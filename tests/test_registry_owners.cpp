// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// The hub takes the first definition that matches a device's model id and manufacturer name. So every id a definition
// names must come back to a definition of the same vendor: a stub of another vendor registered earlier hides the real
// one.

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

#include "registry_order.hpp"
#include "test_ctx.hpp"
#include "zhc/runtime/definition_runtime.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/zcl/decoder.hpp"

namespace {

int g_failed = 0;

const zhc::PreparedDefinition* pick(const char* model, const char* manufacturer) {
    return zhc::find_definition(model, manufacturer, all(), {}, -1);
}

// Ids another vendor's definition wins for good reason: the hub sees only model id, manufacturer name and power source.
// The reasons are the ones in tools/collision_allowlist.txt.
constexpr const char* kIeee     = "z2m tells them apart only by an ieeeAddr regex";
constexpr const char* kBuild    = "z2m tells them apart only by softwareBuildID";
constexpr const char* kEndpoint = "z2m tells them apart only by endpoints and manufacturerID";
struct Known { const char* model; const char* vendor; const char* reason; bool seen; };
Known g_known[] = {
    {"GreenPower_2", "Sunricher", kIeee, false},
    {"GreenPower_2", "Legrand", kIeee, false},
    {"GreenPower_2", "Enocean", kIeee, false},
    {"GreenPower_2", "LedTrading", kIeee, false},
    {"GreenPower_254", "Legrand", kIeee, false},
    {"Dimmer-Switch-ZB3.0", "Ecodim", kEndpoint, false},
    {"TLSR82xx", "Tnce", kEndpoint, false},
    {"ON/OFF -M", "Vesternet", kBuild, false},
    {"HK-ZCC-A", "Vesternet", kBuild, false},
    {"ZGRC-KEY-013", "Vesternet", kBuild, false},
    {"HK-SL-RELAY-A", "Vesternet", kBuild, false},
    {"ZG2833K4_EU06", "Vesternet", kBuild, false},
    {"ZG2833K8_EU05", "Vesternet", kBuild, false},
};

void probe(const zhc::PreparedDefinition& owner, const char* model, const char* manufacturer) {
    const zhc::PreparedDefinition* got = pick(model, manufacturer);
    if (got && std::strcmp(got->vendor, owner.vendor) == 0) return;
    for (Known& k : g_known) {
        if (std::strcmp(k.model, model) == 0 && std::strcmp(k.vendor, owner.vendor) == 0) {
            k.seen = true;
            return;
        }
    }
    ++g_failed;
    std::printf("FAIL %s|%s: %s/%s is hidden by %s/%s\n", model, manufacturer ? manufacturer : "", owner.vendor,
                owner.model, got ? got->vendor : "-", got ? got->model : "nothing");
}

void every_id_reaches_its_vendor() {
    for (const zhc::PreparedDefinition* d : all()) {
        for (std::size_t f = 0; f < d->fingerprints_count; ++f) {
            const auto& p = d->fingerprints[f];
            if (!p.layout && p.model) probe(*d, p.model, p.manufacturer);
        }
        for (std::size_t m = 0; m < d->zigbee_models_count; ++m) {
            if (!d->manufacturer_names_count) probe(*d, d->zigbee_models[m], nullptr);
            for (std::size_t n = 0; n < d->manufacturer_names_count; ++n) {
                probe(*d, d->zigbee_models[m], d->manufacturer_names[n]);
            }
        }
    }
    for (const Known& k : g_known) {
        if (k.seen) continue;
        ++g_failed;
        std::printf("FAIL stale entry %s / %s (%s): delete it\n", k.model, k.vendor, k.reason);
    }
}

// Ids an early stub or an early twin used to take from the maintained definition.
void maintained_definition_wins() {
    struct Row { const char* model; const char* manufacturer; const char* vendor; const char* device; };
    constexpr Row rows[] = {
        {"TS0601", "_TZE200_t1blo2bj", "Neo", "NAS-AB02B2"},
        {"TS0601", "_TZE200_7hfcudw5", "Neo", "NAS-PD07"},
        {"TS0601", "_TZE200_locansqn", "Nous", "SZ-T04"},
        {"TS0601", "_TZE200_zppcgbdj", "Nous", "E6"},
        {"TS0601", "_TZE200_a7sghmms", "Giex", "QT06_2"},
        {"TS0601", "_TZE200_c88teujp", "Saswell", "SEA801-Zigbee/SEA802-Zigbee"},
        {"TS0601", "_TZE200_azqp6ssj", "Saswell", "SEA801-Zigbee/SEA802-Zigbee"},
        {"TS0601", "_TZE200_b6wax7g0", "Moes", "BRT-100-TRV"},
        {"TS0601", "_TZE200_amp6tsvy", "Moes", "ZTS-EU_1gang"},
        {"TS0601", "_TZE284_upt8lzi0", "Moes", "ZS-SF-EUC-WH-MS"},
        {"TS0726", "_TZ3002_vaq2bfcu", "Moes", "SR-ZS"},
        {"TS0601", "_TZE204_xtrnjaoz", "Moes", "GM25TEQ-TYZ-2/25"},
        {"TS0601", "_TZE200_xtrnjaoz", "Moes", "GM25TEQ-TYZ-2/25"},
        {"TS0601", "_TZE284_8whfphjv", "Moes", "GM25TEQ-TYZ-2/25"},
        {"TS0601", "_TZE200_tviaymwx", "Moes", "ZTS-EU_1gang"},
        {"TS0601", "_TZE200_g1ib5ldv", "Moes", "ZTS-EU_2gang"},
        {"TS0601", "_TZE200_tz32mtza", "Moes", "ZTS-EU_3gang"},
        {"TS0601", "_TZE200_1ozguk6x", "Moes", "ZTS-EU_4gang"},
        {"TS0041", "_TZ3000_axpdxqgu", "Moes", "ZT-B-EU1"},
        {"TS0042", "_TZ3000_5e235jpa", "Moes", "ZT-B-EU2"},
        {"TS0043", "_TZ3000_gbm10jnj", "Moes", "ZT-B-EU3"},
        // Ids of one product with a definition each: every one of them carries the product's name.
        {"TS0601", "_TZE200_moycceze", "Immax", "07505L"},
        {"TS0601", "_TZE200_n9clpsht", "Immax", "07505L"},
        {"TS0601", "_TZE200_nyvavzbj", "Immax", "07505L"},
        {"TS0601", "_TZE200_stvgmdjz", "Moes", "SFL02-Z-1"},
        {"TS0601", "_TZE200_ydkqbmpt", "Nova Digital", "TPZ-1"},
        {"TS0601", "_TZE200_z3u99qxt", "Moes", "SFL02-Z-1"},
        {"TS0601", "_TZE200_rd8cdssd", "Nova Digital", "TPZ-3"},
        {"TS0601", "_TZE200_wv9ukqca", "Moes", "SFL02-Z-3"},
        {"TS0601", "_TZE200_zo0cfekv", "Moes", "SFL02-Z-3"},
        {"TS0601", "_TZE200_9dhenr94", "Moes", "SFL02-Z-4"},
        {"TS0601", "_TZE200_dq8bu0pt", "Moes", "SFL02-Z-4"},
        {"TS0601", "_TZE200_hmabvy81", "Nova Digital", "TPZ-4"},
        {"TS0601", "_TZE200_fhn3negr", "Moes", "SH4-ZB"},
        {"TS0601", "_TZE204_x9usygq1", "Moes", "ZHT-PT01-M-MS"},
        {"TS0601", "_TZE284_rlytpmij", "Moes", "ZHT-S01"},
        {"TS0601", "_TZE204_zxkwaztm", "Moes", "ZHT-S03"},
        {"TS011F", "_TZ3000_2xlvlnez", "Moes", "ZP-LZ-FR2U"},
        {"TS011F", "_TZ3000_cymsnfvf", "Moes", "ZP-LZ-FR2U"},
        {"TS011F", "_TZ3210_2uk4z8ce", "Moes", "ZP-LZ-FR2U"},
        {"TS0601", "_TZE200_a1ovdobn", "Moes", "ZS-D1"},
        {"TS0601", "_TZE284_a1ovdobn", "Moes", "ZS-D1"},
        {"TS0601", "_TZE200_rlqamjhp", "Moes", "ZS-D2"},
        {"TS0601", "_TZE284_vizxbhco", "Moes", "ZS-D3"},
        {"TS0601", "_TZE200_ivdc0kwl", "Moes", "ZTRV-S01"},
        {"TS0601", "_TZE200_127x7wnl", "Moes", "ZTS-EUR-C"},
        {"TS0601", "_TZE200_nhyj64w2", "Moes", "ZTS-EUR-C"},
        {"TS0601", "_TZE204_5slehgeo", "Moes", "ZTS-EUR-C"},
        {"TS0601", "_TZE284_5slehgeo", "Moes", "ZTS-EUR-C"},
        {"TS0601", "_TZE200_ne4pikwm", "Nedis", "ZBHTR20WT"},
        {"TS0601", "_TZE284_hcs66axl", "Nedis", "ZBHTR20WT"},
        {"TS0601", "_TZE284_ne4pikwm", "Nedis", "ZBHTR20WT"},
        {"TS0601", "_TZE204_kgaxpvxr", "Onenuo", "288WZ"},
        {"TS0601", "_TZE284_n4ttsck2", "Onenuo", "288WZ"},
    };
    for (const Row& r : rows) {
        const zhc::PreparedDefinition* got = pick(r.model, r.manufacturer);
        if (got && std::strcmp(got->vendor, r.vendor) == 0 && std::strcmp(got->model, r.device) == 0) continue;
        ++g_failed;
        std::printf("FAIL %s|%s: want %s/%s, got %s/%s\n", r.model, r.manufacturer, r.vendor, r.device,
                    got ? got->vendor : "-", got ? got->model : "nothing");
    }
}

bool shown(const zhc::PreparedDefinition& d, const char* key) {
    for (std::size_t i = 0; i < d.exposes_count; ++i) {
        if (std::strcmp(d.exposes[i].name, key) == 0) return true;
    }
    return false;
}

// What the maintained definition makes of a datapoint, as z2m's converter of the device does (lib/legacy.ts), and the
// datapoint it writes for the same word.
void maintained_definition_speaks_the_device() {
    struct Row { const char* manufacturer; std::uint8_t dp, type, value; const char* key; const char* word; bool write; };
    constexpr Row rows[] = {
        {"_TZE200_b6wax7g0",   7, 1,  1, "running_state",               "idle",  false},
        {"_TZE200_b6wax7g0",   7, 1,  0, "running_state",               "heat",  false},
        {"_TZE200_b6wax7g0",   9, 1,  1, "window",                      "false", false},   // CLOSED
        {"_TZE200_b6wax7g0",   9, 1,  0, "window",                      "true",  false},   // OPEN
        {"_TZE200_t1blo2bj",  21, 4,  5, "melody",                      "5",     true},
        {"_TZE200_7hfcudw5", 102, 4,  3, "battery_low",                 "true",  false},
        {"_TZE200_7hfcudw5", 102, 4,  0, "battery_low",                 "false", false},
        {"_TZE200_7hfcudw5", 106, 1,  1, "temperature_scale",           "°C",    true},
        {"_TZE200_7hfcudw5", 106, 1,  0, "temperature_scale",           "°F",    true},
        {"_TZE200_7hfcudw5", 113, 4,  0, "alarm",                       "over_temperature", false},
        {"_TZE200_zppcgbdj",  17, 2, 30, "temperature_report_interval", "30",    true},
        {"_TZE200_zppcgbdj",  19, 2,  5, "temperature_sensitivity",     "0.5",   true},
        {"_TZE200_zppcgbdj",  20, 2,  3, "humidity_sensitivity",        "3",     true},
        {"_TZE200_fhn3negr",  34, 2, 110, "battery",                    "60",    false},   // the device counts 50..150
    };
    for (const Row& r : rows) {
        const zhc::PreparedDefinition& d = *pick("TS0601", r.manufacturer);
        const std::uint8_t wide[] = {0, 0, 0, r.value};
        const std::span<const std::uint8_t> data(r.type == 2 ? wide : wide + 3, r.type == 2 ? 4 : 1);

        zhc::DecodedMessage msg{};
        msg.family = zhc::FrameFamily::TuyaDp;
        msg.type = zhc::MessageType::Command;
        msg.cluster = "manuSpecificTuya";
        msg.direction = zhc::Direction::ServerToClient;
        msg.command_id = 0x02;
        msg.src_endpoint = msg.dst_endpoint = 1;
        zhc::InboundApsFrame raw{};
        raw.cluster_id = 0xEF00;
        raw.src_endpoint = raw.dst_endpoint = 1;
        const zhc::TuyaDpRecord rec[] = {{r.dp, r.type, data}};
        const auto got = zhc::dispatch_from_zigbee(msg, rec, d, raw, test_ctx());
        const zhc::Value* v = got.merged.find(r.key);
        char word[32] = "nothing";
        if (v && v->type == zhc::ValueType::StringRef) std::snprintf(word, sizeof(word), "%s", v->str);
        else if (v && v->type == zhc::ValueType::Bool) std::snprintf(word, sizeof(word), "%s", v->b ? "true" : "false");
        else if (v && v->type == zhc::ValueType::Float) std::snprintf(word, sizeof(word), "%g", v->f);
        else if (v) std::snprintf(word, sizeof(word), "%d", static_cast<int>(v->i));
        if (std::strcmp(word, r.word) != 0 || !shown(d, r.key)) {
            ++g_failed;
            std::printf("FAIL %s datapoint %u = %u: want %s = %s, got %s%s\n", r.manufacturer, r.dp, r.value, r.key, r.word,
                        word, shown(d, r.key) ? "" : " (not shown)");
        }
        if (!r.write) continue;

        zhc::Value in{};
        in.type = r.type == 2 ? zhc::ValueType::Float : zhc::ValueType::StringRef;
        if (r.type == 2) in.f = std::strtof(r.word, nullptr);
        else in.str = r.word;
        std::uint8_t out[32] = {};
        const auto w = zhc::dispatch_to_zigbee(d, r.key, in, test_ctx(), out);
        // ZCL header and sequence number, then the datapoint: id, type, length (2), value
        const std::size_t n = data.size() + 4;
        const std::uint8_t head[] = {r.dp, r.type, 0, static_cast<std::uint8_t>(data.size())};
        if (w.ok && w.frame_size >= n && std::memcmp(out + w.frame_size - n, head, 4) == 0 &&
            std::memcmp(out + w.frame_size - data.size(), data.data(), data.size()) == 0) continue;
        ++g_failed;
        std::printf("FAIL %s %s = %s: %s\n", r.manufacturer, r.key, r.word, w.ok ? "wrong datapoint" : "refused");
    }
}

bool lists(const zhc::PreparedDefinition& d, const char* key, std::initializer_list<const char*> words) {
    for (std::size_t i = 0; i < d.exposes_count; ++i) {
        const zhc::Expose& e = d.exposes[i];
        if (std::strcmp(e.name, key) != 0 || e.enum_count != words.size()) continue;
        return std::equal(words.begin(), words.end(), e.enum_values,
                          [](const char* a, const char* b) { return std::strcmp(a, b) == 0; });
    }
    return false;
}

// The touch switches list the words their two settings take: without them a UI has nothing to offer.
void moes_switch_settings_list_their_words() {
    for (const char* manufacturer : {"_TZE200_tviaymwx", "_TZE200_amp6tsvy", "_TZE200_g1ib5ldv", "_TZE200_tz32mtza",
                                     "_TZE200_1ozguk6x"}) {
        const zhc::PreparedDefinition& d = *pick("TS0601", manufacturer);
        if (lists(d, "power_on_behavior", {"off", "on", "previous"}) &&
            lists(d, "indicate_light", {"off", "switch", "position", "freeze"})) continue;
        ++g_failed;
        std::printf("FAIL %s: power_on_behavior or indicate_light does not list its words\n", manufacturer);
    }
}

// z2m gives the ZT-B-EU remotes a battery and a list of actions, no voltage, and binds nothing: battery reporting makes
// remotes of this kind drop off the network.
void moes_remotes_as_z2m() {
    struct Row {
        const char* model;
        const char* manufacturer;
        std::initializer_list<const char*> actions;
        const char* second_button_twice;
    };
    const Row rows[] = {
        {"TS0041", "_TZ3000_axpdxqgu", {"single", "double", "hold"}, "double"},
        {"TS0042", "_TZ3000_5e235jpa", {"1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold"},
         "2_double"},
        {"TS0043", "_TZ3000_gbm10jnj", {"1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold", "3_single",
                                        "3_double", "3_hold"},
         "2_double"},
    };
    for (const Row& r : rows) {
        const zhc::PreparedDefinition& d = *pick(r.model, r.manufacturer);
        if (!lists(d, "action", r.actions) || !shown(d, "battery") || shown(d, "voltage") || d.bindings_count) {
            ++g_failed;
            std::printf("FAIL %s|%s: actions, battery, voltage or binds are not z2m's\n", r.model, r.manufacturer);
        }
        const std::uint8_t press[] = {0x01, 0x0C, 0xFD, 0x01};   // commandTuyaAction, 1 = double
        zhc::InboundApsFrame raw{};
        raw.cluster_id = 0x0006;
        raw.src_endpoint = 2;
        raw.dst_endpoint = 1;
        raw.data = press;
        zhc::DecodedMessage msg{};
        const bool decoded = zhc::decode_frame(raw, {}, msg);
        msg.cluster = "genOnOff";
        const auto got = zhc::dispatch_from_zigbee(msg, {}, d, raw, test_ctx());
        const zhc::Value* v = got.merged.find("action");
        if (decoded && v && v->type == zhc::ValueType::StringRef && std::strcmp(v->str, r.second_button_twice) == 0) continue;
        ++g_failed;
        std::printf("FAIL %s|%s: a double press on endpoint 2 is not %s\n", r.model, r.manufacturer, r.second_button_twice);
    }
}

// The settings z2m lets a user change: listed as settable with z2m's limits and step, and a write sends the value
// datapoint z2m sends.
void moes_and_nedis_thermostat_settings_can_be_set() {
    struct Row {
        const char* manufacturer;
        const char* key;
        double min, max, step;
        float value;
        std::uint8_t dp;
        std::int32_t sent;
    };
    constexpr Row rows[] = {
        {"_TZE200_fhn3negr", "current_heating_setpoint",      0.0, 30, 0.5, 21.5f,  16,  43},
        {"_TZE200_fhn3negr", "comfort_temperature",           5.0, 30, 0.5, 14.5f, 101,  29},
        {"_TZE200_fhn3negr", "eco_temperature",               5.0, 30, 0.5, 14.5f, 102,  29},
        {"_TZE200_fhn3negr", "local_temperature_calibration", -5., 5., 0.1, -1.5f, 104, -15},
        {"_TZE200_fhn3negr", "auto_setpoint_override",        0.5, 30, 0.5, 11.5f, 105,  23},
        {"_TZE200_fhn3negr", "open_window_temperature",       5.0, 30, 0.5, 14.5f, 116,  29},
        {"_TZE200_fhn3negr", "window_detection_time",         0.0, 60, 0.0, 22.0f, 117,  22},
        {"_TZE200_ivdc0kwl", "current_heating_setpoint",      5.0, 35, 0.5, 21.5f, 108, 215},
        {"_TZE204_zxkwaztm", "current_heating_setpoint",      5.0, 35, 0.5, 21.5f,  16, 215},
        {"_TZE284_rlytpmij", "current_heating_setpoint",      5.0, 35, 0.5, 21.5f, 111, 215},
        {"_TZE204_x9usygq1", "current_heating_setpoint",      5.0, 30, 0.5, 21.5f,  50, 215},
        {"_TZE200_ne4pikwm", "current_heating_setpoint",      5.0, 30, 0.5, 21.5f, 103, 215},
        {"_TZE284_ne4pikwm", "current_heating_setpoint",      5.0, 30, 0.5, 21.5f, 103, 215},
        {"_TZE284_hcs66axl", "current_heating_setpoint",      5.0, 30, 0.5, 21.5f, 103, 215},
    };
    for (const Row& r : rows) {
        const zhc::PreparedDefinition& d = *pick("TS0601", r.manufacturer);
        const zhc::Expose* e = nullptr;
        for (std::size_t i = 0; i < d.exposes_count; ++i) {
            if (std::strcmp(d.exposes[i].name, r.key) == 0) e = &d.exposes[i];
        }
        if (!e || e->access != zhc::Access::StateSet || zhc::expose_min(*e) != r.min || zhc::expose_max(*e) != r.max ||
            zhc::expose_step(*e) != r.step) {
            ++g_failed;
            std::printf("FAIL %s %s: not settable, or not with z2m's limits\n", r.manufacturer, r.key);
        }
        zhc::Value in{};
        in.type = zhc::ValueType::Float;
        in.f = r.value;
        std::uint8_t out[32] = {};
        const auto w = zhc::dispatch_to_zigbee(d, r.key, in, test_ctx(), out);
        const auto u = static_cast<std::uint32_t>(r.sent);
        const std::uint8_t want[] = {r.dp, 2, 0, 4, static_cast<std::uint8_t>(u >> 24), static_cast<std::uint8_t>(u >> 16),
                                     static_cast<std::uint8_t>(u >> 8), static_cast<std::uint8_t>(u)};
        if (w.ok && w.frame_size >= sizeof(want) &&
            std::memcmp(out + w.frame_size - sizeof(want), want, sizeof(want)) == 0) continue;
        ++g_failed;
        std::printf("FAIL %s %s = %g: %s\n", r.manufacturer, r.key, static_cast<double>(r.value),
                    w.ok ? "wrong datapoint" : "refused");
    }
    // Neither has a datapoint, in z2m or here.
    const zhc::PreparedDefinition& valve = *pick("TS0601", "_TZE200_fhn3negr");
    if (shown(valve, "state") || shown(valve, "action")) {
        ++g_failed;
        std::printf("FAIL _TZE200_fhn3negr: shows state or action, which the valve does not have\n");
    }
}

// z2m's coverPosition() lists `state` next to `position`; a UI draws the cover buttons from it.
void gm25_exposes_state() {
    if (shown(*pick("TS0601", "_TZE204_xtrnjaoz"), "state")) return;
    ++g_failed;
    std::printf("FAIL _TZE204_xtrnjaoz: no state expose\n");
}

}  // namespace

int main() {
    every_id_reaches_its_vendor();
    maintained_definition_wins();
    maintained_definition_speaks_the_device();
    gm25_exposes_state();
    moes_switch_settings_list_their_words();
    moes_remotes_as_z2m();
    moes_and_nedis_thermostat_settings_can_be_set();
    std::printf("registry_owners: %d failed\n", g_failed);
    return g_failed ? 1 : 0;
}
