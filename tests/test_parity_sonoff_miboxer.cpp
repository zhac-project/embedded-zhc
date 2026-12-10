// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SONOFF + MiBoxer z2m parity round (2026-12-10). One section per task, appended in task order; main() at the end
// runs them all. Wire bytes and expected values come from zigbee-herdsman-converters v26.139.0 (devices/sonoff.ts,
// devices/miboxer.ts) and the findings in zhac-tools/parity/sonoff_miboxer_2026_12_10/, never from the code under test.
//
// Task 1: SONOFF S60ZBTPF / S60ZBTPG plug (sonoff.ts:11279 / 11411): eWeLink meter on 0xFC11 (power and current zeroed
// unless the kept state is ON, genOnOff off clears them), network_indicator, outlet_control_protect, energy_*,
// inching_control_set, overload_protection (attribute 0x7003, a CHAR_STR record), configure as z2m.
//
// Task 2: MiBoxer CT lights, tuya.ts TS0502B (FUT035Z+ / E2-ZR / PZ2; three registrations) and TS0501B (FUT036Z):
// tuyaLight exposes (bounds, effect without colorloop, do_not_disturb text), genLevelCtrl 0xF000 brightness, the
// FUT035Z RF colour-temperature frame (only what herdsman cannot parse), configure reporting, moveToLevel twin.
//
// Task 3: MiBoxer colour lights, PIR and remote: FUT038Z (miboxer.ts:295), TS0503B / FUT037Z (tuya.ts:5848), TS0505B_1
// (tuya.ts:5649; model name, red fix, no reporting), TS0202 / PIR1-ZB (tuya.ts:5970; ssIasZone zoneStatus attribute
// report, battery configure, no tamper for the Nedis unit, WHD02 pair) and FUT089Z (miboxer.ts:295 / :121; z2m's
// action_* keys, group-only commands, no bindings).
//
// Task 4: SONOFF correctness bugs: fz.ewelink_action (SNZB-01 / 01P, Develco SBTZB-110), SNZB-01-KF / 01M buttons, the
// iasZoneAlarm family (SNZB-04 / 04P / 04PR2 / 03 / 05P), eWeLink tamper, SNZB-03P / MG1_5RZ occupancy, the endpoint-layout
// fingerprints (TH01 / WB01 / DS01 / 66666), S61SZBTPB total_energy_consumption and SWV irrigation_plan_remove.
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <iterator>
#include <span>
#include <string>
#include <utility>
#include <vector>
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "zhc/devices/miboxer_registry.hpp"
#include "zhc/devices/sonoff_registry.hpp"
#include "zhc/devices/tuya_registry.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/definition_runtime.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/types.hpp"
#include "zhc/zcl/decoder.hpp"
#include "test_ctx.hpp"

using namespace zhc;

namespace {

int g_failures = 0;
void check(bool cond, const char* what) {
    if (!cond) { std::printf("  FAIL: %s\n", what); ++g_failures; }
}
bool approx(double a, double b, double eps = 0.0006) { return std::fabs(a - b) <= eps; }

using Bytes = std::vector<std::uint8_t>;

std::span<const PreparedDefinition* const> sonoff_all() {
    return std::span<const PreparedDefinition* const>(devices::sonoff::kSonoffRegistry,
                                                      devices::sonoff::kSonoffRegistryCount);
}
const PreparedDefinition* resolve(const char* zigbee_model) {
    return find_definition(zigbee_model, nullptr, sonoff_all());
}
const Expose* find_expose(const PreparedDefinition& d, const char* name) {
    for (std::size_t i = 0; i < d.exposes_count; ++i)
        if (std::strcmp(d.exposes[i].name, name) == 0) return &d.exposes[i];
    return nullptr;
}

// The hub's kept state (device_shadow): key -> text. The power / current zeroing reads `state`.
std::vector<std::pair<std::string, std::string>> g_kept;
bool kept_hook(std::uint16_t, const char* key, char* out, std::size_t cap) {
    for (const auto& [k, v] : g_kept)
        if (k == key && v.size() + 1 <= cap) { std::memcpy(out, v.c_str(), v.size() + 1); return true; }
    return false;
}
RuntimeContext& fresh_ctx() {
    RuntimeContext& ctx = test_ctx();
    ctx.state_text = kept_hook;
    ctx.tz_endpoint = 0;
    return ctx;
}
void kept_state(const char* s) { g_kept.clear(); if (s) g_kept.push_back({"state", s}); }

// ── Wire frames (ZCL, server to client, no manufacturer code, as the S60 sends on 0xFC11) ──
struct Rec { std::uint16_t attr; std::uint8_t type; Bytes val; };
Bytes le32(std::uint32_t v) { return {std::uint8_t(v), std::uint8_t(v >> 8), std::uint8_t(v >> 16), std::uint8_t(v >> 24)}; }
Rec u32(std::uint16_t a, std::uint32_t v) { return {a, 0x23, le32(v)}; }
Rec i32(std::uint16_t a, std::int32_t v) { return {a, 0x2B, le32(static_cast<std::uint32_t>(v))}; }
Rec u8(std::uint16_t a, std::uint8_t v) { return {a, 0x20, {v}}; }
Rec boolean(std::uint16_t a, std::uint8_t v) { return {a, 0x10, {v}}; }
// CHAR_STR: the ZCL length byte, then the content.
Rec cstr(std::uint16_t a, const Bytes& content) {
    Bytes v{std::uint8_t(content.size())};
    v.insert(v.end(), content.begin(), content.end());
    return {a, 0x42, v};
}
Bytes report(std::initializer_list<Rec> recs) {   // Report Attributes, 0x0A
    Bytes b{0x18, 0x01, 0x0A};
    for (const Rec& r : recs) {
        b.push_back(std::uint8_t(r.attr)); b.push_back(std::uint8_t(r.attr >> 8)); b.push_back(r.type);
        b.insert(b.end(), r.val.begin(), r.val.end());
    }
    return b;
}
Bytes read_response(std::initializer_list<Rec> recs) {   // Read Attributes Response, 0x01
    Bytes b{0x18, 0x01, 0x01};
    for (const Rec& r : recs) {
        b.push_back(std::uint8_t(r.attr)); b.push_back(std::uint8_t(r.attr >> 8)); b.push_back(0x00); b.push_back(r.type);
        b.insert(b.end(), r.val.begin(), r.val.end());
    }
    return b;
}
DispatchResult dispatch(const PreparedDefinition& d, std::uint16_t cluster, const Bytes& frame, RuntimeContext& ctx) {
    InboundApsFrame raw{};
    raw.cluster_id   = cluster;
    raw.src_endpoint = 1;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;
    raw.data         = std::span<const std::uint8_t>(frame.data(), frame.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "decode_frame"); return {}; }
    return dispatch_from_zigbee(msg, {}, d, raw, ctx);
}
constexpr std::uint16_t kEw = 0xFC11, kOnOff = 0x0006;

double f_of(const DispatchResult& r, const char* key) {
    const Value* v = r.merged.find(key);
    if (!v) return -1e18;
    if (v->type == ValueType::Float) return v->f;
    if (v->type == ValueType::Int)   return static_cast<double>(v->i);
    if (v->type == ValueType::Uint)  return static_cast<double>(v->u);
    return -1e18;
}
bool has(const DispatchResult& r, const char* key) { return r.merged.find(key) != nullptr; }
bool b_is(const DispatchResult& r, const char* key, bool want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Bool && v->b == want;
}
bool s_is(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
}

// ── Writes ──
Value str(const char* s) { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
Value yes() { Value v{}; v.type = ValueType::Bool; v.b = true; return v; }
struct Enc { bool ok = false; std::uint16_t cluster = 0; Bytes frame; TzReadBack rb{}; };
Enc encode(const PreparedDefinition& d, const char* key, const Value& v, RuntimeContext& ctx) {
    Enc e{};
    std::uint8_t buf[96] = {};
    const TzDispatchResult r = dispatch_to_zigbee(d, key, v, ctx, std::span<std::uint8_t>(buf, sizeof(buf)));
    if (!r.ok) return e;
    e.ok = true; e.cluster = r.cluster_id; e.rb = r.read_back;
    e.frame.assign(buf, buf + r.frame_size);
    return e;
}
bool bytes_are(const Enc& e, const Bytes& want, const char* what) {
    const bool ok = e.ok && e.frame == want;
    if (!ok) {
        std::printf("  %s: got %s:", what, e.ok ? "" : "(refused)");
        for (std::uint8_t b : e.frame) std::printf(" %02X", b);
        std::printf("\n");
    }
    check(ok, what);
    return ok;
}
Bytes cat(const Bytes& a, const Bytes& b) { Bytes r = a; r.insert(r.end(), b.begin(), b.end()); return r; }
// Write Attributes of 0x7003, default response requested, no manufacturer code: fc 00, tsn, 02, attr, 0x42, record.
Bytes write7003(const Bytes& record) { return cat({0x00, 0x00, 0x02, 0x03, 0x70, 0x42}, record); }

// ── Exposes ──────────────────────────────────────────────────────────
void s60_exposes() {
    constexpr Access S = Access::State, W = Access::Set, SW = Access::StateSet;
    struct Want { const char* name; Access a; };
    const Want want[] = {
        {"state", SW}, {"power_on_behavior", SW}, {"energy", S}, {"network_indicator", SW}, {"current", S},
        {"voltage", S}, {"power", S}, {"energy_yesterday", S}, {"energy_today", S}, {"energy_month", S},
        {"inching_control_set", W}, {"outlet_control_protect", SW}, {"overload_protection", SW} };
    struct Unit { const char* model; const char* limits[4]; };
    const Unit units[] = { {"S60ZBTPF", {"0.1-4000 W", "0.1-17 A", nullptr, nullptr}},
                           {"S60ZBTPG", {"0.1-3250 W", "0.1-14 A", nullptr, nullptr}} };
    for (const Unit& u : units) {
        char what[120];
        const PreparedDefinition* d = resolve(u.model);
        std::snprintf(what, sizeof what, "%s resolves, vendor SONOFF", u.model);
        check(d && std::strcmp(d->model, u.model) == 0 && d->vendor && std::strcmp(d->vendor, "SONOFF") == 0, what);
        if (!d) continue;
        for (const Want& w : want) {
            const Expose* e = find_expose(*d, w.name);
            std::snprintf(what, sizeof what, "%s expose %s (access)", u.model, w.name);
            check(e && e->access == w.a, what);
        }
        for (const char* cfg : {"network_indicator", "outlet_control_protect", "inching_control_set"}) {
            const Expose* e = find_expose(*d, cfg);
            std::snprintf(what, sizeof what, "%s expose %s is config", u.model, cfg);
            check(e && e->category == ExposeCategory::Config, what);
        }
        const Expose* ov = find_expose(*d, "overload_protection");
        for (const char* lim : u.limits) {
            if (!lim) continue;
            std::snprintf(what, sizeof what, "%s overload_protection description names %s", u.model, lim);
            check(ov && ov->description && std::strstr(ov->description, lim), what);
        }
        std::snprintf(what, sizeof what, "%s overload_protection names every z2m member", u.model);
        bool all = ov && ov->description;
        for (const char* m : {"max_power", "enable_min_power", "min_power", "enable_max_voltage", "max_voltage",
                              "enable_min_voltage", "min_voltage", "max_current", "enable_min_current", "min_current"})
            all = all && std::strstr(ov->description, m);
        check(all, what);
    }
}

// ── Meter, 0xFC11 (z2m numeric rows; sonoff.ts:11303-11346 zeroing) ───
void s60_meter() {
    const PreparedDefinition* pf = resolve("S60ZBTPF");
    const PreparedDefinition* pg = resolve("S60ZBTPG");
    if (!pf || !pg) { check(false, "s60_meter: defs"); return; }
    RuntimeContext& ctx = fresh_ctx();
    for (const PreparedDefinition* d : {pf, pg}) {
        const char* m = d->model;
        char what[160];
        // Kept state ON: current 0x7004 / 1000, voltage 0x7005 / 1000, power 0x7006 / 1000.
        kept_state("ON");
        DispatchResult r = dispatch(*d, kEw, report({u32(0x7004, 1234), u32(0x7005, 230500), u32(0x7006, 45600)}), ctx);
        std::snprintf(what, sizeof what, "%s: current / voltage / power while ON", m);
        check(approx(f_of(r, "current"), 1.234) && approx(f_of(r, "voltage"), 230.5) && approx(f_of(r, "power"), 45.6), what);
        // Kept state OFF (or none): the device keeps reporting them, z2m publishes 0 for power and current; the
        // voltage is not zeroed.
        for (const char* st : {"OFF", static_cast<const char*>(nullptr)}) {
            kept_state(st);
            r = dispatch(*d, kEw, report({u32(0x7004, 1234), u32(0x7005, 230500), u32(0x7006, 45600)}), ctx);
            std::snprintf(what, sizeof what, "%s: power and current zero when the kept state is %s", m, st ? st : "unknown");
            check(f_of(r, "current") == 0.0 && f_of(r, "power") == 0.0 && approx(f_of(r, "voltage"), 230.5), what);
        }
        // Energies (scale 1000) and the two settings.
        kept_state("ON");
        r = dispatch(*d, kEw, report({u32(0x7009, 12345), u32(0x700A, 678901), u32(0x700B, 4321), u8(0x7007, 1),
                                      boolean(0x0001, 1)}), ctx);
        std::snprintf(what, sizeof what, "%s: energy_today / month / yesterday, outlet_control_protect, network_indicator", m);
        check(approx(f_of(r, "energy_today"), 12.345) && approx(f_of(r, "energy_month"), 678.901) &&
                  approx(f_of(r, "energy_yesterday"), 4.321) && b_is(r, "outlet_control_protect", true) &&
                  b_is(r, "network_indicator", true), what);
        r = dispatch(*d, kEw, report({u8(0x7007, 0), boolean(0x0001, 0)}), ctx);
        check(b_is(r, "outlet_control_protect", false) && b_is(r, "network_indicator", false), "outlet / network off");
        // m.binary valueOn [true, 1]: any other value is false.
        r = dispatch(*d, kEw, report({u8(0x7007, 2)}), ctx);
        check(b_is(r, "outlet_control_protect", false), "outlet_control_protect: 2 is not valueOn");
        // herdsman parses by the wire type: an INT32 power reaches the same key, signed.
        r = dispatch(*d, kEw, report({i32(0x7006, -1500), i32(0x7004, 2500)}), ctx);
        std::snprintf(what, sizeof what, "%s: INT32 power / current are accepted", m);
        check(approx(f_of(r, "power"), -1.5) && approx(f_of(r, "current"), 2.5), what);
        // A UINT32 is unsigned: 3 000 000 000 / 1000 (BASIC-ZB1GSP reads its power signed).
        r = dispatch(*d, kEw, report({u32(0x7006, 3000000000u)}), ctx);
        std::snprintf(what, sizeof what, "%s: UINT32 power is unsigned", m);
        check(approx(f_of(r, "power"), 3000000.0, 1.0), what);
        // A read response carries the same values (configure read).
        r = dispatch(*d, kEw, read_response({u32(0x7004, 1000), u32(0x7005, 231000), u32(0x7006, 2000)}), ctx);
        check(approx(f_of(r, "current"), 1.0) && approx(f_of(r, "power"), 2.0), "read response decodes");
        // Frames z2m's stack never hands to a converter produce nothing: Default Response, Write Attributes
        // Response, Configure Reporting Response, on 0xFC11 and genOnOff.
        const Bytes noise[] = { {0x18, 0x01, 0x0B, 0x02, 0x00}, {0x18, 0x01, 0x04, 0x00}, {0x18, 0x01, 0x07, 0x00} };
        bool silent = true;
        for (std::uint16_t cl : {kEw, kOnOff})
            for (const Bytes& n : noise) {
                r = dispatch(*d, cl, n, ctx);
                for (const char* k : {"state", "power", "current", "voltage", "network_indicator", "outlet_control_protect",
                                      "energy_today", "overload_protection"})
                    silent = silent && !has(r, k);
            }
        std::snprintf(what, sizeof what, "%s: Default / Write / Configure Reporting responses publish nothing", m);
        check(silent, what);
    }
    // BASIC-ZB1GSP keeps its own reading: signed power, only the current zeroed while OFF.
    const PreparedDefinition* basic = resolve("BASIC-ZB1GSP");
    if (!basic) { check(false, "BASIC-ZB1GSP resolves"); return; }
    kept_state("OFF");
    DispatchResult r = dispatch(*basic, kEw, report({u32(0x7006, 0xFFFFFFFEu), u32(0x7004, 1234)}), ctx);
    check(approx(f_of(r, "power"), -0.002) && f_of(r, "current") == 0.0, "BASIC-ZB1GSP: signed power, current zeroed only");
    kept_state("ON");
    r = dispatch(*basic, kEw, report({u32(0x7006, 3000000000u)}), ctx);
    check(approx(f_of(r, "power"), -1294967.296, 1.0), "BASIC-ZB1GSP: power stays signed (UINT32 as int32)");
    kept_state(nullptr);
}

// ── genOnOff off clears the electricity (fzLocal.on_off_clear_electricity, sonoff.ts:1612) ──
void s60_on_off_clear() {
    RuntimeContext& ctx = fresh_ctx();
    for (const char* model : {"S60ZBTPF", "S60ZBTPG"}) {
        const PreparedDefinition* d = resolve(model);
        if (!d) { check(false, "on_off_clear: def"); continue; }
        char what[120];
        kept_state("ON");
        DispatchResult r = dispatch(*d, kOnOff, report({boolean(0x0000, 0)}), ctx);
        std::snprintf(what, sizeof what, "%s: onOff 0 report = state false, power 0, current 0", model);
        check(b_is(r, "state", false) && f_of(r, "power") == 0.0 && f_of(r, "current") == 0.0, what);
        r = dispatch(*d, kOnOff, read_response({boolean(0x0000, 0)}), ctx);
        std::snprintf(what, sizeof what, "%s: onOff 0 read response clears too", model);
        check(b_is(r, "state", false) && f_of(r, "power") == 0.0 && f_of(r, "current") == 0.0, what);
        r = dispatch(*d, kOnOff, report({boolean(0x0000, 1)}), ctx);
        std::snprintf(what, sizeof what, "%s: onOff 1 = state true, no power / current", model);
        check(b_is(r, "state", true) && !has(r, "power") && !has(r, "current"), what);
        // m.onOff powerOnBehavior: startUpOnOff 0x4003 keeps working.
        r = dispatch(*d, kOnOff, report({{0x4003, 0x30, {0x02}}}), ctx);
        std::snprintf(what, sizeof what, "%s: power_on_behavior still decoded", model);
        check(has(r, "power_on_behavior") && !has(r, "power"), what);
    }
    kept_state(nullptr);
}

// ── inching_control_set (sonoffExtend.inchingControlSet, sonoff.ts:2688) ──
void s60_inching() {
    const PreparedDefinition* pf = resolve("S60ZBTPF");
    if (!pf) { check(false, "inching: def"); return; }
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    // fc 05 (cluster-specific, manufacturer-specific, default response), 0x1286, tsn, protocolData 0x01, the 11-byte
    // record [01 17 07 80 mode channel t_lo t_hi 00 00 xor]; xor of bytes 0..9.
    const Bytes head{0x05, 0x86, 0x12, 0x00, 0x01};
    bytes_are(encode(*pf, "inching_control_set",
                     str("{\"inching_control\":\"ENABLE\",\"inching_time\":1,\"inching_mode\":\"ON\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x81, 0x00, 0x02, 0x00, 0x00, 0x00, 0x12}), "S60ZBTPF inching 1 s ENABLE ON");
    bytes_are(encode(*pf, "inching_control_set",
                     str("{\"inching_control\":\"DISABLE\",\"inching_time\":10,\"inching_mode\":\"OFF\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x85}), "S60ZBTPF inching 10 s DISABLE OFF");
    // 3599.5 s = 7199 half seconds = 0x1C1F; the S60 maximum.
    bytes_are(encode(*pf, "inching_control_set",
                     str("{\"inching_control\":\"ENABLE\",\"inching_time\":3599.5,\"inching_mode\":\"ON\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x81, 0x00, 0x1F, 0x1C, 0x00, 0x00, 0x13}), "S60ZBTPF inching 3599.5 s");
    check(!encode(*pf, "inching_control_set", str("{\"inching_time\":3600}"), ctx).ok &&
              !encode(*pf, "inching_control_set", str("{\"inching_time\":0.2}"), ctx).ok,
          "S60ZBTPF inching time outside 0.5..3599.5 refused");
}

// The shared inching writer with channel support (sonoffExtend.inchingControlSet({endpointNames: ["l1", "l2"]}),
// sonoff.ts:2688-2779): the members are inching_control_<label> ..., the record's channel byte is 1 for "l2". A
// definition that gives the writer no per-channel config keeps the bare names whatever its endpoint map says.
void inching_channels() {
    const PreparedDefinition* base = resolve("S60ZBTPF");
    if (!base) { check(false, "inching channels: def"); return; }
    static const EndpointLabel kEps[] = { {"l1", 1}, {"l2", 2} };
    static constexpr sonoff::EwInchingCfg kCfg{ 3599.5, true };
    static constexpr TzConverter kTz = sonoff::ewelink_inching_tz(&kCfg);
    static const TzConverter* const kList[] = { &kTz };
    PreparedDefinition d = *base;   // a two-channel definition made of the S60's
    d.endpoint_map = kEps;
    d.endpoint_map_count = 2;
    d.to_zigbee = kList;
    d.to_zigbee_count = 1;
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    const Bytes head{0x05, 0x86, 0x12, 0x00, 0x01};
    ctx.tz_endpoint = 2;
    bytes_are(encode(d, "inching_control_set",
                     str("{\"inching_control_l2\":\"ENABLE\",\"inching_time_l2\":1,\"inching_mode_l2\":\"ON\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x81, 0x01, 0x02, 0x00, 0x00, 0x00, 0x13}), "inching channel 2: byte 5 = 1");
    ctx.tz_endpoint = 1;
    bytes_are(encode(d, "inching_control_set",
                     str("{\"inching_control_l1\":\"DISABLE\",\"inching_time_l1\":10,\"inching_mode_l1\":\"OFF\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x85}), "inching channel 1: byte 5 = 0");
    // The bare members are not this channel's: z2m reads value["inching_control_l2"], finds none, and writes its
    // defaults (enabled, ON, 0 s).
    ctx.tz_endpoint = 2;
    bytes_are(encode(d, "inching_control_set",
                     str("{\"inching_control\":\"DISABLE\",\"inching_time\":10,\"inching_mode\":\"OFF\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x81, 0x01, 0x00, 0x00, 0x00, 0x00, 0x11}), "inching channel 2: bare members ignored");
    // A member left out comes from this channel's kept object, not the other channel's.
    g_kept = { {"inching_control_set_l2", "{\"inching_control_l2\":\"DISABLE\",\"inching_time_l2\":10,\"inching_mode_l2\":\"ON\"}"},
               {"inching_control_set_l1", "{\"inching_control_l1\":\"ENABLE\",\"inching_time_l1\":2,\"inching_mode_l1\":\"ON\"}"} };
    bytes_are(encode(d, "inching_control_set", str("{\"inching_mode_l2\":\"OFF\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x00, 0x01, 0x14, 0x00, 0x00, 0x00, 0x84}), "inching channel 2: merged over its kept object");
    g_kept.clear();
    check(!encode(d, "inching_control_set", str("{\"inching_time_l2\":3600}"), ctx).ok, "inching channel 2: time above the maximum refused");
    // An endpoint no label names (or none given): the bare names, channel 0.
    ctx.tz_endpoint = 0;
    bytes_are(encode(d, "inching_control_set",
                     str("{\"inching_control\":\"ENABLE\",\"inching_time\":1,\"inching_mode\":\"ON\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x81, 0x00, 0x02, 0x00, 0x00, 0x00, 0x12}), "inching without an endpoint: bare names");
    // MINI-ZB1GSP has an endpoint map (one outlet) but a bare-keyed inching: its sender's endpoint changes nothing.
    const PreparedDefinition* gsp = resolve("MINI-ZB1GSP");
    if (!gsp) { check(false, "inching: MINI-ZB1GSP"); return; }
    ctx.tz_endpoint = 1;
    bytes_are(encode(*gsp, "inching_control_set",
                     str("{\"inching_control\":\"ENABLE\",\"inching_time\":1,\"inching_mode\":\"ON\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x81, 0x00, 0x02, 0x00, 0x00, 0x00, 0x12}), "MINI-ZB1GSP inching keeps bare names");
    ctx.tz_endpoint = 0;
}

// ── overload_protection (sonoffExtend.overloadProtection, sonoff.ts:5235-5533) ──
void s60_overload_encode() {
    const PreparedDefinition* pf = resolve("S60ZBTPF");
    const PreparedDefinition* pg = resolve("S60ZBTPG");
    if (!pf || !pg) { check(false, "overload encode: defs"); return; }
    RuntimeContext& ctx = fresh_ctx();
    // Nothing given: the device maximum for the current and the power, nothing enabled. Record =
    // [N-1, 04, N-3, current flags 01, voltage flags 00, power flags 01, max_current mA, max_power mW].
    Enc e = encode(*pf, "overload_protection", str("{}"), ctx);
    bytes_are(e, write7003({0x0D, 0x04, 0x0B, 0x01, 0x00, 0x01, 0x68, 0x42, 0x00, 0x00, 0x00, 0x09, 0x3D, 0x00}),
              "S60ZBTPF overload {} = 17 A / 4000 W");
    check(e.cluster == kEw && e.rb.count == 1 && e.rb.cluster[0] == kEw && e.rb.attr[0] == 0x7003,
          "S60ZBTPF overload write reads 0x7003 back (cluster 0xFC11)");
    bytes_are(encode(*pg, "overload_protection", str("{}"), ctx),
              write7003({0x0D, 0x04, 0x0B, 0x01, 0x00, 0x01, 0xB0, 0x36, 0x00, 0x00, 0x50, 0x97, 0x31, 0x00}),
              "S60ZBTPG overload {} = 14 A / 3250 W");
    // Every field: flags 03 / 03 / 03, values in the order max_current, min_current, max_voltage, min_voltage,
    // max_power, min_power (mA, mV, mW).
    bytes_are(encode(*pf, "overload_protection",
                     str("{\"max_power\":1000,\"enable_min_power\":\"ENABLE\",\"min_power\":10,"
                         "\"enable_max_voltage\":\"ENABLE\",\"max_voltage\":250,\"enable_min_voltage\":\"ENABLE\","
                         "\"min_voltage\":200,\"max_current\":10,\"enable_min_current\":\"ENABLE\",\"min_current\":1}"), ctx),
              write7003({0x1D, 0x04, 0x1B, 0x03, 0x03, 0x03, 0x10, 0x27, 0x00, 0x00, 0xE8, 0x03, 0x00, 0x00, 0x90, 0xD0,
                         0x03, 0x00, 0x40, 0x0D, 0x03, 0x00, 0x40, 0x42, 0x0F, 0x00, 0x10, 0x27, 0x00, 0x00}),
              "S60ZBTPF overload, every field enabled");
    // An enable counts only for the exact word ENABLE; a value of a disabled limit is not sent.
    bytes_are(encode(*pf, "overload_protection",
                     str("{\"max_current\":5,\"max_power\":2000,\"enable_max_voltage\":true,\"max_voltage\":250,"
                         "\"enable_min_power\":\"enable\",\"min_power\":5}"), ctx),
              write7003({0x0D, 0x04, 0x0B, 0x01, 0x00, 0x01, 0x88, 0x13, 0x00, 0x00, 0x80, 0x84, 0x1E, 0x00}),
              "S60ZBTPF overload: only the exact word ENABLE enables");
    // value * 1000 is cut to an integer (JavaScript bitwise), not rounded: 2.01 * 1000 = 2009.9999999999998 -> 2009.
    bytes_are(encode(*pf, "overload_protection", str("{\"max_current\":2.01}"), ctx),
              write7003({0x0D, 0x04, 0x0B, 0x01, 0x00, 0x01, 0xD9, 0x07, 0x00, 0x00, 0x00, 0x09, 0x3D, 0x00}),
              "S60ZBTPF overload: 2.01 A is 2009 mA");
    // z2m throws when an enabled minimum is not below its maximum (after the maximum defaults).
    check(!encode(*pf, "overload_protection",
                  str("{\"max_current\":5,\"enable_min_current\":\"ENABLE\",\"min_current\":5}"), ctx).ok &&
              !encode(*pf, "overload_protection",
                      str("{\"enable_min_current\":\"ENABLE\",\"min_current\":17.5}"), ctx).ok &&
              !encode(*pf, "overload_protection",
                      str("{\"enable_max_voltage\":\"ENABLE\",\"max_voltage\":200,\"enable_min_voltage\":\"ENABLE\","
                          "\"min_voltage\":250}"), ctx).ok &&
              !encode(*pf, "overload_protection",
                      str("{\"enable_min_power\":\"ENABLE\",\"min_power\":4000}"), ctx).ok,
          "S60ZBTPF overload: min not below max refused");
    check(encode(*pf, "overload_protection",
                 str("{\"enable_min_current\":\"ENABLE\",\"min_current\":16.9}"), ctx).ok &&
              !encode(*pg, "overload_protection",
                      str("{\"enable_min_current\":\"ENABLE\",\"min_current\":14}"), ctx).ok,
          "overload: the default maximum is the model's (17 A / 14 A)");
    check(!encode(*pf, "overload_protection", str("[]"), ctx).ok &&
              !encode(*pf, "overload_protection", str("{\"max_power\":\"x\"}"), ctx).ok &&
              !encode(*pf, "overload_protection", yes(), ctx).ok,
          "S60ZBTPF overload: not an object / not a number refused");
}
std::string overload_text(const char* eMaxV, const char* eMinC, const char* eMinP, const char* eMinV, const char* maxC,
                          const char* maxP, const char* maxV, const char* minC, const char* minP, const char* minV) {
    std::string s = "\x1D{\"enable_max_voltage\":\"";
    s += eMaxV; s += "\",\"enable_min_current\":\""; s += eMinC; s += "\",\"enable_min_power\":\""; s += eMinP;
    s += "\",\"enable_min_voltage\":\""; s += eMinV; s += "\",\"max_current\":"; s += maxC; s += ",\"max_power\":"; s += maxP;
    s += ",\"max_voltage\":"; s += maxV; s += ",\"min_current\":"; s += minC; s += ",\"min_power\":"; s += minP;
    s += ",\"min_voltage\":"; s += minV; s += "}";
    return s;
}
void s60_overload_decode() {
    const PreparedDefinition* pf = resolve("S60ZBTPF");
    if (!pf) { check(false, "overload decode: def"); return; }
    RuntimeContext& ctx = fresh_ctx();
    kept_state("ON");
    // The record without the ZCL length byte: [type, sub-length, flags..., u32 LE values / 1000].
    const Bytes defaults{0x04, 0x0B, 0x01, 0x00, 0x01, 0x68, 0x42, 0x00, 0x00, 0x00, 0x09, 0x3D, 0x00};
    const std::string kDefaults = overload_text("DISABLE", "DISABLE", "DISABLE", "DISABLE", "17", "4000", "0", "0", "0", "0");
    DispatchResult r = dispatch(*pf, kEw, read_response({cstr(0x7003, defaults)}), ctx);
    check(s_is(r, "overload_protection", kDefaults.c_str()), "overload read response (single record)");
    // An attribute report decodes the same (z2m's fixed raw offset only fits the single-record read response).
    r = dispatch(*pf, kEw, report({cstr(0x7003, defaults)}), ctx);
    check(s_is(r, "overload_protection", kDefaults.c_str()), "overload attribute report");
    // The five-attribute configure read: the record sits in the middle; every value is its own attribute's.
    r = dispatch(*pf, kEw, read_response({u32(0x7004, 1234), u32(0x7005, 230500), u32(0x7006, 45600), cstr(0x7003, defaults),
                                          u8(0x7007, 1)}), ctx);
    check(s_is(r, "overload_protection", kDefaults.c_str()) && approx(f_of(r, "current"), 1.234) &&
              approx(f_of(r, "voltage"), 230.5) && approx(f_of(r, "power"), 45.6) &&
              b_is(r, "outlet_control_protect", true),
          "overload inside the multi-attribute configure read response");
    // The record first, a value after it.
    r = dispatch(*pf, kEw, read_response({cstr(0x7003, defaults), u32(0x7005, 231000)}), ctx);
    check(s_is(r, "overload_protection", kDefaults.c_str()) && approx(f_of(r, "voltage"), 231.0),
          "overload record first, voltage after it");
    // Every limit set (type 4, flags 03 / 03 / 03).
    const Bytes full{0x04, 0x1B, 0x03, 0x03, 0x03, 0x10, 0x27, 0x00, 0x00, 0xE8, 0x03, 0x00, 0x00, 0x90, 0xD0, 0x03, 0x00,
                     0x40, 0x0D, 0x03, 0x00, 0x40, 0x42, 0x0F, 0x00, 0x10, 0x27, 0x00, 0x00};
    r = dispatch(*pf, kEw, read_response({cstr(0x7003, full)}), ctx);
    const std::string kFull = overload_text("ENABLE", "ENABLE", "ENABLE", "ENABLE", "10", "1000", "250", "1", "10", "200");
    check(s_is(r, "overload_protection", kFull.c_str()), "overload with every limit set");
    // Types 1 / 2 / 3: one group only (a current-flags byte, or voltage, or power).
    r = dispatch(*pf, kEw, read_response({cstr(0x7003, {0x01, 0x09, 0x03, 0x88, 0x13, 0x00, 0x00, 0xF4, 0x01, 0x00, 0x00})}), ctx);
    check(s_is(r, "overload_protection",
               overload_text("DISABLE", "ENABLE", "DISABLE", "DISABLE", "5", "0", "0", "0.5", "0", "0").c_str()),
          "overload type 1 (current only)");
    r = dispatch(*pf, kEw, read_response({cstr(0x7003, {0x02, 0x05, 0x02, 0x20, 0xBF, 0x02, 0x00})}), ctx);
    check(s_is(r, "overload_protection",
               overload_text("DISABLE", "DISABLE", "DISABLE", "ENABLE", "0", "0", "0", "0", "0", "180").c_str()),
          "overload type 2 (voltage only, minimum)");
    r = dispatch(*pf, kEw, read_response({cstr(0x7003, {0x03, 0x09, 0x03, 0xA0, 0x25, 0x26, 0x00, 0xA0, 0x86, 0x01, 0x00})}), ctx);
    check(s_is(r, "overload_protection",
               overload_text("DISABLE", "DISABLE", "ENABLE", "DISABLE", "0", "2500", "0", "0", "100", "0").c_str()),
          "overload type 3 (power only)");
    // A record cut short publishes nothing (z2m's readUInt32LE throws).
    Bytes cut = defaults;
    cut.pop_back();
    r = dispatch(*pf, kEw, read_response({cstr(0x7003, cut)}), ctx);
    check(!has(r, "overload_protection"), "overload: truncated record publishes nothing");
    kept_state(nullptr);
}

// ── Configure (sonoff.ts:11391-11407 + the extends) ──
bool has_report(const PreparedDefinition& d, std::uint16_t cl, std::uint16_t at, std::uint8_t type, std::uint16_t mn,
                std::uint16_t mx, std::uint32_t change) {
    for (std::size_t i = 0; i < d.reports_count; ++i) {
        const ReportingSpec& r = d.reports[i];
        if (r.endpoint == 1 && r.cluster_id == cl && r.attr_id == at && r.attr_type == type && r.min_interval == mn &&
            r.max_interval == mx && r.reportable_change == change && r.manufacturer_code == 0) return true;
    }
    return false;
}
bool has_bind(const PreparedDefinition& d, std::uint16_t cl) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == 1 && d.bindings[i].cluster_id == cl) return true;
    return false;
}
// A Read step on `cl` listing every id in `ids`.
bool reads(const PreparedDefinition& d, std::uint16_t cl, std::initializer_list<std::uint16_t> ids) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || s.cluster_id != cl || s.manu_code != 0) continue;
        bool all = true;
        for (std::uint16_t id : ids) {
            bool found = false;
            for (std::size_t k = 0; k + 1 < s.payload_len; k += 2)
                found = found || (s.payload[k] | (s.payload[k + 1] << 8)) == id;
            all = all && found;
        }
        if (all) return true;
    }
    return false;
}
void s60_configure() {
    struct Unit { const char* model; std::uint32_t power_change; };
    for (const Unit& u : {Unit{"S60ZBTPF", 1}, Unit{"S60ZBTPG", 0}}) {
        const PreparedDefinition* d = resolve(u.model);
        if (!d) { check(false, "configure: def"); continue; }
        char what[140];
        std::snprintf(what, sizeof what, "%s binds genOnOff, 0xFC11, seMetering on endpoint 1", u.model);
        check(has_bind(*d, 0x0006) && has_bind(*d, 0xFC11) && has_bind(*d, 0x0702), what);
        // The plug ends with m.onOff's {MIN, MAX, 1} = {0, 65000, 1}: the definition's own reporting.onOff {1, 1800, 0}
        // runs first (index.ts:296) and the extend's configure (modernExtend.ts:633-636) then replaces it on the device.
        // Only the final entry is sent: a second one for the same attribute would be replaced anyway.
        std::snprintf(what, sizeof what, "%s reports onOff {0, 65000, 1} (z2m's final value), once", u.model);
        unsigned on_off_specs = 0;
        for (std::size_t i = 0; i < d->reports_count; ++i)
            if (d->reports[i].cluster_id == 0x0006 && d->reports[i].attr_id == 0x0000) ++on_off_specs;
        check(has_report(*d, 0x0006, 0x0000, 0x10, 0, 65000, 1) && on_off_specs == 1, what);
        std::snprintf(what, sizeof what, "%s reports current {10, 65000, 2} and power {10, 65000, %u}", u.model,
                      static_cast<unsigned>(u.power_change));
        check(has_report(*d, 0xFC11, 0x7004, 0x23, 10, 65000, 2) &&
                  has_report(*d, 0xFC11, 0x7006, 0x23, 10, 65000, u.power_change), what);
        std::snprintf(what, sizeof what, "%s reports the three energies {60, 3600, 50}", u.model);
        check(has_report(*d, 0xFC11, 0x7009, 0x23, 60, 3600, 50) && has_report(*d, 0xFC11, 0x700A, 0x23, 60, 3600, 50) &&
                  has_report(*d, 0xFC11, 0x700B, 0x23, 60, 3600, 50), what);
        std::snprintf(what, sizeof what, "%s reports currentSummDelivered {5, 3600, 257}", u.model);
        check(has_report(*d, 0x0702, 0x0000, 0x25, 5, 3600, 257), what);
        std::snprintf(what, sizeof what, "%s reads the 0xFC11 values and settings, the metering scale, onOff / startUpOnOff", u.model);
        check(reads(*d, 0xFC11, {0x7004, 0x7005, 0x7006, 0x7003, 0x7007}) &&
                  reads(*d, 0xFC11, {0x0001, 0x7009, 0x700A, 0x700B}) && reads(*d, 0x0702, {0x0301, 0x0302}) &&
                  reads(*d, 0x0006, {0x0000, 0x4003}), what);
        // One Read Attributes Response must fit one APS frame (~80 bytes): at most five 0xFC11 attributes per step.
        bool small = true;
        for (std::size_t i = 0; i < d->config_steps_count; ++i)
            if (d->config_steps[i].op == ConfigStepOp::Read && d->config_steps[i].cluster_id == 0xFC11 &&
                d->config_steps[i].payload_len > 10) small = false;
        std::snprintf(what, sizeof what, "%s: no 0xFC11 read step over five attributes", u.model);
        check(small, what);
    }
}


// ═══════════════════════════════════════════════════════════════════════
// Task 2: MiBoxer CT lights, TS0502B and TS0501B (tuya.ts:8727 / 5902, lib/tuya.ts tuyaLight)
// ═══════════════════════════════════════════════════════════════════════
std::span<const PreparedDefinition* const> tuya_all() {
    return std::span<const PreparedDefinition* const>(devices::tuya::kTuyaRegistry, devices::tuya::kTuyaRegistryCount);
}
const PreparedDefinition* resolve_tuya(const char* model, const char* manu) { return find_definition(model, manu, tuya_all()); }

// z2m tuyaExposes.doNotDisturb (lib/tuya.ts:875) and e.effect() (lib/exposes.ts:1084).
constexpr const char* kDndText =
    "Controls state after power outage: false = on, true = restore previous state. Power-cycle twice to ignore this setting and force on";
constexpr const char* kEffectText = "Triggers an effect on the light (e.g. make light blink for a few seconds)";
constexpr const char* kEffectValues[] = {"blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect"};

Value num_u(std::uint64_t n) { Value v{}; v.type = ValueType::Uint; v.u = n; return v; }
Rec u16(std::uint16_t a, std::uint16_t v) { return {a, 0x21, {std::uint8_t(v), std::uint8_t(v >> 8)}}; }

// The three TS0502B registrations (z2m: zigbeeModel TS0502B + fingerprint TS0503B/_TZB210_lmqquxus; the RF unit is
// the same definition, told apart in z2m by fzLocal.FUT035ZrfColorTemp's manufacturerName guard).
struct Ts0502b { const char* label; const char* model; const char* manu; };
constexpr Ts0502b kTs0502b[] = {
    {"TS0502B", "TS0502B", "_TZ3210_frm6149r"},
    {"TS0502B (TS0503B fingerprint)", "TS0503B", "_TZB210_lmqquxus"},
    {"TS0502B (RF unit)", "TS0502B", "_TZB210_ue01a0s2"},
};
// TS0501B: the bare model, and the one manufacturer z2m sets moveToLevelWithOnOffDisable for.
constexpr Ts0502b kTs0501b[] = {
    {"TS0501B", "TS0501B", "_TZ3210_dxroobu3"},
    {"TS0501B (_TZ3218_ofguu6mz)", "TS0501B", "_TZ3218_ofguu6mz"},
};

bool effect_values_are_z2m(const Expose& e) {
    if (e.enum_count != std::size(kEffectValues)) return false;
    for (std::size_t i = 0; i < e.enum_count; ++i)
        if (std::strcmp(e.enum_values[i], kEffectValues[i]) != 0) return false;
    return true;
}
// A tuyaLight expose: z2m's light features (state, brightness 0..254), then the extras.
void check_light_rows(const PreparedDefinition& d, const char* label) {
    char what[160];
    const Expose* st = find_expose(d, "state");
    std::snprintf(what, sizeof what, "%s: state is StateSet", label);
    check(st && st->access == Access::StateSet, what);
    const Expose* br = find_expose(d, "brightness");
    std::snprintf(what, sizeof what, "%s: brightness StateSet 0..254", label);
    check(br && br->access == Access::StateSet && expose_min(*br) == 0 && expose_max(*br) == 254, what);
    const Expose* fx = find_expose(d, "effect");
    std::snprintf(what, sizeof what, "%s: effect is Set, z2m's six values (no colorloop), z2m's text", label);
    check(fx && fx->access == Access::Set && effect_values_are_z2m(*fx) && fx->description &&
              std::strcmp(fx->description, kEffectText) == 0, what);
    const Expose* dnd = find_expose(d, "do_not_disturb");
    std::snprintf(what, sizeof what, "%s: do_not_disturb StateSet, config, z2m's description", label);
    check(dnd && dnd->access == Access::StateSet && dnd->category == ExposeCategory::Config && dnd->description &&
              std::strcmp(dnd->description, kDndText) == 0, what);
}

void ct_exposes() {
    for (const Ts0502b& u : kTs0502b) {
        char what[160];
        const PreparedDefinition* d = resolve_tuya(u.model, u.manu);
        std::snprintf(what, sizeof what, "%s (%s / %s) resolves to model TS0502B", u.label, u.model, u.manu);
        check(d && std::strcmp(d->model, "TS0502B") == 0, what);
        if (!d) continue;
        check_light_rows(*d, u.label);
        const Expose* ct = find_expose(*d, "color_temp");
        std::snprintf(what, sizeof what, "%s: color_temp StateSet mired 153..500", u.label);
        check(ct && ct->access == Access::StateSet && ct->unit && std::strcmp(ct->unit, "mired") == 0 &&
                  expose_min(*ct) == 153 && expose_max(*ct) == 500, what);
        // z2m's list is these five and nothing else (oracle z2m_exposes.json): no colour_temp_startup, no power_on_behavior.
        std::snprintf(what, sizeof what, "%s: exactly state, brightness, color_temp, effect, do_not_disturb", u.label);
        check(d->exposes_count == 5, what);
    }
    for (const Ts0502b& u : kTs0501b) {
        char what[160];
        const PreparedDefinition* d = resolve_tuya(u.model, u.manu);
        std::snprintf(what, sizeof what, "%s resolves to model TS0501B", u.label);
        check(d && std::strcmp(d->model, "TS0501B") == 0, what);
        if (!d) continue;
        check_light_rows(*d, u.label);
        // tuyaLight({doNotDisturb: true}) without colorTemp: no colour temperature at all.
        std::snprintf(what, sizeof what, "%s: no color_temp, exactly state, brightness, effect, do_not_disturb", u.label);
        check(!find_expose(*d, "color_temp") && d->exposes_count == 4, what);
    }
    // The two TS0501B registrations are two definitions (the twin carries moveToLevelWithOnOffDisable).
    check(resolve_tuya("TS0501B", "_TZ3218_ofguu6mz") != resolve_tuya("TS0501B", "_TZ3210_dxroobu3"),
          "TS0501B _TZ3218_ofguu6mz is its own registration");
    // The ECODO repeater (also TS0501B, _TZ3210_cmnwaylf) is not swallowed by either.
    const PreparedDefinition* rep = resolve_tuya("TS0501B", "_TZ3210_cmnwaylf");
    check(rep && std::strcmp(rep->model, "ECD-ZB-REPEATER") == 0, "ECD-ZB-REPEATER still resolves for _TZ3210_cmnwaylf");
}

// tuya.ts:8741-8757 whiteLabel list of TS0502B, in z2m's order (oracle: 15 entries).
void ct_white_labels() {
    struct Wl { const char* vendor; const char* model; };
    const Wl want[] = {
        {"Mercator Ikuü", "SMI7040"}, {"Mercator Ikuü", "SMD9300"}, {"Aldi", "F122SB62H22A4.5W"}, {"Sibling", "Light-ZSLL"},
        {"MiBoxer", "FUT035Z+"}, {"MiBoxer", "E2-ZR"}, {"MiBoxer", "PZ2"}, {"Lidl", "14156408L"}, {"EcoDim", "ED-10032"},
        {"ECODO", "ECD-48V-MGT"}, {"Mercator Ikuü", "SMCL01-ZB"}, {"LUUMR", "10024773"}, {"LUUMR", "10010339"},
        {"ECODO", "ECD-SS12"}, {"ECODO", "DR-MW-2436"} };
    for (const Ts0502b& u : kTs0502b) {
        const PreparedDefinition* d = resolve_tuya(u.model, u.manu);
        if (!d) { check(false, "white labels: def"); continue; }
        char what[160];
        std::snprintf(what, sizeof what, "%s: %zu white labels, z2m has 15", u.label, std::size_t(d->white_labels_count));
        check(d->white_labels_count == std::size(want), what);
        for (const Wl& w : want) {
            bool found = false;
            for (std::size_t i = 0; i < d->white_labels_count; ++i)
                found = found || (std::strcmp(d->white_labels[i].vendor, w.vendor) == 0 &&
                                  std::strcmp(d->white_labels[i].model, w.model) == 0);
            std::snprintf(what, sizeof what, "%s: white label %s %s", u.label, w.vendor, w.model);
            check(found, what);
        }
    }
    // TS0501B keeps its two (tuya.ts:5911).
    const PreparedDefinition* d = resolve_tuya("TS0501B", "_TZ3210_dxroobu3");
    check(d && d->white_labels_count == 2 && std::strcmp(d->white_labels[0].model, "FUT036Z") == 0 &&
              std::strcmp(d->white_labels[1].model, "SMFL20W-ZB") == 0, "TS0501B white labels FUT036Z, SMFL20W-ZB");
}

// ── tuyaFz.brightness (lib/tuya.ts:3875): genLevelCtrl attribute 0xF000 0..1000, mapNumberRange to 0..255 ──
void ct_brightness_f000() {
    const Ts0502b* all[] = {&kTs0502b[0], &kTs0502b[1], &kTs0502b[2], &kTs0501b[0], &kTs0501b[1]};
    for (const Ts0502b* u : all) {
        const PreparedDefinition* d = resolve_tuya(u->model, u->manu);
        if (!d) { check(false, "0xF000: def"); continue; }
        char what[160];
        RuntimeContext& ctx = fresh_ctx();
        // 400 -> 102 exactly; 500 -> 127.5, Math.round -> 128; 1 -> 0.255 -> 0.
        DispatchResult r = dispatch(*d, 0x0008, report({u16(0xF000, 400)}), ctx);
        std::snprintf(what, sizeof what, "%s: report 0xF000 = 400 -> brightness 102", u->label);
        check(approx(f_of(r, "brightness"), 102), what);
        r = dispatch(*d, 0x0008, report({u16(0xF000, 500)}), ctx);
        std::snprintf(what, sizeof what, "%s: report 0xF000 = 500 -> brightness 128", u->label);
        check(approx(f_of(r, "brightness"), 128), what);
        r = dispatch(*d, 0x0008, read_response({u16(0xF000, 1)}), ctx);
        std::snprintf(what, sizeof what, "%s: read response 0xF000 = 1 -> brightness 0", u->label);
        check(approx(f_of(r, "brightness"), 0), what);
        // The plain currentLevel still decodes.
        r = dispatch(*d, 0x0008, report({u8(0x0000, 200)}), ctx);
        std::snprintf(what, sizeof what, "%s: currentLevel 200 still -> brightness 200", u->label);
        check(approx(f_of(r, "brightness"), 200), what);
    }
}

// ── tz.effect (toZigbee.ts:1488): genIdentify triggerEffect {effectid, effectvariant 0} ──
void ct_effect_encode() {
    struct E { const char* label; std::uint8_t id; };
    const E effects[] = {{"blink", 0}, {"breathe", 1}, {"okay", 2}, {"channel_change", 11}, {"finish_effect", 254}, {"stop_effect", 255}};
    const Ts0502b* all[] = {&kTs0502b[0], &kTs0502b[1], &kTs0502b[2], &kTs0501b[0], &kTs0501b[1]};
    for (const Ts0502b* u : all) {
        const PreparedDefinition* d = resolve_tuya(u->model, u->manu);
        if (!d) { check(false, "effect: def"); continue; }
        RuntimeContext& ctx = fresh_ctx();
        for (const E& e : effects) {
            char what[160];
            std::snprintf(what, sizeof what, "%s: effect %s -> genIdentify triggerEffect %u 0", u->label, e.label, unsigned(e.id));
            const Enc enc = encode(*d, "effect", str(e.label), ctx);
            check(enc.ok && enc.cluster == 0x0003 && enc.frame.size() == 5 && enc.frame[2] == 0x40 && enc.frame[3] == e.id &&
                      enc.frame[4] == 0x00, what);
        }
        // Not in the list z2m exposes for these lights (colorloop is added only with colour).
        char what[160];
        std::snprintf(what, sizeof what, "%s: effect colorloop is not written", u->label);
        check(!encode(*d, "effect", str("colorloop"), ctx).ok, what);
    }
}

// ── fzLocal.FUT035ZrfColorTemp (tuya.ts:1790): `raw`, which herdsman emits only for a frame it cannot parse ──
// The last two bytes of the frame, little endian, 0..1000: color_temp = Math.round(500 - raw * 347 / 1000).
void ct_rf_guard() {
    const PreparedDefinition* rf = resolve_tuya("TS0502B", "_TZB210_ue01a0s2");
    const PreparedDefinition* plain = resolve_tuya("TS0502B", "_TZ3210_frm6149r");
    if (!rf || !plain) { check(false, "rf: defs"); return; }
    RuntimeContext& ctx = fresh_ctx();
    // The frames herdsman parses (foundation 0x00..0x16): z2m never hands them to a `raw` converter.
    // Default Response to a colour command (cmd 0x0A moveToColorTemp, status SUCCESS): last two bytes 0A 00 = 10.
    DispatchResult r = dispatch(*rf, 0x0300, {0x18, 0x10, 0x0B, 0x0A, 0x00}, ctx);
    check(!has(r, "color_temp"), "rf: Default Response on 0x0300 gives no color_temp");
    // Configure Reporting Response, all attributes SUCCESS (a single status byte): last two bytes 07 00 = 7.
    r = dispatch(*rf, 0x0300, {0x18, 0x11, 0x07, 0x00}, ctx);
    check(!has(r, "color_temp"), "rf: Configure Reporting Response on 0x0300 gives no color_temp");
    // Write Attributes Response: 04 00 = 4.
    r = dispatch(*rf, 0x0300, {0x18, 0x12, 0x04, 0x00}, ctx);
    check(!has(r, "color_temp"), "rf: Write Attributes Response on 0x0300 gives no color_temp");
    // Report Attributes of colorTemperature (a parsed frame): the attribute decoder answers, the RF one does not add
    // a second value (z2m: the report carries 0x00F4 as its last two bytes; it is a parsed frame).
    r = dispatch(*rf, 0x0300, {0x18, 0x13, 0x0A, 0x07, 0x00, 0x21, 0xF4, 0x01}, ctx);
    check(approx(f_of(r, "color_temp"), 500), "rf: colorTemperature report stays the attribute value (500), not the RF formula");
    // The RF frame: a cluster-specific server-to-client command no cluster definition has (herdsman: parse fails, `raw`).
    // 500 -> 500 - 173.5 = 326.5, Math.round = 327 (rounds the whole sum, not the 173.5).
    r = dispatch(*rf, 0x0300, {0x19, 0x2A, 0x00, 0xF4, 0x01}, ctx);
    check(approx(f_of(r, "color_temp"), 327), "rf: raw 500 -> color_temp 327");
    r = dispatch(*rf, 0x0300, {0x19, 0x2B, 0x00, 0x00, 0x00}, ctx);
    check(approx(f_of(r, "color_temp"), 500), "rf: raw 0 -> color_temp 500");
    r = dispatch(*rf, 0x0300, {0x19, 0x2C, 0x00, 0xE8, 0x03}, ctx);
    check(approx(f_of(r, "color_temp"), 153), "rf: raw 1000 -> color_temp 153");
    r = dispatch(*rf, 0x0300, {0x19, 0x2D, 0x00, 0xFA, 0x00}, ctx);
    check(approx(f_of(r, "color_temp"), 413), "rf: raw 250 -> color_temp 413 (500 - 86.75)");
    r = dispatch(*rf, 0x0300, {0x19, 0x2E, 0x00, 0xE9, 0x03}, ctx);
    check(!has(r, "color_temp"), "rf: raw 1001 is out of range, nothing");
    // A foundation command herdsman does not know (id above 0x16) is unparseable there too: `raw`. 0x16 (discover
    // attributes extended response) is the last one it knows.
    r = dispatch(*rf, 0x0300, {0x18, 0x2F, 0x30, 0xF4, 0x01}, ctx);
    check(approx(f_of(r, "color_temp"), 327), "rf: unknown foundation command, raw 500 -> 327");
    r = dispatch(*rf, 0x0300, {0x18, 0x32, 0x16, 0xF4, 0x01}, ctx);
    check(!has(r, "color_temp"), "rf: foundation command 0x16 (known to herdsman) gives no color_temp");
    r = dispatch(*rf, 0x0300, {0x18, 0x33, 0x17, 0xF4, 0x01}, ctx);
    check(approx(f_of(r, "color_temp"), 327), "rf: foundation command 0x17 (unknown to herdsman) is raw, 327");
    // The manufacturerName guard: any other TS0502B ignores the RF frame.
    r = dispatch(*plain, 0x0300, {0x19, 0x30, 0x00, 0xF4, 0x01}, ctx);
    check(!has(r, "color_temp"), "rf: the other TS0502B registration ignores the RF frame");
    // The Configure Reporting Response of the other registrations is silent as well.
    r = dispatch(*plain, 0x0300, {0x18, 0x31, 0x07, 0x00}, ctx);
    check(!has(r, "color_temp"), "rf: plain TS0502B Configure Reporting Response gives no color_temp");
}

// ── Configure ──
// TS0502B: tuyaLight({configureReporting: true}) = m.light's configure — lightConfigure reads (colorCapabilities, the
// physical colour-temperature limits), then per cluster bind + Configure Reporting + read — after the definition's own
// configure (saveClusterAttributeKeyValue, tuya.configureMagicPacket: the genBasic read). index.ts:296: definition first.
// onOff {MIN 0, MAX 65000, 1}, currentLevel {5 s, MAX, 1}, colorTemperature {10 s, MAX, 1} (modernExtend.ts:1475-1481);
// the extend runs last and nothing else reports these attributes, so these are the final values.
void ct_configure() {
    for (const Ts0502b& u : kTs0502b) {
        const PreparedDefinition* d = resolve_tuya(u.model, u.manu);
        if (!d) { check(false, "configure: def"); continue; }
        char what[160];
        std::snprintf(what, sizeof what, "%s: binds genOnOff, genLevelCtrl, lightingColorCtrl on endpoint 1", u.label);
        check(has_bind(*d, 0x0006) && has_bind(*d, 0x0008) && has_bind(*d, 0x0300), what);
        std::snprintf(what, sizeof what, "%s: reports onOff {0, 65000, 1}, currentLevel {5, 65000, 1}, colorTemperature {10, 65000, 1}", u.label);
        check(d->reports_count == 3 && has_report(*d, 0x0006, 0x0000, 0x10, 0, 65000, 1) &&
                  has_report(*d, 0x0008, 0x0000, 0x20, 5, 65000, 1) && has_report(*d, 0x0300, 0x0007, 0x21, 10, 65000, 1), what);
        std::snprintf(what, sizeof what, "%s: reads colorCapabilities and colorTempPhysicalMin / Max (light.ts:98)", u.label);
        check(reads(*d, 0x0300, {0x400A}) && reads(*d, 0x0300, {0x400B, 0x400C}), what);
        std::snprintf(what, sizeof what, "%s: reads the three reported attributes back (setupAttributes read)", u.label);
        check(reads(*d, 0x0006, {0x0000}) && reads(*d, 0x0008, {0x0000}) && reads(*d, 0x0300, {0x0007}), what);
    }
    // TS0501B: tuyaLight({doNotDisturb: true}), configureReporting off: no binds, no reporting; only lightConfigure's reads.
    for (const Ts0502b& u : kTs0501b) {
        const PreparedDefinition* d = resolve_tuya(u.model, u.manu);
        if (!d) { check(false, "configure: def"); continue; }
        char what[160];
        std::snprintf(what, sizeof what, "%s: no binds, no reporting", u.label);
        check(d->bindings_count == 0 && d->reports_count == 0, what);
        std::snprintf(what, sizeof what, "%s: reads colorCapabilities and colorTempPhysicalMin / Max", u.label);
        check(reads(*d, 0x0300, {0x400A}) && reads(*d, 0x0300, {0x400B, 0x400C}), what);
    }
}

// ── Configure order on the device (index.ts:296: the definition's configure first, then the extends') ──
// z2m sends tuya.configureMagicPacket (genBasic read) before anything else; the extend's lightConfigure reads and
// the bind / Configure Reporting / read per cluster follow. run_configure runs bindings, reports, then steps, so the
// magic packet goes in a `configure_first` callback; the colour reads stay steps and so follow the reporting.
struct CfgOp { char kind; std::uint8_t ep; std::uint16_t cl; std::uint16_t attr; std::string attrs; };
std::vector<CfgOp> g_cfg;
bool cfg_bind(std::uint16_t, std::uint8_t ep, std::uint16_t cl) { g_cfg.push_back({'b', ep, cl, 0, ""}); return true; }
bool cfg_report(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint8_t, std::uint16_t,
                std::uint16_t, std::uint32_t, std::uint16_t) {
    g_cfg.push_back({'r', ep, cl, attr, ""});
    return true;
}
bool cfg_read(std::uint16_t, std::uint8_t ep, std::uint16_t cl, const std::uint8_t* ids, std::uint8_t n, std::uint16_t manu) {
    std::string a;
    for (std::uint8_t i = 0; i < n; ++i) {
        char t[8];
        std::snprintf(t, sizeof t, "%04X ", unsigned(ids[2 * i] | (ids[2 * i + 1] << 8)));
        a += t;
    }
    g_cfg.push_back({manu ? 'M' : 'R', ep, cl, 0, a});
    return true;
}
void cfg_sleep(std::uint16_t) {}

void ct_configure_order() {
    for (const Ts0502b& u : kTs0502b) {
        const PreparedDefinition* d = resolve_tuya(u.model, u.manu);
        if (!d) { check(false, "configure order: def"); continue; }
        char what[200];
        RuntimeContext& ctx = fresh_ctx();
        ctx.configure_bind = cfg_bind; ctx.configure_report = cfg_report; ctx.configure_read = cfg_read;
        ctx.configure_sleep = cfg_sleep; ctx.configure_cmd = nullptr; ctx.configure_write = nullptr;
        g_cfg.clear();
        const bool ok = run_configure(*d, ctx);
        std::snprintf(what, sizeof what, "%s: configure succeeds", u.label);
        check(ok, what);
        auto at = [&](char kind, std::uint16_t cl, const char* attrs) {   // index of the first matching op, -1 = none
            for (std::size_t i = 0; i < g_cfg.size(); ++i)
                if (g_cfg[i].kind == kind && g_cfg[i].cl == cl && (!attrs || g_cfg[i].attrs == attrs)) return int(i);
            return -1;
        };
        const int magic = at('R', 0x0000, "0004 0000 0001 0005 0007 FFFE ");
        const int bind0 = at('b', 0x0006, nullptr);
        const int rep0 = at('r', 0x0006, nullptr);
        const int caps = at('R', 0x0300, "400A ");
        const int lims = at('R', 0x0300, "400B 400C ");
        int last_rep = -1;
        for (std::size_t i = 0; i < g_cfg.size(); ++i) if (g_cfg[i].kind == 'r') last_rep = int(i);
        std::snprintf(what, sizeof what, "%s: the magic packet read is the first thing sent (index %d)", u.label, magic);
        check(magic == 0, what);
        std::snprintf(what, sizeof what, "%s: binds and Configure Reporting follow it (bind %d, first report %d)", u.label, bind0, rep0);
        check(magic >= 0 && bind0 > magic && rep0 > bind0, what);
        std::snprintf(what, sizeof what, "%s: the colour reads follow the reporting (caps %d, limits %d, last report %d)", u.label, caps, lims, last_rep);
        check(last_rep >= 0 && caps > last_rep && lims > caps, what);
        std::snprintf(what, sizeof what, "%s: the magic packet is sent once, on endpoint 1", u.label);
        unsigned n = 0;
        for (const CfgOp& o : g_cfg) if (o.kind == 'R' && o.cl == 0x0000) { ++n; check(o.ep == 1, what); }
        check(n == 1, what);
    }
    // TS0501B's configure does not touch genBasic (z2m: tuyaLight without the magic packet).
    for (const Ts0502b& u : kTs0501b) {
        const PreparedDefinition* d = resolve_tuya(u.model, u.manu);
        if (!d) { check(false, "configure order: def"); continue; }
        RuntimeContext& ctx = fresh_ctx();
        ctx.configure_bind = cfg_bind; ctx.configure_report = cfg_report; ctx.configure_read = cfg_read;
        ctx.configure_sleep = cfg_sleep; ctx.configure_cmd = nullptr; ctx.configure_write = nullptr;
        g_cfg.clear();
        char what[160];
        std::snprintf(what, sizeof what, "%s: configure sends no genBasic read and no bind / report", u.label);
        bool basic = false, other = false;
        const bool ok = run_configure(*d, ctx);
        for (const CfgOp& o : g_cfg) { basic = basic || o.cl == 0x0000; other = other || o.kind == 'b' || o.kind == 'r'; }
        check(ok && !basic && !other, what);
    }
}

// ── moveToLevelWithOnOffDisable for _TZ3218_ofguu6mz only (tuya.ts:5915; toZigbee.ts:1292) ──
void ct_move_to_level() {
    const PreparedDefinition* base = resolve_tuya("TS0501B", "_TZ3210_dxroobu3");
    const PreparedDefinition* twin = resolve_tuya("TS0501B", "_TZ3218_ofguu6mz");
    if (!base || !twin) { check(false, "moveToLevel: defs"); return; }
    RuntimeContext& ctx = fresh_ctx();
    kept_state("ON");
    // brightness 100 while ON: moveToLevelWithOnOff (cmd 0x04) normally, moveToLevel (cmd 0x00) with the flag;
    // payload {level, transtime u16 0, optionsMask 0, optionsOverride 0}.
    const Enc a = encode(*base, "brightness", num_u(100), ctx);
    check(a.ok && a.cluster == 0x0008 && a.frame.size() == 8 && a.frame[2] == 0x04 && a.frame[3] == 100 && a.frame[4] == 0x00 &&
              a.frame[5] == 0x00 && a.frame[6] == 0x00 && a.frame[7] == 0x00, "TS0501B: brightness 100 -> moveToLevelWithOnOff");
    const Enc b = encode(*twin, "brightness", num_u(100), ctx);
    check(b.ok && b.cluster == 0x0008 && b.frame.size() == 8 && b.frame[2] == 0x00 && b.frame[3] == 100 &&
              b.frame[4] == 0x00 && b.frame[5] == 0x00 && b.frame[6] == 0x00 && b.frame[7] == 0x00,
          "TS0501B _TZ3218_ofguu6mz: brightness 100 -> moveToLevel");
    kept_state(nullptr);
}

// ── do_not_disturb text (lib/tuya.ts:875): no Tuya / MiBoxer light carries the old description ──
void ct_dnd_text() {
    unsigned seen = 0;
    auto scan = [&](const PreparedDefinition* const* reg, std::size_t n, const char* what) {
        for (std::size_t i = 0; i < n; ++i) {
            const PreparedDefinition* d = reg[i];
            for (std::size_t k = 0; d && k < d->exposes_count; ++k) {
                const Expose& e = d->exposes[k];
                if (std::strcmp(e.name, "do_not_disturb") != 0 || !e.description) continue;
                ++seen;
                if (std::strcmp(e.description, kDndText) != 0) {
                    std::printf("  %s %s: do_not_disturb says \"%s\"\n", what, d->model, e.description);
                    check(false, "do_not_disturb carries z2m's description");
                }
            }
        }
    };
    scan(devices::tuya::kTuyaRegistry, devices::tuya::kTuyaRegistryCount, "tuya");
    scan(devices::miboxer::kMiboxerRegistry, devices::miboxer::kMiboxerRegistryCount, "miboxer");
    check(seen >= 8, "do_not_disturb rows were scanned");
}


// ═══════════════════════════════════════════════════════════════════════
// Task 3: MiBoxer colour lights, PIR and remote
// ═══════════════════════════════════════════════════════════════════════
// The hub's merge order for the vendors involved: Tuya first, MiBoxer after (a manufacturer-listed MiBoxer definition
// wins in find_definition's Tuya-styled pass whatever its place).
std::span<const PreparedDefinition* const> mb_all() {
    static std::vector<const PreparedDefinition*> v;
    if (v.empty()) {
        for (std::size_t i = 0; i < devices::tuya::kTuyaRegistryCount; ++i) v.push_back(devices::tuya::kTuyaRegistry[i]);
        for (std::size_t i = 0; i < devices::miboxer::kMiboxerRegistryCount; ++i) v.push_back(devices::miboxer::kMiboxerRegistry[i]);
    }
    return std::span<const PreparedDefinition* const>(v.data(), v.size());
}
const PreparedDefinition* resolve_mb(const char* model, const char* manu) { return find_definition(model, manu, mb_all()); }

constexpr const char* kEffectValuesColor[] = {"blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect",
                                              "colorloop", "stop_colorloop"};
constexpr const char* kCpobText = "Power on behavior state";

// tuyaLight with colour: FUT038Z colorTemp [153, 500] + xy, TS0503B xy only, TS0505B_1 colorTemp [153, 500] + xy.
struct ColourUnit { const char* label; const char* model; const char* manu; const char* z2m_model; const char* vendor; bool ct; };
constexpr ColourUnit kColour[] = {
    {"FUT038Z", "TS0504B", "_TZ3210_ttkgurpb", "FUT038Z", "MiBoxer", true},
    {"TS0503B (FUT037Z)", "TS0503B", "_TZ3210_778drfdt", "TS0503B", "Tuya", false},
    {"TS0505B_1", "TS0505B", "_TZ3210_klv2wul0", "TS0505B_1", "Tuya", true},
    {"TS0505B_1 (moveToLevel twin)", "TS0505B", "_TZB210_uoiqhjqe", "TS0505B_1", "Tuya", true},
};

void cl_exposes() {
    for (const ColourUnit& u : kColour) {
        char what[200];
        const PreparedDefinition* d = resolve_mb(u.model, u.manu);
        std::snprintf(what, sizeof what, "%s resolves to z2m model %s, vendor %s", u.label, u.z2m_model, u.vendor);
        check(d && d->model && std::strcmp(d->model, u.z2m_model) == 0 && d->vendor && std::strcmp(d->vendor, u.vendor) == 0, what);
        if (!d) continue;
        // z2m (oracle): state, brightness, [color_temp], color (x, y), effect, do_not_disturb, color_power_on_behavior.
        // color_mode is the hub's own listing of what fz.color_colortemp publishes. No hue / saturation: xy only.
        std::snprintf(what, sizeof what, "%s: exactly the z2m features (+ color_mode)", u.label);
        check(d->exposes_count == (u.ct ? 9u : 8u), what);
        const Expose* st = find_expose(*d, "state");
        const Expose* br = find_expose(*d, "brightness");
        std::snprintf(what, sizeof what, "%s: state and brightness (0..254) StateSet", u.label);
        check(st && st->access == Access::StateSet && br && br->access == Access::StateSet && expose_min(*br) == 0 &&
                  expose_max(*br) == 254, what);
        const Expose* ct = find_expose(*d, "color_temp");
        std::snprintf(what, sizeof what, "%s: color_temp %s", u.label, u.ct ? "StateSet mired 153..500" : "absent");
        if (u.ct)
            check(ct && ct->access == Access::StateSet && ct->unit && std::strcmp(ct->unit, "mired") == 0 && expose_min(*ct) == 153 &&
                      expose_max(*ct) == 500, what);
        else
            check(!ct, what);
        const Expose* cx = find_expose(*d, "color_x");
        const Expose* cy = find_expose(*d, "color_y");
        std::snprintf(what, sizeof what, "%s: color_x / color_y StateSet, no hue / saturation", u.label);
        check(cx && cx->access == Access::StateSet && cy && cy->access == Access::StateSet && !find_expose(*d, "hue") &&
                  !find_expose(*d, "saturation"), what);
        const Expose* cm = find_expose(*d, "color_mode");
        std::snprintf(what, sizeof what, "%s: color_mode is read-only", u.label);
        check(cm && cm->access == Access::State, what);
        const Expose* fx = find_expose(*d, "effect");
        bool fx8 = fx && fx->enum_count == std::size(kEffectValuesColor);
        for (std::size_t i = 0; fx8 && i < fx->enum_count; ++i) fx8 = std::strcmp(fx->enum_values[i], kEffectValuesColor[i]) == 0;
        std::snprintf(what, sizeof what, "%s: effect is Set, the six identify effects + colorloop + stop_colorloop, z2m's text", u.label);
        check(fx && fx->access == Access::Set && fx8 && fx->description && std::strcmp(fx->description, kEffectText) == 0, what);
        const Expose* dnd = find_expose(*d, "do_not_disturb");
        std::snprintf(what, sizeof what, "%s: do_not_disturb StateSet, config, z2m's description", u.label);
        check(dnd && dnd->access == Access::StateSet && dnd->category == ExposeCategory::Config && dnd->description &&
                  std::strcmp(dnd->description, kDndText) == 0, what);
        const Expose* cp = find_expose(*d, "color_power_on_behavior");
        constexpr const char* kCpob[] = {"initial", "previous", "customized"};
        bool cp3 = cp && cp->enum_count == 3;
        for (std::size_t i = 0; cp3 && i < 3; ++i) cp3 = std::strcmp(cp->enum_values[i], kCpob[i]) == 0;
        std::snprintf(what, sizeof what, "%s: color_power_on_behavior StateSet, config, initial / previous / customized", u.label);
        check(cp && cp->access == Access::StateSet && cp->category == ExposeCategory::Config && cp3 && cp->description &&
                  std::strcmp(cp->description, kCpobText) == 0, what);
    }
    // The two TS0505B_1 registrations are two definitions (moveToLevelWithOnOffDisable lists eight manufacturers).
    check(resolve_mb("TS0505B", "_TZ3210_klv2wul0") != resolve_mb("TS0505B", "_TZB210_uoiqhjqe"),
          "TS0505B_1: the moveToLevel twin is its own registration");
}

// tuya.ts:5649 whiteLabel list: 59 entries (oracle); the three ZHAC lacked.
void cl_white_labels() {
    const PreparedDefinition* d = resolve_mb("TS0505B", "_TZ3210_klv2wul0");
    if (!d) { check(false, "TS0505B_1 white labels: def"); return; }
    auto has_wl = [&](const char* vendor, const char* model) {
        for (std::size_t i = 0; i < d->white_labels_count; ++i)
            if (std::strcmp(d->white_labels[i].vendor, vendor) == 0 && std::strcmp(d->white_labels[i].model, model) == 0) return true;
        return false;
    };
    check(d->white_labels_count == 59, "TS0505B_1: 59 white labels, as z2m (oracle)");
    check(has_wl("ECODO", "BU-GU10-Zigbee"), "TS0505B_1 white label ECODO BU-GU10-Zigbee");
    check(has_wl("Ledisons", "LDN22-RGBWW5"), "TS0505B_1 white label Ledisons LDN22-RGBWW5");
    check(has_wl("ECODO", "PSL-24V/RGBCW/ECD"), "TS0505B_1 white label ECODO PSL-24V/RGBCW/ECD");
    check(has_wl("MiBoxer", "FUT039Z") && has_wl("MiBoxer", "E3-ZR") && has_wl("TechToy", "_TZ3210_iw0zkcu8"),
          "TS0505B_1 keeps its MiBoxer / TechToy labels");
    const PreparedDefinition* t = resolve_mb("TS0503B", "_TZ3210_778drfdt");
    check(t && t->white_labels_count == 2, "TS0503B keeps its two white labels");
    if (t) {
        bool fut = false;
        for (std::size_t i = 0; i < t->white_labels_count; ++i)
            fut = fut || (std::strcmp(t->white_labels[i].vendor, "MiBoxer") == 0 && std::strcmp(t->white_labels[i].model, "FUT037Z") == 0);
        check(fut, "TS0503B white label MiBoxer FUT037Z");
    }
}

// tuyaFz.brightness (lib/tuya.ts:3875): every tuyaLight definition decodes genLevelCtrl 0xF000.
void cl_brightness_f000() {
    for (const ColourUnit& u : kColour) {
        const PreparedDefinition* d = resolve_mb(u.model, u.manu);
        if (!d) { check(false, "0xF000: def"); continue; }
        char what[160];
        RuntimeContext& ctx = fresh_ctx();
        DispatchResult r = dispatch(*d, 0x0008, report({u16(0xF000, 400)}), ctx);
        std::snprintf(what, sizeof what, "%s: report 0xF000 = 400 -> brightness 102", u.label);
        check(approx(f_of(r, "brightness"), 102), what);
        r = dispatch(*d, 0x0008, read_response({u16(0xF000, 500)}), ctx);
        std::snprintf(what, sizeof what, "%s: read response 0xF000 = 500 -> brightness 128", u.label);
        check(approx(f_of(r, "brightness"), 128), what);
        r = dispatch(*d, 0x0008, report({u8(0x0000, 200)}), ctx);
        std::snprintf(what, sizeof what, "%s: currentLevel 200 still -> brightness 200", u.label);
        check(approx(f_of(r, "brightness"), 200), what);
    }
}

// tz.effect (toZigbee.ts:1488): the identify effects, and with colour colorloop / stop_colorloop = moveHue.
void cl_effect_encode() {
    struct E { const char* label; std::uint8_t id; };
    const E effects[] = {{"blink", 0}, {"breathe", 1}, {"okay", 2}, {"channel_change", 11}, {"finish_effect", 254}, {"stop_effect", 255}};
    for (const ColourUnit& u : kColour) {
        const PreparedDefinition* d = resolve_mb(u.model, u.manu);
        if (!d) { check(false, "effect: def"); continue; }
        RuntimeContext& ctx = fresh_ctx();
        for (const E& e : effects) {
            char what[160];
            std::snprintf(what, sizeof what, "%s: effect %s -> genIdentify triggerEffect %u 0", u.label, e.label, unsigned(e.id));
            const Enc enc = encode(*d, "effect", str(e.label), ctx);
            check(enc.ok && enc.cluster == 0x0003 && enc.frame.size() == 5 && enc.frame[2] == 0x40 && enc.frame[3] == e.id &&
                      enc.frame[4] == 0x00, what);
        }
        char what[160];
        // colorloop: speed = round(255 / 15) = 17, moveHue up; stop: moveHue stop, rate 1 (toZigbee.ts:1495-1501, 1230-1236).
        const Enc up = encode(*d, "effect", str("colorloop"), ctx);
        std::snprintf(what, sizeof what, "%s: effect colorloop -> moveHue up, rate 17", u.label);
        check(up.ok && up.cluster == 0x0300 && up.frame.size() == 7 && up.frame[2] == 0x01 && up.frame[3] == 0x01 &&
                  up.frame[4] == 17 && up.frame[5] == 0x00 && up.frame[6] == 0x00, what);
        const Enc stop = encode(*d, "effect", str("stop_colorloop"), ctx);
        std::snprintf(what, sizeof what, "%s: effect stop_colorloop -> moveHue stop, rate 1", u.label);
        check(stop.ok && stop.cluster == 0x0300 && stop.frame.size() == 7 && stop.frame[2] == 0x01 && stop.frame[3] == 0x00 &&
                  stop.frame[4] == 1, what);
    }
}

// applyRedFix (tuya.ts:5748 meta, tuyaLight color default): xy 0.701 / 0.299 goes out as 0.7006 / 0.2993.
void cl_red_fix() {
    for (const ColourUnit& u : kColour) {
        const PreparedDefinition* d = resolve_mb(u.model, u.manu);
        if (!d) { check(false, "red fix: def"); continue; }
        RuntimeContext& ctx = fresh_ctx();
        char what[160];
        const Enc plain = encode(*d, "color_xy", str("0.5,0.25"), ctx);
        std::snprintf(what, sizeof what, "%s: xy 0.5 / 0.25 -> moveToColor 0x8000 0x4000", u.label);
        check(plain.ok && plain.cluster == 0x0300 && plain.frame.size() == 11 && plain.frame[2] == 0x07 && plain.frame[3] == 0x00 &&
                  plain.frame[4] == 0x80 && plain.frame[5] == 0x00 && plain.frame[6] == 0x40, what);
        const Enc red = encode(*d, "color_xy", str("0.701,0.299"), ctx);
        std::snprintf(what, sizeof what, "%s: xy 0.701 / 0.299 -> 0.7006 / 0.2993 (applyRedFix)", u.label);
        check(red.ok && red.cluster == 0x0300 && red.frame.size() == 11 && red.frame[2] == 0x07 && red.frame[3] == 0x5A &&
                  red.frame[4] == 0xB3 && red.frame[5] == 0x9F && red.frame[6] == 0x4C, what);
    }
}

// Configure: tuyaLight without configureReporting = light.ts configure only: no binds, no reporting, the two colour reads
// (colorCapabilities, colorTempPhysicalMin / Max). Nothing else goes out (no genBasic magic packet).
void cl_configure() {
    for (const ColourUnit& u : kColour) {
        const PreparedDefinition* d = resolve_mb(u.model, u.manu);
        if (!d) { check(false, "colour configure: def"); continue; }
        char what[160];
        std::snprintf(what, sizeof what, "%s: no binds, no reporting", u.label);
        check(d->bindings_count == 0 && d->reports_count == 0, what);
        std::snprintf(what, sizeof what, "%s: reads colorCapabilities and colorTempPhysicalMin / Max (light.ts:98)", u.label);
        check(reads(*d, 0x0300, {0x400A}) && reads(*d, 0x0300, {0x400B, 0x400C}), what);
        RuntimeContext& ctx = fresh_ctx();
        ctx.configure_bind = cfg_bind; ctx.configure_report = cfg_report; ctx.configure_read = cfg_read;
        ctx.configure_sleep = cfg_sleep; ctx.configure_cmd = nullptr; ctx.configure_write = nullptr;
        g_cfg.clear();
        const bool ok = run_configure(*d, ctx);
        bool only_colour_reads = !g_cfg.empty();
        for (const CfgOp& o : g_cfg) only_colour_reads = only_colour_reads && o.kind == 'R' && o.cl == 0x0300;
        std::snprintf(what, sizeof what, "%s: configure sends only the colour reads", u.label);
        check(ok && only_colour_reads, what);
    }
}

// ── TS0202 / PIR1-ZB (tuya.ts:5970) ──
// fz.ias_occupancy_alarm_1_report (fromZigbee.ts:1239): ssIasZone zoneStatus (0x0002) in an attribute report or a read
// response; type ["attributeReport", "readResponse"], so a Default / Write / Configure Reporting Response gives nothing.
void pir_zone_status() {
    struct Unit { const char* label; const char* manu; const char* model; };
    const Unit units[] = {{"PIR1-ZB (_TZ3040_wqmtjsyk)", "_TZ3040_wqmtjsyk", "TS0202"}, {"ZP01 (moved converter)", "_TZ3000_lf56vpxj", "ZP01"}};
    for (const Unit& u : units) {
        const PreparedDefinition* d = resolve_mb("TS0202", u.manu);
        char what[160];
        std::snprintf(what, sizeof what, "%s resolves to %s", u.label, u.model);
        check(d && std::strcmp(d->model, u.model) == 0, what);
        if (!d) continue;
        RuntimeContext& ctx = fresh_ctx();
        // Report Attributes: zoneStatus (0x0002, map16 0x19) = 0x0005: alarm_1 (bit 0) + tamper (bit 2).
        DispatchResult r = dispatch(*d, 0x0500, {0x18, 0x01, 0x0A, 0x02, 0x00, 0x19, 0x05, 0x00}, ctx);
        std::snprintf(what, sizeof what, "%s: zoneStatus report 0x0005 -> occupancy, tamper, no battery_low", u.label);
        check(b_is(r, "occupancy", true) && b_is(r, "tamper", true) && b_is(r, "battery_low", false), what);
        // 0x0008: battery_low only.
        r = dispatch(*d, 0x0500, {0x18, 0x02, 0x0A, 0x02, 0x00, 0x19, 0x08, 0x00}, ctx);
        std::snprintf(what, sizeof what, "%s: zoneStatus report 0x0008 -> battery_low only", u.label);
        check(b_is(r, "occupancy", false) && b_is(r, "tamper", false) && b_is(r, "battery_low", true), what);
        // Read Attributes Response (status 0): the same.
        r = dispatch(*d, 0x0500, {0x18, 0x03, 0x01, 0x02, 0x00, 0x00, 0x19, 0x01, 0x00}, ctx);
        std::snprintf(what, sizeof what, "%s: zoneStatus read response 0x0001 -> occupancy", u.label);
        check(b_is(r, "occupancy", true) && b_is(r, "tamper", false) && b_is(r, "battery_low", false), what);
        // Review focus 1: Default Response (0x0B), Write Attributes Response (0x04), Configure Reporting Response (0x07).
        r = dispatch(*d, 0x0500, {0x18, 0x04, 0x0B, 0x00, 0x00}, ctx);
        std::snprintf(what, sizeof what, "%s: Default Response gives no state", u.label);
        check(!has(r, "occupancy") && !has(r, "tamper") && !has(r, "battery_low"), what);
        r = dispatch(*d, 0x0500, {0x18, 0x05, 0x04, 0x00}, ctx);
        std::snprintf(what, sizeof what, "%s: Write Attributes Response gives no state", u.label);
        check(!has(r, "occupancy") && !has(r, "tamper") && !has(r, "battery_low"), what);
        r = dispatch(*d, 0x0500, {0x18, 0x06, 0x07, 0x00}, ctx);
        std::snprintf(what, sizeof what, "%s: Configure Reporting Response gives no state", u.label);
        check(!has(r, "occupancy") && !has(r, "tamper") && !has(r, "battery_low"), what);
        // A read response that failed (status 0x86, no value) and an attribute other than zoneStatus: nothing.
        r = dispatch(*d, 0x0500, {0x18, 0x07, 0x01, 0x02, 0x00, 0x86}, ctx);
        std::snprintf(what, sizeof what, "%s: a failed zoneStatus read gives no state", u.label);
        check(!has(r, "occupancy") && !has(r, "tamper") && !has(r, "battery_low"), what);
        r = dispatch(*d, 0x0500, {0x18, 0x08, 0x0A, 0x01, 0x00, 0x31, 0x0D, 0x00}, ctx);   // zoneType, not zoneStatus
        std::snprintf(what, sizeof what, "%s: another ssIasZone attribute gives no state", u.label);
        check(!has(r, "occupancy") && !has(r, "tamper") && !has(r, "battery_low"), what);
        // The zone status change notification (command 0x00, server to client) still decodes (fz.ias_occupancy_alarm_1).
        r = dispatch(*d, 0x0500, {0x19, 0x09, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00}, ctx);
        std::snprintf(what, sizeof what, "%s: zone status change notification 0x0005 -> occupancy, tamper", u.label);
        check(b_is(r, "occupancy", true) && b_is(r, "tamper", true) && b_is(r, "battery_low", false), what);
    }
}

void pir_configure() {
    const PreparedDefinition* d = resolve_mb("TS0202", "_TZ3040_wqmtjsyk");
    if (!d) { check(false, "PIR configure: def"); return; }
    // z2m: bind genPowerCfg; batteryPercentageRemaining and batteryVoltage {HOUR 3600, MAX 65000, change 0}, each read
    // back; reporting and read in try/catch. No bind of ssIasZone (IAS enrolment is the hub's own).
    check(d->bindings_count == 1 && has_bind(*d, 0x0001) && !has_bind(*d, 0x0500), "PIR1-ZB: binds genPowerCfg only");
    check(d->reports_count == 2 && has_report(*d, 0x0001, 0x0021, 0x20, 3600, 65000, 0) && has_report(*d, 0x0001, 0x0020, 0x20, 3600, 65000, 0),
          "PIR1-ZB: batteryPercentageRemaining and batteryVoltage report {3600, 65000, 0}");
    bool optional = d->reports_count == 2;
    for (std::size_t i = 0; i < d->reports_count; ++i) optional = optional && (d->reports[i].flags & kReportFlagOptional);
    check(optional, "PIR1-ZB: a refused report does not abort configure (z2m try/catch)");
    check(reads(*d, 0x0001, {0x0021}) && reads(*d, 0x0001, {0x0020}), "PIR1-ZB: reads both battery attributes back");
    RuntimeContext& ctx = fresh_ctx();
    ctx.configure_bind = cfg_bind; ctx.configure_report = cfg_report; ctx.configure_read = cfg_read;
    ctx.configure_sleep = cfg_sleep; ctx.configure_cmd = nullptr; ctx.configure_write = nullptr;
    g_cfg.clear();
    check(run_configure(*d, ctx), "PIR1-ZB: configure succeeds");
    int bind = -1, rep = -1, rd = -1;
    for (std::size_t i = 0; i < g_cfg.size(); ++i) {
        if (g_cfg[i].kind == 'b' && bind < 0) bind = int(i);
        if (g_cfg[i].kind == 'r' && rep < 0) rep = int(i);
        if (g_cfg[i].kind == 'R' && g_cfg[i].cl == 0x0001 && rd < 0) rd = int(i);
    }
    check(bind == 0 && rep > bind && rd > rep, "PIR1-ZB: bind, then Configure Reporting, then the reads");
}

void pir_matching() {
    // z2m: fingerprint {WHD02, _TZ3000_hktqahrq} + zigbeeModel TS0202; a bare WHD02 is not the PIR.
    const PreparedDefinition* a = resolve_mb("WHD02", "_TZ3000_hktqahrq");
    check(a && std::strcmp(a->model, "TS0202") == 0, "WHD02 / _TZ3000_hktqahrq resolves to TS0202");
    const PreparedDefinition* b = resolve_mb("WHD02", "_TZ3000_unknown1");
    check(!b || std::strcmp(b->model, "TS0202") != 0, "WHD02 from any other manufacturer is not the TS0202 PIR");
    // The wall-switch module of the same manufacturer still resolves to WHD02 (TS0001 pair).
    const PreparedDefinition* w = resolve_mb("TS0001", "_TZ3000_hktqahrq");
    check(w && std::strcmp(w->model, "WHD02") == 0, "TS0001 / _TZ3000_hktqahrq is still the WHD02 switch module");
    // z2m's TS0202 white labels: 11, without ZP01 (its own definition).
    const PreparedDefinition* d = resolve_mb("TS0202", "_TZ3040_wqmtjsyk");
    if (!d) { check(false, "PIR white labels: def"); return; }
    bool zp01 = false, pir = false;
    for (std::size_t i = 0; i < d->white_labels_count; ++i) {
        zp01 = zp01 || std::strcmp(d->white_labels[i].model, "ZP01") == 0;
        pir = pir || (std::strcmp(d->white_labels[i].vendor, "MiBoxer") == 0 && std::strcmp(d->white_labels[i].model, "PIR1-ZB") == 0);
    }
    check(d->white_labels_count == 11 && !zp01 && pir, "TS0202: 11 white labels (oracle), MiBoxer PIR1-ZB, no ZP01");
}

// exposes(device): z2m drops tamper for _TZ3000_nss8amz9 (Nedis ZBSM10WT) and _TZ3000_bsvqrxru (which TS0202_1 matches first).
void pir_tamper() {
    const PreparedDefinition* nedis = resolve_mb("TS0202", "_TZ3000_nss8amz9");
    const PreparedDefinition* pir = resolve_mb("TS0202", "_TZ3040_wqmtjsyk");
    if (!nedis || !pir) { check(false, "PIR tamper: defs"); return; }
    check(std::strcmp(nedis->model, "TS0202") == 0 && nedis != pir, "Nedis ZBSM10WT (_TZ3000_nss8amz9) is its own TS0202 registration");
    check(!find_expose(*nedis, "tamper") && find_expose(*nedis, "occupancy") && find_expose(*nedis, "battery_low") &&
              find_expose(*nedis, "battery") && find_expose(*nedis, "voltage"),
          "Nedis ZBSM10WT: occupancy, battery_low, battery, voltage and no tamper");
    check(find_expose(*pir, "tamper") && pir->exposes_count == 5, "TS0202: occupancy, battery_low, battery, voltage, tamper");
    // Same decode, same configure as the generic one.
    RuntimeContext& ctx = fresh_ctx();
    const DispatchResult r = dispatch(*nedis, 0x0500, {0x18, 0x01, 0x0A, 0x02, 0x00, 0x19, 0x01, 0x00}, ctx);
    check(b_is(r, "occupancy", true), "Nedis ZBSM10WT decodes the zoneStatus report");
    check(nedis->bindings_count == 1 && has_bind(*nedis, 0x0001) && nedis->reports_count == 2, "Nedis ZBSM10WT: same configure as the TS0202");
    // The unit TS0202_1 claims (z2m lists it there first) stays on TS0202_1.
    const PreparedDefinition* hw = resolve_mb("TS0202", "_TZ3000_bsvqrxru");
    check(hw && std::strcmp(hw->model, "TS0202_1") == 0, "_TZ3000_bsvqrxru stays on TS0202_1");
}

// ── FUT089Z (miboxer.ts:121 miboxerFut089zControls; fromZigbee.ts:1588 / :1664 / the level converter) ──
Bytes cmd(std::uint8_t fc, std::uint8_t tsn, std::uint8_t id, std::initializer_list<std::uint8_t> body) {
    Bytes b{fc, tsn, id};
    b.insert(b.end(), body.begin(), body.end());
    return b;
}
// A frame addressed to `group` (0 = unicast): InboundApsFrame.group_id.
DispatchResult dispatch_group(const PreparedDefinition& d, std::uint16_t cluster, const Bytes& frame, std::uint16_t group,
                              RuntimeContext& ctx) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.linkquality = 0xC8; raw.group_id = group;
    raw.data = std::span<const std::uint8_t>(frame.data(), frame.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "decode_frame"); return {}; }
    return dispatch_from_zigbee(msg, {}, d, raw, ctx);
}
bool u_is(const DispatchResult& r, const char* key, std::uint64_t want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Uint && v->u == want;
}

void rem_exposes() {
    const PreparedDefinition* d = resolve_mb("TS1002", "_TZ3000_xwh1e22x");
    if (!d) { check(false, "FUT089Z: def"); return; }
    check(std::strcmp(d->model, "FUT089Z") == 0 && d->vendor && std::strcmp(d->vendor, "MiBoxer") == 0, "FUT089Z resolves, vendor MiBoxer");
    const PreparedDefinition* l = resolve_mb("TS1002", "_TZ3000_zwszqdpy");
    check(l == d, "Ledron YK-16 (_TZ3000_zwszqdpy) is the same definition");
    // z2m exposes battery, voltage, action; the numerics hue / saturation / color_temperature exist there only behind the
    // expose_values option (an option the hub has no store for), and their keys are action_*.
    check(find_expose(*d, "battery") && find_expose(*d, "voltage") && find_expose(*d, "action"), "FUT089Z: battery, voltage, action");
    check(!find_expose(*d, "color_temperature") && !find_expose(*d, "hue") && !find_expose(*d, "saturation"),
          "FUT089Z: no option-gated color_temperature / hue / saturation exposes");
}

void rem_actions() {
    const PreparedDefinition* d = resolve_mb("TS1002", "_TZ3000_xwh1e22x");
    if (!d) { check(false, "FUT089Z actions: def"); return; }
    RuntimeContext& ctx = fresh_ctx();
    DispatchResult r;
    // moveToColorTemp (lightingColorCtrl 0x0A): colortemp u16 370, transtime u16 10; to group 103. z2m: action
    // color_temperature_move, action_color_temperature 370, action_transition_time 10 (raw, no / 10), action_group 103.
    r = dispatch_group(*d, 0x0300, cmd(0x11, 0x21, 0x0A, {0x72, 0x01, 0x0A, 0x00}), 103, ctx);
    check(s_is(r, "action", "color_temperature_move") && u_is(r, "action_color_temperature", 370) &&
              u_is(r, "action_transition_time", 10) && u_is(r, "action_group", 103), "FUT089Z: move_to_color_temp -> action_color_temperature 370, transition 10 (raw)");
    check(!has(r, "color_temperature"), "FUT089Z: move_to_color_temp publishes no `color_temperature`");
    check(u_is(r, "zone", 3), "FUT089Z: the hub's zone = group - 100 stays");
    // moveToHueAndSaturation (0x06): hue 127, saturation 254, transtime 7; group 101.
    r = dispatch_group(*d, 0x0300, cmd(0x11, 0x22, 0x06, {0x7F, 0xFE, 0x07, 0x00}), 101, ctx);
    check(s_is(r, "action", "move_to_hue_and_saturation") && u_is(r, "action_hue", 127) && u_is(r, "action_saturation", 254) &&
              u_is(r, "action_transition_time", 7) && u_is(r, "action_group", 101), "FUT089Z: move_to_hue_and_saturation -> action_hue / action_saturation / transition 7 (raw)");
    check(!has(r, "hue") && !has(r, "saturation"), "FUT089Z: move_to_hue_and_saturation publishes no `hue` / `saturation`");
    // on / off / moveToLevel (transtime / 10) keep working when sent to a group.
    r = dispatch_group(*d, 0x0006, cmd(0x11, 0x23, 0x01, {}), 105, ctx);
    check(s_is(r, "action", "on") && u_is(r, "action_group", 105) && u_is(r, "zone", 5), "FUT089Z: on to group 105");
    r = dispatch_group(*d, 0x0006, cmd(0x11, 0x24, 0x00, {}), 105, ctx);
    check(s_is(r, "action", "off") && u_is(r, "action_group", 105), "FUT089Z: off to group 105");
    r = dispatch_group(*d, 0x0008, cmd(0x11, 0x25, 0x00, {100, 0x14, 0x00}), 102, ctx);
    check(s_is(r, "action", "brightness_move_to_level") && u_is(r, "action_level", 100) && approx(f_of(r, "action_transition_time"), 2.0) &&
              u_is(r, "action_group", 102), "FUT089Z: move_to_level to group 102 -> action_level 100, transition 2 (/ 10)");
    r = dispatch_group(*d, 0x0008, cmd(0x11, 0x26, 0x04, {200, 0x00, 0x00}), 102, ctx);
    check(s_is(r, "action", "brightness_move_to_level") && u_is(r, "action_level", 200), "FUT089Z: move_to_level_with_on_off to a group");
    // miboxer.ts:58-81: a command without a group id (unicast) gives nothing.
    r = dispatch_group(*d, 0x0006, cmd(0x11, 0x27, 0x01, {}), 0, ctx);
    check(!has(r, "action"), "FUT089Z: unicast on gives no action");
    r = dispatch_group(*d, 0x0006, cmd(0x11, 0x28, 0x00, {}), 0, ctx);
    check(!has(r, "action"), "FUT089Z: unicast off gives no action");
    r = dispatch_group(*d, 0x0008, cmd(0x11, 0x29, 0x00, {100, 0x14, 0x00}), 0, ctx);
    check(!has(r, "action") && !has(r, "action_level"), "FUT089Z: unicast move_to_level gives no action");
    r = dispatch_group(*d, 0x0008, cmd(0x11, 0x2A, 0x04, {100, 0x14, 0x00}), 0, ctx);
    check(!has(r, "action"), "FUT089Z: unicast move_to_level_with_on_off gives no action");
    r = dispatch_group(*d, 0x0300, cmd(0x11, 0x2B, 0x0A, {0x72, 0x01, 0x0A, 0x00}), 0, ctx);
    check(!has(r, "action") && !has(r, "action_color_temperature"), "FUT089Z: unicast move_to_color_temp gives no action");
    r = dispatch_group(*d, 0x0300, cmd(0x11, 0x2C, 0x06, {0x7F, 0xFE, 0x07, 0x00}), 0, ctx);
    check(!has(r, "action") && !has(r, "action_hue"), "FUT089Z: unicast move_to_hue_and_saturation gives no action");
    // Not wrapped in z2m: battery (genPowerCfg 0x0021 half percent) and the Tuya scene action (genOnOff 0xFD).
    r = dispatch_group(*d, 0x0001, report({u8(0x0021, 180)}), 0, ctx);
    check(approx(f_of(r, "battery"), 90), "FUT089Z: battery report still decodes (unicast)");
    r = dispatch_group(*d, 0x0006, cmd(0x11, 0x2D, 0xFD, {0x03}), 0, ctx);
    check(s_is(r, "action", "switch_scene") && u_is(r, "action_scene", 3), "FUT089Z: switch_scene still decodes (unicast)");
}

// The generic converters themselves (every other definition that lists them): z2m's keys, from a bare definition.
void rem_generic_converters() {
    const FzConverter* const fz[] = {&generic::kFzCommandMoveToColorTemp, &generic::kFzCommandMoveToHueAndSaturation};
    PreparedDefinition d{};
    d.model = "generic-remote"; d.from_zigbee = fz; d.from_zigbee_count = 2;
    RuntimeContext& ctx = fresh_ctx();
    DispatchResult r = dispatch(d, 0x0300, cmd(0x11, 0x31, 0x0A, {0x72, 0x01, 0x0A, 0x00}), ctx);
    check(s_is(r, "action", "color_temperature_move") && u_is(r, "action_color_temperature", 370) && u_is(r, "action_transition_time", 10) &&
              !has(r, "color_temperature"), "generic move_to_color_temp -> action_color_temperature + action_transition_time (fromZigbee.ts:1664)");
    r = dispatch(d, 0x0300, cmd(0x11, 0x32, 0x06, {0x7F, 0xFE, 0x07, 0x00}), ctx);
    check(s_is(r, "action", "move_to_hue_and_saturation") && u_is(r, "action_hue", 127) && u_is(r, "action_saturation", 254) &&
              u_is(r, "action_transition_time", 7) && !has(r, "hue") && !has(r, "saturation"),
          "generic move_to_hue_and_saturation -> action_hue / action_saturation / action_transition_time (fromZigbee.ts:1588)");
}

void rem_configure() {
    const PreparedDefinition* d = resolve_mb("TS1002", "_TZ3000_xwh1e22x");
    if (!d) { check(false, "FUT089Z configure: def"); return; }
    // z2m binds nothing (configure = magic packet, miboxerSetZones, tuyaSetup; miboxer.ts:267-287) and gets the battery
    // without a bind: no bind at all, not even genPowerCfg (a bind to a sleepy remote at configure buys nothing).
    check(d->bindings_count == 0 && !has_bind(*d, 0x0001) && !has_bind(*d, 0x0006) && !has_bind(*d, 0x0008) && !has_bind(*d, 0x0300),
          "FUT089Z: no binds at all (a remote that also unicasts would double-fire)");
    // The sequence itself is unchanged: magic packet read, genGroups 0xF0 miboxerSetZones, genBasic 0xF0 tuyaSetup.
    unsigned cmds = 0;
    for (std::size_t i = 0; i < d->config_steps_count; ++i)
        if (d->config_steps[i].op == ConfigStepOp::Cmd) ++cmds;
    check(cmds == 2 && reads(*d, 0x0000, {0x0004, 0x0000, 0x0001, 0x0005, 0x0007, 0xFFFE}), "FUT089Z: magic packet, setZones, tuyaSetup unchanged");
}


// ── tzLocal.TS0505B_1_transitionFixesOnOffBrightness (tuya.ts:1514) ──
// The bulb treats transition 0 as 1 s. For state / brightness / brightness_percent with a transition of 0 or none:
// state OFF (message.state a string "off") erases the transition (a plain Off); anything else goes out as if the
// message had transition 0.1 (transtime 1). A transition the sender gave (> 0) is untouched; the colour converters are
// not wrapped. Only the state read after the fade (setTimeout 100 ms + the fade) is not ported (the hub cannot).
void cl_transition_fix() {
    const PreparedDefinition* base = resolve_mb("TS0505B", "_TZ3210_klv2wul0");
    const PreparedDefinition* twin = resolve_mb("TS0505B", "_TZB210_uoiqhjqe");
    if (!base || !twin) { check(false, "transition fix: defs"); return; }
    // moveToLevelWithOnOff (0x04) / moveToLevel (0x00): {level, transtime u16 LE, optionsMask 0, optionsOverride 0}.
    auto level_frame = [](const Enc& e, std::uint8_t cmd, std::uint8_t level, std::uint16_t tt) {
        return e.ok && e.cluster == 0x0008 && e.frame.size() == 8 && e.frame[2] == cmd && e.frame[3] == level &&
               e.frame[4] == (tt & 0xFF) && e.frame[5] == (tt >> 8) && e.frame[6] == 0x00 && e.frame[7] == 0x00;
    };
    auto plain = [](const Enc& e, std::uint8_t cmd) {
        return e.ok && e.cluster == 0x0006 && e.frame.size() == 3 && e.frame[2] == cmd;
    };
    // brightness without a transition, and with an explicit 0: transtime 1 (not the 1 s fade of transtime 0).
    kept_state("ON");
    for (std::uint16_t given : {kTransitionUnset, std::uint16_t{0}}) {
        char what[160];
        RuntimeContext& c1 = fresh_ctx();
        c1.transition_ds = given;
        std::snprintf(what, sizeof what, "TS0505B_1: brightness 100, transition %s -> moveToLevelWithOnOff, transtime 1",
                      given == kTransitionUnset ? "none" : "0");
        check(level_frame(encode(*base, "brightness", num_u(100), c1), 0x04, 100, 1), what);
        RuntimeContext& c2 = fresh_ctx();
        c2.transition_ds = given;
        std::snprintf(what, sizeof what, "TS0505B_1 twin: brightness 100, transition %s -> moveToLevel, transtime 1",
                      given == kTransitionUnset ? "none" : "0");
        check(level_frame(encode(*twin, "brightness", num_u(100), c2), 0x00, 100, 1), what);
    }
    // A transition the sender gave is the sender's: 2 s = transtime 20.
    RuntimeContext& c3 = fresh_ctx();
    c3.transition_ds = 20;
    check(level_frame(encode(*base, "brightness", num_u(100), c3), 0x04, 100, 20), "TS0505B_1: brightness 100 with transition 2 s -> transtime 20");
    // state OFF while on, with no transition or an explicit 0: z2m erases the transition, a plain Off (an explicit 0 would
    // otherwise be a moveToLevelWithOnOff 0 fade).
    for (std::uint16_t given : {kTransitionUnset, std::uint16_t{0}}) {
        char what[160];
        for (const PreparedDefinition* d : {base, twin}) {
            RuntimeContext& c = fresh_ctx();
            c.transition_ds = given;
            std::snprintf(what, sizeof what, "TS0505B_1%s: state OFF, transition %s -> plain genOnOff Off",
                          d == twin ? " twin" : "", given == kTransitionUnset ? "none" : "0");
            check(plain(encode(*d, "state", str("OFF"), c), 0x00), what);
        }
    }
    // state OFF with brightness in the same message: z2m replaces the message by {state: OFF}: still one plain Off.
    {
        RuntimeContext& c = fresh_ctx();
        const KeyValue msg[] = {{"state", str("OFF")}, {"brightness", num_u(100)}};
        c.tz_message = msg; c.tz_message_count = 2; c.transition_ds = 0;
        check(plain(encode(*base, "state", str("OFF"), c), 0x00), "TS0505B_1: state OFF + brightness, transition 0 -> plain Off");
        RuntimeContext& c2 = fresh_ctx();
        c2.tz_message = msg; c2.tz_message_count = 2; c2.transition_ds = kTransitionUnset;
        check(plain(encode(*base, "brightness", num_u(100), c2), 0x00), "TS0505B_1: brightness keyed call of that message -> the same plain Off");
    }
    // OFF with a transition the sender gave: the fade to 0 (moveToLevelWithOnOff 0, transtime 30).
    {
        RuntimeContext& c = fresh_ctx();
        c.transition_ds = 30;
        check(level_frame(encode(*base, "state", str("OFF"), c), 0x04, 0, 30), "TS0505B_1: state OFF with transition 3 s -> fade to 0, transtime 30");
    }
    // state ON while off, no transition: as a transition of 0.1 s (z2m: message {state: ON, transition: 0.1}):
    // moveToLevelWithOnOff to the previous level (254 when none is known), transtime 1.
    kept_state("OFF");
    {
        RuntimeContext& c = fresh_ctx();
        check(level_frame(encode(*base, "state", str("ON"), c), 0x04, 254, 1), "TS0505B_1: state ON, no transition -> moveToLevelWithOnOff 254, transtime 1");
    }
    // state ON + brightness in one message stays one frame: moveToLevelWithOnOff 100, transtime 1.
    {
        RuntimeContext& c = fresh_ctx();
        const KeyValue msg[] = {{"state", str("ON")}, {"brightness", num_u(100)}};
        c.tz_message = msg; c.tz_message_count = 2;
        check(level_frame(encode(*base, "state", str("ON"), c), 0x04, 100, 1), "TS0505B_1: state ON + brightness 100 -> one moveToLevelWithOnOff 100, transtime 1");
    }
    kept_state(nullptr);
    // The colour converters are not wrapped in z2m: colour temperature keeps transtime 0 (moveToColorTemp: ct u16,
    // transtime u16, options).
    {
        RuntimeContext& c = fresh_ctx();
        const Enc e = encode(*base, "color_temp", num_u(300), c);
        check(e.ok && e.cluster == 0x0300 && e.frame.size() == 9 && e.frame[2] == 0x0A && e.frame[3] == 0x2C && e.frame[4] == 0x01 &&
                  e.frame[5] == 0x00 && e.frame[6] == 0x00, "TS0505B_1: color_temp keeps transtime 0");
    }
    // The wrapper is not a converter of its own: it never claims a key or leaves a frame behind.
    {
        RuntimeContext& c = fresh_ctx();
        const Enc e = encode(*base, "effect", str("blink"), c);
        check(e.ok && e.cluster == 0x0003 && e.frame.size() == 5, "TS0505B_1: effect still reaches its converter");
    }
}

// ═══════════════════════════════════════════════════════════════════════
// Task 4: SONOFF correctness bugs: buttons (SNZB-01 family), IAS sensors, occupancy, matching, S61 energy, SWV remove
// ═══════════════════════════════════════════════════════════════════════
// A frame from endpoint `ep` (the 4-way button names its key after it).
DispatchResult dispatch_ep(const PreparedDefinition& d, std::uint16_t cluster, std::uint8_t ep, const Bytes& frame,
                           RuntimeContext& ctx) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
    raw.data = std::span<const std::uint8_t>(frame.data(), frame.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "decode_frame"); return {}; }
    return dispatch_from_zigbee(msg, {}, d, raw, ctx);
}
// A Read step of `cl` for attribute `id` carrying manufacturer code `manu`.
bool reads_manu(const PreparedDefinition& d, std::uint16_t cl, std::uint16_t id, std::uint16_t manu) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || s.cluster_id != cl || s.manu_code != manu) continue;
        for (std::size_t k = 0; k + 1 < s.payload_len; k += 2)
            if ((s.payload[k] | (s.payload[k + 1] << 8)) == id) return true;
    }
    return false;
}
// ssIasZone zone status change notification (command 0x00, server to client) and a zoneStatus attribute report.
Bytes ias_cmd(std::uint16_t status) { return {0x09, 0x42, 0x00, std::uint8_t(status), std::uint8_t(status >> 8), 0x00, 0x00, 0x00, 0x00}; }
Bytes ias_rep(std::uint16_t status) { return {0x18, 0x43, 0x0A, 0x02, 0x00, 0x19, std::uint8_t(status), std::uint8_t(status >> 8)}; }
Bytes ias_rsp(std::uint16_t status) { return {0x18, 0x44, 0x01, 0x02, 0x00, 0x00, 0x19, std::uint8_t(status), std::uint8_t(status >> 8)}; }
bool all_enum(const Expose* e, std::initializer_list<const char*> values) {
    if (!e || e->type != ExposeType::Enum || e->enum_count != values.size()) return false;
    std::size_t i = 0;
    for (const char* v : values) if (std::strcmp(e->enum_values[i++], v) != 0) return false;
    return true;
}
bool expose_is(const PreparedDefinition& d, const char* name, Access a) {
    const Expose* e = find_expose(d, name);
    return e && e->access == a;
}
bool no_report(const PreparedDefinition& d, std::uint16_t cl, std::uint16_t at) {
    for (std::size_t i = 0; i < d.reports_count; ++i)
        if (d.reports[i].cluster_id == cl && d.reports[i].attr_id == at) return false;
    return true;
}

// ── fz.ewelink_action (fromZigbee.ts:1974) and the ewelinkAction / ewelinkBattery configure (lib/ewelink.ts:660-690) ──
void t4_ewelink_action() {
    for (const char* zm : {"SNZB-01", "SNZB-01P"}) {
        const PreparedDefinition* d = resolve(zm);
        char what[140];
        std::snprintf(what, sizeof what, "%s resolves", zm);
        check(d && std::strcmp(d->model, zm) == 0, what);
        if (!d) continue;
        RuntimeContext& ctx = fresh_ctx();
        // commandToggle (0x02) -> single, commandOn (0x01) -> double, commandOff (0x00) -> long.
        struct Row { std::uint8_t id; const char* action; };
        for (const Row& r : {Row{0x02, "single"}, Row{0x01, "double"}, Row{0x00, "long"}}) {
            std::snprintf(what, sizeof what, "%s: genOnOff command 0x%02X -> %s", zm, r.id, r.action);
            check(s_is(dispatch(*d, kOnOff, cmd(0x01, 0x11, r.id, {}), ctx), "action", r.action), what);
        }
        std::snprintf(what, sizeof what, "%s: another genOnOff command gives no action", zm);
        check(!has(dispatch(*d, kOnOff, cmd(0x01, 0x12, 0x40, {}), ctx), "action"), what);
        std::snprintf(what, sizeof what, "%s: action single / double / long, battery, voltage", zm);
        check(all_enum(find_expose(*d, "action"), {"single", "double", "long"}) && expose_is(*d, "action", Access::State) &&
                  expose_is(*d, "battery", Access::State) && expose_is(*d, "voltage", Access::State), what);
        // ewelinkAction binds genOnOff (output), the battery extend genPowerCfg.
        std::snprintf(what, sizeof what, "%s binds genOnOff and genPowerCfg", zm);
        check(has_bind(*d, 0x0006) && has_bind(*d, 0x0001), what);
        // The battery reads (setupConfigureForReporting access STATE_GET).
        std::snprintf(what, sizeof what, "%s reads batteryPercentageRemaining and batteryVoltage at configure", zm);
        check(reads(*d, 0x0001, {0x0021}) && reads(*d, 0x0001, {0x0020}), what);
    }
    // SNZB-01: ewelinkBattery {3600, 7200, 2} / {3600, 7200, 100}.
    const PreparedDefinition* b = resolve("WB01");
    check(b && std::strcmp(b->model, "SNZB-01") == 0 && has_report(*b, 0x0001, 0x0021, 0x20, 3600, 7200, 2) &&
              has_report(*b, 0x0001, 0x0020, 0x20, 3600, 7200, 100), "SNZB-01 reports battery {3600, 7200, 2} and voltage {3600, 7200, 100}");
    // SNZB-01P: m.battery with percentage {3600, 7200, 0} and voltage {3600, 7200, 0}.
    const PreparedDefinition* p = resolve("SNZB-01P");
    check(p && has_report(*p, 0x0001, 0x0021, 0x20, 3600, 7200, 0) && has_report(*p, 0x0001, 0x0020, 0x20, 3600, 7200, 0),
          "SNZB-01P reports battery and voltage {3600, 7200, 0}");
    // The battery decoder stays (half percent, mV).
    if (p) {
        RuntimeContext& ctx = fresh_ctx();
        DispatchResult r = dispatch(*p, 0x0001, report({u8(0x0021, 180), u8(0x0020, 30)}), ctx);
        check(approx(f_of(r, "battery"), 90) && approx(f_of(r, "voltage"), 3000), "SNZB-01P battery 90 %, voltage 3000 mV");
    }
}

// ── SNZB-01-KF: fz.command_status_change_notification_action (fromZigbee.ts:1982) ──
void t4_kf() {
    const PreparedDefinition* d = resolve("KF01");
    check(d && std::strcmp(d->model, "SNZB-01-KF") == 0, "KF01 resolves to SNZB-01-KF");
    if (!d) return;
    RuntimeContext& ctx = fresh_ctx();
    check(all_enum(find_expose(*d, "action"), {"off", "single"}) && expose_is(*d, "action", Access::State) &&
              expose_is(*d, "battery", Access::State) && expose_is(*d, "voltage", Access::State) && !find_expose(*d, "state"),
          "SNZB-01-KF: action off / single, battery, voltage, no switch state");
    // The whole zonestatus value through {0 off, 1 single, 2 double, 3 hold}, as the converter does.
    struct Row { std::uint16_t status; const char* action; };
    for (const Row& r : {Row{0, "off"}, Row{1, "single"}, Row{2, "double"}, Row{3, "hold"}}) {
        char what[100];
        std::snprintf(what, sizeof what, "SNZB-01-KF: zonestatus %u -> %s", unsigned(r.status), r.action);
        check(s_is(dispatch(*d, 0x0500, ias_cmd(r.status), ctx), "action", r.action), what);
    }
    check(!has(dispatch(*d, 0x0500, ias_cmd(4), ctx), "action"), "SNZB-01-KF: an unknown zonestatus gives no action");
    check(!has(dispatch(*d, 0x0500, ias_cmd(1), ctx), "state"), "SNZB-01-KF: the IAS frame publishes no switch state");
    check(!has(dispatch(*d, kOnOff, cmd(0x01, 0x21, 0x01, {}), ctx), "state") &&
              !has(dispatch(*d, kOnOff, cmd(0x01, 0x22, 0x01, {}), ctx), "action"), "SNZB-01-KF: genOnOff gives neither state nor action");
    check(!encode(*d, "state", str("ON"), ctx).ok, "SNZB-01-KF: no on/off writer (z2m toZigbee is empty)");
    // z2m binds ssIasZone (and genPowerCfg for the battery), not genOnOff.
    check(has_bind(*d, 0x0500) && has_bind(*d, 0x0001) && !has_bind(*d, 0x0006), "SNZB-01-KF binds ssIasZone and genPowerCfg only");
    check(has_report(*d, 0x0001, 0x0021, 0x20, 3600, 7200, 2) && has_report(*d, 0x0001, 0x0020, 0x20, 3600, 7200, 100) &&
              reads(*d, 0x0001, {0x0021}) && reads(*d, 0x0001, {0x0020}), "SNZB-01-KF ewelinkBattery reports and reads stay");
}

// ── SNZB-01M: fzLocal.key_action_event on 0xFC12 (sonoff.ts:1592) ──
void t4_01m() {
    const PreparedDefinition* d = resolve("SNZB-01M");
    check(d && std::strcmp(d->model, "SNZB-01M") == 0, "SNZB-01M resolves");
    if (!d) return;
    RuntimeContext& ctx = fresh_ctx();
    const char* const kAll[] = {
        "single_button_1", "double_button_1", "long_button_1", "triple_button_1",
        "single_button_2", "double_button_2", "long_button_2", "triple_button_2",
        "single_button_3", "double_button_3", "long_button_3", "triple_button_3",
        "single_button_4", "double_button_4", "long_button_4", "triple_button_4"};
    const Expose* a = find_expose(*d, "action");
    bool same = a && a->type == ExposeType::Enum && a->enum_count == std::size(kAll);
    for (std::size_t i = 0; same && i < std::size(kAll); ++i) same = std::strcmp(a->enum_values[i], kAll[i]) == 0;
    check(same && a->access == Access::State, "SNZB-01M: action with z2m's 16 values");
    check(expose_is(*d, "battery", Access::State) && !find_expose(*d, "voltage") && !find_expose(*d, "state"),
          "SNZB-01M: battery only (no voltage, no switch state)");
    // keyActionEvent (0xFC12 attribute 0x0000, UINT8): 1 single, 2 double, 3 long, 4 triple, named after the source endpoint.
    const char* const kEvents[] = {"single", "double", "long", "triple"};
    for (std::uint8_t ep = 1; ep <= 4; ++ep)
        for (std::uint8_t v = 1; v <= 4; ++v) {
            char want[40], what[80];
            std::snprintf(want, sizeof want, "%s_button_%u", kEvents[v - 1], unsigned(ep));
            std::snprintf(what, sizeof what, "SNZB-01M: endpoint %u event %u -> %s", unsigned(ep), unsigned(v), want);
            check(s_is(dispatch_ep(*d, 0xFC12, ep, report({u8(0x0000, v)}), ctx), "action", want), what);
        }
    check(s_is(dispatch_ep(*d, 0xFC12, 2, read_response({u8(0x0000, 3)}), ctx), "action", "long_button_2"),
          "SNZB-01M: a read response decodes too");
    check(!has(dispatch_ep(*d, 0xFC12, 1, report({u8(0x0000, 0)}), ctx), "action") &&
              !has(dispatch_ep(*d, 0xFC12, 1, report({u8(0x0000, 5)}), ctx), "action"),
          "SNZB-01M: an unknown event gives no action (getFromLookup throws)");
    check(!has(dispatch_ep(*d, kOnOff, 1, cmd(0x01, 0x31, 0x02, {}), ctx), "action") &&
              !has(dispatch_ep(*d, kOnOff, 1, cmd(0x01, 0x32, 0x02, {}), ctx), "state"), "SNZB-01M: genOnOff is not a button here");
    check(!encode(*d, "state", str("ON"), ctx).ok, "SNZB-01M: no on/off writer");
    // m.battery({percentage: true, percentageReporting: true}): {1_HOUR, MAX, 10} and the read; binds genPowerCfg only.
    check(has_report(*d, 0x0001, 0x0021, 0x20, 3600, 65000, 10) && no_report(*d, 0x0001, 0x0020) && reads(*d, 0x0001, {0x0021}),
          "SNZB-01M reports battery {3600, 65000, 10} and reads it");
    check(has_bind(*d, 0x0001) && !has_bind(*d, 0x0006), "SNZB-01M binds genPowerCfg, not genOnOff");
    check(approx(f_of(dispatch(*d, 0x0001, report({u8(0x0021, 150)}), ctx), "battery"), 75), "SNZB-01M battery 75 %");
}

// ── m.iasZoneAlarm({zoneType, zoneAttributes: [alarm_1, battery_low]}) (modernExtend.ts:1819) ──
struct IasUnit { const char* zm; const char* model; const char* key; bool invert; bool eweTamper; };
constexpr IasUnit kIas[] = {
    {"SNZB-04", "SNZB-04", "contact", true, false},
    {"SNZB-04P", "SNZB-04P", "contact", true, true},
    {"SNZB-04PR2", "SNZB-04PR2", "contact", true, true},
    {"SNZB-03", "SNZB-03", "occupancy", false, false},
    {"SNZB-05P", "SNZB-05P", "water_leak", false, false},
};
void t4_ias() {
    for (const IasUnit& u : kIas) {
        const PreparedDefinition* d = resolve(u.zm);
        char what[160];
        std::snprintf(what, sizeof what, "%s resolves", u.model);
        check(d && std::strcmp(d->model, u.model) == 0, what);
        if (!d) continue;
        std::snprintf(what, sizeof what, "%s exposes %s, battery_low, battery; no `alarm`", u.model, u.key);
        check(expose_is(*d, u.key, Access::State) && expose_is(*d, "battery_low", Access::State) &&
                  expose_is(*d, "battery", Access::State) && !find_expose(*d, "alarm"), what);
        if (std::strcmp(u.model, "SNZB-05P") != 0) {   // z2m's SNZB-05P is m.battery(): percentage only (voltage is Task 7)
            std::snprintf(what, sizeof what, "%s exposes voltage", u.model);
            check(expose_is(*d, "voltage", Access::State), what);
        }
        std::snprintf(what, sizeof what, "%s: tamper is exposed %s", u.model, u.eweTamper ? "(0xFC11)" : "not at all (z2m has no zone tamper)");
        check(u.eweTamper ? expose_is(*d, "tamper", Access::State) : !find_expose(*d, "tamper"), what);
        RuntimeContext& ctx = fresh_ctx();
        // bit 0 = alarm_1 (contact is inverted: bit 0 set = open = contact false), bit 2 tamper (never published), bit 3 battery_low.
        struct Row { std::uint16_t status; bool alarm; bool low; };
        for (const Row& r : {Row{0x0000, false, false}, Row{0x0001, true, false}, Row{0x0008, false, true}, Row{0x0005, true, false},
                             Row{0x000D, true, true}}) {
            const bool want = u.invert ? !r.alarm : r.alarm;
            for (int path = 0; path < 3; ++path) {
                const Bytes f = path == 0 ? ias_cmd(r.status) : path == 1 ? ias_rep(r.status) : ias_rsp(r.status);
                const DispatchResult res = dispatch(*d, 0x0500, f, ctx);
                std::snprintf(what, sizeof what, "%s: zone status 0x%04X via %s -> %s %s, battery_low %s, no alarm / zone tamper", u.model,
                              unsigned(r.status), path == 0 ? "status change" : path == 1 ? "report" : "read response", u.key,
                              want ? "true" : "false", r.low ? "true" : "false");
                check(b_is(res, u.key, want) && b_is(res, "battery_low", r.low) && !has(res, "alarm") && !has(res, "tamper") &&
                          !has(res, "alarm_1"), what);
            }
        }
        // Review focus 1: frames z2m's stack never hands to the converter.
        const Bytes defaults[] = {{0x18, 0x50, 0x0B, 0x00, 0x00}, {0x18, 0x51, 0x04, 0x00}, {0x18, 0x52, 0x07, 0x00}};
        for (const Bytes& f : defaults) {
            const DispatchResult res = dispatch(*d, 0x0500, f, ctx);
            std::snprintf(what, sizeof what, "%s: a Default / Write / Configure Reporting Response gives no state", u.model);
            check(!has(res, u.key) && !has(res, "battery_low") && !has(res, "tamper"), what);
        }
        std::snprintf(what, sizeof what, "%s: a failed zoneStatus read and another zone attribute give no state", u.model);
        check(!has(dispatch(*d, 0x0500, {0x18, 0x53, 0x01, 0x02, 0x00, 0x86}, ctx), u.key) &&
                  !has(dispatch(*d, 0x0500, {0x18, 0x54, 0x0A, 0x01, 0x00, 0x31, 0x0D, 0x00}, ctx), u.key), what);
    }
}

// ── eWeLink tamper: 0xFC11 attribute 0x2000 UINT8 (m.binary valueOn [true, 1]), manufacturer code 0x1286 ──
void t4_tamper() {
    for (const char* zm : {"SNZB-04P", "SNZB-04PR2"}) {
        const PreparedDefinition* d = resolve(zm);
        char what[140];
        if (!d) { check(false, "tamper: def"); continue; }
        RuntimeContext& ctx = fresh_ctx();
        std::snprintf(what, sizeof what, "%s: 0xFC11 0x2000 = 1 -> tamper true, 0 -> false", zm);
        check(b_is(dispatch(*d, kEw, report({u8(0x2000, 1)}), ctx), "tamper", true) &&
                  b_is(dispatch(*d, kEw, report({u8(0x2000, 0)}), ctx), "tamper", false), what);
        std::snprintf(what, sizeof what, "%s: any value other than 1 is false (valueOff for everything else)", zm);
        check(b_is(dispatch(*d, kEw, report({u8(0x2000, 2)}), ctx), "tamper", false), what);
        std::snprintf(what, sizeof what, "%s: a read response decodes too", zm);
        check(b_is(dispatch(*d, kEw, read_response({u8(0x2000, 1)}), ctx), "tamper", true), what);
        // The frame carrying the COOLKIT manufacturer code (FC bit 2, code 0x1286 little endian before the TSN).
        std::snprintf(what, sizeof what, "%s: a frame with manufacturer code 0x1286 decodes", zm);
        check(b_is(dispatch(*d, kEw, {0x1C, 0x86, 0x12, 0x01, 0x0A, 0x00, 0x20, 0x20, 0x01}, ctx), "tamper", true), what);
        // The IAS tamper bit is not the source: a zone status with bit 2 changes nothing.
        std::snprintf(what, sizeof what, "%s: the zone's tamper bit publishes nothing", zm);
        check(!has(dispatch(*d, 0x0500, ias_cmd(0x0004), ctx), "tamper"), what);
        std::snprintf(what, sizeof what, "%s reads 0xFC11 0x2000 with manufacturer code 0x1286 at configure", zm);
        check(reads_manu(*d, kEw, 0x2000, 0x1286), what);
    }
    // SNZB-04P: ewelinkBattery {3600, 7200, 2} / {3600, 7200, 100}; SNZB-04PR2: percentage {3600, 7200, 2}, the voltage only read.
    const PreparedDefinition* p = resolve("SNZB-04P");
    check(p && has_report(*p, 0x0001, 0x0021, 0x20, 3600, 7200, 2) && has_report(*p, 0x0001, 0x0020, 0x20, 3600, 7200, 100) &&
              reads(*p, 0x0001, {0x0021}) && reads(*p, 0x0001, {0x0020}), "SNZB-04P: ewelinkBattery reports and reads stay");
    const PreparedDefinition* r2 = resolve("SNZB-04PR2");
    check(r2 && has_report(*r2, 0x0001, 0x0021, 0x20, 3600, 7200, 2) && no_report(*r2, 0x0001, 0x0020) &&
              reads(*r2, 0x0001, {0x0021}) && reads(*r2, 0x0001, {0x0020}) && has_bind(*r2, 0x0001),
          "SNZB-04PR2: battery {3600, 7200, 2} reported, voltage only read (voltageReportingConfig false), genPowerCfg bound");
    // Configure order on the device: the tamper read follows the reports.
    if (p) {
        RuntimeContext& ctx = fresh_ctx();
        ctx.configure_bind = cfg_bind; ctx.configure_report = cfg_report; ctx.configure_read = cfg_read;
        ctx.configure_sleep = cfg_sleep;
        g_cfg.clear();
        check(run_configure(*p, ctx), "SNZB-04P: configure succeeds");
        bool tamper_read = false;
        for (const CfgOp& o : g_cfg) tamper_read = tamper_read || (o.kind == 'M' && o.cl == kEw && o.attrs == "2000 ");
        check(tamper_read, "SNZB-04P: the manufacturer-coded tamper read goes out");
    }
}

// ── SNZB-03P (sonoff.ts:10067) and MG1_5RZ (sonoff.ts:10142): msOccupancySensing ──
void t4_occupancy() {
    const PreparedDefinition* d = resolve("SNZB-03P");
    check(d && std::strcmp(d->model, "SNZB-03P") == 0, "SNZB-03P resolves");
    if (d) {
        const Expose* mt = find_expose(*d, "motion_timeout");
        check(expose_is(*d, "occupancy", Access::State) && mt && mt->access == Access::StateSet && mt->value_min == 5 &&
                  mt->value_max == 60 && !mt->unit && expose_is(*d, "battery", Access::State) && expose_is(*d, "voltage", Access::State) &&
                  all_enum(find_expose(*d, "illumination"), {"dim", "bright"}) && expose_is(*d, "illumination", Access::State) &&
                  !find_expose(*d, "state"), "SNZB-03P exposes occupancy, motion_timeout 5-60, illumination dim / bright, battery, voltage; no state");
        RuntimeContext& ctx = fresh_ctx();
        check(b_is(dispatch(*d, 0x0406, report({{0x0000, 0x18, {1}}}), ctx), "occupancy", true) &&
                  b_is(dispatch(*d, 0x0406, report({{0x0000, 0x18, {0}}}), ctx), "occupancy", false) &&
                  b_is(dispatch(*d, 0x0406, read_response({{0x0000, 0x18, {1}}}), ctx), "occupancy", true),
              "SNZB-03P: occupancy = bit 0 of msOccupancySensing 0x0000");
        check(approx(f_of(dispatch(*d, 0x0406, report({u16(0x0020, 30)}), ctx), "motion_timeout"), 30),
              "SNZB-03P: ultrasonicOToUDelay 0x0020 -> motion_timeout");
        check(s_is(dispatch(*d, kEw, report({u8(0x2001, 0)}), ctx), "illumination", "dim") &&
                  s_is(dispatch(*d, kEw, report({u8(0x2001, 1)}), ctx), "illumination", "bright") &&
                  !has(dispatch(*d, kEw, report({u8(0x2001, 2)}), ctx), "illumination"), "SNZB-03P: 0xFC11 0x2001 -> illumination dim 0 / bright 1");
        // The motion_timeout write: UINT16 on 0x0406 0x0020, 5..60.
        bytes_are(encode(*d, "motion_timeout", num_u(30), ctx), {0x10, 0x00, 0x02, 0x20, 0x00, 0x21, 30, 0}, "SNZB-03P: motion_timeout 30 writes 0x0020 UINT16");
        check(!encode(*d, "motion_timeout", num_u(4), ctx).ok && !encode(*d, "motion_timeout", num_u(61), ctx).ok,
              "SNZB-03P: motion_timeout outside 5..60 is refused");
        check(!encode(*d, "state", str("ON"), ctx).ok, "SNZB-03P: no on/off writer");
        // Configure: bind msOccupancySensing and genPowerCfg; occupancy {MIN, 1_HOUR, 0}; battery as ewelinkBattery; the reads.
        check(has_bind(*d, 0x0406) && has_bind(*d, 0x0001) && !has_bind(*d, 0x0006), "SNZB-03P binds msOccupancySensing and genPowerCfg");
        check(has_report(*d, 0x0406, 0x0000, 0x18, 0, 3600, 0) && has_report(*d, 0x0001, 0x0021, 0x20, 3600, 7200, 2) &&
                  has_report(*d, 0x0001, 0x0020, 0x20, 3600, 7200, 100), "SNZB-03P reports occupancy {0, 3600, 0} and the ewelinkBattery pair");
        check(reads(*d, 0x0406, {0x0000, 0x0020}) && reads(*d, 0x0001, {0x0021}) && reads(*d, 0x0001, {0x0020}),
              "SNZB-03P reads occupancy, motion_timeout and both battery attributes");
    }
    const PreparedDefinition* m = resolve("MG1_5RZ");
    check(m && std::strcmp(m->model, "MG1_5RZ") == 0, "MG1_5RZ resolves");
    if (m) {
        const Expose* o2u = find_expose(*m, "occupied_to_unoccupied_delay");
        const Expose* u2o = find_expose(*m, "unoccupied_to_occupied_delay");
        check(expose_is(*m, "occupancy", Access::State) && o2u && o2u->access == Access::StateSet && o2u->value_min == 60 && o2u->value_max == 65535 &&
                  u2o && u2o->access == Access::StateSet && u2o->value_min == 0 && u2o->value_max == 65535 &&
                  all_enum(find_expose(*m, "occupancy_sensitivity"), {"low", "medium", "high"}) &&
                  expose_is(*m, "occupancy_sensitivity", Access::StateSet) && !find_expose(*m, "state") && !find_expose(*m, "battery") &&
                  !find_expose(*m, "voltage"), "MG1_5RZ exposes z2m's four keys (no state, battery, voltage)");
        RuntimeContext& ctx = fresh_ctx();
        check(b_is(dispatch(*m, 0x0406, report({{0x0000, 0x18, {1}}}), ctx), "occupancy", true) &&
                  approx(f_of(dispatch(*m, 0x0406, report({u16(0x0020, 90)}), ctx), "occupied_to_unoccupied_delay"), 90) &&
                  approx(f_of(dispatch(*m, 0x0406, report({u16(0x0021, 5)}), ctx), "unoccupied_to_occupied_delay"), 5) &&
                  s_is(dispatch(*m, 0x0406, report({u8(0x0022, 1)}), ctx), "occupancy_sensitivity", "low") &&
                  s_is(dispatch(*m, 0x0406, report({u8(0x0022, 2)}), ctx), "occupancy_sensitivity", "medium") &&
                  s_is(dispatch(*m, 0x0406, read_response({u8(0x0022, 3)}), ctx), "occupancy_sensitivity", "high") &&
                  !has(dispatch(*m, 0x0406, report({u8(0x0022, 0)}), ctx), "occupancy_sensitivity"),
              "MG1_5RZ decodes occupancy, both delays and the sensitivity lookup 1 / 2 / 3");
        bytes_are(encode(*m, "occupied_to_unoccupied_delay", num_u(120), ctx), {0x10, 0x00, 0x02, 0x20, 0x00, 0x21, 120, 0},
                  "MG1_5RZ: occupied_to_unoccupied_delay writes 0x0020 UINT16");
        bytes_are(encode(*m, "unoccupied_to_occupied_delay", num_u(3), ctx), {0x10, 0x00, 0x02, 0x21, 0x00, 0x21, 3, 0},
                  "MG1_5RZ: unoccupied_to_occupied_delay writes 0x0021 UINT16");
        bytes_are(encode(*m, "occupancy_sensitivity", str("high"), ctx), {0x10, 0x00, 0x02, 0x22, 0x00, 0x20, 3},
                  "MG1_5RZ: occupancy_sensitivity high writes 0x0022 UINT8 3");
        check(!encode(*m, "occupied_to_unoccupied_delay", num_u(59), ctx).ok, "MG1_5RZ: occupied_to_unoccupied_delay below 60 is refused");
        check(!encode(*m, "state", str("ON"), ctx).ok, "MG1_5RZ: no on/off writer");
        // m.occupancy({reporting: false}): no bind, no report; the three settings are read at configure.
        check(m->bindings_count == 0 && m->reports_count == 0 && reads(*m, 0x0406, {0x0020, 0x0021, 0x0022}),
              "MG1_5RZ: no binds, no reports, reads 0x0020 / 0x0021 / 0x0022");
    }
}

// ── Matching: z2m's endpoint-layout fingerprints (sonoff.ts:9212 / 9288-9310 / 9750-9768) ──
// `find_definition` with the device's simple descriptors. Layouts: the contact / motion sensors (device id 1026, in
// 0 3 1280 1, out 3) and the temperature sensors (770, in 0 3 1026 1029 1, out 3).
constexpr std::uint16_t kCtxIn[] = {0x0000, 0x0003, 0x0500, 0x0001}, kCtxOut[] = {0x0003};
constexpr std::uint16_t kThIn[] = {0x0000, 0x0003, 0x0402, 0x0405, 0x0001}, kThOut[] = {0x0003};
constexpr std::uint16_t kBtnIn[] = {0x0000, 0x0003, 0x0001}, kBtnOut[] = {0x0003, 0x0006};
const PreparedDefinition* resolve_eps(const char* model, const char* manu, std::uint16_t device_id,
                                      std::span<const std::uint16_t> in, std::span<const std::uint16_t> out) {
    const DeviceEndpoint ep{1, 260, device_id, in, out};
    return find_definition(model, manu, sonoff_all(), std::span<const DeviceEndpoint>(&ep, 1));
}
bool is_model(const PreparedDefinition* d, const char* model) { return d && std::strcmp(d->model, model) == 0; }
void t4_matching() {
    // TH01 from eWeLink with the contact layout is the SNZB-04 (sonoff.ts:9212); with the temperature layout, or no
    // endpoints known, it stays the SNZB-02 (its zigbeeModel).
    check(is_model(resolve_eps("TH01", "eWeLink", 1026, kCtxIn, kCtxOut), "SNZB-04"), "TH01 + eWeLink + contact layout -> SNZB-04");
    check(is_model(resolve_eps("TH01", "eWeLink", 770, kThIn, kThOut), "SNZB-02"), "TH01 + eWeLink + temperature layout -> SNZB-02");
    check(is_model(find_definition("TH01", "eWeLink", sonoff_all()), "SNZB-02"), "TH01 + eWeLink, endpoints unknown -> SNZB-02 (as before)");
    check(is_model(find_definition("TH01", "Zbeacon", sonoff_all()), "SNZB-02") &&
              is_model(resolve_eps("TH01", "Zbeacon", 1026, kCtxIn, kCtxOut), "SNZB-02"), "TH01 + Zbeacon -> SNZB-02 whatever the endpoints");
    // WB01 and DS01 reuse the button's / contact sensor's model id on a temperature sensor (sonoff.ts:9288 / 9302).
    check(is_model(resolve_eps("WB01", "eWeLink", 770, kThIn, kThOut), "SNZB-02"), "WB01 + eWeLink + temperature layout -> SNZB-02");
    check(is_model(resolve_eps("WB01", "eWeLink", 0x0006, kBtnIn, kBtnOut), "SNZB-01"), "WB01 + eWeLink + button layout -> SNZB-01");
    check(is_model(find_definition("WB01", "eWeLink", sonoff_all()), "SNZB-01"), "WB01, endpoints unknown -> SNZB-01 (as before)");
    check(is_model(resolve_eps("DS01", "eWeLink", 770, kThIn, kThOut), "SNZB-02"), "DS01 + eWeLink + temperature layout -> SNZB-02");
    check(is_model(resolve_eps("DS01", "eWeLink", 1026, kCtxIn, kCtxOut), "SNZB-04"), "DS01 + eWeLink + contact layout -> SNZB-04");
    check(is_model(find_definition("DS01", "eWeLink", sonoff_all()), "SNZB-04"), "DS01, endpoints unknown -> SNZB-04 (as before)");
    // 66666: temperature layout -> SNZB-02 (sonoff.ts:9296), motion layout -> SNZB-03 (sonoff.ts:9753).
    check(is_model(resolve_eps("66666", "eWeLink", 770, kThIn, kThOut), "SNZB-02"), "66666 + eWeLink + temperature layout -> SNZB-02");
    check(is_model(resolve_eps("66666", "eWeLink", 1026, kCtxIn, kCtxOut), "SNZB-03"), "66666 + eWeLink + motion layout -> SNZB-03");
    // The hub passes no endpoints yet: a 66666 unit keeps landing on SNZB-03 (tests/test_domraem_parity.cpp R14).
    check(is_model(find_definition("66666", "eWeLink", sonoff_all()), "SNZB-03"), "66666, endpoints unknown -> SNZB-03 (as before)");
    // The SNZB-03 modelID is z2m's single candidate: it resolves whatever the endpoints are.
    check(is_model(resolve_eps("SNZB-03", "eWeLink", 1026, kCtxIn, kCtxOut), "SNZB-03") &&
              is_model(find_definition("SNZB-03", "eWeLink", sonoff_all()), "SNZB-03"), "SNZB-03 + eWeLink -> SNZB-03");
    // Besisglas MS01 / WL01 are z2m's own definitions (besisglas.ts), not SONOFF's: the SONOFF definitions carry no pair
    // for them. The units still resolve to the SONOFF twins through their zigbeeModel (no Besisglas definition here).
    for (const char* zm : {"SNZB-03", "SNZB-05P"}) {
        const PreparedDefinition* d = resolve(zm);
        bool zbeacon = false;
        for (std::size_t i = 0; d && i < d->fingerprints_count; ++i)
            zbeacon = zbeacon || (d->fingerprints[i].manufacturer && (std::strcmp(d->fingerprints[i].manufacturer, "zbeacon") == 0 ||
                                                                      std::strcmp(d->fingerprints[i].manufacturer, "Zbeacon") == 0));
        char what[100];
        std::snprintf(what, sizeof what, "%s carries no Besisglas (zbeacon) fingerprint pair", zm);
        check(d && !zbeacon, what);
    }
    check(is_model(find_definition("MS01", "zbeacon", sonoff_all()), "SNZB-03") &&
              is_model(find_definition("SNZB-05P", "Zbeacon", sonoff_all()), "SNZB-05P"),
          "Besisglas MS01 / WL01 units still resolve (stand-in, as before)");
}

// ── S61SZBTPB total_energy_consumption (sonoff.ts:14187): currentSummDelivered * multiplier / divisor ──
std::vector<std::pair<std::array<std::uint32_t, 4>, std::uint32_t>> g_scale;   // {device, ep, cluster, attr} -> value
bool scale_get(std::uint16_t idx, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint32_t* v) {
    for (const auto& [k, val] : g_scale)
        if (k == std::array<std::uint32_t, 4>{idx, ep, cl, attr}) { *v = val; return true; }
    return false;
}
void scale_save(std::uint16_t idx, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint32_t v) {
    for (auto& [k, val] : g_scale)
        if (k == std::array<std::uint32_t, 4>{idx, ep, cl, attr}) { val = v; return; }
    g_scale.push_back({{idx, ep, cl, attr}, v});
}
Rec u48(std::uint16_t a, std::uint64_t v) {
    Rec r{a, 0x25, {}};
    for (int i = 0; i < 6; ++i) r.val.push_back(std::uint8_t(v >> (8 * i)));
    return r;
}
Rec u24(std::uint16_t a, std::uint32_t v) { return {a, 0x22, {std::uint8_t(v), std::uint8_t(v >> 8), std::uint8_t(v >> 16)}}; }
void t4_s61_energy() {
    const PreparedDefinition* d = resolve("S61SZBTPB");
    check(d && std::strcmp(d->model, "S61SZBTPB") == 0, "S61SZBTPB resolves");
    if (!d) return;
    g_scale.clear();
    g_cluster_attr_store = ClusterAttrStore{&scale_get, &scale_save, nullptr};
    RuntimeContext& ctx = fresh_ctx();
    // No pair known: z2m's fallback multiplier 1 / divisor 1000, so 12345 Wh is 12.345 kWh.
    DispatchResult r = dispatch(*d, 0x0702, report({u48(0x0000, 12345)}), ctx);
    check(approx(f_of(r, "total_energy_consumption"), 12.345, 1e-4), "S61SZBTPB: 12345 with no pair -> 12.345 (1 / 1000)");
    // The pair in the same frame (herdsman stores it before the converter runs): 1 / 100.
    r = dispatch(*d, 0x0702, report({u48(0x0000, 12345), u24(0x0301, 1), u24(0x0302, 100)}), ctx);
    check(approx(f_of(r, "total_energy_consumption"), 123.45, 1e-3), "S61SZBTPB: pair in the frame (1 / 100) -> 123.45");
    // Kept for the next frame, which carries the reading alone.
    r = dispatch(*d, 0x0702, report({u48(0x0000, 5000)}), ctx);
    check(approx(f_of(r, "total_energy_consumption"), 50.0, 1e-3), "S61SZBTPB: the kept pair applies to a later report (5000 -> 50)");
    // A multiplier of 3 and a divisor of 1000.
    r = dispatch(*d, 0x0702, read_response({u24(0x0301, 3), u24(0x0302, 1000), u48(0x0000, 2000)}), ctx);
    check(approx(f_of(r, "total_energy_consumption"), 6.0, 1e-3), "S61SZBTPB: multiplier 3, divisor 1000 -> 2000 gives 6");
    // A multiplier or divisor of 0 falls back (z2m `|| 1` / `|| 1000`).
    g_scale.clear();
    r = dispatch(*d, 0x0702, report({u24(0x0301, 0), u24(0x0302, 0), u48(0x0000, 7000)}), ctx);
    check(approx(f_of(r, "total_energy_consumption"), 7.0, 1e-3), "S61SZBTPB: pair 0 / 0 falls back to 1 / 1000");
    // The invalid reading 0xFFFFFFFFFFFF publishes nothing.
    r = dispatch(*d, 0x0702, report({u48(0x0000, 0xFFFFFFFFFFFFull)}), ctx);
    check(!has(r, "total_energy_consumption"), "S61SZBTPB: 0xFFFFFFFFFFFF is dropped");
    // A frame of only the pair still keeps it.
    g_scale.clear();
    dispatch(*d, 0x0702, report({u24(0x0302, 10)}), ctx);
    r = dispatch(*d, 0x0702, report({u48(0x0000, 100)}), ctx);
    check(approx(f_of(r, "total_energy_consumption"), 10.0, 1e-3), "S61SZBTPB: a pair-only frame is kept (divisor 10 -> 100 gives 10)");
    g_cluster_attr_store = ClusterAttrStore{};
}

// ── SWV irrigation_plan_remove (sonoff.ts:7366): a composite {plan_index} ──
void t4_swv_remove() {
    constexpr const char* kOne = "{\"plan_index\":3}";
    const PreparedDefinition* zfe = resolve("SWV-ZFE");
    const PreparedDefinition* zne = resolve("SWV-ZNE");
    const PreparedDefinition* zf2 = resolve("SWV-ZF2");
    check(zfe && zne && zf2, "SWV valves resolve");
    if (!zfe || !zne || !zf2) return;
    RuntimeContext& ctx = fresh_ctx();
    // z2m: irrigationPlanRemove command 0x07 [plan_index], disableDefaultResponse -> fc 0x11.
    bytes_are(encode(*zfe, "irrigation_plan_remove", str(kOne), ctx), {0x11, 0x00, 0x07, 0x03}, "SWV-ZFE: {plan_index 3} removes plan 3");
    bytes_are(encode(*zne, "irrigation_plan_remove", str(kOne), ctx), {0x11, 0x00, 0x07, 0x03}, "SWV-ZNE: {plan_index 3} removes plan 3");
    // The hub keeps a composite as JSON text behind a text mark.
    bytes_are(encode(*zfe, "irrigation_plan_remove", str("\x1D{\"plan_index\":0}"), ctx), {0x11, 0x00, 0x07, 0x00},
              "SWV-ZFE: the marked text of a composite works, plan 0");
    bytes_are(encode(*zfe, "irrigation_plan_remove", str("{\"plan_index\":\"5\"}"), ctx), {0x11, 0x00, 0x07, 0x05},
              "SWV-ZFE: numeric text is a number (z2m Number())");
    // ZF2: the outlet is the write's endpoint (irrigation_plan_remove_1 / _2).
    ctx.tz_endpoint = 2;
    bytes_are(encode(*zf2, "irrigation_plan_remove", str("{\"plan_index\":1}"), ctx), {0x11, 0x00, 0x07, 0x01}, "SWV-ZF2 outlet 2: {plan_index 1}");
    ctx.tz_endpoint = 0;
    check(!encode(*zf2, "irrigation_plan_remove", str(kOne), ctx).ok, "SWV-ZF2: no outlet, no write");
    // Not an object, no plan_index, null, not a whole number, out of range: nothing is sent (z2m would remove plan 0 on NaN).
    for (const char* bad : {"{}", "{\"plan_index\":null}", "{\"plan_index\":1.5}", "{\"plan_index\":-1}", "{\"plan_index\":256}",
                            "{\"plan_index\":\"x\"}", "{\"plan_index\":true}", "[3]", "plan"}) {
        char what[100];
        std::snprintf(what, sizeof what, "SWV-ZFE: %s is refused", bad);
        check(!encode(*zfe, "irrigation_plan_remove", str(bad), ctx).ok, what);
    }
    // The expose is the composite (a set-only object), no longer a bare number.
    for (const PreparedDefinition* d : {zfe, zne}) {
        const Expose* e = find_expose(*d, "irrigation_plan_remove");
        check(e && e->type == ExposeType::String && e->access == Access::Set && e->description && std::strstr(e->description, "plan_index"),
              "SWV expose irrigation_plan_remove is a set-only composite naming plan_index");
    }
    // ZF2 carries one per outlet.
    check(find_expose(*zf2, "irrigation_plan_remove_1") && find_expose(*zf2, "irrigation_plan_remove_1")->type == ExposeType::String &&
              find_expose(*zf2, "irrigation_plan_remove_2") && find_expose(*zf2, "irrigation_plan_remove_2")->type == ExposeType::String,
          "SWV-ZF2 exposes irrigation_plan_remove_1 / _2 as composites");
}

}  // namespace

int main() {
    s60_exposes();
    s60_meter();
    s60_on_off_clear();
    s60_inching();
    inching_channels();
    s60_overload_encode();
    s60_overload_decode();
    s60_configure();
    ct_exposes();
    ct_white_labels();
    ct_brightness_f000();
    ct_effect_encode();
    ct_rf_guard();
    ct_configure();
    ct_configure_order();
    ct_move_to_level();
    ct_dnd_text();
    cl_exposes();
    cl_white_labels();
    cl_brightness_f000();
    cl_effect_encode();
    cl_red_fix();
    cl_configure();
    cl_transition_fix();
    pir_zone_status();
    pir_configure();
    pir_matching();
    pir_tamper();
    rem_exposes();
    rem_actions();
    rem_generic_converters();
    rem_configure();
    t4_ewelink_action();
    t4_kf();
    t4_01m();
    t4_ias();
    t4_tamper();
    t4_occupancy();
    t4_matching();
    t4_s61_energy();
    t4_swv_remove();
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("zhc_parity_sonoff_miboxer_tests: all checks passed\n");
    return 0;
}
