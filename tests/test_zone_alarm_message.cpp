// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// An IAS Zone sensor tells the hub about an alarm with the command Zone Status Change Notification (cluster 0x0500,
// command 0x00, server to client; the payload starts with the 16-bit zone status). A decoder that reads only the
// ZoneStatus attribute drops it: the door opens and the hub shows nothing. Two checks:
//
//   1. Every definition the hub can pick that decodes the zone cluster: an exposed key must change when the
//      notification sets bit 0 (alarm_1) or bit 1 (alarm_2, the alarm of some gas and motion sensors). The definitions
//      that rightly show nothing are listed with a reason, and an entry that no longer applies fails too.
//   2. The definitions that once dropped it, key by key and bit by bit as Zigbee2MQTT publishes them (the hub's own
//      alarm works by the key: it watches `contact` or `smoke`, not `alarm`). The notification, the attribute report
//      and the read answer say the same, and every published key is an exposed one.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/definition_runtime.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/store.hpp"
#include "zhc/zcl/decoder.hpp"
#include "registry_order.hpp"
#include "test_ctx.hpp"

using namespace zhc;

namespace {

int g_failed = 0;

// ── Check 1: definitions that show nothing for alarm_1 / alarm_2 ─────────────────────────────────────────────────────
struct Exception { const char* vendor; const char* model; const char* why; };
constexpr Exception kNoAlarm[] = {
    // Zigbee2MQTT reads no alarm from the zone either, only what is named here.
    {"Climax",           "KP-23EL-ZBS-ACE", "keypad: tamper, battery_low"},
    {"Develco",          "KEYZB-110",       "keypad: tamper, battery_low"},
    {"Develco",          "ZHOT201",         "tamper, battery_low; the motion comes from the occupancy cluster"},
    {"Ewelink",          "NAS-AB03B3",      "siren: battery_low; `alarm` is its on / off switch"},
    {"Ewelink",          "NAS-AB06B3",      "siren: battery_low; `alarm` is its on / off switch"},
    {"Loginovo",         "ZG-101Z",         "button: battery_low"},
    {"Pushok",           "POK012",          "ac_status, battery_defect"},
    {"CustomDevicesDiy", "ptvo.switch",     "publishes alarm_lN without a row: what a channel is, is the unit's own setting"},
    // The event is in another place than these two bits.
    {"Heiman",           "HS2DB",           "doorbell: a press is status 0x8000 (check_doorbells)"},
    {"Heiman",           "HS2SS-E_V03",     "doorbell: a press is status 0x8000 (check_doorbells)"},
    {"Byun",             "M415-5C",         "the alarm is status 0x0021, the end another cluster"},
    {"Byun",             "M415-6C",         "the alarm is status 0x0021, the end another cluster"},
    {"Fireangel",        "W2-Module",       "the alarm is bit 8"},
    {"Kami",             "N20",             "the contact is byte 7 of the frame"},
    {"Xiaomi",           "DJT12LM",         "the vibration is an attribute of its own"},
    // Zigbee2MQTT reads the attribute report only (ias_alarm_only_alarm_1).
    {"Cleverio",         "SA100",           "siren"},
    {"Woox",             "R7051",           "siren"},
};

// ── Check 2: key <- status bit ───────────────────────────────────────────────────────────────────────────────────────
struct Bit { const char* key; int bit; bool inverted; };
struct Device { const char* vendor; const char* model; std::uint8_t endpoint; std::vector<Bit> keys; };

constexpr Bit kContact{"contact", 0, true};   // closed = the bit is clear
constexpr Bit kTamper{"tamper", 2, false};
constexpr Bit kBatteryLow{"battery_low", 3, false};
const std::vector<Bit> kAlarm = {{"alarm", 0, false}, kTamper, kBatteryLow};
const std::vector<Bit> kSplitAlarm = {{"alarm_1", 0, false}, {"alarm_2", 1, false}, kTamper, kBatteryLow};
const std::vector<Bit> kDevelcoSiren = {{"smoke", 0, false}, kBatteryLow, {"supervision_reports", 4, false},
                                        {"restore_reports", 5, false}, {"test", 8, false}};
const std::vector<Bit> kHalo = {{"smoke", 0, false}, kTamper, kBatteryLow, {"mains_power_connected", 7, true},
                                {"test", 8, false}};
const std::vector<Bit> kHaloCo = {{"carbon_monoxide", 0, false}};

const Device kDevices[] = {
    {"Ikea", "E2013", 2, {kContact}},   // PARASOLL: the zone is on endpoint 2, the key has no endpoint
    {"Ikea", "E2202", 1, {{"water_leak", 0, false}}},   // BADRING
    {"Ikea", "E1842", 1, {{"water_leak", 0, false}}},   // KNYCKLAN
    {"Sunricher", "SR-ZG9010A", 1, {kContact}},
    {"Pushok", "POK019", 1, {kContact}},
    {"NoDieby", "ND-01", 1, {{"occupancy", 0, false}}},
    {"Shinasystem", "DSM-300ZB", 1, {kContact, kTamper, kBatteryLow}},
    {"Shinasystem", "FAM-300Z", 1, {{"smoke", 0, false}}},
    {"Robb", "ROB_200-001-0", 1, {kContact, kTamper, kBatteryLow}},
    {"Robb", "ROB_200-070-0", 1, kSplitAlarm},
    {"SlackyDiy", "TS0203-z-Sld", 1, {kContact}},
    {"SlackyDiy", "Watermeter_TLSR8258", 1, {{"water_leak", 0, false}}},
    {"Develco", "KEYZB-110", 44, {kTamper, kBatteryLow}},
    {"Develco", "SIRZB-110", 43, kDevelcoSiren},
    {"Develco", "SIRZB-111", 43, kDevelcoSiren},
    {"Feibit", "FB56-DOS06HM1.1", 1, kSplitAlarm},
    {"Ewelink", "NAS-AB03B3", 1, {kBatteryLow}},
    {"Ewelink", "NAS-AB06B3", 1, {kBatteryLow}},
    {"Immax", "07502L", 1, {{"occupancy", 0, false}, kTamper}},
    {"Bosch", "BSIR-EZ", 1, {{"external_trigger", 0, false}, {"power_outage", 1, false}, kTamper}},
    {"Climax", "KP-23EL-ZBS-ACE", 1, {kTamper, kBatteryLow}},
    {"Frient", "SIRZB-112", 1, {{"alarm_alarm_1", 0, false}, {"alarm_alarm_2", 1, false}, kTamper, kBatteryLow}},
    {"HaloSmartLabs", "HALO", 1, kHalo},
    {"HaloSmartLabs", "HALO", 3, kHaloCo},
    {"HaloSmartLabs", "HALO+", 1, kHalo},
    {"HaloSmartLabs", "HALO+", 3, kHaloCo},
    {"Somfy", "1811680", 1, {{"alarm_1", 0, false}, kBatteryLow}},
    {"Somfy", "1811681", 1, {{"occupancy", 0, false}, kBatteryLow}},
    {"Vesternet", "VES-ZB-PIR-21", 1,
     {{"occupancy_alarm_1", 0, false}, {"occupancy_alarm_2", 1, false}, kTamper, kBatteryLow}},
    // Zigbee2MQTT publishes `alarm`, or reads no zone status while the definition has an `alarm` row: the row fills.
    {"Heiman", "HS2WD-EF", 1, kAlarm},
    {"Schneider", "S520619", 1, kAlarm},
    {"Adeo", "LDSENK07", 1, kAlarm},
    {"Lincukoo", "E04CF-Z10T", 1, kAlarm},
    {"Lincukoo", "SZLM04U", 1, kAlarm},
    {"Bitron", "AV2010/29A", 1, kAlarm},
    {"Immax", "07504L", 1, kAlarm},
    {"Immax", "07505L", 1, kAlarm},
    {"Ecolink", "FFZB1-SM-ECO", 1, kAlarm},
    {"Onenuo", "288WZ", 1, kAlarm},
};

// ── Helpers ──────────────────────────────────────────────────────────────────────────────────────────────────────────
using Payload = std::map<std::string, std::string>;   // key -> true / false / the text

enum class Form { Notification, Report, ReadAnswer };
constexpr Form kForms[] = {Form::Notification, Form::Report, Form::ReadAnswer};
constexpr const char* kFormName[] = {"notification", "report", "read answer"};

std::vector<std::uint8_t> message(Form form, unsigned status) {
    const auto lo = static_cast<std::uint8_t>(status & 0xFF);
    const auto hi = static_cast<std::uint8_t>(status >> 8);
    switch (form) {
        case Form::Report: return {0x18, 0x01, 0x0A, 0x02, 0x00, 0x19, lo, hi};
        case Form::ReadAnswer: return {0x18, 0x01, 0x01, 0x02, 0x00, 0x00, 0x19, lo, hi};
        default: return {0x09, 0x01, 0x00, lo, hi, 0x00, 0xFF, 0x00, 0x00};
    }
}

Payload decode(const PreparedDefinition& def, std::uint16_t cluster, std::uint8_t endpoint,
               const std::vector<std::uint8_t>& bytes, RuntimeContext& ctx) {
    InboundApsFrame frame{};
    frame.cluster_id = cluster;
    frame.src_endpoint = endpoint;
    frame.dst_endpoint = 1;
    frame.data = bytes;
    DecodedMessage msg{};
    if (!decode_frame(frame, {}, msg)) return {{"the frame", "does not decode"}};
    const DispatchResult r = dispatch_from_zigbee(msg, {}, def, frame, ctx);
    Payload out;
    for (std::uint8_t i = 0; i < r.merged.count; ++i) {
        const Value& v = r.merged.items[i].value;
        std::string& value = out[r.merged.items[i].key];
        if (v.type == ValueType::Bool) value = v.b ? "true" : "false";
        else value = v.type == ValueType::StringRef ? v.str : "?";
    }
    return out;
}

Payload decode(const PreparedDefinition& def, Form form, std::uint8_t endpoint, unsigned status,
               RuntimeContext& ctx = test_ctx()) {
    return decode(def, 0x0500, endpoint, message(form, status), ctx);
}

std::string text(const Payload& p) {
    std::string s;
    for (const auto& [key, value] : p) s += " " + key + "=" + value;
    return s.empty() ? " nothing" : s;
}

bool exposes(const PreparedDefinition& def, const std::string& key) {
    for (std::size_t i = 0; i < def.exposes_count; ++i)
        if (def.exposes[i].name && key == def.exposes[i].name) return true;
    return false;
}

bool reads_zone(const PreparedDefinition& def) {
    for (std::size_t i = 0; i < def.from_zigbee_count; ++i) {
        const FzConverter* fz = def.from_zigbee[i];
        if (fz && fz->cluster && std::strcmp(fz->cluster, "ssIasZone") == 0) return true;
    }
    return false;
}

// The one that reads the zone: a few models have a second definition of the same name, built on Tuya datapoints.
const PreparedDefinition* find(const char* vendor, const char* model) {
    for (const PreparedDefinition* d : all())
        if (d && std::strcmp(d->vendor, vendor) == 0 && std::strcmp(d->model, model) == 0 && reads_zone(*d)) return d;
    std::printf("  no definition of %s %s reads the zone\n", vendor, model);
    ++g_failed;
    return nullptr;
}

void expect(const PreparedDefinition& def, Form form, std::uint8_t endpoint, unsigned status, const Payload& want,
            RuntimeContext& ctx = test_ctx()) {
    const Payload got = decode(def, form, endpoint, status, ctx);
    if (got != want) {
        std::printf("  %s %s endpoint %u, %s with status 0x%04X:%s, not%s\n", def.vendor, def.model, endpoint,
                    kFormName[static_cast<int>(form)], status, text(got).c_str(), text(want).c_str());
        ++g_failed;
    }
    for (const auto& [key, value] : got)
        if (!exposes(def, key)) {
            std::printf("  %s %s publishes %s and does not show it\n", def.vendor, def.model, key.c_str());
            ++g_failed;
        }
}

// ── The checks ───────────────────────────────────────────────────────────────────────────────────────────────────────
bool shows_alarm(const PreparedDefinition& def) {
    for (const std::uint8_t endpoint : {1, 2, 3}) {
        const Payload idle = decode(def, Form::Notification, endpoint, 0x0000);
        for (const unsigned status : {0x0001u, 0x0002u})
            for (const auto& [key, value] : decode(def, Form::Notification, endpoint, status)) {
                const auto before = idle.find(key);
                if (exposes(def, key) && (before == idle.end() || before->second != value)) return true;
            }
    }
    return false;
}

void check_every_definition() {
    int zone = 0, dropped = 0;
    std::vector<bool> used(sizeof(kNoAlarm) / sizeof(kNoAlarm[0]), false);
    for (const PreparedDefinition* d : all()) {
        if (!d || !reads_zone(*d)) continue;
        ++zone;
        const bool shown = shows_alarm(*d);
        std::size_t e = 0;
        while (e < used.size() && (std::strcmp(kNoAlarm[e].vendor, d->vendor) != 0 ||
                                   std::strcmp(kNoAlarm[e].model, d->model) != 0)) ++e;
        if (e < used.size()) used[e] = true;
        if (shown && e < used.size()) {
            std::printf("  %s %s shows the alarm now: take it off the list (%s)\n", d->vendor, d->model,
                        kNoAlarm[e].why);
            ++g_failed;
        } else if (!shown && e == used.size()) {
            std::printf("  %s %s drops the alarm\n", d->vendor, d->model);
            ++dropped;
        }
    }
    for (std::size_t e = 0; e < used.size(); ++e)
        if (!used[e]) {
            std::printf("  %s %s is on the list and does not read the zone\n", kNoAlarm[e].vendor, kNoAlarm[e].model);
            ++g_failed;
        }
    std::printf("%d definitions read the zone, %d of them drop the alarm\n", zone, dropped);
    g_failed += dropped;
}

void check_keys() {
    for (const Device& device : kDevices) {
        const PreparedDefinition* def = find(device.vendor, device.model);
        if (!def) continue;
        for (int bit = -1; bit < 10; ++bit) {   // no bit set, then each one alone
            const unsigned status = bit < 0 ? 0u : 1u << bit;
            Payload want;
            for (const Bit& k : device.keys) want[k.key] = (k.bit == bit) != k.inverted ? "true" : "false";
            for (const Form form : kForms) expect(*def, form, device.endpoint, status, want);
        }
    }
}

// A press comes with the notification alone: a report or a read answer repeats the last status and must not ring, and
// neither must a repeated notification (the same transaction number).
void check_doorbells() {
    struct Doorbell { const char* vendor; const char* model; unsigned press; };
    for (const Doorbell bell : {Doorbell{"Heiman", "HS2DB", 0x8000}, Doorbell{"Heiman", "HS2SS-E_V03", 0x8000},
                                Doorbell{"Lidl", "HG06668", 0x0001}}) {
        const PreparedDefinition* def = find(bell.vendor, bell.model);
        if (!def) continue;
        const Payload idle = {{"battery_low", "false"}, {"tamper", "false"}};
        const Payload pressed = {{"action", "pressed"}, {"battery_low", "false"}, {"tamper", "false"}};
        expect(*def, Form::Notification, 1, 0x0000, idle);
        expect(*def, Form::Notification, 1, 0x0002, idle);
        expect(*def, Form::Notification, 1, 0x0008, {{"battery_low", "true"}, {"tamper", "false"}});
        expect(*def, Form::Notification, 1, bell.press | 0x0004,
               {{"action", "pressed"}, {"battery_low", "false"}, {"tamper", "true"}});
        expect(*def, Form::Report, 1, bell.press, idle);
        expect(*def, Form::ReadAnswer, 1, bell.press, idle);
        RuntimeStore<1> store;
        RuntimeContext ctx{};
        ctx.store = &store;
        ctx.store_get = &RuntimeStore<1>::get;
        expect(*def, Form::Notification, 1, bell.press, pressed, ctx);
        expect(*def, Form::Notification, 1, bell.press, idle, ctx);
    }
}

// What Zigbee2MQTT has the device report: the zone status ("required to prevent the device's reported state being stuck
// after it quickly changed back and forth", ikea.ts) and the low battery of the Bosch siren, which its zone status does
// not carry. The hub stops the setup at a bind the device refuses, so the endpoint must be the one with the cluster.
void check_reports() {
    struct Report { const char* vendor; const char* model; std::uint8_t endpoint; std::uint16_t cluster, attribute; };
    for (const Report& r : {Report{"Ikea", "E2013", 2, 0x0500, 0x0002}, Report{"Ikea", "E2202", 1, 0x0500, 0x0002},
                            Report{"Shinasystem", "FAM-300Z", 1, 0x0500, 0x0002},
                            Report{"Develco", "SIRZB-110", 43, 0x0500, 0x0002},
                            Report{"Develco", "SIRZB-111", 43, 0x0500, 0x0002},
                            Report{"Bosch", "BSIR-EZ", 1, 0x0001, 0x003E}}) {
        const PreparedDefinition* def = find(r.vendor, r.model);
        if (!def) continue;
        bool bound = false, reported = false;
        for (std::size_t i = 0; i < def->bindings_count; ++i)
            if (def->bindings[i].cluster_id == r.cluster) bound = def->bindings[i].endpoint == r.endpoint;
        for (std::size_t i = 0; i < def->reports_count; ++i)
            reported |= def->reports[i].endpoint == r.endpoint && def->reports[i].cluster_id == r.cluster &&
                        def->reports[i].attr_id == r.attribute;
        if (bound && reported) continue;
        std::printf("  %s %s: cluster 0x%04X on endpoint %u is %s\n", r.vendor, r.model, r.cluster, r.endpoint,
                    bound ? "not reported" : "not bound");
        ++g_failed;
    }
}

// PARASOLL with firmware 20230406 has a frame of its own for the contact; this one is Zigbee2MQTT's example (ikea.ts
// ikeaParasollRawConverter), the last byte is 0 while the door is closed.
void check_parasoll_raw() {
    const PreparedDefinition* def = find("Ikea", "E2013");
    for (const std::uint8_t open : {0, 1}) {
        const Payload want = {{"contact", open ? "false" : "true"}};
        const Payload got = decode(*def, 0xFF55, 1,
                                   {0x15, 0x68, 0x11, 0x3E, 0xF0, 0x6E, 0x6F, 0x74, 0x69, 0x66, 0x79, 0, 0, open}, test_ctx());
        if (got == want) continue;
        std::printf("  PARASOLL raw frame ending in %u:%s, not%s\n", open, text(got).c_str(), text(want).c_str());
        ++g_failed;
    }
}

}  // namespace

int main() {
    check_every_definition();
    check_keys();
    check_doorbells();
    check_reports();
    check_parasoll_raw();
    if (g_failed) std::printf("zone_alarm_message: %d checks failed\n", g_failed);
    else std::printf("zone_alarm_message: OK\n");
    return g_failed ? 1 : 0;
}
