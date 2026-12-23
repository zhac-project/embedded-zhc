// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// A key shown as an on / off switch (a Binary expose) takes true / false, 1 / 0, 1.0 / 0.0 and "1" / "0" alike: the
// hub's page writes a boolean, Home Assistant sends "1" / "0", a rule sends a number. dispatch_to_zigbee brings them
// to a Bool, so a converter need not know them all. Checked on a made-up definition (which converter is asked with what,
// in which order) and on every writable switch in the registry: each form of on sends the same frames, so does each form
// of off, and the two differ.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <span>
#include <string>
#include <string_view>

#include "registry_order.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/store.hpp"
#include "zhc/types.hpp"
#include "zhc/zcl/decoder.hpp"
#include "test_ctx.hpp"

using namespace zhc;
namespace {
int g_failures = 0;
void check(bool ok, const std::string& what) {
    if (!ok) { std::printf("  FAIL: %s\n", what.c_str()); ++g_failures; }
}

Value flag(bool b)       { Value v{}; v.type = ValueType::Bool; v.b = b; return v; }
Value uns(unsigned u)    { Value v{}; v.type = ValueType::Uint; v.u = u; return v; }
Value num(int i)         { Value v{}; v.type = ValueType::Int; v.i = i; return v; }
Value dec(float f)       { Value v{}; v.type = ValueType::Float; v.f = f; return v; }
Value str(const char* s) { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
struct Form { const char* name; Value on, off; };
const Form kForms[] = {{"true", flag(true), flag(false)}, {"1 (unsigned)", uns(1), uns(0)}, {"1 (signed)", num(1), num(0)},
                       {"1.0", dec(1), dec(0)}, {"\"1\"", str("1"), str("0")}};

// ── The dispatcher, on a made-up definition ────────────────────────

std::string text(const Value& v) {
    switch (v.type) {
        case ValueType::Bool:      return v.b ? "true" : "false";
        case ValueType::Uint:      return "u" + std::to_string(v.u);
        case ValueType::Int:       return "i" + std::to_string(v.i);
        case ValueType::Float:     return "f" + std::to_string(v.f);
        case ValueType::StringRef: return std::string("'") + v.str + "'";
        default:                   return "none";
    }
}

// What a converter takes.
struct Takes { char name; bool boolean, number; };
std::string g_asked;   // who was asked with what, in order
bool tz_takes(std::string_view, const Value& v, const TzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
              std::span<std::uint8_t> out, std::size_t& n) {
    const Takes& t = *static_cast<const Takes*>(self.user_config);
    if (!g_asked.empty()) g_asked += ' ';
    g_asked += t.name + (":" + text(v));
    if (ctx.tz_cluster_override != 0xFFFF || ctx.read_back.count || ctx.tz_consumed || ctx.tz_frames_before ||
        ctx.tz_frames_after || ctx.tz_gap_ms || ctx.tz_queue_key || n)
        g_asked += "(left over)";
    const bool takes = v.type == ValueType::Bool ? t.boolean
                                                 : v.type != ValueType::StringRef && v.type != ValueType::None && t.number;
    if (!takes) {   // a refusal that leaves everything set
        ctx.tz_cluster_override = 0x0008;
        ctx.read_back.count = 1;
        ctx.tz_consumed = ctx.tz_frames_before = ctx.tz_frames_after = 1;
        ctx.tz_gap_ms = 100;
        ctx.tz_queue_key = "queue";
        n = 1;
        return false;
    }
    const std::string s = text(v);
    n = s.copy(reinterpret_cast<char*>(out.data()), out.size());
    return true;
}
constexpr Takes kA{'a', true, false}, kB{'b', false, true}, kC{'c', false, false}, kD{'d', true, true};
constexpr TzConverter tz(const char* key, const Takes& t) {
    return {.key = key, .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x01, .fn = tz_takes, .user_config = &t};
}
constexpr TzConverter kConverters[] = {
    tz("lamp", kA), tz("fan", kB), tz("siren", kC), tz("siren", kA), tz("level", kD), tz("contact", kD), tz("state", kD)};
constexpr Expose row(const char* name, ExposeType type, Access access) {
    return {name, type, access, nullptr, nullptr, nullptr, 0};
}
constexpr Expose kExposes[] = {
    row("lamp", ExposeType::Binary, Access::StateSet), row("fan", ExposeType::Binary, Access::StateSet),
    row("siren", ExposeType::Binary, Access::StateSet), row("level", ExposeType::Numeric, Access::StateSet),
    row("contact", ExposeType::Binary, Access::State),
    row("state_l1", ExposeType::Binary, Access::StateSet), row("state_cover", ExposeType::Enum, Access::StateSet)};
constexpr EndpointLabel kLabels[] = {{"l1", 1}, {"cover", 3}};

// One write; the converters asked and, after "->", the frame ("refused" when none was made).
std::string ask(const PreparedDefinition& def, const char* key, const Value& v, std::uint8_t endpoint = 1) {
    std::uint8_t out[32]{};
    RuntimeContext ctx{};
    ctx.tz_endpoint = endpoint;
    g_asked.clear();
    const TzDispatchResult r = dispatch_to_zigbee(def, key, v, ctx, out);
    return g_asked + " -> " + (r.ok ? std::string(reinterpret_cast<const char*>(out), r.frame_size) : "refused");
}

void dispatcher() {
    std::printf("dispatcher\n");
    const TzConverter* list[std::size(kConverters)];
    for (std::size_t i = 0; i < std::size(list); ++i) list[i] = &kConverters[i];
    PreparedDefinition def{};
    def.exposes = kExposes;             def.exposes_count = std::size(kExposes);
    def.to_zigbee = list;               def.to_zigbee_count = std::size(list);
    def.endpoint_map = kLabels;         def.endpoint_map_count = std::size(kLabels);

    auto is = [&](const std::string& got, const std::string& want, const std::string& what) {
        check(got == want, what + ": " + got + ", expected " + want);
    };
    for (const Form& f : kForms) for (const bool on : {true, false}) {
        const Value& v = on ? f.on : f.off;
        const std::string w = on ? "true" : "false", as = std::string(" ") + f.name + (on ? "" : " (off)");
        is(ask(def, "lamp", v), "a:" + w + " -> " + w, "asked with a Bool," + as);
        is(ask(def, "fan", v), "b:" + w + " -> refused", "a number is never tried (registry() finds such a converter)," + as);
        is(ask(def, "siren", v), "c:" + w + " a:" + w + " -> " + w, "the first refuses, the next one writes," + as);
        is(ask(def, "state", v, 1), "d:" + w + " -> " + w, "state of the endpoint shown as a switch," + as);
        is(ask(def, "state_l1", v, 1), " -> refused", "no converter names the key," + as);
        // Not a switch: the value arrives as it was written.
        const std::string given = text(v), end = v.type == ValueType::StringRef ? " -> refused" : " -> " + given;
        is(ask(def, "level", v), "d:" + given + end, "a number setting," + as);
        is(ask(def, "contact", v), "d:" + given + end, "shown, but not to be written," + as);
        is(ask(def, "state", v, 3), "d:" + given + end, "state of the endpoint shown as a cover," + as);
    }
    // Anything else goes through a switch as given too, once.
    for (const Value& v : {uns(2), num(-1), dec(0.5f), str("ON"), str("true"), str(""), Value{}})
        is(ask(def, "lamp", v), "a:" + text(v) + " -> refused", "not a form of on / off");
}

// ── Every writable switch in the registry ──────────────────────────

RuntimeStore<1> g_store;
const char* g_kept = nullptr;   // the text the hub keeps for every key; nullptr = none
bool state_text(std::uint16_t, const char*, char* out, std::size_t cap) {
    return g_kept && std::snprintf(out, cap, "%s", g_kept) > 0;
}

// A write as the hub sends it (zhac-components zhc_adapter/src/tz_send.hpp): a label on the key names the endpoint,
// then the main frame, the extra ones, and for a write the device is told at its next report the frames made then.
// Everything that goes out, as text; empty = refused. `message`: all keys of the message the write came in.
std::string write(const PreparedDefinition& def, std::string_view key, const Value& v, const char* kept = nullptr,
                  std::span<const KeyValue> message = {}) {
    RuntimeContext& ctx = test_ctx();
    g_store.reset(0);
    g_kept = kept;
    ctx.store = &g_store; ctx.store_get = &RuntimeStore<1>::get; ctx.state_text = &state_text;
    ctx.tz_message = message.data(); ctx.tz_message_count = static_cast<std::uint8_t>(message.size());
    ctx.tz_endpoint = def.default_endpoint ? def.default_endpoint : 1;
    std::size_t cut = 0;
    for (std::size_t i = 0; def.endpoint_map && i < def.endpoint_map_count; ++i) {
        const std::string_view l(def.endpoint_map[i].label ? def.endpoint_map[i].label : "");
        if (l.size() < cut || l.empty() || key.size() <= l.size() + 1 || !key.ends_with(l) || key[key.size() - l.size() - 1] != '_') continue;
        cut = l.size() + 1;
        ctx.tz_endpoint = def.endpoint_map[i].endpoint;
    }
    key.remove_suffix(cut);
    std::string s;
    char b[160];
    bool queued = false;
    for (int pass = 0; pass <= int(queued); ++pass) {
        ctx.tz_flush = pass == 1;
        for (int f = 0, frames = 1; f < frames; ++f) {
            std::uint8_t out[256]{};
            ctx.tz_frame = static_cast<std::uint8_t>(f);
            const TzDispatchResult r = dispatch_to_zigbee(def, key, v, ctx, out);
            if (!r.ok) { s += f || pass ? " refused" : ""; continue; }
            std::snprintf(b, sizeof b, " [%04x/%02x to %u from %u, %x, %u ms, %u + %u%s%s] ", r.cluster_id, r.command_id,
                          r.endpoint ? r.endpoint : ctx.tz_endpoint, r.src_endpoint, r.profile_id, r.gap_ms, r.frames_before,
                          r.frames_after, r.queue_key ? " " : "", r.queue_key ? r.queue_key : "");
            s += b;
            for (std::size_t i = 0; i < r.frame_size; ++i) { std::snprintf(b, sizeof b, "%02x", out[i]); s += b; }
            for (int i = 0; i < r.read_back.count; ++i) {
                std::snprintf(b, sizeof b, " read %04x/%04x", r.read_back.cluster[i], r.read_back.attr[i]);
                s += b;
            }
            if (!f) { frames += r.frames_before + r.frames_after; queued |= r.queue_key != nullptr; }
        }
    }
    return s;
}

constexpr const char* kSame = "on and off send the same";
constexpr const char* kRefused = "true or false is refused";
// Where that is right.
struct Known { const char* model; const char* key; const char* verdict; const char* why; bool seen = false; };
Known g_known[] = {
    {"PEHPL0X", "alarm_voltage_min", kSame, "a write clears the alarm, whatever the value (z2m alarms_reset)"},
    {"PEHPL0X", "alarm_voltage_max", kSame, "as alarm_voltage_min"},
    {"PEHPL0X", "alarm_power_max", kSame, "as alarm_voltage_min"},
    {"PEHPL0X", "alarm_consumed_energy", kSame, "as alarm_voltage_min"},
    {"106-03", "calibrate_valve", kSame, "a command, sent for any value (z2m plugwise_calibrate_valve)"},
    {"BTH-RA", "boost_heating", kRefused, "no boost while the kept system_mode is not heat (z2m boost_heating)"},
    {"BTH-RM", "boost_heating", kRefused, "as BTH-RA"},
    {"BTH-RM230Z", "boost_heating", kRefused, "as BTH-RA, and only for a radiator"},
};

// What is wrong with the switch `key`, nullptr = nothing; `taken`: some form is written, so it has a writer.
const char* judge(const PreparedDefinition& d, const char* key, const char* kept, bool& taken, std::string& what) {
    std::string on[std::size(kForms)], off[std::size(kForms)];
    bool any = false;
    for (std::size_t i = 0; i < std::size(kForms); ++i) {
        on[i] = write(d, key, kForms[i].on, kept);
        off[i] = write(d, key, kForms[i].off, kept);
        any |= !on[i].empty() || !off[i].empty();
    }
    if (!any) return nullptr;
    taken = true;
    // Some frames carry a number that moves on with every write: leave its two digits out.
    const std::string first = on[0], again = write(d, key, kForms[0].on, kept);
    for (std::size_t p = 1; p < std::min(first.size(), again.size()); ++p)
        if (first[p] != again[p])
            for (auto& side : {on, off}) for (std::size_t i = 0; i < std::size(kForms); ++i)
                if (p < side[i].size()) side[i][p - 1] = side[i][p] = '.';
    for (std::size_t i = 0; i < std::size(kForms); ++i) {
        what = std::string(", ") + kForms[i].name + ":" + on[i] + " /" + off[i];
        if ((on[i].empty() && !on[0].empty()) || (off[i].empty() && !off[0].empty())) return "a form is refused";
        if (on[i] != on[0] || off[i] != off[0]) return "a form does something else than true / false";
    }
    // An off may be told by sending nothing at the device's next report, an on may not.
    const char* verdict = on[0].empty() || off[0].empty() || on[0].ends_with(" refused") ? kRefused : on[0] == off[0] ? kSame : nullptr;
    for (Known& k : g_known)
        if (verdict == k.verdict && !std::strcmp(k.model, d.model) && !std::strcmp(k.key, key)) { k.seen = true; return nullptr; }
    return verdict;
}

// A switch that takes no form of on / off has no writer, or one that wants something else: a number, or its own words.
// Asked with nothing shown as a switch, so that a number reaches the converters as one.
bool takes_other(PreparedDefinition d, const char* key, std::string& what) {
    d.exposes_count = 0;
    for (const char* kept : {static_cast<const char*>(nullptr), "1"})
        for (const Value& v : {uns(1), num(1), dec(1), str("1"), str("ON"), str("on"), str("true"), str("OPEN"), str("open"),
                               str("LOCK"), str("lock"), str("ENABLE"), str("enable"), str("START"), str("start")}) {
            const std::string s = write(d, key, v, kept);
            if (s.empty()) continue;
            what = ", " + text(v) + ":" + s;
            return true;
        }
    return false;
}

void registry() {
    std::printf("registry\n");
    std::map<std::string, int> bad;
    int settings = 0, no_writer = 0;
    for (const PreparedDefinition* d : all()) for (std::size_t e = 0; d && e < d->exposes_count; ++e) {
        const Expose& x = d->exposes[e];
        if (!x.name || x.type != ExposeType::Binary || x.access == Access::State) continue;
        ++settings;
        bool taken = false;
        std::string what;
        const char* wrong = judge(*d, x.name, nullptr, taken, what);
        // Some settings go out in one frame with others, once those are known: "1" stands for each of them.
        if (!wrong) wrong = judge(*d, x.name, "1", taken, what);
        no_writer += !taken;
        if (!taken && takes_other(*d, x.name, what)) wrong = "takes something, but no form of on / off";
        if (!wrong) continue;
        ++g_failures;
        if (++bad[wrong] <= 12) std::printf("  FAIL: %s %s %s: %s%s\n", d->vendor, d->model, x.name, wrong, what.c_str());
    }
    for (const Known& k : g_known) check(k.seen, std::string("listed but not so: ") + k.model + " " + k.key + ", " + k.verdict);
    std::printf("  %d on / off settings, %d of them without a writer\n", settings, no_writer);
    for (const auto& [kind, n] : bad) std::printf("  %s: %d\n", kind.c_str(), n);
}

// ── Known devices ──────────────────────────────────────────────────

// The definition of a model, or of a Tuya manufacturer name.
const PreparedDefinition& device(const char* id) {
    static const PreparedDefinition none{};
    for (const PreparedDefinition* d : all()) {
        if (!d) continue;
        if (d->model && !std::strcmp(d->model, id)) return *d;
        for (std::size_t i = 0; i < d->manufacturer_names_count; ++i)
            if (!std::strcmp(d->manufacturer_names[i], id)) return *d;
    }
    check(false, std::string("no definition ") + id);
    return none;
}

void known_devices() {
    std::printf("known devices\n");
    const struct { const char* id; const char* key; const char* on; const char* off; } rows[] = {
        // legacy zs_thermostat_child_lock: datapoint 40, bool.
        {"368308_2010", "child_lock", " [ef00/00 to 1 from 0, 0, 0 ms, 0 + 0] 01000000012801000101",
                                      " [ef00/00 to 1 from 0, 0, 0 ms, 0 + 0] 01000000012801000100"},
        // lumi_power_outage_memory: two writes of genBasic 0xFFF0.
        {"ZNCZ02LM", "power_outage_memory",
         " [0000/02 to 1 from 0, 0, 0 ms, 0 + 1] 145f110002f0ff4109aa8005d14707011001"
         " [0000/02 to 1 from 0, 0, 0 ms, 0 + 0] 145f110002f0ff4107aa8003d3070801",
         " [0000/02 to 1 from 0, 0, 0 ms, 0 + 1] 145f110002f0ff4109aa8005d14709011000"
         " [0000/02 to 1 from 0, 0, 0 ms, 0 + 0] 145f110002f0ff4107aa8003d3070a01"},
        // manuSpecificSinope 613, enum8, manufacturer code 0x119C.
        {"HP6000ZB", "display_led", " [ff01/02 to 1 from 0, 0, 0 ms, 0 + 0] 149c11000265023001",
                                    " [ff01/02 to 1 from 0, 0, 0 ms, 0 + 0] 149c11000265023000"},
        // A relay beside a cover, which has its own endpoint 3.
        {"SBDV-00199", "state_switch_2", " [0006/00 to 2 from 0, 0, 0 ms, 0 + 0] 110001",
                                         " [0006/00 to 2 from 0, 0, 0 ms, 0 + 0] 110000"},
    };
    for (const auto& r : rows) for (const Form& f : kForms) {
        const PreparedDefinition& d = device(r.id);
        const std::string on = write(d, r.key, f.on), off = write(d, r.key, f.off), w = std::string(r.id) + " " + r.key + ", " + f.name;
        check(on == r.on, w + ":" + on);
        check(off == r.off, w + " (off):" + off);
    }
}

// ── A switch beside the setting written ────────────────────────────

// Some settings go out in one frame with a switch of the same message, which no dispatch has brought to a Bool. One
// device for each converter that reads one.
void beside() {
    std::printf("beside\n");
    const struct { const char* id; const char* key; unsigned value; const char* other; } rows[] = {
        {"LGZCDD01LM", "brightness", 50, "state"},
        {"TYZS1L", "brightness", 50, "state"},
        {"TS110E_1gang_1", "brightness", 1, "state"},
        {"TS0505B_1", "brightness", 50, "state"},
        {"YMF30", "pin_code", 1234, "user_enabled"},
        {"TS0002_basic", "inching_time_1", 5, "inching_control_1"},
        {"STB3L-125-ZJ", "over_current_threshold", 10, "over_current_breaker"},
        {"EAYCBM-Z-1P", "over_current_threshold", 10, "over_current_breaker"},
        {"D5Z", "leakage_current_threshold", 10, "leakage_current_alarm"},
        {"SPM02", "over_current_threshold", 10, "over_current_alarm"},
        {"TS0601_rcbo", "over_temperature_threshold", 50, "over_temperature_trip"},
    };
    for (const auto& r : rows) {
        const PreparedDefinition& d = device(r.id);
        const auto with = [&](const Value& v) {
            const KeyValue message[] = {{r.key, uns(r.value)}, {r.other, v}, {"user", uns(1)}};
            return write(d, r.key, uns(r.value), "1", message);
        };
        const std::string on = with(flag(true)), off = with(flag(false)), who = std::string(r.id) + " " + r.key + " beside " + r.other;
        check(!on.empty() && !off.empty() && on != off, who + ":" + on + " /" + off);
        for (const Form& f : kForms) check(with(f.on) == on && with(f.off) == off, who + " " + f.name + ":" + with(f.on) + " /" + with(f.off));
        // Known from before instead: the hub keeps a switch as "1" / "0".
        if (std::strcmp(r.id, "TS0002_basic")) continue;
        check(write(d, r.key, uns(r.value), "1") == on && write(d, r.key, uns(r.value), "0") == off, who + ", kept");
    }
    // Devices that read the switch only from what the hub knows. For the TS110E "1" / "0" stands for its brightness too: the
    // same level while it is off switches it on.
    const struct { const char* id; const char* key; unsigned value; const char* on; const char* off; } kept[] = {
        {"TS011F_with_threshold", "temperature_threshold", 60, " [e001/e6 to 1 from 0, 0, 0 ms, 0 + 0] 0100e60501003c",
                                                                " [e001/e6 to 1 from 0, 0, 0 ms, 0 + 0] 0100e60500003c"},
        {"TS011F_with_threshold", "power_threshold", 20, " [e001/e6 to 1 from 0, 0, 0 ms, 0 + 0] 0100e607010014",
                                                          " [e001/e6 to 1 from 0, 0, 0 ms, 0 + 0] 0100e607000014"},
        {"TS011F_with_threshold", "over_current_threshold", 10, " [e001/e7 to 1 from 0, 0, 0 ms, 0 + 0] 0100e70101000a",
                                                                 " [e001/e7 to 1 from 0, 0, 0 ms, 0 + 0] 0100e70100000a"},
        {"TS011F_with_threshold", "over_voltage_threshold", 260, " [e001/e7 to 1 from 0, 0, 0 ms, 0 + 0] 0100e703010104",
                                                                  " [e001/e7 to 1 from 0, 0, 0 ms, 0 + 0] 0100e703000104"},
        {"TS011F_with_threshold", "under_voltage_threshold", 200, " [e001/e7 to 1 from 0, 0, 0 ms, 0 + 0] 0100e7040100c8",
                                                                   " [e001/e7 to 1 from 0, 0, 0 ms, 0 + 0] 0100e7040000c8"},
        {"TS110E_1gang_2", "brightness", 1, " [0008/f0 to 1 from 0, 0, 0 ms, 0 + 0] 0100f004006400",
                                            " [0006/f0 to 1 from 0, 0, 0 ms, 0 + 0] 010001"},
    };
    for (const auto& r : kept) {
        const PreparedDefinition& d = device(r.id);
        const std::string on = write(d, r.key, uns(r.value), "1"), off = write(d, r.key, uns(r.value), "0"), who = std::string(r.id) + " " + r.key + ", kept";
        check(on == r.on, who + " on:" + on);
        check(off == r.off, who + " off:" + off);
    }
}

// ── Settings that are no switch ────────────────────────────────────

// Shown as a switch until now, a list of words in z2m: `words` in the expose's order, each with the end of the frame it
// sends (the attribute's or the datapoint's value).
struct List { const char* id; const char* key; Access access; std::initializer_list<std::pair<const char*, const char*>> words; };

void lists() {
    std::printf("lists\n");
    const List rows[] = {
        {"S520619", "system_mode", Access::StateSet, {{"off", "00"}, {"heat", "04"}, {"cool", "03"}}},
        {"WDE011680", "system_mode", Access::StateSet, {{"off", "00"}, {"heat", "04"}}},
        {"3156105", "system_mode", Access::StateSet, {{"off", "00"}, {"heat", "04"}, {"cool", "03"}, {"emergency_heating", "05"}}},
        {"BRI4P", "system_mode", Access::StateSet, {{"off", "00"}, {"cool", "03"}, {"heat", "04"}}},
        {"4512758", "system_mode", Access::StateSet, {{"off", "00"}, {"heat", "04"}}},
        {"IHC-Enki", "system_mode", Access::StateSet, {{"off", "00"}, {"heat", "04"}, {"auto", "01"}}},
        // Acova's own codes: heat is 1, not 4 (away).
        {"ALCANTARA2", "system_mode", Access::StateSet, {{"off", "00"}, {"heat", "01"}, {"auto", "03"}}},
        {"TAFFETAS2/PERCALE2", "system_mode", Access::StateSet, {{"off", "00"}, {"heat", "01"}, {"auto", "03"}}},
        {"R7067", "system_mode", Access::StateSet, {{"auto", "00"}, {"heat", "01"}}},
        {"_TZE284_2qx7sivb", "disarm", Access::StateSet, {{"normal", "00"}}},
        {"_TZE284_8sejxcue", "disarm", Access::StateSet, {{"normal", "00"}}},
        {"_TZE284_aghfucwi", "disarm", Access::StateSet, {{"normal", "00"}}},
        {"_TZE284_iunyuzwe", "alarm_ringtone", Access::StateSet, {{"ring1", "00"}, {"ring2", "01"}, {"ring3", "02"}}},
        {"_TZE284_aghfucwi", "battery_state", Access::State, {{"low", ""}, {"medium", ""}, {"high", ""}}},
        {"_TZE284_vbgmewta", "battery_state", Access::State, {{"low", ""}, {"middle", ""}, {"high", ""}}},
        // Valves and vents: a level of 255 or 0, and stop.
        {"VA4200WZ", "state", Access::StateSet, {{"OPEN", "110004ff0000"}, {"CLOSE", "110004000000"}}},
        {"VA4201WZ", "state", Access::StateSet, {{"OPEN", "110004ff0000"}, {"CLOSE", "110004000000"}}},
        {"VA4220ZB", "state", Access::StateSet, {{"OPEN", "110004ff0000"}, {"CLOSE", "110004000000"}}},
        {"SV01", "state", Access::StateSet, {{"OPEN", "110004ff0000"}, {"CLOSE", "110004000000"}, {"STOP", "110003"}}},
        {"SV02", "state", Access::StateSet, {{"OPEN", "110004ff0000"}, {"CLOSE", "110004000000"}, {"STOP", "110003"}}},
    };
    for (const List& r : rows) {
        const PreparedDefinition& d = device(r.id);
        const std::string who = std::string(r.id) + " " + r.key;
        const Expose* x = nullptr;
        for (std::size_t i = 0; i < d.exposes_count; ++i) if (!std::strcmp(d.exposes[i].name, r.key)) x = &d.exposes[i];
        const bool shape = x && x->type == ExposeType::Enum && x->access == r.access && x->enum_count == r.words.size();
        check(shape, who + ": a list of " + std::to_string(r.words.size()) + " words");
        std::size_t i = 0;
        for (const auto& [word, end] : r.words) {
            if (shape) check(!std::strcmp(x->enum_values[i++], word), who + ": word " + word);
            if (r.access == Access::State) continue;
            const std::string s = write(d, r.key, str(word));
            check(s.ends_with(end), who + " " + word + ":" + s);
            if (std::strcmp(r.key, "system_mode") || !std::strcmp(r.id, "R7067")) continue;
            // The report of that mode shows the same word.
            const std::uint8_t raw[] = {0x18, 0x01, 0x0A, 0x1C, 0x00, 0x30, static_cast<std::uint8_t>(end[1] - '0')};
            InboundApsFrame f{};
            f.cluster_id = 0x0201; f.src_endpoint = 1; f.dst_endpoint = 1; f.data = raw;
            DecodedMessage m{};
            check(decode_frame(f, {}, m), "decode");
            const DispatchResult got = dispatch_from_zigbee(m, {}, d, f, test_ctx());
            const Value* v = got.merged.find(d.endpoint_map_count ? "system_mode_l1" : "system_mode");
            check(v && v->type == ValueType::StringRef && !std::strcmp(v->str, word), who + ": the report of " + word + " shows " + (v ? text(*v) : "nothing"));
        }
        // A rule made for the switch still says on: refused, and never taken for off.
        for (const char* old : {"on", "ON", "true", "nonsense", ""}) {
            const std::string s = write(d, r.key, str(old));
            check(s.empty(), who + " \"" + old + "\":" + s);
        }
    }
}
}  // namespace

int main() {
    dispatcher();
    registry();
    known_devices();
    beside();
    lists();
    std::printf("%d failures\n", g_failures);
    return g_failures ? 1 : 0;
}
