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
//
// Task 5: SONOFF temperature / humidity sensors: the shared eWeLink 0xFC11 settings and calibrations (SNZB-02D / 02DR2 /
// 02P / 02LD / 02WD / 02B / 02M / 02UL, SS-Z2N), calculated dew_point / vpd, the SNZB-02 sanity clamps, m.battery()
// percentage only, configure reads, SS-Z2N derived status keys and comfort pair check.
//
// Task 6: SONOFF relays, switches, dimmer, curtain and the remaining small rows (ZBMicro, ZBMINIR2, ZBM5-1C / 2C / 3C,
// MINI-ZBRBS, MINI-ZB2GS / -L, MINI-ZBDIM, MINI-ZB1GS / 1GSP / 1GP, BASIC-ZB1GSP, S61SZBTPB, SNZB-06P24 / 09P / 03PR2,
// SNZT-03P, SWV-*): eWeLink settings, inching per channel, the programmable stepper, detach semantics, configure.
//
// Task 7: SONOFF sweep: vendor "SONOFF", power_source_override, the router identity definitions (NSPanelP-Router, Dongle-PMG24,
// ZBDongle-E, Dongle-M, Dongle-LMG21), the m.onOff configure of the plain relays, fz.on_off_skip_duplicate_transaction, ZBMINIL2
// external_trigger_mode, ssIasZone binds, white labels, SNZB-05P / 06P, TRV / TP-WGZBA fractional bounds, configure reads.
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
#include "zhc/runtime/store.hpp"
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
// The ssIasZone bind is the LAST row and the only optional one (kept until the hub's IAS enrolment, C11, is
// hardware-verified); genPowerCfg stays mandatory before it. z2m itself binds nothing: a deliberate deviation.
bool ias_bind_optional(const PreparedDefinition& d) {
    const std::size_t n = d.bindings_count;
    return n == 2 && d.bindings_optional_count == 1 && d.bindings[0].endpoint == 1 && d.bindings[0].cluster_id == 0x0001 &&
           d.bindings[1].endpoint == 1 && d.bindings[1].cluster_id == 0x0500;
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
    // back; reporting and read in try/catch. z2m binds no ssIasZone; ZHAC keeps it as the last, OPTIONAL row until the
    // hub's IAS enrolment (C11) is hardware-verified.
    check(ias_bind_optional(*d), "PIR1-ZB: binds genPowerCfg, plus ssIasZone as an optional last row (C11 not HW-verified)");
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
    check(ias_bind_optional(*nedis) && nedis->reports_count == 2, "Nedis ZBSM10WT: same configure as the TS0202 (optional ssIasZone bind too)");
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

// ═══════════════════════════════════════════════════════════════════════
// Task 5: SONOFF temperature / humidity sensors (sonoff.ts SNZB-02 family 9283-9700, 9972, 12731-12860, 13935, 14455)
// Wire bytes and values come from z2m: m.numeric / m.enumLookup (value / 100, Math.round(value * 100)), fz.battery
// (m.battery: pct only), sonoffExtend.temperatureHumidityCalculatedValues (sonoff.ts:8228), fzLocal.SNZB02_temperature
// (sonoff.ts:1671), ssZ2nClassifyStatus (sonoff.ts:9040).
// ═══════════════════════════════════════════════════════════════════════
Rec i16(std::uint16_t a, std::int16_t v) { return {a, 0x29, {std::uint8_t(v & 0xFF), std::uint8_t((v >> 8) & 0xFF)}}; }
Value flt(double d) { Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(d); return v; }
void kept_set(std::initializer_list<std::pair<const char*, const char*>> kv) {
    g_kept.clear();
    for (const auto& [k, v] : kv) g_kept.push_back({k, v});
}
// Write Attributes, no manufacturer code, default response off: fc 0x10, tsn, 0x02, attr, type, value (little endian).
Bytes wr(std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> val) {
    Bytes b{0x10, 0x00, 0x02, std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type};
    b.insert(b.end(), val.begin(), val.end());
    return b;
}
const PreparedDefinition* th(const char* model) {
    const PreparedDefinition* d = resolve(model);
    if (!d) { char w[80]; std::snprintf(w, sizeof w, "T5: %s resolves", model); check(false, w); }
    return d;
}

struct ThExpose { const char* name; Access acc; const char* unit; double mn, mx, step; };
// Numeric exposes: access, unit and, when mx > mn, bounds and step (z2m withValueMin / Max / Step).
void th_check(const PreparedDefinition& d, const ThExpose& w) {
    char what[160];
    const Expose* e = find_expose(d, w.name);
    std::snprintf(what, sizeof what, "%s: expose %s (access)", d.model, w.name);
    check(e && e->access == w.acc, what);
    if (!e) return;
    if (w.unit) {
        std::snprintf(what, sizeof what, "%s: expose %s unit %s", d.model, w.name, w.unit);
        check(e->unit && std::strcmp(e->unit, w.unit) == 0, what);
    }
    if (w.mx > w.mn) {
        std::snprintf(what, sizeof what, "%s: expose %s bounds %g..%g step %g", d.model, w.name, w.mn, w.mx, w.step);
        check(approx(expose_min(*e), w.mn, 1e-9) && approx(expose_max(*e), w.mx, 1e-9) &&
                  approx(expose_step(*e), w.step, 1e-9), what);
    }
}
constexpr Access kS = Access::State, kSW = Access::StateSet;
// The shared set (SNZB-02D / 02DR2, sonoff.ts:9380-9470; 02UL differs only in the temperature bounds).
void th_comfort_exposes(const PreparedDefinition& d, double tmin, double tmax) {
    th_check(d, {"comfort_temperature_min", kSW, "°C", tmin, tmax, 0.1});
    th_check(d, {"comfort_temperature_max", kSW, "°C", tmin, tmax, 0.1});
    th_check(d, {"comfort_humidity_min", kSW, "%", 5, 95, 0.1});
    th_check(d, {"comfort_humidity_max", kSW, "%", 5, 95, 0.1});
    for (const char* n : {"comfort_temperature_min", "comfort_temperature_max", "comfort_humidity_min", "comfort_humidity_max",
                          "temperature_units", "temperature_calibration", "humidity_calibration"}) {
        const Expose* e = find_expose(d, n);
        char what[100];
        std::snprintf(what, sizeof what, "%s: %s is a config expose", d.model, n);
        check(!e || e->category == ExposeCategory::Config, what);
    }
}
void th_units_expose(const PreparedDefinition& d) {
    const Expose* u = find_expose(d, "temperature_units");
    char what[100];
    std::snprintf(what, sizeof what, "%s: temperature_units enum celsius / fahrenheit, config", d.model);
    check(u && u->access == kSW && u->type == ExposeType::Enum && all_enum(u, {"celsius", "fahrenheit"}) &&
              u->category == ExposeCategory::Config, what);
}
bool lacks(const PreparedDefinition& d, const char* name) { return find_expose(d, name) == nullptr; }

void t5_exposes() {
    // SNZB-02D (sonoff.ts:9362): m.battery() / temperature / humidity, no voltage; seven 0xFC11 settings.
    if (const PreparedDefinition* d = th("SNZB-02D")) {
        for (const char* n : {"battery", "temperature", "humidity"}) th_check(*d, {n, kS, nullptr, 0, 0, 0});
        check(lacks(*d, "voltage"), "SNZB-02D: no voltage expose (m.battery() is percentage only)");
        th_comfort_exposes(*d, -10, 60);
        th_units_expose(*d);
        th_check(*d, {"temperature_calibration", kSW, "°C", -50, 50, 0.1});
        th_check(*d, {"humidity_calibration", kSW, "%", -50, 50, 0.1});
        check(lacks(*d, "dew_point") && lacks(*d, "vpd"), "SNZB-02D: no calculated values (z2m has none)");
    }
    // SNZB-02DR2 (sonoff.ts:9577): m.battery({voltage: true}), the same seven settings.
    if (const PreparedDefinition* d = th("SNZB-02DR2")) {
        for (const char* n : {"battery", "voltage", "temperature", "humidity"}) th_check(*d, {n, kS, nullptr, 0, 0, 0});
        th_comfort_exposes(*d, -10, 60);
        th_units_expose(*d);
        th_check(*d, {"temperature_calibration", kSW, "°C", -50, 50, 0.1});
        th_check(*d, {"humidity_calibration", kSW, "%", -50, 50, 0.1});
    }
    // SNZB-02P (sonoff.ts:9972): the two calibrations only, no voltage.
    if (const PreparedDefinition* d = th("SNZB-02P")) {
        for (const char* n : {"battery", "temperature", "humidity"}) th_check(*d, {n, kS, nullptr, 0, 0, 0});
        check(lacks(*d, "voltage"), "SNZB-02P: no voltage expose (m.battery({percentage: true}))");
        th_check(*d, {"temperature_calibration", kSW, "°C", -50, 50, 0.1});
        th_check(*d, {"humidity_calibration", kSW, "%", -50, 50, 0.1});
    }
    // SNZB-02LD (sonoff.ts:9477): the calibration steps by 0.1 (valueStep: 0.1).
    if (const PreparedDefinition* d = th("SNZB-02LD")) {
        th_check(*d, {"battery", kS, nullptr, 0, 0, 0});
        th_check(*d, {"temperature", kS, nullptr, 0, 0, 0});
        th_units_expose(*d);
        th_check(*d, {"temperature_calibration", kSW, "°C", -50, 50, 0.1});
        check(lacks(*d, "humidity") && lacks(*d, "humidity_calibration"), "SNZB-02LD: no humidity");
    }
    // SNZB-02WD (sonoff.ts:9520): m.battery({voltage: true}); both calibrations step 0.1.
    if (const PreparedDefinition* d = th("SNZB-02WD")) {
        for (const char* n : {"battery", "voltage", "temperature", "humidity"}) th_check(*d, {n, kS, nullptr, 0, 0, 0});
        th_units_expose(*d);
        th_check(*d, {"temperature_calibration", kSW, "°C", -50, 50, 0.1});
        th_check(*d, {"humidity_calibration", kSW, "%", -50, 50, 0.1});
    }
    // SNZB-02B (sonoff.ts:12731): calculated values and both calibrations, humidity 0..100, no voltage.
    if (const PreparedDefinition* d = th("SNZB-02B")) {
        for (const char* n : {"battery", "temperature"}) th_check(*d, {n, kS, nullptr, 0, 0, 0});
        th_check(*d, {"humidity", kS, "%", 0, 100, 0});
        th_check(*d, {"dew_point", kS, "°C", 0, 0, 0});
        th_check(*d, {"vpd", kS, "kPa", 0, 0, 0});
        check(lacks(*d, "voltage"), "SNZB-02B: no voltage expose (m.battery())");
        th_check(*d, {"temperature_calibration", kSW, "°C", -50, 50, 0.1});
        th_check(*d, {"humidity_calibration", kSW, "%", -50, 50, 0.1});
        const Expose* t = find_expose(*d, "temperature_calibration");
        check(t && t->description && std::strstr(t->description, "button on the top"), "SNZB-02B: calibration says wake the device with the button on the top");
    }
    // SNZB-02M (sonoff.ts:12786): pressure + pressure_calibration -200..200 step 0.1 hPa.
    if (const PreparedDefinition* d = th("SNZB-02M")) {
        for (const char* n : {"battery", "temperature", "pressure"}) th_check(*d, {n, kS, nullptr, 0, 0, 0});
        th_check(*d, {"humidity", kS, "%", 0, 100, 0});
        th_check(*d, {"dew_point", kS, "°C", 0, 0, 0});
        th_check(*d, {"vpd", kS, "kPa", 0, 0, 0});
        check(lacks(*d, "voltage"), "SNZB-02M: no voltage expose (m.battery())");
        th_check(*d, {"temperature_calibration", kSW, "°C", -50, 50, 0.1});
        th_check(*d, {"humidity_calibration", kSW, "%", -50, 50, 0.1});
        th_check(*d, {"pressure_calibration", kSW, "hPa", -200, 200, 0.1});
    }
    // SNZB-02UL (sonoff.ts:13935): comfort temperature 0..50 (not -10..60), units, calibrations, calculated values.
    if (const PreparedDefinition* d = th("SNZB-02UL")) {
        for (const char* n : {"battery", "temperature", "humidity"}) th_check(*d, {n, kS, nullptr, 0, 0, 0});
        th_check(*d, {"dew_point", kS, "°C", 0, 0, 0});
        th_check(*d, {"vpd", kS, "kPa", 0, 0, 0});
        check(lacks(*d, "voltage"), "SNZB-02UL: no voltage expose (m.battery())");
        th_comfort_exposes(*d, 0, 50);
        th_units_expose(*d);
        th_check(*d, {"temperature_calibration", kSW, "°C", -50, 50, 0.1});
        th_check(*d, {"humidity_calibration", kSW, "%", -50, 50, 0.1});
    }
    // SNZB-02 (sonoff.ts:9283) keeps its four exposes, voltage included (e.battery_voltage()).
    if (const PreparedDefinition* d = th("SNZB-02")) {
        for (const char* n : {"battery", "temperature", "humidity", "voltage"}) th_check(*d, {n, kS, nullptr, 0, 0, 0});
        check(d->exposes_count == 4, "SNZB-02: exactly the four z2m exposes");
    }
    // SS-Z2N (sonoff.ts:14455): the calibration steps by 0.1 (±10); the derived status enums.
    if (const PreparedDefinition* d = th("SS-Z2N")) {
        th_check(*d, {"temperature_calibration", kSW, "°C", -10, 10, 0.1});
        th_check(*d, {"humidity_calibration", kSW, "%", -100, 100, 1});
        for (const auto& [n, vals] : std::initializer_list<std::pair<const char*, std::initializer_list<const char*>>>{
                 {"temperature_status", {"Low", "Normal", "High"}}, {"humidity_status", {"Low", "Normal", "High"}},
                 {"frost_risk_status", {"Risk", "Normal"}}}) {
            const Expose* e = find_expose(*d, n);
            char what[100];
            std::snprintf(what, sizeof what, "SS-Z2N: %s is a state-only enum", n);
            check(e && e->access == kS && all_enum(e, vals), what);
        }
    }
}

// ── 0xFC11 settings: decode (m.numeric value / 100, m.enumLookup) and encode (Math.round(value * 100)) ──
void t5_settings_decode() {
    RuntimeContext& ctx = fresh_ctx();
    for (const char* model : {"SNZB-02D", "SNZB-02DR2", "SNZB-02UL"}) {
        const PreparedDefinition* d = th(model);
        if (!d) continue;
        char what[140];
        DispatchResult r = dispatch(*d, kEw, report({i16(0x0004, -1050), i16(0x0003, 2750), u16(0x0005, 3500), u16(0x0006, 7525),
                                                     i16(0x2003, -150), i16(0x2004, 250)}), ctx);
        std::snprintf(what, sizeof what, "%s: comfort temperature / humidity and both calibrations decode (value / 100)", model);
        check(approx(f_of(r, "comfort_temperature_min"), -10.5) && approx(f_of(r, "comfort_temperature_max"), 27.5) &&
                  approx(f_of(r, "comfort_humidity_min"), 35.0) && approx(f_of(r, "comfort_humidity_max"), 75.25) &&
                  approx(f_of(r, "temperature_calibration"), -1.5) && approx(f_of(r, "humidity_calibration"), 2.5), what);
        r = dispatch(*d, kEw, report({u16(0x0007, 1)}), ctx);
        std::snprintf(what, sizeof what, "%s: temperature_units 1 = fahrenheit", model);
        check(s_is(r, "temperature_units", "fahrenheit"), what);
        r = dispatch(*d, kEw, read_response({u16(0x0007, 0)}), ctx);
        std::snprintf(what, sizeof what, "%s: a read response carries temperature_units 0 = celsius", model);
        check(s_is(r, "temperature_units", "celsius"), what);
        r = dispatch(*d, kEw, report({u16(0x0007, 2)}), ctx);
        std::snprintf(what, sizeof what, "%s: temperature_units outside the lookup publishes nothing", model);
        check(!has(r, "temperature_units"), what);
    }
    // A device only decodes what z2m exposes for it: 02P has the calibrations, no comfort / units rows.
    if (const PreparedDefinition* d = th("SNZB-02P")) {
        DispatchResult r = dispatch(*d, kEw, report({i16(0x2003, 55), i16(0x2004, -75), i16(0x0004, 100), u16(0x0007, 1)}), ctx);
        check(approx(f_of(r, "temperature_calibration"), 0.55) && approx(f_of(r, "humidity_calibration"), -0.75) &&
                  !has(r, "comfort_temperature_min") && !has(r, "temperature_units"), "SNZB-02P: only the two calibrations decode");
    }
    if (const PreparedDefinition* d = th("SNZB-02LD")) {
        DispatchResult r = dispatch(*d, kEw, report({u16(0x0007, 1), i16(0x2003, -20), i16(0x2004, 5)}), ctx);
        check(s_is(r, "temperature_units", "fahrenheit") && approx(f_of(r, "temperature_calibration"), -0.2) && !has(r, "humidity_calibration"),
              "SNZB-02LD: units + temperature calibration, no humidity calibration");
    }
    if (const PreparedDefinition* d = th("SNZB-02WD")) {
        DispatchResult r = dispatch(*d, kEw, report({u16(0x0007, 0), i16(0x2003, 100), i16(0x2004, -100)}), ctx);
        check(s_is(r, "temperature_units", "celsius") && approx(f_of(r, "temperature_calibration"), 1.0) &&
                  approx(f_of(r, "humidity_calibration"), -1.0), "SNZB-02WD: units + both calibrations");
    }
    // SNZB-02B / 02M: calibrations (INT16 / 100); 02M also pressure_calibration 0x2007 and its pressure 0x0004 INT32 / 100.
    for (const char* model : {"SNZB-02B", "SNZB-02M"}) {
        const PreparedDefinition* d = th(model);
        if (!d) continue;
        DispatchResult r = dispatch(*d, kEw, report({i16(0x2003, -325), i16(0x2004, 1000)}), ctx);
        char what[100];
        std::snprintf(what, sizeof what, "%s: temperature / humidity calibration decode", model);
        check(approx(f_of(r, "temperature_calibration"), -3.25) && approx(f_of(r, "humidity_calibration"), 10.0), what);
    }
    if (const PreparedDefinition* d = th("SNZB-02M")) {
        DispatchResult r = dispatch(*d, kEw, report({i16(0x2007, -2050)}), ctx);
        check(approx(f_of(r, "pressure_calibration"), -20.5), "SNZB-02M: pressure_calibration 0x2007 -2050 -> -20.5");
        r = dispatch(*d, 0x0403, report({i32(0x0004, 101325)}), ctx);
        check(approx(f_of(r, "pressure"), 1013.25), "SNZB-02M: pressure 0x0403 0x0004 INT32 101325 -> 1013.25");
        r = dispatch(*d, 0x0403, read_response({i32(0x0004, 98012)}), ctx);
        check(approx(f_of(r, "pressure"), 980.12), "SNZB-02M: a pressure read response decodes");
    }
}

void t5_settings_encode() {
    RuntimeContext& ctx = fresh_ctx();
    // The same wire bytes for every device that exposes the key: attribute, type, Math.round(value * 100) little endian.
    for (const char* model : {"SNZB-02D", "SNZB-02DR2", "SNZB-02UL"}) {
        const PreparedDefinition* d = th(model);
        if (!d) continue;
        char what[140];
        std::snprintf(what, sizeof what, "%s: comfort_temperature_min -10.5 -> 0x0004 INT16 -1050", model);
        bytes_are(encode(*d, "comfort_temperature_min", flt(-10.5), ctx), wr(0x0004, 0x29, {0xE6, 0xFB}), what);
        std::snprintf(what, sizeof what, "%s: comfort_temperature_max 27.5 -> 0x0003 INT16 2750", model);
        bytes_are(encode(*d, "comfort_temperature_max", flt(27.5), ctx), wr(0x0003, 0x29, {0xBE, 0x0A}), what);
        std::snprintf(what, sizeof what, "%s: comfort_humidity_min 35 -> 0x0005 UINT16 3500", model);
        bytes_are(encode(*d, "comfort_humidity_min", flt(35), ctx), wr(0x0005, 0x21, {0xAC, 0x0D}), what);
        std::snprintf(what, sizeof what, "%s: comfort_humidity_max 75.25 -> 0x0006 UINT16 7525", model);
        bytes_are(encode(*d, "comfort_humidity_max", flt(75.25), ctx), wr(0x0006, 0x21, {0x65, 0x1D}), what);
        std::snprintf(what, sizeof what, "%s: temperature_units fahrenheit -> 0x0007 UINT16 1", model);
        bytes_are(encode(*d, "temperature_units", str("fahrenheit"), ctx), wr(0x0007, 0x21, {0x01, 0x00}), what);
        std::snprintf(what, sizeof what, "%s: temperature_calibration -1.5 -> 0x2003 INT16 -150", model);
        bytes_are(encode(*d, "temperature_calibration", flt(-1.5), ctx), wr(0x2003, 0x29, {0x6A, 0xFF}), what);
        std::snprintf(what, sizeof what, "%s: humidity_calibration 2.5 -> 0x2004 INT16 250", model);
        bytes_are(encode(*d, "humidity_calibration", flt(2.5), ctx), wr(0x2004, 0x29, {0xFA, 0x00}), what);
        // A value z2m would also refuse: a word for a number, an unknown unit.
        std::snprintf(what, sizeof what, "%s: temperature_units 'kelvin' is refused", model);
        check(!encode(*d, "temperature_units", str("kelvin"), ctx).ok, what);
    }
    for (const char* model : {"SNZB-02P", "SNZB-02B", "SNZB-02M", "SNZB-02WD"}) {
        const PreparedDefinition* d = th(model);
        if (!d) continue;
        char what[140];
        std::snprintf(what, sizeof what, "%s: both calibrations write 0x2003 / 0x2004 INT16 x100", model);
        bytes_are(encode(*d, "temperature_calibration", flt(-1.5), ctx), wr(0x2003, 0x29, {0x6A, 0xFF}), what);
        bytes_are(encode(*d, "humidity_calibration", flt(2.5), ctx), wr(0x2004, 0x29, {0xFA, 0x00}), what);
    }
    if (const PreparedDefinition* d = th("SNZB-02LD")) {
        bytes_are(encode(*d, "temperature_calibration", flt(-1.5), ctx), wr(0x2003, 0x29, {0x6A, 0xFF}), "SNZB-02LD: temperature_calibration -1.5");
        bytes_are(encode(*d, "temperature_units", str("celsius"), ctx), wr(0x0007, 0x21, {0x00, 0x00}), "SNZB-02LD: temperature_units celsius");
        check(!encode(*d, "humidity_calibration", flt(1), ctx).ok, "SNZB-02LD: no humidity_calibration write (z2m has none)");
    }
    if (const PreparedDefinition* d = th("SNZB-02P"))
        check(!encode(*d, "temperature_units", str("celsius"), ctx).ok && !encode(*d, "comfort_humidity_min", flt(40), ctx).ok,
              "SNZB-02P: no units / comfort writes (z2m has none)");
    if (const PreparedDefinition* d = th("SNZB-02M"))
        bytes_are(encode(*d, "pressure_calibration", flt(-20.5), ctx), wr(0x2007, 0x29, {0xFE, 0xF7}), "SNZB-02M: pressure_calibration -20.5 -> 0x2007 INT16 -2050");
    // A calibration outside INT16 after x100 is refused by herdsman's type range (400 * 100 = 40000).
    if (const PreparedDefinition* d = th("SNZB-02D"))
        check(!encode(*d, "temperature_calibration", flt(400), ctx).ok, "SNZB-02D: calibration 400 (x100 = 40000) does not fit INT16, refused");
}

// ── Battery: m.battery() publishes the percentage only; m.battery({voltage: true}) adds voltage ──
void t5_battery() {
    RuntimeContext& ctx = fresh_ctx();
    // batteryVoltage 0x0020 = 30 (3000 mV), batteryPercentageRemaining 0x0021 = 151 (75.5 %)
    const Bytes both = report({u8(0x0020, 30), u8(0x0021, 151)});
    for (const char* model : {"SNZB-02D", "SNZB-02P", "SNZB-02LD", "SNZB-02B", "SNZB-02M", "SNZB-02UL", "SS-Z2N"}) {
        const PreparedDefinition* d = th(model);
        if (!d) continue;
        char what[120];
        DispatchResult r = dispatch(*d, 0x0001, both, ctx);
        std::snprintf(what, sizeof what, "%s: battery 75.5 and no voltage (m.battery() voltage false)", model);
        check(approx(f_of(r, "battery"), 75.5) && !has(r, "voltage"), what);
        r = dispatch(*d, 0x0001, read_response({u8(0x0021, 200)}), ctx);
        std::snprintf(what, sizeof what, "%s: a read response 200 = battery 100", model);
        check(approx(f_of(r, "battery"), 100.0), what);
        r = dispatch(*d, 0x0001, report({u8(0x0021, 255), u8(0x0020, 255)}), ctx);
        std::snprintf(what, sizeof what, "%s: 255 is invalid, publishes nothing", model);
        check(!has(r, "battery") && !has(r, "voltage"), what);
    }
    for (const char* model : {"SNZB-02WD", "SNZB-02DR2", "SNZB-02"}) {
        const PreparedDefinition* d = th(model);
        if (!d) continue;
        char what[120];
        DispatchResult r = dispatch(*d, 0x0001, both, ctx);
        std::snprintf(what, sizeof what, "%s: battery 75.5 and voltage 3000", model);
        check(approx(f_of(r, "battery"), 75.5) && approx(f_of(r, "voltage"), 3000.0), what);
    }
}

// ── Calculated values: sonoffExtend.temperatureHumidityCalculatedValues (sonoff.ts:8228) ──
// Expected numbers are z2m's own `calculate` run in node (zhac-tools one-off, verbatim formula).
struct Dew { double t, h; bool dew; double dew_point, vpd; };
void t5_dew_point() {
    const Dew rows[] = {
        {21.5, 55, true, 12.1, 1.15},   {23.62, 52, true, 13.2, 1.4},   {-5.25, 80.5, true, -8.1, 0.08},
        {30, 100, true, 30, 0},         {10, 0.01, true, -78.5, 1.23},  {40, 95.55, true, 39.1, 0.33},
        {-20, 5, true, -49.8, 0.12},    {25.55, 45.45, true, 12.9, 1.79}, {-0.05, 60, true, -6.9, 0.24},
        {21.5, 0, false, 0, 2.56},      {0, 0, false, 0, 0.61},
    };
    for (const char* model : {"SNZB-02B", "SNZB-02M", "SNZB-02UL"}) {
        const PreparedDefinition* d = th(model);
        if (!d) continue;
        RuntimeContext& ctx = fresh_ctx();
        for (const Dew& w : rows) {
            char tv[24], hv[24], what[200];
            std::snprintf(tv, sizeof tv, "%g", w.t);
            std::snprintf(hv, sizeof hv, "%g", w.h);
            const auto raw_t = std::int16_t(std::lround(w.t * 100));
            const auto raw_h = std::uint16_t(std::lround(w.h * 100));
            // A temperature report: the frame's temperature, the kept humidity (meta.state.humidity).
            kept_set({{"humidity", hv}});
            DispatchResult r = dispatch(*d, 0x0402, report({i16(0x0000, raw_t)}), ctx);
            std::snprintf(what, sizeof what, "%s: t=%s h=%s (temperature frame): dew_point %g vpd %g%s", model, tv, hv, w.dew_point, w.vpd,
                          w.dew ? "" : " (humidity 0: vpd only)");
            check(approx(f_of(r, "temperature"), raw_t / 100.0) && approx(f_of(r, "vpd"), w.vpd, 1e-4) &&
                      (w.dew ? approx(f_of(r, "dew_point"), w.dew_point, 1e-4) : !has(r, "dew_point")), what);
            // A humidity report: the frame's humidity, the kept temperature (meta.state.temperature).
            kept_set({{"temperature", tv}});
            r = dispatch(*d, 0x0405, report({u16(0x0000, raw_h)}), ctx);
            std::snprintf(what, sizeof what, "%s: t=%s h=%s (humidity frame): dew_point %g vpd %g", model, tv, hv, w.dew_point, w.vpd);
            check(approx(f_of(r, "humidity"), raw_h / 100.0) && approx(f_of(r, "vpd"), w.vpd, 1e-4) &&
                      (w.dew ? approx(f_of(r, "dew_point"), w.dew_point, 1e-4) : !has(r, "dew_point")), what);
        }
        char what[140];
        // Read responses count too (type attributeReport + readResponse).
        kept_set({{"humidity", "55"}});
        DispatchResult r = dispatch(*d, 0x0402, read_response({i16(0x0000, 2150)}), ctx);
        std::snprintf(what, sizeof what, "%s: a temperature read response gives dew_point 12.1, vpd 1.15", model);
        check(approx(f_of(r, "dew_point"), 12.1, 1e-4) && approx(f_of(r, "vpd"), 1.15, 1e-4), what);
        // Without the other value (nothing kept, or kept text that is not a number) nothing is calculated.
        kept_set({});
        r = dispatch(*d, 0x0402, report({i16(0x0000, 2150)}), ctx);
        std::snprintf(what, sizeof what, "%s: no kept humidity -> temperature only", model);
        check(has(r, "temperature") && !has(r, "dew_point") && !has(r, "vpd"), what);
        r = dispatch(*d, 0x0405, report({u16(0x0000, 5500)}), ctx);
        std::snprintf(what, sizeof what, "%s: no kept temperature -> humidity only", model);
        check(has(r, "humidity") && !has(r, "dew_point") && !has(r, "vpd"), what);
        kept_set({{"humidity", "n/a"}});
        r = dispatch(*d, 0x0402, report({i16(0x0000, 2150)}), ctx);
        std::snprintf(what, sizeof what, "%s: kept humidity that is not a number -> nothing calculated", model);
        check(!has(r, "dew_point") && !has(r, "vpd"), what);
        // A frame without measuredValue (another attribute) calculates nothing.
        kept_set({{"humidity", "55"}});
        r = dispatch(*d, 0x0402, report({i16(0x0001, 100)}), ctx);
        std::snprintf(what, sizeof what, "%s: a temperature frame without measuredValue calculates nothing", model);
        check(!has(r, "dew_point") && !has(r, "vpd"), what);
    }
    // No calculated values on the sensors z2m gives none (SNZB-02D, SNZB-02P ...).
    for (const char* model : {"SNZB-02D", "SNZB-02P", "SNZB-02WD", "SNZB-02"}) {
        const PreparedDefinition* d = th(model);
        if (!d) continue;
        RuntimeContext& ctx = fresh_ctx();
        kept_set({{"humidity", "55"}});
        DispatchResult r = dispatch(*d, 0x0402, report({i16(0x0000, 2150)}), ctx);
        char what[100];
        std::snprintf(what, sizeof what, "%s: no dew_point / vpd", model);
        check(!has(r, "dew_point") && !has(r, "vpd"), what);
    }
    kept_set({});
}

// ── SNZB-02: fzLocal.SNZB02_temperature (-33 < t < 100, sonoff.ts:1671) and fz.humidity (0..100, fromZigbee.ts:498) ──
void t5_snzb02_sane() {
    const PreparedDefinition* d = th("SNZB-02");
    if (!d) return;
    RuntimeContext& ctx = fresh_ctx();
    kept_set({});
    struct Row { std::int16_t raw; bool published; };
    for (const Row& r : {Row{2150, true}, Row{9999, true}, Row{10000, false}, Row{-3299, true}, Row{-3300, false}, Row{-3276, true},
                         Row{-32768, false}, Row{32767, false}}) {
        char what[100];
        DispatchResult res = dispatch(*d, 0x0402, report({i16(0x0000, r.raw)}), ctx);
        std::snprintf(what, sizeof what, "SNZB-02: temperature raw %d is %s", r.raw, r.published ? "published" : "dropped");
        check(r.published ? approx(f_of(res, "temperature"), r.raw / 100.0) : !has(res, "temperature"), what);
    }
    DispatchResult res = dispatch(*d, 0x0402, read_response({i16(0x0000, 12000)}), ctx);
    check(!has(res, "temperature"), "SNZB-02: a read response of 120 degrees is dropped too");
    struct HRow { std::uint16_t raw; bool published; };
    for (const HRow& r : {HRow{0, true}, HRow{5200, true}, HRow{10000, true}, HRow{10001, false}, HRow{65535, false}}) {
        char what[100];
        res = dispatch(*d, 0x0405, report({u16(0x0000, r.raw)}), ctx);
        std::snprintf(what, sizeof what, "SNZB-02: humidity raw %u is %s (fz.humidity: 0..100)", r.raw, r.published ? "published" : "dropped");
        check(r.published ? approx(f_of(res, "humidity"), r.raw / 100.0) : !has(res, "humidity"), what);
    }
    // Other SONOFF sensors use m.temperature / m.humidity: no clamp there.
    if (const PreparedDefinition* o = th("SNZB-02D")) {
        res = dispatch(*o, 0x0402, report({i16(0x0000, 12000)}), ctx);
        check(approx(f_of(res, "temperature"), 120.0), "SNZB-02D: m.temperature publishes 120 (no clamp)");
    }
}

// ── Configure: binds, reporting and the reads setupConfigureForReporting makes for GET attributes ──
bool reports_with_change(const PreparedDefinition& d, std::uint16_t cl, std::uint16_t at, std::uint8_t type, std::uint16_t mn,
                         std::uint16_t mx, std::uint32_t ch) { return has_report(d, cl, at, type, mn, mx, ch); }
// Every id is read by some step (how the ids are chunked is the definition's business; steps_small bounds it).
bool rd(const PreparedDefinition& d, std::uint16_t cl, std::initializer_list<std::uint16_t> ids) {
    for (std::uint16_t id : ids) if (!reads(d, cl, {id})) return false;
    return true;
}
// A Read step carries at most four 0xFC11 attributes (z2m's chunks of 4), and every step fits one frame.
bool steps_small(const PreparedDefinition& d) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i)
        if (d.config_steps[i].op == ConfigStepOp::Read && d.config_steps[i].cluster_id == kEw && d.config_steps[i].payload_len > 8) return false;
    return true;
}
void t5_configure() {
    // temperature() / humidity() defaults {10 s, 1 h, 100}; m.battery() {1 h, MAX, 10} (modernExtend.ts:978 / 1020 / 393).
    for (const char* model : {"SNZB-02D", "SNZB-02DR2", "SNZB-02P"}) {
        const PreparedDefinition* d = th(model);
        if (!d) continue;
        char what[160];
        std::snprintf(what, sizeof what, "%s binds genPowerCfg, temperature, humidity, genPollCtrl", model);
        check(has_bind(*d, 0x0001) && has_bind(*d, 0x0402) && has_bind(*d, 0x0405) && has_bind(*d, 0x0020), what);
        std::snprintf(what, sizeof what, "%s reports temperature / humidity {10, 3600, 100}, battery %% {3600, 65000, 10}", model);
        check(reports_with_change(*d, 0x0402, 0x0000, 0x29, 10, 3600, 100) && reports_with_change(*d, 0x0405, 0x0000, 0x21, 10, 3600, 100) &&
                  reports_with_change(*d, 0x0001, 0x0021, 0x20, 3600, 65000, 10), what);
        std::snprintf(what, sizeof what, "%s reads battery %%, temperature, humidity at configure", model);
        check(rd(*d, 0x0001, {0x0021}) && rd(*d, 0x0402, {0x0000}) && rd(*d, 0x0405, {0x0000}), what);
        std::snprintf(what, sizeof what, "%s: no 0xFC11 read step over four attributes", model);
        check(steps_small(*d), what);
    }
    const PreparedDefinition* dr2 = th("SNZB-02DR2");
    if (dr2) {
        check(reports_with_change(*dr2, 0x0001, 0x0020, 0x20, 3600, 65000, 10) && rd(*dr2, 0x0001, {0x0020}),
              "SNZB-02DR2: m.battery({voltageReporting}) reports and reads the voltage {3600, 65000, 10} too");
        check(rd(*dr2, kEw, {0x600E}), "SNZB-02DR2: reads 0x600E (the status the remote source reads back)");
    }
    if (const PreparedDefinition* d = th("SNZB-02D")) {
        check(no_report(*d, 0x0001, 0x0020), "SNZB-02D: no voltage reporting (m.battery())");
        check(rd(*d, kEw, {0x0004, 0x0003, 0x0005, 0x0006}) && rd(*d, kEw, {0x0007, 0x2003, 0x2004}),
              "SNZB-02D reads the seven 0xFC11 settings (all ALL)");
    }
    if (dr2) check(rd(*dr2, kEw, {0x0004, 0x0003, 0x0005, 0x0006}) && rd(*dr2, kEw, {0x0007, 0x2003, 0x2004}),
                   "SNZB-02DR2 reads the seven 0xFC11 settings");
    if (const PreparedDefinition* d = th("SNZB-02P"))
        check(rd(*d, kEw, {0x2003, 0x2004}) && no_report(*d, 0x0001, 0x0020), "SNZB-02P reads both calibrations, no voltage report");
    // SNZB-02LD: temperature {5, 3600, 20}.
    if (const PreparedDefinition* d = th("SNZB-02LD")) {
        check(has_bind(*d, 0x0001) && has_bind(*d, 0x0402) && has_bind(*d, 0x0020) &&
                  reports_with_change(*d, 0x0402, 0x0000, 0x29, 5, 3600, 20) && reports_with_change(*d, 0x0001, 0x0021, 0x20, 3600, 65000, 10),
              "SNZB-02LD binds and reports as z2m");
        check(rd(*d, 0x0001, {0x0021}) && rd(*d, 0x0402, {0x0000}) && rd(*d, kEw, {0x0007, 0x2003}),
              "SNZB-02LD reads battery %, temperature, units and the calibration");
    }
    // SNZB-02WD: temperature {5, 3600, 20}, humidity {5, 3600, 100}, battery + voltage.
    if (const PreparedDefinition* d = th("SNZB-02WD")) {
        check(has_bind(*d, 0x0001) && has_bind(*d, 0x0402) && has_bind(*d, 0x0405) && has_bind(*d, 0x0020) &&
                  reports_with_change(*d, 0x0402, 0x0000, 0x29, 5, 3600, 20) && reports_with_change(*d, 0x0405, 0x0000, 0x21, 5, 3600, 100) &&
                  reports_with_change(*d, 0x0001, 0x0021, 0x20, 3600, 65000, 10) && reports_with_change(*d, 0x0001, 0x0020, 0x20, 3600, 65000, 10),
              "SNZB-02WD binds and reports as z2m");
        check(rd(*d, 0x0001, {0x0021}) && rd(*d, 0x0001, {0x0020}) && rd(*d, 0x0402, {0x0000}) && rd(*d, 0x0405, {0x0000}) &&
                  rd(*d, kEw, {0x0007, 0x2003, 0x2004}), "SNZB-02WD reads battery, voltage, temperature, humidity, units and both calibrations");
    }
    // SNZB-02B: {5, 3600, 20} / {5, 3600, 100}; genPollCtrl bound.
    if (const PreparedDefinition* d = th("SNZB-02B")) {
        check(has_bind(*d, 0x0001) && has_bind(*d, 0x0402) && has_bind(*d, 0x0405) && has_bind(*d, 0x0020) &&
                  reports_with_change(*d, 0x0402, 0x0000, 0x29, 5, 3600, 20) && reports_with_change(*d, 0x0405, 0x0000, 0x21, 5, 3600, 100) &&
                  reports_with_change(*d, 0x0001, 0x0021, 0x20, 3600, 65000, 10), "SNZB-02B binds (genPollCtrl too) and reports as z2m");
        check(rd(*d, 0x0001, {0x0021}) && rd(*d, 0x0402, {0x0000}) && rd(*d, 0x0405, {0x0000}) && rd(*d, kEw, {0x2003, 0x2004}),
              "SNZB-02B reads battery %, temperature, humidity and both calibrations");
    }
    // SNZB-02M: pressure 0x0403 0x0004 INT32 {5, 3600, 50}, read; three calibrations.
    if (const PreparedDefinition* d = th("SNZB-02M")) {
        check(has_bind(*d, 0x0001) && has_bind(*d, 0x0402) && has_bind(*d, 0x0405) && has_bind(*d, 0x0403) && has_bind(*d, 0x0020) &&
                  reports_with_change(*d, 0x0402, 0x0000, 0x29, 5, 3600, 20) && reports_with_change(*d, 0x0405, 0x0000, 0x21, 5, 3600, 100) &&
                  reports_with_change(*d, 0x0403, 0x0004, 0x2B, 5, 3600, 50) && reports_with_change(*d, 0x0001, 0x0021, 0x20, 3600, 65000, 10),
              "SNZB-02M binds (genPollCtrl too) and reports, battery % included");
        check(rd(*d, 0x0001, {0x0021}) && rd(*d, 0x0402, {0x0000}) && rd(*d, 0x0405, {0x0000}) && rd(*d, 0x0403, {0x0004}) &&
                  rd(*d, kEw, {0x2003, 0x2004, 0x2007}), "SNZB-02M reads battery %, temperature, humidity, pressure and the three calibrations");
    }
    // SNZB-02UL: {5, 1800, 20} / {5, 1800, 100}, genOnOff bound by the definition's own configure.
    if (const PreparedDefinition* d = th("SNZB-02UL")) {
        check(has_bind(*d, 0x0001) && has_bind(*d, 0x0402) && has_bind(*d, 0x0405) && has_bind(*d, 0x0020) && has_bind(*d, 0x0006) &&
                  reports_with_change(*d, 0x0402, 0x0000, 0x29, 5, 1800, 20) && reports_with_change(*d, 0x0405, 0x0000, 0x21, 5, 1800, 100) &&
                  reports_with_change(*d, 0x0001, 0x0021, 0x20, 3600, 65000, 10), "SNZB-02UL binds (genPollCtrl, genOnOff) and reports as z2m");
        check(rd(*d, 0x0001, {0x0021}) && rd(*d, 0x0402, {0x0000}) && rd(*d, 0x0405, {0x0000}) &&
                  rd(*d, kEw, {0x0004, 0x0003, 0x0007, 0x0005}) && rd(*d, kEw, {0x0006, 0x2003, 0x2004}),
              "SNZB-02UL reads battery %, temperature, humidity, then comfort min / max, units, comfort humidity, calibrations");
    }
    // SNZB-02 (sonoff.ts:9333): a plain configure with reporting {30, 3600, 20} / {30, 3600, 100}, battery {3600, 65000, 0}.
    if (const PreparedDefinition* d = th("SNZB-02")) {
        check(has_bind(*d, 0x0402) && has_bind(*d, 0x0405) && has_bind(*d, 0x0001) &&
                  reports_with_change(*d, 0x0402, 0x0000, 0x29, 30, 3600, 20) && reports_with_change(*d, 0x0405, 0x0000, 0x21, 30, 3600, 100) &&
                  reports_with_change(*d, 0x0001, 0x0020, 0x20, 3600, 65000, 0) && reports_with_change(*d, 0x0001, 0x0021, 0x20, 3600, 65000, 0),
              "SNZB-02 reports temperature {30, 3600, 20}, humidity {30, 3600, 100}, battery voltage and % {3600, 65000, 0}");
        check(rd(*d, 0x0001, {0x0020}) && rd(*d, 0x0001, {0x0021}), "SNZB-02 reads battery voltage and % after reporting them (reporting.ts:60-68)");
    }
}

// ── SS-Z2N (sonoff.ts:9036-9115, 14455): derived status keys, comfort pair check, battery reporting, configure reads ──
void t5_ssz2n() {
    const PreparedDefinition* d = th("SS-Z2N");
    if (!d) return;
    RuntimeContext& ctx = fresh_ctx();
    // temperature_status / frost_risk_status come with every temperature report, humidity_status with every soil moisture
    // report: value < min Low, > max High, else Normal (equal to a limit is Normal); frost: value < threshold Risk.
    kept_set({{"comfort_temperature_min", "8"}, {"comfort_temperature_max", "32"}, {"frost_protection_temperature", "5"},
              {"comfort_humidity_min", "15"}, {"comfort_humidity_max", "30"}});
    struct T { std::int16_t raw; const char* status; const char* frost; };
    for (const T& t : {T{2500, "Normal", "Normal"}, T{3300, "High", "Normal"}, T{700, "Low", "Normal"}, T{800, "Normal", "Normal"},
                       T{3200, "Normal", "Normal"}, T{3201, "High", "Normal"}, T{400, "Low", "Risk"}, T{500, "Low", "Normal"},
                       T{799, "Low", "Normal"}, T{-1000, "Low", "Risk"}}) {
        char what[140];
        DispatchResult r = dispatch(*d, 0x0402, report({i16(0x0000, t.raw)}), ctx);
        std::snprintf(what, sizeof what, "SS-Z2N: temperature %g -> temperature_status %s, frost_risk_status %s", t.raw / 100.0, t.status, t.frost);
        check(approx(f_of(r, "temperature"), t.raw / 100.0) && s_is(r, "temperature_status", t.status) && s_is(r, "frost_risk_status", t.frost), what);
    }
    DispatchResult r = dispatch(*d, 0x0402, read_response({i16(0x0000, 3300)}), ctx);
    check(s_is(r, "temperature_status", "High"), "SS-Z2N: a temperature read response gives the status too");
    for (const auto& [raw, status] : std::initializer_list<std::pair<std::uint16_t, const char*>>{
             {2550, "Normal"}, {2999, "Normal"}, {3000, "Normal"}, {3001, "High"}, {1500, "Normal"}, {1499, "Low"}, {0, "Low"}}) {
        char what[120];
        r = dispatch(*d, 0x0408, report({u16(0x0000, raw)}), ctx);
        std::snprintf(what, sizeof what, "SS-Z2N: soil moisture %g -> humidity_status %s", raw / 100.0, status);
        check(approx(f_of(r, "soil_moisture"), raw / 100.0) && s_is(r, "humidity_status", status), what);
    }
    // A missing (or non-numeric) limit: no status (ssZ2nClassifyStatus returns undefined).
    kept_set({{"comfort_temperature_min", "8"}});
    r = dispatch(*d, 0x0402, report({i16(0x0000, 2500)}), ctx);
    check(has(r, "temperature") && !has(r, "temperature_status") && !has(r, "frost_risk_status"), "SS-Z2N: no kept max / frost threshold -> no status");
    kept_set({{"comfort_temperature_min", "x"}, {"comfort_temperature_max", "32"}, {"frost_protection_temperature", "5"}});
    r = dispatch(*d, 0x0402, report({i16(0x0000, 2500)}), ctx);
    check(!has(r, "temperature_status") && s_is(r, "frost_risk_status", "Normal"), "SS-Z2N: a kept limit that is no number -> no temperature_status, frost still");
    kept_set({});
    r = dispatch(*d, 0x0408, report({u16(0x0000, 2000)}), ctx);
    check(has(r, "soil_moisture") && !has(r, "humidity_status"), "SS-Z2N: no kept humidity limits -> no humidity_status");
    // A frame without measuredValue changes nothing.
    kept_set({{"comfort_temperature_min", "8"}, {"comfort_temperature_max", "32"}, {"frost_protection_temperature", "5"}});
    r = dispatch(*d, 0x0402, report({i16(0x0001, 100)}), ctx);
    check(!has(r, "temperature_status") && !has(r, "frost_risk_status"), "SS-Z2N: a temperature frame without measuredValue gives no status");

    // The comfort write refuses an inverted pair (ssZ2nThresholdConvertSet): min >= kept max, max <= kept min; nothing is sent.
    kept_set({{"comfort_temperature_min", "8"}, {"comfort_temperature_max", "32"}, {"comfort_humidity_min", "15"}, {"comfort_humidity_max", "30"}});
    check(!encode(*d, "comfort_temperature_min", flt(32), ctx).ok && !encode(*d, "comfort_temperature_min", flt(33), ctx).ok,
          "SS-Z2N: comfort_temperature_min >= kept max is refused");
    bytes_are(encode(*d, "comfort_temperature_min", flt(31.5), ctx), wr(0x0004, 0x29, {0x4E, 0x0C}), "SS-Z2N: comfort_temperature_min 31.5 -> 0x0004 INT16 3150");
    check(!encode(*d, "comfort_temperature_max", flt(8), ctx).ok && !encode(*d, "comfort_temperature_max", flt(7), ctx).ok,
          "SS-Z2N: comfort_temperature_max <= kept min is refused");
    bytes_are(encode(*d, "comfort_temperature_max", flt(8.5), ctx), wr(0x0003, 0x29, {0x52, 0x03}), "SS-Z2N: comfort_temperature_max 8.5 -> 0x0003 INT16 850");
    check(!encode(*d, "comfort_humidity_min", flt(30), ctx).ok, "SS-Z2N: comfort_humidity_min >= kept max is refused");
    bytes_are(encode(*d, "comfort_humidity_min", flt(29), ctx), wr(0x0005, 0x21, {0x54, 0x0B}), "SS-Z2N: comfort_humidity_min 29 -> 0x0005 UINT16 2900");
    check(!encode(*d, "comfort_humidity_max", flt(15), ctx).ok, "SS-Z2N: comfort_humidity_max <= kept min is refused");
    bytes_are(encode(*d, "comfort_humidity_max", flt(16), ctx), wr(0x0006, 0x21, {0x40, 0x06}), "SS-Z2N: comfort_humidity_max 16 -> 0x0006 UINT16 1600");
    // A number only (utils.assertNumber): text is refused.
    check(!encode(*d, "comfort_temperature_min", str("20"), ctx).ok, "SS-Z2N: comfort_temperature_min '20' (text) is refused");
    // No kept pair: the write goes out (z2m: typeof cachedPair !== "number").
    kept_set({});
    bytes_are(encode(*d, "comfort_temperature_min", flt(50), ctx), wr(0x0004, 0x29, {0x88, 0x13}), "SS-Z2N: no kept max -> comfort_temperature_min 50 is written");
    // The frost threshold has no pair: written as m.numeric (Math.round(value * 100)).
    bytes_are(encode(*d, "frost_protection_temperature", flt(5), ctx), wr(0x6002, 0x29, {0xF4, 0x01}), "SS-Z2N: frost_protection_temperature 5 -> 0x6002 INT16 500");

    // m.battery({percentageReportingConfig: {1620, 1740, 2}}): reported and read.
    check(has_report(*d, 0x0001, 0x0021, 0x20, 1620, 1740, 2), "SS-Z2N reports battery % {1620, 1740, 2}");
    check(has_report(*d, 0x0402, 0x0000, 0x29, 120, 3600, 100) && has_report(*d, 0x0408, 0x0000, 0x21, 120, 3600, 300),
          "SS-Z2N keeps temperature {120, 3600, 100} and soil moisture {120, 3600, 300}");
    check(has_bind(*d, 0x0001) && has_bind(*d, 0x0402) && has_bind(*d, 0x0408) && has_bind(*d, 0x0020), "SS-Z2N binds battery, temperature, soil moisture, genPollCtrl");
    // setupConfigureForReporting reads every GET attribute: battery %, temperature, soil moisture, the 0xFC11 settings and hour statistics.
    check(rd(*d, 0x0001, {0x0021}) && rd(*d, 0x0402, {0x0000}) && rd(*d, 0x0408, {0x0000}), "SS-Z2N reads battery %, temperature, soil moisture");
    check(rd(*d, kEw, {0x2003, 0x2004, 0x202D, 0x0004, 0x0003, 0x0005, 0x0006, 0x6002, 0x202A, 0x202B, 0x202C,
                       0x2008, 0x2009, 0x200A, 0x200B, 0x200C, 0x200D}), "SS-Z2N reads the calibrations, interval, comfort / frost limits, enables and hour statistics");
    check(steps_small(*d), "SS-Z2N: no 0xFC11 read step over four attributes");
    // Existing decode stays.
    r = dispatch(*d, kEw, report({i16(0x2003, -50), u16(0x202D, 4), u8(0x202A, 1), i16(0x2008, 2345), u16(0x0005, 1500)}), ctx);
    check(approx(f_of(r, "temperature_calibration"), -0.5) && s_is(r, "measure_interval", "1_hour") && b_is(r, "temperature_threshold_enable", true) &&
              approx(f_of(r, "temperature_max_in_hour"), 23.45) && approx(f_of(r, "comfort_humidity_min"), 15.0), "SS-Z2N: the 0xFC11 decode is unchanged");
    r = dispatch(*d, 0x0001, report({u8(0x0021, 151), u8(0x0020, 30)}), ctx);
    check(approx(f_of(r, "battery"), 75.5) && !has(r, "voltage"), "SS-Z2N: battery % only");
    kept_set({});
}

// ── Several frames per write (RuntimeContext::tz_frame): frame 0 is the main one, 1..before go first, then after ──
struct Enc3 { bool ok = false; std::uint16_t cluster = 0; Bytes frame; TzReadBack rb{}; std::uint8_t before = 0, after = 0; };
Enc3 encode_n(const PreparedDefinition& d, const char* key, const Value& v, RuntimeContext& ctx, std::uint8_t frame_no) {
    Enc3 e{};
    std::uint8_t buf[96] = {};
    ctx.tz_frame = frame_no;
    const TzDispatchResult r = dispatch_to_zigbee(d, key, v, ctx, std::span<std::uint8_t>(buf, sizeof(buf)));
    ctx.tz_frame = 0;
    if (!r.ok) return e;
    e.ok = true; e.cluster = r.cluster_id; e.rb = r.read_back; e.before = r.frames_before; e.after = r.frames_after;
    e.frame.assign(buf, buf + r.frame_size);
    return e;
}
bool bytes_n(const Enc3& e, const Bytes& want, const char* what) {
    const bool ok = e.ok && e.frame == want;
    if (!ok) {
        std::printf("  %s: got %s:", what, e.ok ? "" : "(refused)");
        for (std::uint8_t b : e.frame) std::printf(" %02X", b);
        std::printf("\n");
    }
    check(ok, what);
    return ok;
}
// Write Attributes of an ARRAY of UINT8 (0x48, element type 0x20, count, elements): fc 0x10, tsn, 0x02, attr, 0x48, 0x20, count.
Bytes arr(std::uint16_t attr, const Bytes& el) {
    Bytes b{0x10, 0x00, 0x02, std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), 0x48, 0x20, std::uint8_t(el.size() & 0xFF), std::uint8_t(el.size() >> 8)};
    b.insert(b.end(), el.begin(), el.end());
    return b;
}
Rec array_rec(std::uint16_t attr, const Bytes& el) {   // an ARRAY attribute of a report (type 0x48, element type 0x20, count)
    Bytes v{0x20, std::uint8_t(el.size() & 0xFF), std::uint8_t(el.size() >> 8)};
    v.insert(v.end(), el.begin(), el.end());
    return {attr, 0x48, v};
}
struct CmdRec { bool called = false; std::uint8_t ep = 0; std::uint16_t cluster = 0; std::uint8_t cmd = 0; Bytes payload; std::uint8_t flags = 0;
                std::uint16_t manu = 0; std::uint8_t tsn = 0; };
CmdRec g_cmd_rec;
bool cmd_hook(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint8_t cmd, const std::uint8_t* p, std::uint8_t n, std::uint8_t flags,
              std::uint16_t manu, std::uint8_t tsn) {
    g_cmd_rec = {true, ep, cl, cmd, Bytes(p, p + n), flags, manu, tsn};
    return true;
}
bool is_state_only(const Enc& e) { return e.ok && e.frame.empty(); }

// ── SNZB-02UL remote sensor data (sonoffExtend.remoteSensorData, sonoff.ts:4237) and weather (:4358) ──
void t5_ul_remote_weather() {
    const PreparedDefinition* d = th("SNZB-02UL");
    if (!d) return;
    // Exposes: tz-only config rows; periodic_weather_updates is SET only.
    th_check(*d, {"remote_sensors_state", kSW, nullptr, 0, 0, 0});
    th_check(*d, {"remote_temperature", kSW, "°C", -20, 60, 0.1});
    th_check(*d, {"remote_humidity", kSW, "%", 5, 95, 0});
    th_check(*d, {"remote_pressure", kSW, "hPa", 700, 1100, 0.1});
    check(all_enum(find_expose(*d, "remote_sensors_state"), {"enable", "disable"}), "SNZB-02UL: remote_sensors_state enable / disable");
    for (const char* n : {"remote_sensors_state", "remote_temperature", "remote_humidity", "remote_pressure", "periodic_weather_updates", "weather"}) {
        const Expose* e = find_expose(*d, n);
        char what[100];
        std::snprintf(what, sizeof what, "SNZB-02UL: %s is a config expose", n);
        check(e && e->category == ExposeCategory::Config, what);
    }
    check(expose_is(*d, "periodic_weather_updates", Access::Set) && all_enum(find_expose(*d, "periodic_weather_updates"), {"enable"}),
          "SNZB-02UL: periodic_weather_updates is a set-only enum {enable}");
    check(expose_is(*d, "weather", kSW) && all_enum(find_expose(*d, "weather"), {"sunny", "partly_cloudy", "overcast", "rain", "snow", "windy"}),
          "SNZB-02UL: weather enum sunny .. windy");

    RuntimeContext& ctx = fresh_ctx();
    kept_set({});
    // remote_temperature: INT16 x100, one item [type 0, id 0, state 1 (enable), length 2, value] under the 0x601E array header
    // [01 01 00 03, L = 1 + item bytes, count] (buildItem / writePayload, sonoff.ts:4194-4222).
    bytes_are(encode(*d, "remote_temperature", flt(21.5), ctx), arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x07, 0x01, 0x00, 0x00, 0x01, 0x02, 0x66, 0x08}),
              "SNZB-02UL: remote_temperature 21.5 -> 0x601E [.. 00 00 01 02 66 08]");
    bytes_are(encode(*d, "remote_temperature", flt(-5.25), ctx), arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x07, 0x01, 0x00, 0x00, 0x01, 0x02, 0xF3, 0xFD}),
              "SNZB-02UL: remote_temperature -5.25 -> INT16 -525");
    bytes_are(encode(*d, "remote_humidity", flt(55.5), ctx), arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x07, 0x01, 0x01, 0x00, 0x01, 0x02, 0xAE, 0x15}),
              "SNZB-02UL: remote_humidity 55.5 -> type 1 UINT16 5550");
    bytes_are(encode(*d, "remote_pressure", flt(1013.2), ctx), arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x09, 0x01, 0x02, 0x00, 0x01, 0x04, 0xC8, 0x8B, 0x01, 0x00}),
              "SNZB-02UL: remote_pressure 1013.2 -> type 2 INT32 101320");
    // Values the Buffer write functions refuse (RangeError): INT16 / UINT16 / INT32 after x100.
    check(!encode(*d, "remote_temperature", flt(400), ctx).ok && !encode(*d, "remote_humidity", flt(-1), ctx).ok &&
              !encode(*d, "remote_humidity", flt(700), ctx).ok, "SNZB-02UL: a remote value that overflows its type is refused");
    check(!encode(*d, "remote_temperature", str("21.5"), ctx).ok, "SNZB-02UL: remote_temperature as text is refused");
    // remote_sensors_state: enable keeps the state only; disable writes three items with state 0 and no value.
    check(is_state_only(encode(*d, "remote_sensors_state", str("enable"), ctx)), "SNZB-02UL: remote_sensors_state enable sends nothing (state only)");
    bytes_are(encode(*d, "remote_sensors_state", str("disable"), ctx),
              arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x0D, 0x03, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00}),
              "SNZB-02UL: remote_sensors_state disable -> three items, state 0, no value");
    check(!encode(*d, "remote_sensors_state", str("sleep"), ctx).ok, "SNZB-02UL: remote_sensors_state 'sleep' is refused");
    // While the remote sources are disabled (kept state "disable") a value is only kept.
    kept_set({{"remote_sensors_state", "disable"}});
    check(is_state_only(encode(*d, "remote_temperature", flt(21.5), ctx)) && is_state_only(encode(*d, "remote_humidity", flt(50), ctx)) &&
              is_state_only(encode(*d, "remote_pressure", flt(1000), ctx)), "SNZB-02UL: values are state only while remote_sensors_state is disable");
    kept_set({{"remote_sensors_state", "enable"}});
    check(encode(*d, "remote_temperature", flt(21.5), ctx).ok && !encode(*d, "remote_temperature", flt(21.5), ctx).frame.empty(),
          "SNZB-02UL: enable -> the value goes out");
    kept_set({});

    // periodic_weather_updates: longitude 0x5016 = 114057900, latitude 0x5017 = 22543100 (INT32), one write of both.
    bytes_are(encode(*d, "periodic_weather_updates", str("enable"), ctx),
              Bytes{0x10, 0x00, 0x02, 0x16, 0x50, 0x2B, 0xAC, 0x62, 0xCC, 0x06, 0x17, 0x50, 0x2B, 0xFC, 0xFA, 0x57, 0x01},
              "SNZB-02UL: periodic_weather_updates -> 0x5016 / 0x5017 INT32 in one write");
    check(!encode(*d, "periodic_weather_updates", str("disable"), ctx).ok, "SNZB-02UL: periodic_weather_updates 'disable' is refused (only 'enable' exists)");
    // weather: a reply command (0x14, manufacturer 0x1286, no default response) [0x00, 0x01, value], sent to the device.
    const std::pair<const char*, std::uint8_t> kWeather[] = {{"sunny", 0}, {"partly_cloudy", 1}, {"overcast", 2}, {"rain", 3}, {"snow", 4}, {"windy", 5}};
    for (const auto& [w, v] : kWeather) {
        char what[100];
        std::snprintf(what, sizeof what, "SNZB-02UL: weather %s -> cmd 0x14 [00 01 %02X]", w, v);
        bytes_are(encode(*d, "weather", str(w), ctx), Bytes{0x15, 0x86, 0x12, 0x00, 0x14, 0x00, 0x01, v}, what);
    }
    check(!encode(*d, "weather", str("hail"), ctx).ok, "SNZB-02UL: weather 'hail' is refused");
    // The device's request (command 0x14, a 9-byte payload, type 0) is answered with [type, 0x01, kept weather or 0] and its TSN.
    ctx.configure_cmd = cmd_hook;
    const Bytes req{0x1D, 0x86, 0x12, 0x37, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};   // server to client, manufacturer code
    kept_set({{"weather", "snow"}});
    g_cmd_rec = {};
    dispatch(*d, kEw, req, ctx);
    check(g_cmd_rec.called && g_cmd_rec.cluster == kEw && g_cmd_rec.cmd == 0x14 && g_cmd_rec.payload == Bytes{0x00, 0x01, 0x04} &&
              g_cmd_rec.manu == 0x1286 && g_cmd_rec.tsn == 0x37 && (g_cmd_rec.flags & kStepFlagReplyTsn) && (g_cmd_rec.flags & kStepFlagDisableDefaultResponse) &&
              !(g_cmd_rec.flags & kStepFlagServerToClient) && !(g_cmd_rec.flags & kStepFlagProfileWide),
          "SNZB-02UL: the weather request is answered [00 01 snow] with its TSN, cluster-specific, manufacturer 0x1286, no default response");
    kept_set({});
    g_cmd_rec = {};
    dispatch(*d, kEw, req, ctx);
    check(g_cmd_rec.called && g_cmd_rec.payload == Bytes{0x00, 0x01, 0x00}, "SNZB-02UL: no weather chosen -> the reply says sunny (0)");
    g_cmd_rec = {};
    dispatch(*d, kEw, Bytes{0x1D, 0x86, 0x12, 0x38, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, ctx);   // 8 bytes
    check(!g_cmd_rec.called, "SNZB-02UL: a request payload that is not 9 bytes is not answered");
    g_cmd_rec = {};
    dispatch(*d, kEw, Bytes{0x1D, 0x86, 0x12, 0x39, 0x14, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, ctx);   // type 1
    check(!g_cmd_rec.called, "SNZB-02UL: a request of another type is not answered");
    g_cmd_rec = {};
    dispatch(*d, kEw, Bytes{0x1D, 0x86, 0x12, 0x3A, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, ctx);   // command 0x15
    check(!g_cmd_rec.called, "SNZB-02UL: another command id is not answered");
    ctx.configure_cmd = nullptr;
}

// ── SNZB-02DR2 remote source (sonoffExtend.snzb02dr2RemoteSource, sonoff.ts:1972) ──
void t5_dr2_remote_source() {
    const PreparedDefinition* d = th("SNZB-02DR2");
    if (!d) return;
    const char* const kStates[] = {"unbound", "online", "offline", "restored"};
    th_check(*d, {"remote_source_status", kSW, nullptr, 0, 0, 0});
    check(all_enum(find_expose(*d, "remote_source_status"), {"unbound", "using", "offline"}) &&
              find_expose(*d, "remote_source_status")->category == ExposeCategory::Config, "SNZB-02DR2: remote_source_status unbound / using / offline, config");
    for (int src = 1; src <= 2; ++src) {
        char n[48];
        std::snprintf(n, sizeof n, "source_%d_temperature", src);
        th_check(*d, {n, kSW, "°C", -20, 60, 0.1});
        std::snprintf(n, sizeof n, "source_%d_humidity", src);
        th_check(*d, {n, kSW, "%", 0, 99.9, 0.1});
        for (const char* m : {"temperature", "humidity"}) {
            std::snprintf(n, sizeof n, "source_%d_%s_state", src, m);
            const Expose* e = find_expose(*d, n);
            char what[160];
            std::snprintf(what, sizeof what, "SNZB-02DR2: %s enum unbound / online / offline / restored", n);
            check(e && e->access == kSW && all_enum(e, {kStates[0], kStates[1], kStates[2], kStates[3]}), what);
        }
    }
    RuntimeContext& ctx = fresh_ctx();
    kept_set({});

    // ── decode: 0x600E status, 0x601E items ──
    DispatchResult r = dispatch(*d, kEw, report({u8(0x600E, 1)}), ctx);
    check(s_is(r, "remote_source_status", "using"), "SNZB-02DR2: 0x600E 1 -> remote_source_status using");
    check(s_is(dispatch(*d, kEw, report({u8(0x600E, 0)}), ctx), "remote_source_status", "unbound") &&
              s_is(dispatch(*d, kEw, read_response({u8(0x600E, 2)}), ctx), "remote_source_status", "offline") &&
              !has(dispatch(*d, kEw, report({u8(0x600E, 3)}), ctx), "remote_source_status"), "SNZB-02DR2: 0x600E 0 / 2 / 3 -> unbound / offline / nothing");
    // two items: source 1 temperature 21.5 online, source 1 humidity 55 restored
    const Bytes two{0x01, 0x01, 0x00, 0x03, 0x0D, 0x02, 0x00, 0x00, 0x01, 0x02, 0x66, 0x08, 0x01, 0x00, 0x03, 0x02, 0x7C, 0x15};
    r = dispatch(*d, kEw, report({array_rec(0x601E, two)}), ctx);
    check(s_is(r, "source_1_temperature_state", "online") && approx(f_of(r, "source_1_temperature"), 21.5) &&
              s_is(r, "source_1_humidity_state", "restored") && approx(f_of(r, "source_1_humidity"), 55.0) &&
              s_is(r, "remote_source_status", "using") && !has(r, "source_2_temperature"), "SNZB-02DR2: 0x601E two items decode, status using (an online / restored item)");
    r = dispatch(*d, kEw, read_response({u8(0x600E, 2), array_rec(0x601E, two)}), ctx);
    check(s_is(r, "remote_source_status", "offline") && approx(f_of(r, "source_1_temperature"), 21.5),
          "SNZB-02DR2: a status in the same read response wins over the items'");
    // source 2 temperature -5.5 offline with a value: the state and the value both publish
    r = dispatch(*d, kEw, report({array_rec(0x601E, {0x01, 0x01, 0x00, 0x03, 0x07, 0x01, 0x00, 0x01, 0x02, 0x02, 0xDA, 0xFD})}), ctx);
    check(s_is(r, "source_2_temperature_state", "offline") && approx(f_of(r, "source_2_temperature"), -5.5) && !has(r, "remote_source_status"),
          "SNZB-02DR2: source 2 temperature -5.5 offline (INT16), no status from an offline item");
    // an empty list: status unbound (when the frame has none), every state unbound
    r = dispatch(*d, kEw, report({array_rec(0x601E, {0x01, 0x01, 0x00, 0x03, 0x01, 0x00})}), ctx);
    check(s_is(r, "remote_source_status", "unbound") && s_is(r, "source_1_temperature_state", "unbound") && s_is(r, "source_2_temperature_state", "unbound") &&
              s_is(r, "source_1_humidity_state", "unbound") && s_is(r, "source_2_humidity_state", "unbound"), "SNZB-02DR2: an empty item list -> all unbound");
    r = dispatch(*d, kEw, report({u8(0x600E, 1), array_rec(0x601E, {0x01, 0x01, 0x00, 0x03, 0x01, 0x00})}), ctx);
    check(s_is(r, "remote_source_status", "using") && s_is(r, "source_1_humidity_state", "unbound"), "SNZB-02DR2: an empty list keeps the status of 0x600E");
    // an unbound item: its state; z2m sets the value null, the hub keeps no null (the stale value stays)
    r = dispatch(*d, kEw, report({array_rec(0x601E, {0x01, 0x01, 0x00, 0x03, 0x05, 0x01, 0x00, 0x01, 0x00, 0x00})}), ctx);
    check(s_is(r, "source_2_temperature_state", "unbound") && !has(r, "source_2_temperature") && !has(r, "remote_source_status"),
          "SNZB-02DR2: an unbound item publishes its state only");
    // lists z2m's parser rejects publish nothing: wrong header, length byte, count, a humidity above 100.00, a duplicate
    for (const Bytes& bad : {Bytes{0x02, 0x01, 0x00, 0x03, 0x01, 0x00}, Bytes{0x01, 0x01, 0x00, 0x03, 0x02, 0x00},
                             Bytes{0x01, 0x01, 0x00, 0x03, 0x01, 0x05},
                             Bytes{0x01, 0x01, 0x00, 0x03, 0x07, 0x01, 0x01, 0x00, 0x01, 0x02, 0x11, 0x27},
                             Bytes{0x01, 0x01, 0x00, 0x03, 0x09, 0x02, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00},
                             Bytes{0x01, 0x01, 0x00, 0x03, 0x05, 0x01, 0x00, 0x00, 0x01, 0x01}}) {
        r = dispatch(*d, kEw, report({array_rec(0x601E, bad)}), ctx);
        check(!has(r, "remote_source_status") && !has(r, "source_1_temperature_state") && !has(r, "source_1_humidity_state") &&
                  !has(r, "source_2_temperature_state"), "SNZB-02DR2: a list z2m's parser rejects publishes nothing");
    }

    // ── encode ──
    // A value with the gate closed (no kept status): status using first (before frame), then the items = the cached snapshot
    // with the new item first; z2m reads 0x600E + 0x601E afterwards.
    const Bytes t21{0x01, 0x01, 0x00, 0x03, 0x07, 0x01, 0x00, 0x00, 0x01, 0x02, 0x66, 0x08};
    Enc3 m = encode_n(*d, "source_1_temperature", flt(21.5), ctx, 0);
    bytes_n(m, arr(0x601E, t21), "SNZB-02DR2: source_1_temperature 21.5 -> items [00 00 01 02 66 08]");
    check(m.before == 1 && m.after == 0 && m.rb.count == 2 && m.rb.cluster[0] == kEw && m.rb.attr[0] == 0x600E && m.rb.attr[1] == 0x601E,
          "SNZB-02DR2: one frame before (the gate), the read-back of 0x600E + 0x601E");
    bytes_n(encode_n(*d, "source_1_temperature", flt(21.5), ctx, 1), wr(0x600E, 0x20, {0x01}), "SNZB-02DR2: the frame before = write 0x600E using");
    // With the gate open (kept status using or offline): the items only.
    kept_set({{"remote_source_status", "using"}});
    m = encode_n(*d, "source_1_temperature", flt(21.5), ctx, 0);
    bytes_n(m, arr(0x601E, t21), "SNZB-02DR2: status using kept -> items only");
    check(m.before == 0 && m.after == 0 && m.rb.count == 2, "SNZB-02DR2: no extra frame when the status is using");
    kept_set({{"remote_source_status", "offline"}});
    check(encode_n(*d, "source_1_temperature", flt(21.5), ctx, 0).before == 0, "SNZB-02DR2: status offline kept -> the gate is open too");
    kept_set({{"remote_source_status", "unbound"}});
    check(encode_n(*d, "source_1_temperature", flt(21.5), ctx, 0).before == 1, "SNZB-02DR2: status unbound kept -> the gate is closed");
    // With the gate closed the kept items join the write (buildCachedRemoteSourceSnapshot): source 2 temperature (state online)
    // and source 1 humidity (a value, no state: online), in the order temperature 1, 2, humidity 1, 2.
    kept_set({{"source_2_temperature", "19.25"}, {"source_2_temperature_state", "online"}, {"source_1_humidity", "40"}});
    m = encode_n(*d, "source_1_temperature", flt(21.5), ctx, 0);
    bytes_n(m, arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x13, 0x03, 0x00, 0x00, 0x01, 0x02, 0x66, 0x08, 0x00, 0x01, 0x01, 0x02, 0x85, 0x07, 0x01, 0x00, 0x01, 0x02, 0xA0, 0x0F}),
            "SNZB-02DR2: the cached source 2 temperature and source 1 humidity join the write");
    check(m.before == 1, "SNZB-02DR2: ... after the status write (gate closed)");
    // With the gate open (status using) the item goes alone.
    kept_set({{"remote_source_status", "using"}, {"source_2_temperature", "19.25"}, {"source_2_temperature_state", "online"}, {"source_1_humidity", "40"}});
    m = encode_n(*d, "source_1_temperature", flt(21.5), ctx, 0);
    bytes_n(m, arr(0x601E, t21), "SNZB-02DR2: status using kept -> the new item alone, the cached ones stay on the device");
    check(m.before == 0, "SNZB-02DR2: ... no status write");
    // A cached item that is offline carries no value; an unbound one is left out; restored keeps its value.
    kept_set({{"source_1_temperature_state", "offline"}, {"source_2_humidity", "50.5"}, {"source_2_humidity_state", "restored"},
              {"source_1_humidity_state", "unbound"}});
    bytes_n(encode_n(*d, "source_1_temperature", flt(-5.5), ctx, 0),
            arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x0D, 0x02, 0x00, 0x00, 0x01, 0x02, 0xDA, 0xFD, 0x01, 0x01, 0x03, 0x02, 0xBA, 0x13}),
            "SNZB-02DR2: an unbound cached item is left out, a restored one keeps its value");
    kept_set({{"source_2_temperature_state", "offline"}});
    bytes_n(encode_n(*d, "source_1_humidity", flt(40), ctx, 0),
            arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x0B, 0x02, 0x01, 0x00, 0x01, 0x02, 0xA0, 0x0F, 0x00, 0x01, 0x02, 0x00}),
            "SNZB-02DR2: an offline cached item goes without a value");
    // A state key writes one item with no value.
    kept_set({{"remote_source_status", "using"}});
    bytes_n(encode_n(*d, "source_1_humidity_state", str("offline"), ctx, 0), arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x05, 0x01, 0x01, 0x00, 0x02, 0x00}),
            "SNZB-02DR2: source_1_humidity_state offline -> item [01 00 02 00]");
    bytes_n(encode_n(*d, "source_2_temperature_state", str("unbound"), ctx, 0), arr(0x601E, {0x01, 0x01, 0x00, 0x03, 0x05, 0x01, 0x00, 0x01, 0x00, 0x00}),
            "SNZB-02DR2: source_2_temperature_state unbound -> item [00 01 00 00]");
    // remote_source_status: unbound / offline write 0x600E only; using writes it, then the cached items when there are any.
    kept_set({});
    m = encode_n(*d, "remote_source_status", str("unbound"), ctx, 0);
    bytes_n(m, wr(0x600E, 0x20, {0x00}), "SNZB-02DR2: remote_source_status unbound -> 0x600E 0");
    check(m.before == 0 && m.after == 0 && m.rb.count == 2, "SNZB-02DR2: ... and reads 0x600E + 0x601E back");
    bytes_n(encode_n(*d, "remote_source_status", str("offline"), ctx, 0), wr(0x600E, 0x20, {0x02}), "SNZB-02DR2: remote_source_status offline -> 0x600E 2");
    m = encode_n(*d, "remote_source_status", str("using"), ctx, 0);
    bytes_n(m, wr(0x600E, 0x20, {0x01}), "SNZB-02DR2: remote_source_status using, nothing cached -> 0x600E 1 only");
    check(m.before == 0, "SNZB-02DR2: ... no items to follow");
    kept_set({{"source_1_temperature", "21.5"}, {"source_1_temperature_state", "online"}});
    m = encode_n(*d, "remote_source_status", str("using"), ctx, 0);
    bytes_n(m, arr(0x601E, t21), "SNZB-02DR2: remote_source_status using with a cached item -> the items are the main frame");
    check(m.before == 1, "SNZB-02DR2: ... after the status write");
    bytes_n(encode_n(*d, "remote_source_status", str("using"), ctx, 1), wr(0x600E, 0x20, {0x01}), "SNZB-02DR2: ... which is 0x600E 1");
    // Refused (z2m throws): out of range values, a non-number, an unknown word.
    kept_set({});
    check(!encode(*d, "source_1_temperature", flt(60.01), ctx).ok && !encode(*d, "source_1_temperature", flt(-20.01), ctx).ok &&
              !encode(*d, "source_1_humidity", flt(100), ctx).ok && !encode(*d, "source_1_humidity", flt(-0.01), ctx).ok,
          "SNZB-02DR2: temperature outside -20..60 and humidity outside 0..99.9 are refused");
    check(encode(*d, "source_1_temperature", flt(60), ctx).ok && encode(*d, "source_1_temperature", flt(-20), ctx).ok && encode(*d, "source_2_humidity", flt(99.9), ctx).ok &&
              encode(*d, "source_2_humidity", flt(0), ctx).ok, "SNZB-02DR2: the range ends are accepted");
    check(!encode(*d, "source_1_temperature", str("21"), ctx).ok && !encode(*d, "source_1_temperature_state", str("lost"), ctx).ok &&
              !encode(*d, "remote_source_status", str("on"), ctx).ok && !encode(*d, "source_1_humidity_state", flt(1), ctx).ok,
          "SNZB-02DR2: text for a number, an unknown state / status word, a number for a word are refused");
    // A cached value that no longer encodes (z2m's encodeRemoteSourceValue throws) refuses the write.
    kept_set({{"source_2_temperature", "75"}, {"source_2_temperature_state", "online"}});
    check(!encode(*d, "source_1_temperature", flt(21.5), ctx).ok, "SNZB-02DR2: a cached value out of range refuses the write (gate closed)");
    kept_set({{"remote_source_status", "using"}, {"source_2_temperature", "75"}, {"source_2_temperature_state", "online"}});
    check(encode(*d, "source_1_temperature", flt(21.5), ctx).ok, "SNZB-02DR2: ... an open gate does not look at the cache");
    kept_set({});
}

// ═══════════════════════════════════════════════════════════════════════
// Task 6: SONOFF relays, switches, dimmer, curtain and the remaining small rows: ZBMicro, ZBMINIR2, ZBM5-1C / 2C / 3C,
// MINI-ZBRBS, MINI-ZB2GS / -L, MINI-ZBDIM, MINI-ZB1GS / 1GSP / 1GP, BASIC-ZB1GSP, S61SZBTPB, SNZB-06P24, SNZB-09P,
// SNZB-03PR2, SNZT-03P, SWV-*. Bytes and values come from sonoff.ts / modernExtend.ts (v26.139.0): m.onOff, m.binary,
// m.numeric, m.enumLookup, sonoffExtend.*, and herdsman's writeCharStr / cluster table, never from the code under test.
// The final on-device configure is what counts: the definition's configure runs first (index.ts:296), then each extend's
// (m.onOff {MIN, MAX, 1} = {0, 65000, 1} replaces an earlier {1, 1800, 0}).
// ═══════════════════════════════════════════════════════════════════════
Rec u16r(std::uint16_t a, std::uint16_t v) { return {a, 0x21, {std::uint8_t(v & 0xFF), std::uint8_t(v >> 8)}}; }
Rec e8(std::uint16_t a, std::uint8_t v) { return {a, 0x30, {v}}; }
Rec bm8(std::uint16_t a, std::uint8_t v) { return {a, 0x18, {v}}; }
Rec i16r(std::uint16_t a, std::int16_t v) { return {a, 0x29, {std::uint8_t(v & 0xFF), std::uint8_t((v >> 8) & 0xFF)}}; }
// A manufacturer-specific (0x1286) attribute report: fc 0x1C, code, tsn, 0x0A.
Bytes mreport(std::initializer_list<Rec> recs) {
    Bytes b{0x1C, 0x86, 0x12, 0x01, 0x0A};
    for (const Rec& r : recs) {
        b.push_back(std::uint8_t(r.attr)); b.push_back(std::uint8_t(r.attr >> 8)); b.push_back(r.type);
        b.insert(b.end(), r.val.begin(), r.val.end());
    }
    return b;
}
bool has_report_ep(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cl, std::uint16_t at, std::uint8_t type,
                   std::uint16_t mn, std::uint16_t mx, std::uint32_t ch) {
    for (std::size_t i = 0; i < d.reports_count; ++i) {
        const ReportingSpec& r = d.reports[i];
        if (r.endpoint == ep && r.cluster_id == cl && r.attr_id == at && r.attr_type == type && r.min_interval == mn &&
            r.max_interval == mx && r.reportable_change == ch && r.manufacturer_code == 0) return true;
    }
    return false;
}
unsigned report_count(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cl, std::uint16_t at) {
    unsigned n = 0;
    for (std::size_t i = 0; i < d.reports_count; ++i)
        n += d.reports[i].endpoint == ep && d.reports[i].cluster_id == cl && d.reports[i].attr_id == at;
    return n;
}
bool has_bind_ep(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cl) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cl) return true;
    return false;
}
// A Read step of `cl` carrying manufacturer code `manu` that lists every id, on endpoint `ep` (0: the every-endpoint read).
bool reads_ep(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cl, std::initializer_list<std::uint16_t> ids,
              std::uint16_t manu = 0) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || s.cluster_id != cl || s.manu_code != manu) continue;
        const bool every = s.endpoint == 0 && (s.flags & kStepFlagEveryEndpoint);
        if (ep == 0 ? !every : (s.endpoint != ep && !every)) continue;
        bool all = true;
        for (std::uint16_t id : ids) {
            bool found = false;
            for (std::size_t k = 0; k + 1 < s.payload_len; k += 2) found = found || (s.payload[k] | (s.payload[k + 1] << 8)) == id;
            all = all && found;
        }
        if (all) return true;
    }
    return false;
}
// No Read step lists `id` of `cl` (any endpoint, any manufacturer code).
bool never_reads(const PreparedDefinition& d, std::uint16_t cl, std::uint16_t id) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op != ConfigStepOp::Read || s.cluster_id != cl) continue;
        for (std::size_t k = 0; k + 1 < s.payload_len; k += 2)
            if ((s.payload[k] | (s.payload[k + 1] << 8)) == id) return false;
    }
    return true;
}
// Every 0xFC11 Read step lists at most `max_ids` attributes (z2m reads in chunks of four; one answer fits one APS frame).
bool steps_at_most(const PreparedDefinition& d, std::size_t max_ids) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i)
        if (d.config_steps[i].op == ConfigStepOp::Read && d.config_steps[i].cluster_id == kEw && d.config_steps[i].payload_len > 2 * max_ids)
            return false;
    return true;
}
bool whitelabel_is(const PreparedDefinition& d, const char* vendor, const char* model) {
    for (std::size_t i = 0; i < d.white_labels_count; ++i)
        if (std::strcmp(d.white_labels[i].vendor, vendor) == 0 && std::strcmp(d.white_labels[i].model, model) == 0) return true;
    return false;
}
unsigned models_lists(const char* model) {   // registered definitions that list `model` as a Zigbee model
    unsigned n = 0;
    for (const PreparedDefinition* d : sonoff_all())
        for (std::size_t i = 0; i < d->zigbee_models_count; ++i) n += d->zigbee_models[i] && std::strcmp(d->zigbee_models[i], model) == 0;
    return n;
}
const PreparedDefinition* t6(const char* model) {
    const PreparedDefinition* d = resolve(model);
    if (!d) { char w[80]; std::snprintf(w, sizeof w, "T6: %s resolves", model); check(false, w); }
    return d;
}
// A numeric expose: access, unit and, when mx > mn, bounds and step.
void t6_num(const PreparedDefinition& d, const char* name, Access a, const char* unit, double mn, double mx, double step) {
    char what[160];
    const Expose* e = find_expose(d, name);
    std::snprintf(what, sizeof what, "%s: expose %s numeric, access", d.model, name);
    check(e && e->type == ExposeType::Numeric && e->access == a, what);
    if (!e) return;
    if (unit) {
        std::snprintf(what, sizeof what, "%s: %s unit %s", d.model, name, unit);
        check(e->unit && std::strcmp(e->unit, unit) == 0, what);
    }
    if (mx > mn) {
        std::snprintf(what, sizeof what, "%s: %s bounds %g..%g step %g", d.model, name, mn, mx, step);
        check(approx(expose_min(*e), mn, 1e-9) && approx(expose_max(*e), mx, 1e-9) && approx(expose_step(*e), step, 1e-9), what);
    }
}
void t6_exp(const PreparedDefinition& d, std::initializer_list<std::pair<const char*, Access>> list) {
    for (const auto& [name, acc] : list) {
        char what[120];
        std::snprintf(what, sizeof what, "%s: expose %s (access)", d.model, name);
        check(expose_is(d, name, acc), what);
    }
}
void t6_cfg(const PreparedDefinition& d, const char* name) {
    const Expose* e = find_expose(d, name);
    char what[120];
    std::snprintf(what, sizeof what, "%s: %s is a config expose", d.model, name);
    check(e && e->category == ExposeCategory::Config, what);
}
constexpr Access kT6S = Access::State, kT6SW = Access::StateSet, kT6W = Access::Set;
const Bytes kNoFrame;
// Write Attributes, default response requested (z2m defaultResponseOptions): fc 0x00.
Bytes wrd(std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> val) {
    Bytes b{0x00, 0x00, 0x02, std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type};
    b.insert(b.end(), val.begin(), val.end());
    return b;
}
bool d_vendor_is(const char* model, const char* vendor) {
    const PreparedDefinition* d = resolve(model);
    return d && d->vendor && std::strcmp(d->vendor, vendor) == 0;
}
const char* const kDetachAll = "\x1D{\"detach_relay_outlet1\":\"%s\",\"detach_relay_outlet2\":\"%s\",\"detach_relay_outlet3\":\"%s\"}";
bool detach_is(const DispatchResult& r, const char* a, const char* b, const char* c) {
    char want[160];
    std::snprintf(want, sizeof want, kDetachAll, a, b, c);
    return s_is(r, "detach_relay_mode", want);
}

// ── ZBMicro (sonoff.ts:11640): m.onOff, rf_turbo_mode (radioPowerWithManuCode, code 0x1286), inching_control_set ──
void t6_zbmicro() {
    const PreparedDefinition* d = t6("ZBMicro");
    if (!d) return;
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    t6_exp(*d, {{"state", kT6SW}, {"power_on_behavior", kT6SW}, {"rf_turbo_mode", kT6SW}, {"inching_control_set", kT6W}});
    t6_cfg(*d, "rf_turbo_mode");
    const Expose* rf = find_expose(*d, "rf_turbo_mode");
    check(rf && rf->type == ExposeType::Binary && rf->description && std::strcmp(rf->description, "Enable/disable Radio power turbo mode") == 0,
          "ZBMicro: rf_turbo_mode is a binary with z2m's description");
    check(d->vendor && std::strcmp(d->vendor, "SONOFF") == 0, "ZBMicro: vendor SONOFF");
    // m.binary valueOn [true, 0x14]: only 0x14 is true; it must come with manufacturer code 0x1286 (radioPowerWithManuCode).
    check(b_is(dispatch(*d, kEw, mreport({i16r(0x0012, 0x14)}), ctx), "rf_turbo_mode", true), "ZBMicro: 0x0012 = 0x14 with code 0x1286 -> rf_turbo_mode true");
    check(b_is(dispatch(*d, kEw, mreport({i16r(0x0012, 0x09)}), ctx), "rf_turbo_mode", false), "ZBMicro: 0x0012 = 0x09 -> false");
    check(b_is(dispatch(*d, kEw, mreport({i16r(0x0012, 0x05)}), ctx), "rf_turbo_mode", false), "ZBMicro: any value but 0x14 is false");
    check(!has(dispatch(*d, kEw, report({i16r(0x0012, 0x14)}), ctx), "rf_turbo_mode"),
          "ZBMicro: a 0x0012 report without the manufacturer code is radioPower, not rf_turbo_mode (nothing published)");
    // Write with the manufacturer code and default responses (manufacturerOptions): fc 0x04, 0x1286, tsn, 0x02, 0x0012 INT16.
    bytes_are(encode(*d, "rf_turbo_mode", yes(), ctx), Bytes{0x04, 0x86, 0x12, 0x00, 0x02, 0x12, 0x00, 0x29, 0x14, 0x00}, "ZBMicro rf_turbo_mode true");
    Value no{}; no.type = ValueType::Bool; no.b = false;
    bytes_are(encode(*d, "rf_turbo_mode", no, ctx), Bytes{0x04, 0x86, 0x12, 0x00, 0x02, 0x12, 0x00, 0x29, 0x09, 0x00}, "ZBMicro rf_turbo_mode false");
    // inchingControlSet() default maxTime 3599.5.
    const Bytes head{0x05, 0x86, 0x12, 0x00, 0x01};
    bytes_are(encode(*d, "inching_control_set", str("{\"inching_control\":\"ENABLE\",\"inching_time\":1,\"inching_mode\":\"ON\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x81, 0x00, 0x02, 0x00, 0x00, 0x00, 0x12}), "ZBMicro inching 1 s");
    check(!encode(*d, "inching_control_set", str("{\"inching_time\":3600}"), ctx).ok, "ZBMicro inching above 3599.5 refused");
    // Configure: the definition binds genOnOff only; its onOff {1, 1800, 0} is replaced by m.onOff's {0, 65000, 1}.
    check(has_bind_ep(*d, 1, 0x0006) && !has_bind_ep(*d, 1, kEw), "ZBMicro binds genOnOff only");
    check(has_report_ep(*d, 1, 0x0006, 0x0000, 0x10, 0, 65000, 1) && report_count(*d, 1, 0x0006, 0x0000) == 1,
          "ZBMicro reports onOff {0, 65000, 1} (m.onOff after the definition's {1, 1800, 0}), once");
    check(reads_ep(*d, 1, 0x0006, {0x0000, 0x4003}) && reads_ep(*d, 1, kEw, {0x0012}, 0x1286),
          "ZBMicro reads onOff / startUpOnOff and radioPowerWithManuCode (code 0x1286)");
}

// ── ZBMINIR2 (sonoff.ts:11669): model ZBMINIR2, white label MINI-ZBD, eight settings ──
// The same converters, exposes and configure for the unit that reports modelID `id` (ZBMINIR2 or MINI-ZBD).
void t6_zbminir2_checks(const PreparedDefinition* d, const char* id) {
    (void)id;
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    t6_exp(*d, {{"state", kT6SW}, {"power_on_behavior", kT6SW}, {"network_indicator", kT6SW}, {"turbo_mode", kT6SW},
                {"delayed_power_on_state", kT6SW}, {"delayed_power_on_time", kT6SW}, {"detach_relay_mode", kT6SW},
                {"external_trigger_mode", kT6SW}, {"inching_control_set", kT6W}, {"action", kT6S}});
    t6_num(*d, "delayed_power_on_time", kT6SW, "seconds", 0.5, 3599.5, 0.5);
    const Expose* dt = find_expose(*d, "detach_relay_mode");
    check(dt && dt->type == ExposeType::Binary && dt->description && std::strcmp(dt->description, "Enable/Disable detach relay mode") == 0,
          "ZBMINIR2: detach_relay_mode is a plain binary (0x0017), not the 0x0019 composite");
    const Expose* ni = find_expose(*d, "network_indicator");
    check(ni && ni->description && std::strcmp(ni->description, "Network indicator Settings, turn off/turn on the online network indicator.") == 0,
          "ZBMINIR2: network_indicator description as z2m");
    for (const char* n : {"network_indicator", "turbo_mode", "delayed_power_on_state", "delayed_power_on_time", "detach_relay_mode", "external_trigger_mode"})
        t6_cfg(*d, n);
    check(all_enum(find_expose(*d, "external_trigger_mode"), {"edge", "pulse", "following(off)", "following(on)"}),
          "ZBMINIR2: external_trigger_mode values");
    // Decode (each from its m.binary / m.numeric / externalSwitchTriggerMode converter).
    DispatchResult r = dispatch(*d, kEw, report({boolean(0x0001, 1), i16r(0x0012, 0x14), boolean(0x0014, 1), u16r(0x0015, 7), boolean(0x0017, 1)}), ctx);
    check(b_is(r, "network_indicator", true) && b_is(r, "turbo_mode", true) && b_is(r, "delayed_power_on_state", true) &&
              approx(f_of(r, "delayed_power_on_time"), 3.5) && b_is(r, "detach_relay_mode", true),
          "ZBMINIR2 decodes network_indicator / turbo_mode / delayed_power_on_* (time / 2) / detach_relay_mode (0x0017, plain key)");
    r = dispatch(*d, kEw, report({boolean(0x0001, 0), i16r(0x0012, 0x09), boolean(0x0014, 0), boolean(0x0017, 0)}), ctx);
    check(b_is(r, "network_indicator", false) && b_is(r, "turbo_mode", false) && b_is(r, "delayed_power_on_state", false) &&
              b_is(r, "detach_relay_mode", false), "ZBMINIR2: the off values");
    check(s_is(dispatch(*d, kEw, report({u8(0x0016, 130)}), ctx), "external_trigger_mode", "following(on)") &&
              s_is(dispatch(*d, kEw, report({u8(0x0016, 7)}), ctx), "external_trigger_mode", "edge"),
          "ZBMINIR2: external_trigger_mode 130 -> following(on), an unknown value -> edge");
    check(s_is(dispatch(*d, kEw, report({u8(0x0028, 2)}), ctx), "action", "double_click"), "ZBMINIR2: the external switch action stays");
    check(s_is(dispatch(*d, kOnOff, report({e8(0x4003, 1)}), ctx), "power_on_behavior", "on"), "ZBMINIR2: power_on_behavior decodes (m.onOff)");
    // Writes: m.binary / m.numeric (fc 0x10), externalSwitchTriggerMode with default responses (fc 0x00).
    bytes_are(encode(*d, "network_indicator", yes(), ctx), wr(0x0001, 0x10, {1}), "ZBMINIR2 network_indicator");
    bytes_are(encode(*d, "turbo_mode", yes(), ctx), wr(0x0012, 0x29, {0x14, 0x00}), "ZBMINIR2 turbo_mode (no manufacturer code)");
    bytes_are(encode(*d, "delayed_power_on_state", yes(), ctx), wr(0x0014, 0x10, {1}), "ZBMINIR2 delayed_power_on_state");
    bytes_are(encode(*d, "delayed_power_on_time", flt(1.5), ctx), wr(0x0015, 0x21, {3, 0}), "ZBMINIR2 delayed_power_on_time 1.5 s = 3");
    bytes_are(encode(*d, "detach_relay_mode", yes(), ctx), wr(0x0017, 0x10, {1}), "ZBMINIR2 detach_relay_mode true");
    bytes_are(encode(*d, "external_trigger_mode", str("pulse"), ctx), wrd(0x0016, 0x20, {1}), "ZBMINIR2 external_trigger_mode pulse, default response");
    bytes_are(encode(*d, "power_on_behavior", str("on"), ctx), wr(0x4003, 0x30, {1}), "ZBMINIR2 power_on_behavior on");
    check(encode(*d, "inching_control_set", str("{\"inching_time\":3599.5}"), ctx).ok && !encode(*d, "inching_control_set", str("{\"inching_time\":3600}"), ctx).ok,
          "ZBMINIR2 inching 0.5..3599.5");
    // Configure: binds genOnOff + 0xFC11; m.onOff has configureReporting false, so the definition's {1, 1800, 0} stays.
    check(has_bind_ep(*d, 1, 0x0006) && has_bind_ep(*d, 1, kEw), "ZBMINIR2 binds genOnOff and 0xFC11");
    check(has_report_ep(*d, 1, 0x0006, 0x0000, 0x10, 1, 1800, 0) && report_count(*d, 1, 0x0006, 0x0000) == 1, "ZBMINIR2 reports onOff {1, 1800, 0}, once");
    check(reads_ep(*d, 1, kEw, {0x0016}) && reads_ep(*d, 1, kEw, {0x0001, 0x0012, 0x0014, 0x0015}) && reads_ep(*d, 1, kEw, {0x0017}),
          "ZBMINIR2 reads externalTriggerMode and the m.binary / m.numeric attributes");
    check(never_reads(*d, 0x0006, 0x4003), "ZBMINIR2: no startUpOnOff read (m.onOff configureReporting false)");
    check(steps_at_most(*d, 4), "ZBMINIR2: no 0xFC11 read step over four attributes");
}
// z2m: model ZBMINIR2 (white label MINI-ZBD) for a ZBMINIR2 unit, and the white label's own model "MINI-ZBD" for a unit that
// reports modelID MINI-ZBD (findByDevice replaces `model` by the fingerprint match, index.ts:508-518): two definitions, one set of
// converters. A MINI-ZBD unit keeps the name it had before this round.
void t6_zbminir2() {
    const PreparedDefinition* r2 = t6("ZBMINIR2");
    const PreparedDefinition* zbd = t6("MINI-ZBD");
    if (!r2 || !zbd) return;
    check(r2 != zbd, "ZBMINIR2 / MINI-ZBD: one definition per Zigbee model id");
    check(std::strcmp(r2->model, "ZBMINIR2") == 0, "ZBMINIR2: model name ZBMINIR2 (z2m)");
    check(std::strcmp(zbd->model, "MINI-ZBD") == 0, "MINI-ZBD: the unit keeps z2m's white-label model name MINI-ZBD");
    check(whitelabel_is(*r2, "SONOFF", "MINI-ZBD"), "ZBMINIR2: white label {SONOFF, MINI-ZBD}");
    check(models_lists("ZBMINIR2") == 1 && models_lists("MINI-ZBD") == 1, "ZBMINIR2 / MINI-ZBD: each id is listed by one registered definition");
    check(r2->vendor && zbd->vendor && std::strcmp(r2->vendor, "SONOFF") == 0 && std::strcmp(zbd->vendor, "SONOFF") == 0, "ZBMINIR2 / MINI-ZBD: vendor SONOFF");
    t6_zbminir2_checks(r2, "ZBMINIR2");
    t6_zbminir2_checks(zbd, "MINI-ZBD");
}

// ── ZBM5-1C / 2C / 3C (sonoff.ts:11738-11897) ──
void t6_zbm5() {
    // One registered definition per Zigbee model id: "ZBM5-1C-120" was listed by two.
    check(models_lists("ZBM5-1C-120") == 1 && models_lists("ZBM5-1C-80/86") == 1, "ZBM5-1C: each model id is listed by one registered definition");
    const PreparedDefinition* c120 = t6("ZBM5-1C-120");
    const PreparedDefinition* c86 = t6("ZBM5-1C-80/86");
    if (!c120 || !c86) return;
    check(c120 != c86 && std::strcmp(c120->model, "ZBM5-1C-120") == 0 && std::strcmp(c86->model, "ZBM5-1C-80/86") == 0,
          "ZBM5-1C: the 120 and the 80/86 definitions keep their model names");
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    for (const PreparedDefinition* d : {c120, c86}) {
        t6_exp(*d, {{"state", kT6SW}, {"power_on_behavior", kT6SW}, {"device_work_mode", kT6S}, {"network_indicator", kT6SW},
                    {"detach_relay_mode", kT6SW}, {"action", kT6S}});
        char what[120];
        std::snprintf(what, sizeof what, "%s: action enum is toggle only", d->model);
        check(all_enum(find_expose(*d, "action"), {"toggle"}), what);
        std::snprintf(what, sizeof what, "%s: no per-channel suffix (one gang)", d->model);
        check(d->endpoint_map_count == 0 && !find_expose(*d, "state_l1"), what);
        DispatchResult r = dispatch(*d, kEw, report({u8(0x0018, 1), boolean(0x0001, 1), bm8(0x0019, 0x01)}), ctx);
        std::snprintf(what, sizeof what, "%s decodes device_work_mode / network_indicator / detach_relay_mode", d->model);
        check(s_is(r, "device_work_mode", "Zigbee router") && b_is(r, "network_indicator", true) && detach_is(r, "ENABLE", "DISABLE", "DISABLE"), what);
        r = dispatch(*d, kOnOff, Bytes{0x01, 0x05, 0x02}, ctx);   // the external switch's genOnOff toggle command
        std::snprintf(what, sizeof what, "%s: genOnOff toggle -> action toggle", d->model);
        check(s_is(r, "action", "toggle"), what);
        r = dispatch(*d, kOnOff, report({boolean(0x0000, 1)}), ctx);
        std::snprintf(what, sizeof what, "%s: onOff -> state ON", d->model);
        check(s_is(r, "state", "ON") || b_is(r, "state", true), what);
        // detach_relay_mode {detach_relay_outlet1} on 0x0019 BITMAP8, default response; an outlet the object leaves out is 0.
        std::snprintf(what, sizeof what, "%s detach outlet1 ENABLE", d->model);
        bytes_are(encode(*d, "detach_relay_mode", str("{\"detach_relay_outlet1\":\"ENABLE\"}"), ctx), wrd(0x0019, 0x18, {0x01}), what);
        std::snprintf(what, sizeof what, "%s detach outlet1 DISABLE", d->model);
        bytes_are(encode(*d, "detach_relay_mode", str("{\"detach_relay_outlet1\":\"DISABLE\"}"), ctx), wrd(0x0019, 0x18, {0x00}), what);
        std::snprintf(what, sizeof what, "%s binds genOnOff + 0xFC11 on endpoint 1", d->model);
        check(has_bind_ep(*d, 1, 0x0006) && has_bind_ep(*d, 1, kEw), what);
        std::snprintf(what, sizeof what, "%s reports onOff {0, 65000, 1} (m.onOff after {1, 1800, 0}), once", d->model);
        check(has_report_ep(*d, 1, 0x0006, 0x0000, 0x10, 0, 65000, 1) && report_count(*d, 1, 0x0006, 0x0000) == 1, what);
        std::snprintf(what, sizeof what, "%s reads onOff / startUpOnOff and 0xFC11 0x0010 / 0x0018 / 0x0019, 0x0001", d->model);
        check(reads_ep(*d, 1, 0x0006, {0x0000, 0x4003}) && reads_ep(*d, 1, kEw, {0x0010, 0x0018, 0x0019}) && reads_ep(*d, 1, kEw, {0x0001}), what);
        std::snprintf(what, sizeof what, "%s: no 0xFC11 read step over four attributes", d->model);
        check(steps_at_most(*d, 4), what);
    }
    // 2C / 3C: onOff {0, 65000, 1} on every endpoint, genOnOff reads on each, the 0xFC11 reads on endpoint 1.
    struct Unit { const char* model; std::uint8_t eps; };
    for (const Unit& u : {Unit{"ZBM5-2C-120", 2}, Unit{"ZBM5-2C-80/86", 2}, Unit{"ZBM5-3C-120", 3}, Unit{"ZBM5-3C-80/86", 3}}) {
        const PreparedDefinition* d = t6(u.model);
        if (!d) continue;
        char what[140];
        for (std::uint8_t ep = 1; ep <= u.eps; ++ep) {
            std::snprintf(what, sizeof what, "%s endpoint %u: onOff {0, 65000, 1}, once, and the genOnOff read", u.model, unsigned(ep));
            check(has_report_ep(*d, ep, 0x0006, 0x0000, 0x10, 0, 65000, 1) && report_count(*d, ep, 0x0006, 0x0000) == 1 &&
                      reads_ep(*d, ep, 0x0006, {0x0000, 0x4003}), what);
        }
        std::snprintf(what, sizeof what, "%s reads 0xFC11 0x0010 / 0x0018 / 0x0019 and 0x0001", u.model);
        check(reads_ep(*d, 1, kEw, {0x0010, 0x0018, 0x0019}) && reads_ep(*d, 1, kEw, {0x0001}) && steps_at_most(*d, 4), what);
    }
    check(d_vendor_is("ZBM5-2C-120", "SONOFF") && d_vendor_is("ZBM5-3C-120", "SONOFF") && d_vendor_is("ZBM5-1C-120", "SONOFF"), "ZBM5: vendor SONOFF");
}

// ── detach_relay_mode clears the outlets the object leaves out (sonoff.ts:5204-5218: value[x] === "ENABLE") ──
void t6_detach_clears() {
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    const PreparedDefinition* two = t6("MINI-ZB2GS");
    const PreparedDefinition* three = t6("ZBM5-3C-120");
    const PreparedDefinition* l = t6("MINI-ZB2GS-L");
    if (!two || !three || !l) return;
    static RuntimeStore<2> store{};
    ctx.store = &store; ctx.store_get = &RuntimeStore<2>::get; ctx.device_index = 0;
    // The device reported outlet 2 (and 3) on; a write that names only outlet 1 clears the others, as z2m's does.
    dispatch(*two, kEw, report({bm8(0x0019, 0x06)}), ctx);
    bytes_are(encode(*two, "detach_relay_mode", str("{\"detach_relay_outlet1\":\"ENABLE\"}"), ctx), wrd(0x0019, 0x18, {0x01}),
              "MINI-ZB2GS detach: an outlet left out is cleared, not kept");
    dispatch(*three, kEw, report({bm8(0x0019, 0x05)}), ctx);
    bytes_are(encode(*three, "detach_relay_mode", str("{\"detach_relay_outlet2\":true}"), ctx), wrd(0x0019, 0x18, {0x02}),
              "ZBM5-3C detach: outlets 1 and 3 left out are cleared");
    bytes_are(encode(*three, "detach_relay_mode", str("{\"detach_relay_outlet1\":\"ENABLE\",\"detach_relay_outlet3\":\"ENABLE\"}"), ctx),
              wrd(0x0019, 0x18, {0x05}), "ZBM5-3C detach: outlets 1 + 3");
    bytes_are(encode(*l, "detach_relay_mode", str("{\"detach_relay_outlet2\":\"ENABLE\",\"detach_relay_outlet1\":\"DISABLE\"}"), ctx),
              wrd(0x0019, 0x18, {0x02}), "MINI-ZB2GS-L detach: DISABLE and ENABLE");
    bytes_are(encode(*l, "detach_relay_mode", str("{}"), ctx), wrd(0x0019, 0x18, {0x00}), "MINI-ZB2GS-L detach: an empty object clears every outlet");
    check(!encode(*l, "detach_relay_mode", str("{\"detach_relay_outlet1\":\"maybe\"}"), ctx).ok, "detach: an unknown word is still refused");
    ctx.store = nullptr; ctx.store_get = nullptr; ctx.device_index = 0;
}

// ── MINI-ZBRBS (sonoff.ts:11898): roller shutter ──
void t6_zbrbs() {
    const PreparedDefinition* d = t6("MINI-ZBRBS");
    if (!d) return;
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    t6_exp(*d, {{"state", kT6SW}, {"position", kT6SW}, {"motor_travel_calibration_action", kT6SW}, {"motor_travel_calibration_status", kT6S},
                {"moving", kT6S}, {"external_trigger_mode", kT6SW}, {"single_switch_mode", kT6SW}});
    check(d->vendor && std::strcmp(d->vendor, "SONOFF") == 0, "MINI-ZBRBS: vendor SONOFF");
    check(all_enum(find_expose(*d, "motor_travel_calibration_action"),
                   {"none", "start_automatic", "start_manual", "clear", "manual_2_fully_opened", "manual_3_fully_closed"}),
          "MINI-ZBRBS: motor_travel_calibration_action values");
    check(all_enum(find_expose(*d, "motor_travel_calibration_status"), {"Uncalibrated", "Calibrated"}) &&
              all_enum(find_expose(*d, "moving"), {"stop", "forward", "reverse"}), "MINI-ZBRBS: status / moving values");
    t6_cfg(*d, "motor_travel_calibration_action");
    t6_cfg(*d, "external_trigger_mode");
    t6_cfg(*d, "single_switch_mode");
    DispatchResult r = dispatch(*d, kEw, report({u8(0x5001, 3), u8(0x5012, 1), u8(0x5013, 2), u8(0x0016, 1), boolean(0x6038, 1)}), ctx);
    check(s_is(r, "motor_travel_calibration_action", "start_manual") && s_is(r, "motor_travel_calibration_status", "Calibrated") &&
              s_is(r, "moving", "reverse") && s_is(r, "external_trigger_mode", "pulse") && b_is(r, "single_switch_mode", true),
          "MINI-ZBRBS decodes the calibration enums, moving, external_trigger_mode and single_switch_mode");
    r = dispatch(*d, kEw, report({u8(0x5001, 5), u8(0x5012, 9), u8(0x5013, 3)}), ctx);
    check(!has(r, "motor_travel_calibration_action") && !has(r, "motor_travel_calibration_status") && !has(r, "moving"),
          "MINI-ZBRBS: values the lookups lack publish nothing");
    check(s_is(dispatch(*d, kEw, report({u8(0x5001, 0)}), ctx), "motor_travel_calibration_action", "none"), "MINI-ZBRBS: calibration action 0 = none");
    bytes_are(encode(*d, "motor_travel_calibration_action", str("start_automatic"), ctx), wr(0x5001, 0x20, {2}), "MINI-ZBRBS calibration start_automatic");
    bytes_are(encode(*d, "motor_travel_calibration_action", str("manual_3_fully_closed"), ctx), wr(0x5001, 0x20, {8}), "MINI-ZBRBS calibration manual_3_fully_closed");
    bytes_are(encode(*d, "single_switch_mode", yes(), ctx), wr(0x6038, 0x10, {1}), "MINI-ZBRBS single_switch_mode true");
    bytes_are(encode(*d, "external_trigger_mode", str("following(off)"), ctx), wrd(0x0016, 0x20, {2}), "MINI-ZBRBS external_trigger_mode following(off)");
    check(!encode(*d, "motor_travel_calibration_status", str("Calibrated"), ctx).ok && !encode(*d, "moving", str("stop"), ctx).ok,
          "MINI-ZBRBS: status and moving are read-only");
    // The cover itself stays: state OPEN, position.
    check(encode(*d, "state", str("OPEN"), ctx).ok && encode(*d, "position", flt(50), ctx).ok, "MINI-ZBRBS cover writes stay");
    // m.windowCovering: bind 0x0102, report the lift percentage {1, 65000, 1} and read it; the definition's read of
    // radioPower / 0x0016 / 0x5012 / 0x5013; the extends' reads of 0x5001 and 0x6038.
    check(has_bind_ep(*d, 1, 0x0102) && has_report_ep(*d, 1, 0x0102, 0x0008, 0x20, 1, 65000, 1), "MINI-ZBRBS binds 0x0102, reports currentPositionLiftPercentage {1, 65000, 1}");
    check(reads_ep(*d, 1, 0x0102, {0x0008}) && reads_ep(*d, 1, kEw, {0x0012, 0x0016, 0x5012, 0x5013}) && reads_ep(*d, 1, kEw, {0x5001}) &&
              reads_ep(*d, 1, kEw, {0x6038}), "MINI-ZBRBS reads the lift position, 0x0012 / 0x0016 / 0x5012 / 0x5013, 0x5001 and 0x6038");
    check(steps_at_most(*d, 4), "MINI-ZBRBS: no 0xFC11 read step over four attributes");
}

// ── MINI-ZB2GS / MINI-ZB2GS-L (sonoff.ts:11975 / 12063) ──
void t6_zb2gs() {
    const PreparedDefinition* d = t6("MINI-ZB2GS");
    const PreparedDefinition* l = t6("MINI-ZB2GS-L");
    if (!d || !l) return;
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    t6_exp(*d, {{"inching_control_set_l1", kT6W}, {"inching_control_set_l2", kT6W}, {"programmable_stepper_seq1", kT6SW},
                {"programmable_stepper_seq2", kT6SW}, {"programmable_stepper_seq3", kT6SW}, {"programmable_stepper_seq4", kT6SW},
                {"state_l1", kT6SW}, {"state_l2", kT6SW}, {"network_indicator", kT6SW}, {"turbo_mode", kT6SW}, {"detach_relay_mode", kT6SW}});
    for (const char* n : {"inching_control_set_l1", "inching_control_set_l2", "programmable_stepper_seq1", "programmable_stepper_seq4"}) t6_cfg(*d, n);
    check(!find_expose(*l, "inching_control_set_l1") && !find_expose(*l, "programmable_stepper_seq1"), "MINI-ZB2GS-L has neither inching nor stepper");
    check(d_vendor_is("MINI-ZB2GS", "SONOFF") && d_vendor_is("MINI-ZB2GS-L", "SONOFF"), "MINI-ZB2GS / -L: vendor SONOFF");
    // inchingControlSet({endpointNames: [l1, l2]}): members suffixed, channel byte 0 / 1, max 3599.5.
    const Bytes head{0x05, 0x86, 0x12, 0x00, 0x01};
    ctx.tz_endpoint = 2;
    bytes_are(encode(*d, "inching_control_set",
                     str("{\"inching_control_l2\":\"ENABLE\",\"inching_time_l2\":1,\"inching_mode_l2\":\"ON\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x81, 0x01, 0x02, 0x00, 0x00, 0x00, 0x13}), "MINI-ZB2GS inching_control_set_l2: channel byte 1");
    ctx.tz_endpoint = 1;
    bytes_are(encode(*d, "inching_control_set",
                     str("{\"inching_control_l1\":\"DISABLE\",\"inching_time_l1\":10,\"inching_mode_l1\":\"OFF\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x85}), "MINI-ZB2GS inching_control_set_l1: channel byte 0");
    check(!encode(*d, "inching_control_set", str("{\"inching_time_l1\":3600}"), ctx).ok, "MINI-ZB2GS inching above 3599.5 refused");
    ctx.tz_endpoint = 0;
    // Configure: onOff {0, 65000, 1} on both endpoints (the definition's {1, 1800, 0} is replaced), 0x0016 {0, 3600, 1}.
    for (const PreparedDefinition* x : {d, l}) {
        char what[160];
        for (std::uint8_t ep : {std::uint8_t(1), std::uint8_t(2)}) {
            std::snprintf(what, sizeof what, "%s endpoint %u: binds genOnOff + 0xFC11", x->model, unsigned(ep));
            check(has_bind_ep(*x, ep, 0x0006) && has_bind_ep(*x, ep, kEw), what);
            std::snprintf(what, sizeof what, "%s endpoint %u: onOff {0, 65000, 1} once, externalTriggerMode {0, 3600, 1}", x->model, unsigned(ep));
            check(has_report_ep(*x, ep, 0x0006, 0x0000, 0x10, 0, 65000, 1) && report_count(*x, ep, 0x0006, 0x0000) == 1 &&
                      has_report_ep(*x, ep, kEw, 0x0016, 0x20, 0, 3600, 1), what);
            std::snprintf(what, sizeof what, "%s endpoint %u reads onOff / startUpOnOff", x->model, unsigned(ep));
            check(reads_ep(*x, ep, 0x0006, {0x0000, 0x4003}), what);
        }
        std::snprintf(what, sizeof what, "%s reads 0xFC11 0x0014 / 0x0015 / 0x0016 / 0x0019 on endpoint 1, 0x0014 / 0x0015 / 0x0016 on endpoint 2", x->model);
        check(reads_ep(*x, 1, kEw, {0x0014, 0x0015, 0x0016, 0x0019}) && reads_ep(*x, 2, kEw, {0x0014, 0x0015, 0x0016}), what);
        std::snprintf(what, sizeof what, "%s: no 0xFC11 read step over four attributes", x->model);
        check(steps_at_most(*x, 4), what);
    }
    check(reads_ep(*d, 0, kEw, {0x0001, 0x0012}) || reads_ep(*d, 1, kEw, {0x0001, 0x0012}), "MINI-ZB2GS reads network_indicator and turbo_mode (m.binary ALL)");
    check(!reads_ep(*l, 1, kEw, {0x0001}) && !reads_ep(*l, 1, kEw, {0x0012}), "MINI-ZB2GS-L has no network_indicator / turbo_mode to read");

    // programmableStepperSequence: attribute 0x0022, an ARRAY of UINT8 [0x01, len, count, 8 bytes per sequence]; report only.
    // Sequence 3, enabled, outlet 2, double press 300 ms, four steps.
    const Bytes seq3{0x82, 0x01, 0x81, 0x2C, 0x83, 0x01, 0x00, 0x82};
    Bytes el{0x01, 0x09, 0x01};
    el.insert(el.end(), seq3.begin(), seq3.end());
    DispatchResult r = dispatch(*d, kEw, report({array_rec(0x0022, el)}), ctx);
    check(s_is(r, "programmable_stepper_seq3",
               "\x1D{\"enable_stepper\":true,\"switch_outlet\":2,\"enable_double_press\":true,\"double_press_interval\":300,"
               "\"step_1\":{\"enable_step\":true,\"relay_outlet_1\":true,\"relay_outlet_2\":true},"
               "\"step_2\":{\"enable_step\":false,\"relay_outlet_1\":true,\"relay_outlet_2\":false},"
               "\"step_3\":{\"enable_step\":false,\"relay_outlet_1\":false,\"relay_outlet_2\":false},"
               "\"step_4\":{\"enable_step\":true,\"relay_outlet_1\":false,\"relay_outlet_2\":true}}"),
          "MINI-ZB2GS stepper report: sequence 3 as z2m's programmable_stepper_seq3 object");
    check(!has(r, "programmable_stepper_seq1") && !has(r, "programmable_stepper_seq2"), "MINI-ZB2GS stepper report: only the sequences it carries");
    // Two sequences in one report: 1 (disabled, outlet 1, no double press, 0 ms) and 4 (enabled, outlet 2, 32767 ms).
    Bytes two{0x01, 0x11, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x83, 0x01, 0xFF, 0xFF, 0x80, 0x80, 0x80, 0x80};
    r = dispatch(*d, kEw, report({array_rec(0x0022, two)}), ctx);
    check(s_is(r, "programmable_stepper_seq1",
               "\x1D{\"enable_stepper\":false,\"switch_outlet\":1,\"enable_double_press\":false,\"double_press_interval\":0,"
               "\"step_1\":{\"enable_step\":false,\"relay_outlet_1\":false,\"relay_outlet_2\":false},"
               "\"step_2\":{\"enable_step\":false,\"relay_outlet_1\":false,\"relay_outlet_2\":false},"
               "\"step_3\":{\"enable_step\":false,\"relay_outlet_1\":false,\"relay_outlet_2\":false},"
               "\"step_4\":{\"enable_step\":false,\"relay_outlet_1\":false,\"relay_outlet_2\":false}}") &&
              s_is(r, "programmable_stepper_seq4",
                   "\x1D{\"enable_stepper\":true,\"switch_outlet\":2,\"enable_double_press\":true,\"double_press_interval\":32767,"
                   "\"step_1\":{\"enable_step\":true,\"relay_outlet_1\":false,\"relay_outlet_2\":false},"
                   "\"step_2\":{\"enable_step\":true,\"relay_outlet_1\":false,\"relay_outlet_2\":false},"
                   "\"step_3\":{\"enable_step\":true,\"relay_outlet_1\":false,\"relay_outlet_2\":false},"
                   "\"step_4\":{\"enable_step\":true,\"relay_outlet_1\":false,\"relay_outlet_2\":false}}"),
          "MINI-ZB2GS stepper report: two sequences, each its own key");
    Bytes bad = el;
    bad[0] = 0x02;
    check(!has(dispatch(*d, kEw, report({array_rec(0x0022, bad)}), ctx), "programmable_stepper_seq3"), "MINI-ZB2GS stepper report: array[0] != 1 publishes nothing");
    // Write: the 11-byte record [01, 9, 1, (enable << 7) | (seq - 1), outlet - 1, (double << 7) | (interval >> 8), interval & 0xFF, 4 steps].
    const char* obj = "{\"enable_stepper\":true,\"switch_outlet\":2,\"enable_double_press\":true,\"double_press_interval\":300,"
                      "\"step_1\":{\"enable_step\":true,\"relay_outlet_1\":true,\"relay_outlet_2\":false},"
                      "\"step_2\":{\"enable_step\":false,\"relay_outlet_1\":false,\"relay_outlet_2\":true},"
                      "\"step_4\":{\"enable_step\":true,\"relay_outlet_1\":true,\"relay_outlet_2\":true}}";
    bytes_are(encode(*d, "programmable_stepper_seq2", str(obj), ctx),
              arr(0x0022, {0x01, 0x09, 0x01, 0x81, 0x01, 0x81, 0x2C, 0x81, 0x02, 0x00, 0x83}), "MINI-ZB2GS stepper seq2 write");
    bytes_are(encode(*d, "programmable_stepper_seq4",
                     str("{\"enable_stepper\":false,\"switch_outlet\":1,\"enable_double_press\":false,\"double_press_interval\":0}"), ctx),
              arr(0x0022, {0x01, 0x09, 0x01, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}), "MINI-ZB2GS stepper seq4: steps left out are 0");
    check(!encode(*d, "programmable_stepper_seq1", str("5"), ctx).ok && !encode(*d, "programmable_stepper_seq1", yes(), ctx).ok,
          "MINI-ZB2GS stepper write: not an object refused");
    check(!encode(*d, "programmable_stepper_seq1", str("{\"enable_stepper\":true,\"switch_outlet\":3,\"enable_double_press\":false,\"double_press_interval\":0}"), ctx).ok &&
              !encode(*d, "programmable_stepper_seq1", str("{\"enable_stepper\":true,\"switch_outlet\":1,\"enable_double_press\":false,\"double_press_interval\":32768}"), ctx).ok,
          "MINI-ZB2GS stepper write: outlet 1..2, interval 0..32767");
    // The per-endpoint external trigger write carries default responses (externalSwitchTriggerMode: defaultResponseOptions).
    ctx.tz_endpoint = 2;
    bytes_are(encode(*d, "external_trigger_mode", str("pulse"), ctx), wrd(0x0016, 0x20, {1}), "MINI-ZB2GS external_trigger_mode: default response");
    ctx.tz_endpoint = 0;
}

// ── MINI-ZBDIM (sonoff.ts:12130) ──
void t6_zbdim() {
    const PreparedDefinition* d = t6("MINI-ZBDIM");
    if (!d) return;
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    check(d_vendor_is("MINI-ZBDIM", "SONOFF"), "MINI-ZBDIM: vendor SONOFF");
    t6_exp(*d, {{"state", kT6SW}, {"brightness", kT6SW}, {"power_on_behavior", kT6SW}, {"current", kT6S}, {"voltage", kT6S}, {"power", kT6S},
                {"delayed_power_on_state", kT6SW}, {"delayed_power_on_time", kT6SW}, {"inching_control_set", kT6W}, {"external_trigger_mode", kT6SW},
                {"set_calibration_action", kT6W}, {"calibration_status", kT6S}, {"calibration_progress", kT6S}, {"min_brightness_threshold", kT6SW},
                {"max_brightness_threshold", kT6SW}, {"level_for_calibration", kT6S}, {"dimmer_transition_time", kT6SW}, {"dimming_light_rate", kT6SW}});
    t6_num(*d, "current", kT6S, "A", 0, 0, 0);
    t6_num(*d, "voltage", kT6S, "V", 0, 0, 0);
    t6_num(*d, "power", kT6S, "W", 0, 0, 0);
    t6_num(*d, "delayed_power_on_time", kT6SW, "seconds", 0.5, 3599.5, 0.5);
    t6_num(*d, "calibration_progress", kT6S, "%", 0, 100, 1);
    t6_num(*d, "min_brightness_threshold", kT6SW, "%", 1, 99, 1);
    t6_num(*d, "max_brightness_threshold", kT6SW, "%", 2, 100, 1);
    t6_num(*d, "level_for_calibration", kT6S, "%", 1, 100, 1);
    t6_num(*d, "dimmer_transition_time", kT6SW, "s", 0, 5, 0.1);
    const Expose* cur = find_expose(*d, "current");
    check(cur && std::fabs(expose_step(*cur) - 0.01) < 1e-9, "MINI-ZBDIM: current step 0.01");
    check(all_enum(find_expose(*d, "external_trigger_mode"), {"edge", "pulse", "double pulse", "triple pulse"}), "MINI-ZBDIM: external_trigger_mode is the dimmer lookup");
    check(all_enum(find_expose(*d, "set_calibration_action"), {"start", "stop"}), "MINI-ZBDIM: set_calibration_action start / stop");
    check(all_enum(find_expose(*d, "calibration_status"), {"uncalibrated", "calibrating", "calibration_failed", "calibrated"}), "MINI-ZBDIM: calibration_status values");
    check(all_enum(find_expose(*d, "dimming_light_rate"), {"1x", "2x", "3x", "4x", "5x"}), "MINI-ZBDIM: dimming_light_rate 1x..5x");
    for (const char* n : {"delayed_power_on_state", "delayed_power_on_time", "inching_control_set", "external_trigger_mode", "set_calibration_action",
                          "min_brightness_threshold", "max_brightness_threshold", "dimmer_transition_time", "dimming_light_rate"}) t6_cfg(*d, n);
    for (const char* n : {"calibration_status", "calibration_progress", "level_for_calibration"}) {
        const Expose* e = find_expose(*d, n);
        char what[100];
        std::snprintf(what, sizeof what, "MINI-ZBDIM: %s is a diagnostic expose", n);
        check(e && e->category == ExposeCategory::Diagnostic, what);
    }
    // Decode: m.numeric scale 1000 (UINT32), unsigned power.
    DispatchResult r = dispatch(*d, kEw, report({u32(0x7004, 1500), u32(0x7005, 230123), u32(0x7006, 41500)}), ctx);
    check(approx(f_of(r, "current"), 1.5) && approx(f_of(r, "voltage"), 230.123) && approx(f_of(r, "power"), 41.5),
          "MINI-ZBDIM decodes current / voltage / power (/ 1000)");
    r = dispatch(*d, kEw, report({u32(0x7006, 3000000000u)}), ctx);   // above the int32 range: a signed reading would be negative
    check(approx(f_of(r, "power"), 3000000), "MINI-ZBDIM power is unsigned (no signed reading)");
    r = dispatch(*d, kEw, report({boolean(0x0014, 1), u16r(0x0015, 7), u8(0x0016, 3), u8(0x001E, 3), u8(0x0020, 45), u32(0x001F, 25)}), ctx);
    check(b_is(r, "delayed_power_on_state", true) && approx(f_of(r, "delayed_power_on_time"), 3.5) && s_is(r, "external_trigger_mode", "double pulse") &&
              s_is(r, "calibration_status", "calibrated") && approx(f_of(r, "calibration_progress"), 45) && approx(f_of(r, "dimmer_transition_time"), 2.5),
          "MINI-ZBDIM decodes delayed power-on, the dimmer trigger lookup, calibration status / progress, transition time (/ 10)");
    check(s_is(dispatch(*d, kEw, report({u8(0x0016, 4)}), ctx), "external_trigger_mode", "triple pulse") && !has(dispatch(*d, kEw, report({u8(0x0016, 2)}), ctx), "external_trigger_mode"),
          "MINI-ZBDIM: external_trigger_mode 4 = triple pulse; 2 (not in the dimmer lookup) publishes nothing");
    // Brightness thresholds: scale 2.55, precision 0.
    r = dispatch(*d, kEw, report({u8(0x4001, 26), u8(0x4002, 255), u8(0x4006, 128)}), ctx);
    check(approx(f_of(r, "min_brightness_threshold"), 10) && approx(f_of(r, "max_brightness_threshold"), 100) && approx(f_of(r, "level_for_calibration"), 50),
          "MINI-ZBDIM thresholds: raw / 2.55 rounded (26 -> 10, 255 -> 100, 128 -> 50)");
    // dimming_light_rate: only 1..5 publish (the device reports 0 until it is calibrated).
    check(s_is(dispatch(*d, kEw, report({u8(0x4003, 3)}), ctx), "dimming_light_rate", "3x") && !has(dispatch(*d, kEw, report({u8(0x4003, 0)}), ctx), "dimming_light_rate") &&
              !has(dispatch(*d, kEw, report({u8(0x4003, 6)}), ctx), "dimming_light_rate"), "MINI-ZBDIM dimming_light_rate: 3 -> 3x, 0 and 6 publish nothing");
    // Writes.
    bytes_are(encode(*d, "delayed_power_on_state", yes(), ctx), wr(0x0014, 0x10, {1}), "MINI-ZBDIM delayed_power_on_state");
    bytes_are(encode(*d, "delayed_power_on_time", flt(10), ctx), wr(0x0015, 0x21, {20, 0}), "MINI-ZBDIM delayed_power_on_time 10 s");
    bytes_are(encode(*d, "external_trigger_mode", str("triple pulse"), ctx), wr(0x0016, 0x20, {4}), "MINI-ZBDIM external_trigger_mode triple pulse (a plain enum write)");
    bytes_are(encode(*d, "set_calibration_action", str("start"), ctx), Bytes{0x10, 0x00, 0x02, 0x1D, 0x00, 0x42, 0x03, 0x01, 0x01, 0x01},
              "MINI-ZBDIM set_calibration_action start: CHAR_STR bytes 03 01 01 01 (herdsman writes the array as is)");
    bytes_are(encode(*d, "set_calibration_action", str("stop"), ctx), Bytes{0x10, 0x00, 0x02, 0x1D, 0x00, 0x42, 0x03, 0x01, 0x01, 0x02}, "MINI-ZBDIM set_calibration_action stop");
    bytes_are(encode(*d, "min_brightness_threshold", flt(20), ctx), wr(0x4001, 0x20, {51}), "MINI-ZBDIM min_brightness_threshold 20 % = 51");
    bytes_are(encode(*d, "max_brightness_threshold", flt(100), ctx), wr(0x4002, 0x20, {255}), "MINI-ZBDIM max_brightness_threshold 100 % = 255");
    bytes_are(encode(*d, "dimmer_transition_time", flt(2.5), ctx), wr(0x001F, 0x23, {25, 0, 0, 0}), "MINI-ZBDIM dimmer_transition_time 2.5 s = 25");
    bytes_are(encode(*d, "dimming_light_rate", str("4x"), ctx), wr(0x4003, 0x20, {4}), "MINI-ZBDIM dimming_light_rate 4x");
    check(!encode(*d, "dimming_light_rate", str("6x"), ctx).ok && !encode(*d, "calibration_status", str("calibrated"), ctx).ok && !encode(*d, "level_for_calibration", flt(5), ctx).ok &&
              !encode(*d, "max_brightness_threshold", str("high"), ctx).ok, "MINI-ZBDIM: unknown rate, read-only keys and a word for a number are refused");
    const Bytes head{0x05, 0x86, 0x12, 0x00, 0x01};
    bytes_are(encode(*d, "inching_control_set", str("{\"inching_control\":\"ENABLE\",\"inching_time\":86399.5,\"inching_mode\":\"ON\"}"), ctx),
              cat(head, {0x01, 0x17, 0x07, 0x80, 0x81, 0x00, 0xFF, 0xA2, 0x00, 0x00, 0x4D}),
              "MINI-ZBDIM inching 86399.5 s: 172799 half seconds, z2m's `& 0xff` / `>> 8 & 0xff` keep the low 16 bits (0xA2FF)");
    check(!encode(*d, "inching_control_set", str("{\"inching_time\":86400}"), ctx).ok, "MINI-ZBDIM inching above 86399.5 refused");
    // Configure: m.light(configureReporting) binds genOnOff + genLevelCtrl, reports onOff {0, 65000, 1} and currentLevel {5, 65000, 1};
    // power {10 s, MAX, 0} binds 0xFC11; the reads of the definition and of every GET attribute.
    check(has_bind_ep(*d, 1, 0x0006) && has_bind_ep(*d, 1, 0x0008) && has_bind_ep(*d, 1, kEw), "MINI-ZBDIM binds genOnOff, genLevelCtrl, 0xFC11");
    check(has_report_ep(*d, 1, 0x0006, 0x0000, 0x10, 0, 65000, 1) && has_report_ep(*d, 1, 0x0008, 0x0000, 0x20, 5, 65000, 1) &&
              has_report_ep(*d, 1, kEw, 0x7006, 0x23, 10, 65000, 0), "MINI-ZBDIM reports onOff {0, 65000, 1}, currentLevel {5, 65000, 1}, power {10, 65000, 0}");
    check(reads_ep(*d, 1, 0x0006, {0x0000}) && reads_ep(*d, 1, 0x0008, {0x0000}), "MINI-ZBDIM reads onOff and currentLevel");
    for (std::uint16_t id : {0x0016, 0x001E, 0x4001, 0x4002, 0x4003, 0x4006, 0x7004, 0x7005, 0x7006, 0x0014, 0x0015, 0x0020, 0x001F}) {
        char what[100];
        std::snprintf(what, sizeof what, "MINI-ZBDIM reads 0xFC11 0x%04X at configure", unsigned(id));
        check(reads_ep(*d, 1, kEw, {id}), what);
    }
    check(never_reads(*d, kEw, 0x001D), "MINI-ZBDIM: set_calibration_action is SET only, never read");
    check(steps_at_most(*d, 4), "MINI-ZBDIM: no 0xFC11 read step over four attributes");
}

// ── MINI-ZB1GS (sonoff.ts:13854): MINI-ZB1GSP without the meter and the protector ──
void t6_zb1gs() {
    const PreparedDefinition* d = t6("MINI-ZB1GS");
    if (!d) return;
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    check(d_vendor_is("MINI-ZB1GS", "SONOFF") && std::strcmp(d->model, "MINI-ZB1GS") == 0, "MINI-ZB1GS: vendor SONOFF");
    t6_exp(*d, {{"state", kT6SW}, {"power_on_behavior", kT6SW}, {"network_indicator", kT6SW}, {"turbo_mode", kT6SW}, {"inching_control_set", kT6W},
                {"delayed_power_on_state", kT6SW}, {"delayed_power_on_time", kT6SW}, {"external_trigger_mode", kT6SW}, {"detach_relay_mode", kT6SW},
                {"action", kT6S}, {"device_overheated", kT6S}});
    t6_num(*d, "delayed_power_on_time", kT6SW, "s", 0.5, 3599.5, 0.5);
    check(!find_expose(*d, "power") && !find_expose(*d, "current") && !find_expose(*d, "metering_communication_error") &&
              !find_expose(*d, "overload_protection") && !find_expose(*d, "power_protector"), "MINI-ZB1GS: no meter, no protector, only the overheat fault");
    const Expose* oh = find_expose(*d, "device_overheated");
    check(oh && oh->category == ExposeCategory::Diagnostic, "MINI-ZB1GS: device_overheated is diagnostic");
    check(all_enum(find_expose(*d, "action"), {"single_click", "double_click", "long_press", "switch_on", "switch_off"}), "MINI-ZB1GS: action values");
    // faultCodeMiniZb1gs: TLV type 7, length 2; bit 0 is device_overheated and nothing else is published.
    DispatchResult r = dispatch(*d, kEw, report({u32(0x0010, 0x07020001)}), ctx);
    check(b_is(r, "device_overheated", true) && !has(r, "metering_communication_error") && !has(r, "overload_protection"), "MINI-ZB1GS: fault bit 0 -> device_overheated only");
    r = dispatch(*d, kEw, report({u32(0x0010, 0x07020006)}), ctx);
    check(b_is(r, "device_overheated", false) && !has(r, "metering_communication_error") && !has(r, "overload_protection"), "MINI-ZB1GS: bits 1 / 2 are no keys here");
    check(!has(dispatch(*d, kEw, report({u32(0x0010, 0x06020001)}), ctx), "device_overheated"), "MINI-ZB1GS: a TLV of another type publishes nothing");
    r = dispatch(*d, kEw, report({boolean(0x0001, 1), i16r(0x0012, 0x14), boolean(0x0014, 1), u16r(0x0015, 7), u8(0x0016, 1), bm8(0x0019, 0x01), u8(0x0028, 5)}), ctx);
    check(b_is(r, "network_indicator", true) && b_is(r, "turbo_mode", true) && b_is(r, "delayed_power_on_state", true) && approx(f_of(r, "delayed_power_on_time"), 3.5) &&
              s_is(r, "external_trigger_mode", "pulse") && detach_is(r, "ENABLE", "DISABLE", "DISABLE") && s_is(r, "action", "switch_off"),
          "MINI-ZB1GS decodes the 0xFC11 settings and the external switch action");
    check(!has(r, "state_l1") && (b_is(dispatch(*d, kOnOff, report({boolean(0x0000, 1)}), ctx), "state", true) ||
                                  s_is(dispatch(*d, kOnOff, report({boolean(0x0000, 1)}), ctx), "state", "ON")), "MINI-ZB1GS: bare keys, onOff -> state");
    bytes_are(encode(*d, "network_indicator", yes(), ctx), wr(0x0001, 0x10, {1}), "MINI-ZB1GS network_indicator");
    bytes_are(encode(*d, "turbo_mode", yes(), ctx), wr(0x0012, 0x29, {0x14, 0x00}), "MINI-ZB1GS turbo_mode");
    bytes_are(encode(*d, "delayed_power_on_state", yes(), ctx), wr(0x0014, 0x10, {1}), "MINI-ZB1GS delayed_power_on_state");
    bytes_are(encode(*d, "delayed_power_on_time", flt(2), ctx), wr(0x0015, 0x21, {4, 0}), "MINI-ZB1GS delayed_power_on_time 2 s");
    bytes_are(encode(*d, "external_trigger_mode", str("following(on)"), ctx), wrd(0x0016, 0x20, {130}), "MINI-ZB1GS external_trigger_mode, default response");
    bytes_are(encode(*d, "detach_relay_mode", str("{\"detach_relay_outlet1\":\"ENABLE\"}"), ctx), wrd(0x0019, 0x18, {0x01}), "MINI-ZB1GS detach outlet1");
    check(encode(*d, "inching_control_set", str("{\"inching_time\":86399.5}"), ctx).ok && !encode(*d, "inching_control_set", str("{\"inching_time\":86400}"), ctx).ok,
          "MINI-ZB1GS inching up to 86399.5");
    // Configure: bind genOnOff + 0xFC11, onOff {0, 65000, 1}, read faultCode; the extends read 0x0001 / 0x0012 / 0x0014 / 0x0015 only
    // (externalSwitchTriggerMode and detachRelayModeControl add no configure, so 0x0016 / 0x0019 are not read).
    check(has_bind_ep(*d, 1, 0x0006) && has_bind_ep(*d, 1, kEw), "MINI-ZB1GS binds genOnOff + 0xFC11");
    check(has_report_ep(*d, 1, 0x0006, 0x0000, 0x10, 0, 65000, 1) && report_count(*d, 1, 0x0006, 0x0000) == 1, "MINI-ZB1GS reports onOff {0, 65000, 1}");
    check(reads_ep(*d, 1, 0x0006, {0x0000, 0x4003}) && reads_ep(*d, 1, kEw, {0x0010}) && reads_ep(*d, 1, kEw, {0x0001, 0x0012, 0x0014, 0x0015}),
          "MINI-ZB1GS reads onOff / startUpOnOff, faultCode and the m.binary / m.numeric attributes");
    check(never_reads(*d, kEw, 0x0016) && never_reads(*d, kEw, 0x0019), "MINI-ZB1GS: 0x0016 / 0x0019 are not read at configure (their extends have no configure)");
    check(steps_at_most(*d, 4), "MINI-ZB1GS: no 0xFC11 read step over four attributes");
}

// ── MINI-ZB1GSP / MINI-ZB1GP (sonoff.ts:13273 / 13501) ──
void t6_zb1gsp_gp() {
    const PreparedDefinition* g = t6("MINI-ZB1GSP");
    const PreparedDefinition* p = t6("MINI-ZB1GP");
    if (!g || !p) return;
    RuntimeContext& ctx = fresh_ctx();
    kept_state("ON");
    // fzLocal.on_off_clear_electricity: an onOff report of 0 also publishes power 0 and current 0.
    DispatchResult r = dispatch(*g, kOnOff, report({boolean(0x0000, 0)}), ctx);
    check((s_is(r, "state", "OFF") || b_is(r, "state", false)) && f_of(r, "power") == 0 && f_of(r, "current") == 0, "MINI-ZB1GSP: onOff 0 publishes power 0 and current 0");
    r = dispatch(*g, kOnOff, report({boolean(0x0000, 1)}), ctx);
    check(!has(r, "power") && !has(r, "current"), "MINI-ZB1GSP: onOff 1 publishes no power / current");
    // m.numeric precision 2 on today_runtime / lifetime (scale 3600).
    r = dispatch(*g, kEw, report({u32(0x701C, 5410), u32(0x701D, 1000)}), ctx);
    check(approx(f_of(r, "today_runtime"), 1.5, 1e-9) && approx(f_of(r, "lifetime"), 0.28, 1e-6), "MINI-ZB1GSP: today_runtime / lifetime rounded to 2 decimals (1.5, 0.28)");
    // Configure: onOff {0, 65000, 1}; the reads of every GET attribute (the 0x0016 / 0x0019 reads of the findings do not exist in z2m).
    check(has_report_ep(*g, 1, 0x0006, 0x0000, 0x10, 0, 65000, 1) && report_count(*g, 1, 0x0006, 0x0000) == 1, "MINI-ZB1GSP reports onOff {0, 65000, 1}");
    check(reads_ep(*g, 1, 0x0006, {0x0000, 0x4003}), "MINI-ZB1GSP reads onOff / startUpOnOff");
    for (std::uint16_t id : {0x0001, 0x0012, 0x0014, 0x0015, 0x7006, 0x7004, 0x7005, 0x7029, 0x701C, 0x701D, 0x7009, 0x7018, 0x700A, 0x7019, 0x701E, 0x701F, 0x0010, 0x7016}) {
        char what[100];
        std::snprintf(what, sizeof what, "MINI-ZB1GSP reads 0xFC11 0x%04X at configure", unsigned(id));
        check(reads_ep(*g, 1, kEw, {id}), what);
    }
    check(never_reads(*g, kEw, 0x0016) && never_reads(*g, kEw, 0x0019), "MINI-ZB1GSP: 0x0016 / 0x0019 are not read (z2m's externalSwitchTriggerMode / detach extends have no configure)");
    check(steps_at_most(*g, 4), "MINI-ZB1GSP: no 0xFC11 read step over four attributes");
    // MINI-ZB1GP: only the rows z2m has numerics for (no energy_yesterday, frequency, run times, delayed power-on, action).
    r = dispatch(*p, kEw, report({u32(0x700B, 5000), u32(0x7029, 5000), u32(0x701C, 3600), u32(0x701D, 3600), boolean(0x0014, 1), u8(0x0028, 2)}), ctx);
    check(!has(r, "energy_yesterday") && !has(r, "frequency") && !has(r, "today_runtime") && !has(r, "lifetime") && !has(r, "delayed_power_on_state") && !has(r, "action"),
          "MINI-ZB1GP publishes only what z2m has numerics for");
    r = dispatch(*p, kEw, report({u32(0x7009, 1500), u32(0x700A, 2500), u32(0x7005, 230000), u32(0x701E, 9000), u32(0x7018, 100), u32(0x7019, 200), u32(0x701F, 300)}), ctx);
    check(approx(f_of(r, "energy_today"), 1.5) && approx(f_of(r, "energy_month"), 2.5) && approx(f_of(r, "voltage"), 230) && approx(f_of(r, "total_energy"), 9) &&
              approx(f_of(r, "output_energy_today"), 0.1) && approx(f_of(r, "output_energy_month"), 0.2) && approx(f_of(r, "total_output_energy"), 0.3),
          "MINI-ZB1GP decodes the energies, voltage and the output energies");
    for (std::uint16_t id : {0x0001, 0x0012, 0x7004, 0x7005, 0x7006, 0x7009, 0x700A, 0x7018, 0x7019, 0x701E, 0x701F, 0x0010}) {
        char what[100];
        std::snprintf(what, sizeof what, "MINI-ZB1GP reads 0xFC11 0x%04X at configure", unsigned(id));
        check(reads_ep(*p, 1, kEw, {id}), what);
    }
    check(steps_at_most(*p, 4), "MINI-ZB1GP: no 0xFC11 read step over four attributes");
}

// ── BASIC-ZB1GSP (sonoff.ts:12874) and S61SZBTPB (sonoff.ts:14078): protection bounds, reads, S61 power ──
void t6_basic_s61() {
    const PreparedDefinition* b = t6("BASIC-ZB1GSP");
    const PreparedDefinition* s = t6("S61SZBTPB");
    if (!b || !s) return;
    RuntimeContext& ctx = fresh_ctx();
    t6_num(*b, "ac_current_max_overload", kT6SW, "A", 0.1, 32, 0.1);
    t6_num(*b, "ac_voltage_max_overload", kT6SW, "V", 85, 277, 1);
    t6_num(*b, "ac_power_max_overload", kT6SW, "W", 10, 7680, 1);
    t6_num(*s, "ac_current_max_overload", kT6SW, "A", 0.1, 15, 0.1);
    t6_num(*s, "ac_voltage_max_overload", kT6SW, "V", 85, 277, 1);
    t6_num(*s, "ac_power_max_overload", kT6SW, "W", 10, 3600, 1);
    for (const PreparedDefinition* d : {b, s})
        for (const char* n : {"ac_current_max_overload", "ac_voltage_max_overload", "ac_power_max_overload", "ac_current_max_overload_enable"}) t6_cfg(*d, n);
    // basicZB1GSPConfigureReadAttributes: the three energies join the meter reads; networkLed is an m.binary ALL.
    check(reads_ep(*b, 1, kEw, {0x7009}) && reads_ep(*b, 1, kEw, {0x700A}) && reads_ep(*b, 1, kEw, {0x700B}) && reads_ep(*b, 1, kEw, {0x0001}),
          "BASIC-ZB1GSP reads energy today / month / yesterday and networkLed");
    // S61SZBTPB: power AND current 0 unless the kept state is ON, power unsigned (sonoff.ts:14141-14149).
    kept_state("ON");
    DispatchResult r = dispatch(*s, kEw, report({u32(0x7006, 41500), u32(0x7004, 1500)}), ctx);
    check(approx(f_of(r, "power"), 41.5) && approx(f_of(r, "current"), 1.5), "S61SZBTPB: power / current / 1000 while ON");
    r = dispatch(*s, kEw, report({u32(0x7006, 3000000000u)}), ctx);   // above the int32 range: a signed reading would be negative
    check(approx(f_of(r, "power"), 3000000), "S61SZBTPB: power is unsigned (z2m: raw / 1000, not a signed reading)");
    kept_state("OFF");
    r = dispatch(*s, kEw, report({u32(0x7006, 41500), u32(0x7004, 1500)}), ctx);
    check(f_of(r, "power") == 0 && f_of(r, "current") == 0, "S61SZBTPB: power and current are 0 while OFF");
    kept_state(nullptr);
    // BASIC keeps z2m's signed power / current zeroing only for the current.
    kept_state("OFF");
    r = dispatch(*b, kEw, report({u32(0x7006, 0xFFFFFA24u), u32(0x7004, 1500)}), ctx);
    check(approx(f_of(r, "power"), -1.5) && f_of(r, "current") == 0, "BASIC-ZB1GSP: power signed and kept, current 0 while OFF (unchanged)");
    kept_state(nullptr);
    // m.onOff(configureReporting) follows the definition's own reporting.onOff {1, 1800, 0}: the final entry is {0, 65000, 1}.
    check(has_report_ep(*s, 1, 0x0006, 0x0000, 0x10, 0, 65000, 1) && report_count(*s, 1, 0x0006, 0x0000) == 1, "S61SZBTPB reports onOff {0, 65000, 1}, once (not {1, 1800, 0})");
    // Reads: the m.binary network_indicator, the three energies (STATE_GET), the metering sum (STATE_GET).
    check(reads_ep(*s, 1, kEw, {0x0001}) && reads_ep(*s, 1, kEw, {0x7009}) && reads_ep(*s, 1, kEw, {0x700A}) && reads_ep(*s, 1, kEw, {0x700B}) &&
              reads_ep(*s, 1, 0x0702, {0x0000}), "S61SZBTPB reads networkLed, the energies and currentSummDelivered at configure");
    // m.onOff({configureReporting: true}) reads onOff and then startUpOnOff after its report (modernExtend.ts:633-646); BASIC's m.onOff
    // has configureReporting false and reads neither.
    check(reads_ep(*s, 1, 0x0006, {0x0000, 0x4003}), "S61SZBTPB reads onOff and startUpOnOff at configure");
    check(never_reads(*b, 0x0006, 0x0000) && never_reads(*b, 0x0006, 0x4003), "BASIC-ZB1GSP reads neither (m.onOff configureReporting false)");
}

// ── SNZB-06P24, SNZB-09P, SNZB-03PR2, SNZT-03P ──
void t6_sensors() {
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    // SNZB-06P24 (sonoff.ts:13187): m.illuminance({reporting: false}) is read once; m.occupancy({reporting: false}) is NOT (it adds no
    // configure); pir_o_to_u_delay / illuminance_calibration / radar_sensitivity are ALL, so they are read.
    const PreparedDefinition* p24 = t6("SNZB-06P24");
    if (p24) {
        check(reads_ep(*p24, 1, 0x0400, {0x0000}) && reads_ep(*p24, 1, kEw, {0x2018, 0x2021}) && reads_ep(*p24, 1, 0x0406, {0x0010}) && reads_ep(*p24, 1, kEw, {0x2016}),
              "SNZB-06P24 reads illuminance, the calibration, the radar sensitivity, the delay and the zones");
        check(never_reads(*p24, 0x0406, 0x0000), "SNZB-06P24: occupancy is not read at configure (m.occupancy reporting false adds no configure)");
        // herdsman's pirOToUDelay has max 0xFFFE: z2m cannot write 65535 either (the expose says 65535).
        Value v{}; v.type = ValueType::Uint; v.u = 65534;
        check(encode(*p24, "pir_o_to_u_delay", v, ctx).ok, "SNZB-06P24: pir_o_to_u_delay 65534 writes");
        v.u = 65535;
        check(!encode(*p24, "pir_o_to_u_delay", v, ctx).ok, "SNZB-06P24: pir_o_to_u_delay 65535 refused (herdsman attribute max 0xFFFE)");
        t6_num(*p24, "pir_o_to_u_delay", kT6SW, "s", 15, 65535, 0);   // valueMin 15, valueMax 65535, no valueStep
    }
    // SNZB-09P (sonoff.ts:13656): the chime presets 10..14 decode and are in the expose.
    const PreparedDefinition* siren = t6("SNZB-09P");
    if (siren) {
        const char* const chimes[] = {"chime_doorbell", "chime_classic_clock", "chime_electronic_clock", "chime_bright", "chime_soft"};
        for (std::uint8_t i = 0; i < 5; ++i) {
            char what[100];
            std::snprintf(what, sizeof what, "SNZB-09P: alarm_sound_type %u -> %s", unsigned(10 + i), chimes[i]);
            check(s_is(dispatch(*siren, kEw, report({e8(0x2023, std::uint8_t(10 + i))}), ctx), "alarm_sound_type", chimes[i]), what);
        }
        check(s_is(dispatch(*siren, kEw, report({e8(0x2023, 3)}), ctx), "alarm_sound_type", "siren_rising") && !has(dispatch(*siren, kEw, report({e8(0x2023, 15)}), ctx), "alarm_sound_type"),
              "SNZB-09P: the base presets stay, 15 publishes nothing");
        const Expose* st = find_expose(*siren, "alarm_sound_type");
        check(st && st->enum_count == 15 && all_enum(st, {"siren_classic", "siren_steady", "siren_rising", "siren_warning", "siren_rapid", "siren_emergency", "tone_chirp",
                                                         "tone_hi_lo", "tone_intermittent", "tone_pulse", "chime_doorbell", "chime_classic_clock", "chime_electronic_clock",
                                                         "chime_bright", "chime_soft"}), "SNZB-09P: alarm_sound_type lists all 15 presets (z2m docs / dummy device)");
        // setupConfigureForReporting reads every GET attribute without the manufacturer code (herdsman read, no options); the definition
        // reads spilt with it.
        check(reads_ep(*siren, 1, kEw, {0x0024, 0x2026, 0x2022, 0x2023}) && reads_ep(*siren, 1, kEw, {0x2024, 0x2025}) && reads_ep(*siren, 1, kEw, {0x2000}, 0x1286),
              "SNZB-09P reads power_supply_mode, the alarm settings (no manufacturer code) and spilt (code 0x1286)");
        check(steps_at_most(*siren, 4), "SNZB-09P: no 0xFC11 read step over four attributes");
    }
    // SNZB-03PR2 / SNZT-03P (sonoff.ts:13792 / 14375): illuminance and the battery % are read once; occupancy is not.
    for (const char* model : {"SNZB-03PR2", "SNZT-03P"}) {
        const PreparedDefinition* d = t6(model);
        if (!d) continue;
        char what[140];
        std::snprintf(what, sizeof what, "%s reads illuminance, battery %%, the delay and the offset at configure", model);
        check(reads_ep(*d, 1, 0x0400, {0x0000}) && reads_ep(*d, 1, 0x0001, {0x0021}) && reads_ep(*d, 1, 0x0406, {0x0010}) && reads_ep(*d, 1, kEw, {0x2018}), what);
        std::snprintf(what, sizeof what, "%s: occupancy is not read at configure", model);
        check(never_reads(*d, 0x0406, 0x0000), what);
        std::snprintf(what, sizeof what, "%s binds genPowerCfg and reports the battery %% {3600, 65000, 10}", model);
        check((has_bind_ep(*d, 1, 0x0001) || has_bind_ep(*d, 0, 0x0001)) &&
                  (has_report_ep(*d, 1, 0x0001, 0x0021, 0x20, 3600, 65000, 10) || has_report_ep(*d, 0, 0x0001, 0x0021, 0x20, 3600, 65000, 10)), what);
    }
}

// ── SWV-ZFE / SWV-ZF2 / SWV-ZNE (sonoff.ts:12316 / 12454 / 12624) ──
void t6_swv() {
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    const PreparedDefinition* zfe = t6("SWV-ZFE");
    const PreparedDefinition* zne = t6("SWV-ZNE");
    const PreparedDefinition* zf2 = t6("SWV-ZF2");
    if (!zfe || !zne || !zf2) return;
    check(whitelabel_is(*zfe, "SONOFF", "SWV-ZFU"), "SWV-ZFE: white label {SONOFF, SWV-ZFU}");
    check(whitelabel_is(*zne, "SONOFF", "SWV-ZNU"), "SWV-ZNE: white label {SONOFF, SWV-ZNU}");
    check(resolve("SWV-ZFU") == zfe && resolve("SWV-ZNU") == zne, "SWV: the white-label model ids still resolve to their definitions");
    // SWV-ZF2 on legacy firmware: irrigation_amount_unit is an expose and a write (manualDefaultSettings(true)).
    t6_exp(*zf2, {{"irrigation_amount_unit", kT6SW}});
    check(all_enum(find_expose(*zf2, "irrigation_amount_unit"), {"us_gallon", "liter"}), "SWV-ZF2: irrigation_amount_unit us_gallon / liter");
    t6_cfg(*zf2, "irrigation_amount_unit");
    g_kept = {{"irrigation_amount_unit", "us_gallon"}, {"irrigation_mode", "duration"}, {"irrigation_amount", "100"}, {"fail_safe", "30"}, {"irrigation_duration", "5"}};
    bytes_are(encode(*zf2, "irrigation_amount_unit", str("liter"), ctx),
              arr(0x501D, {0x00, 0x00, 0x05, 0x00, 0x05, 0x00, 0x0A, 0x01, 0x00, 0x64, 0x00, 0x1E}), "SWV-ZF2 irrigation_amount_unit liter: the manual defaults rewritten with unit code 1");
    g_kept.clear();
    // Configure reads: child_lock (every endpoint with 0xFC11), real-time / hourly duration on both outlets, the volumes on every endpoint.
    check(reads_ep(*zf2, 0, kEw, {0x0000, 0x5007, 0x501B}) && reads_ep(*zf2, 1, kEw, {0x5006, 0x501C}) && reads_ep(*zf2, 2, kEw, {0x5006, 0x501C}),
          "SWV-ZF2 reads child_lock, the real-time / hourly durations (ep 1 and 2) and the volumes");
    check(reads_ep(*zf2, 1, kEw, {0x500C}), "SWV-ZF2 keeps its valveAbnormalState read");
    check(steps_at_most(*zf2, 5), "SWV-ZF2: no 0xFC11 read step over five attributes");
}

}  // namespace


// ════════════════════════════════════════════════════════════════════════════════════════════════
// Task 7: SONOFF sweep. Vendor spelling, power source, router identity definitions, m.onOff configure,
// fz.on_off_skip_duplicate_transaction, ZBMINIL2 external_trigger_mode, ssIasZone binds, the remaining white labels,
// SNZB-05P / SNZB-06P, fractional bounds of the TRVs and TP-WGZBA, configure reads.
// ════════════════════════════════════════════════════════════════════════════════════════════════
const PreparedDefinition* by_model(const char* model) {   // the registered SONOFF definition with this model name
    for (const PreparedDefinition* d : sonoff_all()) if (d->model && std::strcmp(d->model, model) == 0) return d;
    char w[96]; std::snprintf(w, sizeof w, "T7: %s is registered", model); check(false, w);
    return nullptr;
}

// z2m spells the vendor "SONOFF" on every model of sonoff.ts (and "MiBoxer" on miboxer.ts).
void t7_vendor() {
    unsigned n = 0;
    for (const PreparedDefinition* d : sonoff_all()) {
        ++n;
        if (!d->vendor || std::strcmp(d->vendor, "SONOFF") != 0) {
            std::printf("  %s: vendor %s\n", d->model, d->vendor ? d->vendor : "(null)");
            check(false, "T7: every SONOFF definition says vendor SONOFF");
        }
    }
    check(n >= 70, "T7: the SONOFF registry is not empty");
    for (std::size_t i = 0; i < devices::miboxer::kMiboxerRegistryCount; ++i)
        check(std::strcmp(devices::miboxer::kMiboxerRegistry[i]->vendor, "MiBoxer") == 0, "T7: MiBoxer definitions say vendor MiBoxer");
}

// Router identity definitions (Dongle-PP10 shape): z2m wires fz.linkquality_from_basic only (transport metadata) and, for the
// dongles with m.forcePowerSource, Mains. ZBDongle-E also exposes light_indicator_level (state only).
void t7_identity() {
    struct Id { const char* zigbee; const char* model; std::uint8_t ps; };
    const Id ids[] = {
        {"NSPanelP-Router", "NSPanelP-Router", 0}, {"Cuber ZLI Router", "NSPanelP-Router", 0},
        {"Dongle-PMG24_ZBRouter", "Dongle-PMG24", 0}, {"Dongle-M_ZBRouter", "Dongle-M", 1},
        {"Dongle-LMG21_ZBRouter", "Dongle-LMG21", 1}, {"DONGLE-E_R", "ZBDongle-E", 1},
        {"Dongle-PP10", "Dongle-PP10", 1}, {"Dongle-MP10_ZBRouter", "Dongle-MP10", 1} };
    for (const Id& id : ids) {
        char w[160];
        const PreparedDefinition* d = resolve(id.zigbee);
        std::snprintf(w, sizeof w, "T7 identity: %s resolves to %s", id.zigbee, id.model);
        check(d && std::strcmp(d->model, id.model) == 0, w);
        if (!d) continue;
        const bool dongle_e = std::strcmp(id.model, "ZBDongle-E") == 0;
        std::snprintf(w, sizeof w, "T7 identity: %s has no tz, bindings, reports or configure steps", id.model);
        check(d->to_zigbee_count == 0 && d->bindings_count == 0 && d->reports_count == 0 && d->config_steps_count == 0, w);
        std::snprintf(w, sizeof w, "T7 identity: %s exposes %s", id.model, dongle_e ? "light_indicator_level only" : "nothing");
        check(d->exposes_count == (dongle_e ? 1u : 0u) && d->from_zigbee_count == (dongle_e ? 1u : 0u), w);
        std::snprintf(w, sizeof w, "T7 identity: %s power source override %u", id.model, id.ps);
        check(d->power_source_override == id.ps, w);
        RuntimeContext& ctx = fresh_ctx();
        kept_state(nullptr);
        check(!has(dispatch(*d, kOnOff, report({boolean(0x0000, 1)}), ctx), "state"), "T7 identity: a genOnOff report publishes no state");
    }
    const PreparedDefinition* e = resolve("DONGLE-E_R");
    if (!e) return;
    RuntimeContext& ctx = fresh_ctx();
    const Expose* x = find_expose(*e, "light_indicator_level");
    check(x && x->type == ExposeType::Numeric && x->access == Access::State && !x->unit &&
              x->description && std::strcmp(x->description, "Brightness of the indicator light") == 0,
          "T7 ZBDongle-E: light_indicator_level numeric, state, z2m's description");
    check(approx(f_of(dispatch(*e, 0x0008, report({u8(0x0000, 200)}), ctx), "light_indicator_level"), 200),
          "T7 ZBDongle-E: genLevelCtrl currentLevel -> light_indicator_level (z2m's fzLocal.router_config sets it but never returns it)");
    check(!has(dispatch(*e, 0x0008, Bytes{0x18, 0x01, 0x0B, 0x00, 0x00}, ctx), "light_indicator_level"),
          "T7 ZBDongle-E: a Default Response publishes nothing");
}

// z2m's final power source: m.forcePowerSource / device.powerSource in the definition's configure, and the battery sensors
// whose m.battery() the T/H round carried here.
void t7_power_source() {
    struct Ps { const char* model; std::uint8_t ps; };
    const Ps table[] = {
        {"ZBMINI-L", 1}, {"ZBMINIL2", 1}, {"ZBMINI", 1}, {"SA-028/SA-029", 1}, {"Z111PL0H-1JX", 1}, {"ZBDongle-E", 1},
        {"Dongle-M", 1}, {"Dongle-LMG21", 1}, {"CAM-Router", 1}, {"ZBCurtain", 3},
        {"SNZB-02", 3}, {"SNZB-05P", 3}, {"SNZB-02B", 3}, {"SNZB-02D", 3}, {"SNZB-02DR2", 3}, {"SNZB-02LD", 3}, {"SNZB-02WD", 3},
        {"SNZB-02P", 3}, {"SNZB-02M", 3}, {"SNZB-02UL", 3}, {"SS-Z2N", 3},
        {"NSPanelP-Router", 0}, {"Dongle-PMG24", 0} };
    for (const Ps& p : table) {
        const PreparedDefinition* d = by_model(p.model);
        char w[120];
        std::snprintf(w, sizeof w, "T7: %s power_source_override %u (z2m %s)", p.model, p.ps,
                      p.ps == 1 ? "Mains (single phase)" : p.ps == 3 ? "Battery" : "none");
        check(d && d->power_source_override == p.ps, w);
    }
}

// fromZigbee.ts:986 on_off_skip_duplicate_transaction: a genOnOff report / read response that carries onOff and whose ZCL
// transaction number the endpoint sent in the last 10 s (five kept, a duplicate does not re-arm) publishes nothing.
std::uint32_t g_t7_now = 1000;
std::uint32_t t7_now() { return g_t7_now; }
Bytes onoff_rep(std::uint8_t tsn, std::uint8_t on) { return {0x18, tsn, 0x0A, 0x00, 0x00, 0x10, on}; }
Bytes onoff_rsp(std::uint8_t tsn, std::uint8_t on) { return {0x18, tsn, 0x01, 0x00, 0x00, 0x00, 0x10, on}; }
Bytes startup_rep(std::uint8_t tsn, std::uint8_t v) { return {0x18, tsn, 0x0A, 0x03, 0x40, 0x30, v}; }
bool any_state(const DispatchResult& r) { return has(r, "state") || has(r, "state_1") || has(r, "state_l1"); }
bool state_is(const DispatchResult& r, bool on) { return b_is(r, "state", on) || b_is(r, "state_1", on) || b_is(r, "state_l1", on); }
void t7_skip_duplicate() {
    // The ten whose state comes from the extend's fz.on_off_skip_duplicate_transaction alone. S60ZBTPF / G and MINI-ZB1GSP list
    // fzLocal.on_off_clear_electricity too, which calls plain fz.on_off: z2m publishes their state on every frame (below).
    const char* const models[] = {"BASICZBR3", "S31ZB", "S40ZBTPB", "S61SZBTPB", "BASIC-ZB1GSP", "MINI-ZB1GS", "SWV", "SWV-ZFE",
                                  "SWV-ZF2", "SWV-ZNE"};
    for (const char* model : models) {
        const PreparedDefinition* d = by_model(model);
        if (!d) continue;
        RuntimeStore<1> st{};
        g_t7_now = 1000;
        auto go = [&](const Bytes& f) -> DispatchResult {
            RuntimeContext& c = fresh_ctx();
            c.store = &st; c.store_get = &RuntimeStore<1>::get; c.device_index = 0; c.now_ms = t7_now;
            kept_state(nullptr);
            return dispatch(*d, kOnOff, f, c);
        };
        char w[160];
        std::snprintf(w, sizeof w, "T7 %s: the first report with TSN 7 gives state ON", model);
        check(state_is(go(onoff_rep(7, 1)), true), w);
        DispatchResult dup = go(onoff_rep(7, 0));
        std::snprintf(w, sizeof w, "T7 %s: the same TSN again (even another value) publishes no state, the frame counts as handled", model);
        check(!any_state(dup) && dup.any_matched, w);
        std::snprintf(w, sizeof w, "T7 %s: a read response with that TSN is a duplicate too", model);
        check(!any_state(go(onoff_rsp(7, 1))), w);
        std::snprintf(w, sizeof w, "T7 %s: TSN 8 is new", model);
        check(state_is(go(onoff_rep(8, 0)), false), w);
        // A frame without onOff (only startUpOnOff) does not use up its number: z2m tests msg.data.onOff first.
        go(startup_rep(9, 1));
        std::snprintf(w, sizeof w, "T7 %s: a startUpOnOff report does not consume its TSN", model);
        check(state_is(go(onoff_rep(9, 1)), true), w);
        g_t7_now += 10001;
        std::snprintf(w, sizeof w, "T7 %s: after 10 s TSN 7 is new again", model);
        check(state_is(go(onoff_rep(7, 1)), true), w);
    }
    // fzLocal.on_off_clear_electricity (sonoff.ts:1612) calls plain fz.on_off (fromZigbee.ts:949: no duplicate test) and adds power 0
    // and current 0 to an off report: S60ZBTPF / G and MINI-ZB1GSP publish state, power and current on a duplicate TSN too (the
    // extend's skip-duplicate copy only suppresses its own second copy of the same `state`).
    for (const char* model : {"S60ZBTPF", "S60ZBTPG", "MINI-ZB1GSP"}) {
        const PreparedDefinition* d = by_model(model);
        if (!d) continue;
        RuntimeStore<1> st{};
        g_t7_now = 1000;
        auto go = [&](const Bytes& f) -> DispatchResult {
            RuntimeContext& c = fresh_ctx();
            c.store = &st; c.store_get = &RuntimeStore<1>::get; c.device_index = 0; c.now_ms = t7_now;
            kept_state(nullptr);
            return dispatch(*d, kOnOff, f, c);
        };
        DispatchResult a = go(onoff_rep(20, 0));
        DispatchResult b = go(onoff_rep(20, 0));
        char w[120];
        std::snprintf(w, sizeof w, "T7 %s: off report -> state OFF, power 0, current 0", model);
        check(b_is(a, "state", false) && approx(f_of(a, "power"), 0) && approx(f_of(a, "current"), 0), w);
        std::snprintf(w, sizeof w, "T7 %s: the duplicate off report still publishes state OFF, power 0 and current 0 (z2m)", model);
        check(b_is(b, "state", false) && approx(f_of(b, "power"), 0) && approx(f_of(b, "current"), 0), w);
    }
    // Definitions z2m gives no skipDuplicateTransaction keep every frame (no TSN filter).
    {
        const PreparedDefinition* d = by_model("ZBMINI");
        RuntimeStore<1> st{};
        auto go = [&](const Bytes& f) -> DispatchResult {
            RuntimeContext& c = fresh_ctx();
            c.store = &st; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
            return dispatch(*d, kOnOff, f, c);
        };
        go(onoff_rep(5, 1));
        check(state_is(go(onoff_rep(5, 1)), true), "T7 ZBMINI: m.onOff without skipDuplicateTransaction publishes a repeated TSN");
    }
}

// m.onOff configure (modernExtend.ts:633-646): bind genOnOff, report onOff {MIN, MAX, 1} = {0, 65000, 1}, read onOff, and with
// power_on_behavior read startUpOnOff too. configureReporting false (BASICZBR3, S31ZB): nothing but the definition's own bind.
void t7_onoff_configure() {
    struct R { const char* model; bool startup; };
    for (const R& r : {R{"ZBMINI-L", true}, R{"ZBMINIL2", true}, R{"ZBMINI", false}, R{"S26R2ZB", false}, R{"S40ZBTPB", false},
                       R{"SA-028/SA-029", true}, R{"Z111PL0H-1JX", false}}) {
        const PreparedDefinition* d = by_model(r.model);
        if (!d) continue;
        char w[160];
        std::snprintf(w, sizeof w, "T7 %s: binds genOnOff", r.model);
        check(has_bind_ep(*d, 1, 0x0006), w);
        std::snprintf(w, sizeof w, "T7 %s: reports onOff {0, 65000, 1}, once", r.model);
        check(has_report_ep(*d, 1, 0x0006, 0x0000, 0x10, 0, 65000, 1) && report_count(*d, 1, 0x0006, 0x0000) == 1, w);
        std::snprintf(w, sizeof w, "T7 %s: reads onOff%s", r.model, r.startup ? " and startUpOnOff" : " (no power_on_behavior: no startUpOnOff)");
        check(reads_ep(*d, 1, 0x0006, {0x0000}) && (r.startup ? reads_ep(*d, 1, 0x0006, {0x0000, 0x4003}) : never_reads(*d, 0x0006, 0x4003)), w);
        std::snprintf(w, sizeof w, "T7 %s: power_on_behavior %s", r.model, r.startup ? "exposed" : "not exposed (powerOnBehavior false)");
        check(expose_is(*d, "power_on_behavior", Access::StateSet) == r.startup, w);
    }
    for (const char* model : {"BASICZBR3", "S31ZB"}) {
        const PreparedDefinition* d = by_model(model);
        if (!d) continue;
        char w[120];
        std::snprintf(w, sizeof w, "T7 %s: configureReporting false: bind only, no report, no read", model);
        check(has_bind_ep(*d, 1, 0x0006) && d->reports_count == 0 && d->config_steps_count == 0, w);
    }
}

// ZBMINIL2 (sonoff.ts:9155): m.onOff + externalSwitchTriggerMode({values: [edge, pulse]}) behind a firmware gate; configure binds
// 0xFC11 and reads externalTriggerMode (with default response). Unknown firmware: the 0xFC11 bind is optional.
void t7_zbminil2() {
    const PreparedDefinition* d = by_model("ZBMINIL2");
    if (!d) return;
    RuntimeContext& ctx = fresh_ctx();
    kept_state(nullptr);
    const Expose* x = find_expose(*d, "external_trigger_mode");
    check(x && x->access == Access::StateSet && x->category == ExposeCategory::Config && all_enum(x, {"edge", "pulse"}) &&
              x->description && std::strncmp(x->description, "External trigger mode, which can be one of edge, pulse. ", 55) == 0,
          "T7 ZBMINIL2: external_trigger_mode enum edge / pulse, config, z2m's description");
    check(s_is(dispatch(*d, kEw, report({u8(0x0016, 0)}), ctx), "external_trigger_mode", "edge") &&
              s_is(dispatch(*d, kEw, report({u8(0x0016, 1)}), ctx), "external_trigger_mode", "pulse") &&
              s_is(dispatch(*d, kEw, report({u8(0x0016, 2)}), ctx), "external_trigger_mode", "following(off)") &&
              s_is(dispatch(*d, kEw, report({u8(0x0016, 130)}), ctx), "external_trigger_mode", "following(on)") &&
              s_is(dispatch(*d, kEw, report({u8(0x0016, 7)}), ctx), "external_trigger_mode", "edge"),
          "T7 ZBMINIL2: 0 edge, 1 pulse, 2 following(off), 130 following(on), an unknown value edge");
    bytes_are(encode(*d, "external_trigger_mode", str("pulse"), ctx), wrd(0x0016, 0x20, {1}), "T7 ZBMINIL2 external_trigger_mode pulse (default response)");
    bytes_are(encode(*d, "external_trigger_mode", str("edge"), ctx), wrd(0x0016, 0x20, {0}), "T7 ZBMINIL2 external_trigger_mode edge");
    check(!encode(*d, "external_trigger_mode", str("sometimes"), ctx).ok, "T7 ZBMINIL2: an unknown word is refused");
    check(has_bind_ep(*d, 1, kEw) && d->bindings_optional_count >= 1 && d->bindings[d->bindings_count - 1].cluster_id == kEw,
          "T7 ZBMINIL2: binds 0xFC11, optional (z2m binds it only on firmware that has it)");
    check(reads_ep(*d, 1, kEw, {0x0016}), "T7 ZBMINIL2: reads externalTriggerMode");
    check(s_is(dispatch(*d, kOnOff, report({e8(0x4003, 1)}), ctx), "power_on_behavior", "on"), "T7 ZBMINIL2: power_on_behavior decodes");
    check(has_report_ep(*d, 1, 0x0006, 0x0000, 0x10, 0, 65000, 1), "T7 ZBMINIL2: onOff reported {0, 65000, 1}");
}

// ZBCurtain (sonoff.ts:9889): e.cover_position() + e.battery(); fz.battery still publishes the voltage, unexposed.
void t7_curtain() {
    const PreparedDefinition* d = by_model("ZBCurtain");
    if (!d) return;
    check(!find_expose(*d, "voltage") && find_expose(*d, "battery") && find_expose(*d, "position") && find_expose(*d, "state"),
          "T7 ZBCurtain: exposes battery, state, position and no voltage");
    RuntimeContext& ctx = fresh_ctx();
    DispatchResult r = dispatch(*d, 0x0001, report({u8(0x0021, 180), u8(0x0020, 30)}), ctx);
    check(approx(f_of(r, "battery"), 90) && has(r, "voltage"), "T7 ZBCurtain: the battery report still publishes battery and voltage (fz.battery)");
}

// Sensors: white labels (sonoff.ts:9208-9260), ssIasZone binds (z2m binds nothing for the iasZoneAlarm sensors; ZHAC keeps the
// bind as an optional row until C11 is HW-verified; SNZB-01-KF binds it in z2m too),
// SNZB-05P (m.battery() + m.forcePowerSource Battery), SNZB-06P exposes.
void t7_sensors() {
    const PreparedDefinition* s1 = by_model("SNZB-01");
    if (s1) {
        check(s1->white_labels_count == 3 && whitelabel_is(*s1, "eWeLink", "RHK07") && whitelabel_is(*s1, "eWeLink", "SNZB-01_eWeLink") &&
                  whitelabel_is(*s1, "eWeLink", "CK-TLSR8656-SS5-01(7000)"), "T7 SNZB-01: white labels RHK07, SNZB-01_eWeLink, CK-TLSR8656-SS5-01(7000)");
    }
    const PreparedDefinition* s4 = by_model("SNZB-04");
    if (s4) {
        check(s4->white_labels_count == 5 && whitelabel_is(*s4, "eWeLink", "RHK06") && whitelabel_is(*s4, "eWeLink", "SNZB-04_eWeLink") &&
                  whitelabel_is(*s4, "eWeLink", "CK-TLSR8656-SS5-01(7003)") && whitelabel_is(*s4, "Tuya", "WL-19DWZ") &&
                  whitelabel_is(*s4, "zbeacon", "DS01"), "T7 SNZB-04: five white labels incl. Tuya WL-19DWZ and zbeacon DS01");
    }
    for (const char* m : {"SNZB-04", "SNZB-04P", "SNZB-04PR2", "SNZB-03", "SNZB-05P"}) {
        const PreparedDefinition* d = by_model(m);
        if (!d) continue;
        char w[120];
        std::snprintf(w, sizeof w, "T7 %s: genPowerCfg stays, ssIasZone kept as an optional last bind (C11 not HW-verified)", m);
        check(ias_bind_optional(*d), w);
    }
    check(has_bind_ep(*by_model("SNZB-01-KF"), 1, 0x0500), "T7 SNZB-01-KF keeps its ssIasZone bind (z2m's own configure)");
    const PreparedDefinition* t2 = by_model("SNZB-02");
    if (t2) {
        bool all_optional = t2->reports_count == 4 && t2->bindings_optional_count == t2->bindings_count;
        for (std::size_t i = 0; i < t2->reports_count; ++i) all_optional = all_optional && (t2->reports[i].flags & kReportFlagOptional);
        check(all_optional, "T7 SNZB-02: every bind and report optional (z2m's configure is one try / catch, issue 5562)");
    }
    const PreparedDefinition* w5 = by_model("SNZB-05P");
    if (w5) {
        check(find_expose(*w5, "battery") && find_expose(*w5, "water_leak") && find_expose(*w5, "battery_low") && !find_expose(*w5, "voltage") &&
                  w5->exposes_count == 3, "T7 SNZB-05P: exposes battery, water_leak, battery_low (m.battery() has no voltage)");
        RuntimeContext& ctx = fresh_ctx();
        DispatchResult r = dispatch(*w5, 0x0001, report({u8(0x0021, 200), u8(0x0020, 30)}), ctx);
        check(approx(f_of(r, "battery"), 100) && !has(r, "voltage"), "T7 SNZB-05P: battery percentage only, no voltage");
        check(has_report_ep(*w5, 1, 0x0001, 0x0021, 0x20, 3600, 65000, 10) && report_count(*w5, 1, 0x0001, 0x0020) == 0,
              "T7 SNZB-05P: battery percentage reported {3600, 65000, 10} (m.battery() default), no voltage report");
        check(reads_ep(*w5, 1, 0x0001, {0x0021}), "T7 SNZB-05P: reads the battery percentage");
        check(b_is(dispatch(*w5, 0x0500, ias_cmd(0x0001), ctx), "water_leak", true), "T7 SNZB-05P: the water_leak decode stays");
    }
    const PreparedDefinition* p6 = by_model("SNZB-06P");
    if (p6) {
        const Expose* t = find_expose(*p6, "occupancy_timeout");
        const Expose* s = find_expose(*p6, "occupancy_sensitivity");
        check(t && !t->unit && t->category == ExposeCategory::State && expose_min(*t) == 15 && expose_max(*t) == 65535,
              "T7 SNZB-06P: occupancy_timeout has no unit and no category (m.numeric without them), 15..65535");
        check(s && s->category == ExposeCategory::State, "T7 SNZB-06P: occupancy_sensitivity has no category");
    }
}

// TRVZB / TRV-ZBT / TRV-ZBL / TP-WGZBA: fractional bounds and steps through value_decimals (sonoff.ts:10183-10440, 531-569, 4131-4160,
// 4470-4505), and the TRVZB's extend reads.
void t7_trv() {
    constexpr Access SW = Access::StateSet;
    const char* const DEGC = "\xC2\xB0""C";
    const PreparedDefinition* v = by_model("TRVZB");
    if (v) {
        t6_num(*v, "occupied_heating_setpoint", SW, DEGC, 4, 35, 0.5);
        t6_num(*v, "local_temperature_calibration", SW, DEGC, -12.7, 12.7, 0.2);
        t6_num(*v, "timer_mode_target_temp", SW, DEGC, 4, 35, 0.5);
        t6_num(*v, "frost_protection_temperature", SW, DEGC, 4, 35, 0.5);
        t6_num(*v, "external_temperature_input", SW, DEGC, 0, 99.9, 0.1);
        t6_num(*v, "temperature_accuracy", SW, DEGC, -1, -0.2, 0.2);
        for (std::uint16_t id : {0x6016, 0x6015, 0x6014, 0x600D, 0x600B, 0x600C, 0x6011, 0x6017, 0x0021}) {
            char w[100];
            std::snprintf(w, sizeof w, "T7 TRVZB: configure reads 0xFC11 0x%04X", id);
            check(reads_ep(*v, 1, kEw, {id}), w);
        }
        check(reads_ep(*v, 1, kEw, {0x0000, 0x6000, 0x6002}) && reads_ep(*v, 1, 0x0201, {0x0010}), "T7 TRVZB: the definition's own reads stay");
    }
    for (const char* m : {"TRV-ZBT", "TRV-ZBL"}) {
        const PreparedDefinition* d = by_model(m);
        if (!d) continue;
        t6_num(*d, "occupied_heating_setpoint", SW, DEGC, 5, 30, 0.5);
        t6_num(*d, "local_temperature_calibration", SW, DEGC, -10, 10, 0.2);
        t6_num(*d, "frost_protection_temperature", SW, DEGC, 5, 15, 0.5);
        t6_num(*d, "external_temperature_input", SW, DEGC, 0, 99.9, 0.1);
        t6_num(*d, "temperature_accuracy", SW, DEGC, -1, -0.2, 0.2);
        t6_num(*d, "temporary_mode_target_temperature", SW, DEGC, 5, 30, 0.5);
        t6_num(*d, "remote_setpoint_temperature", SW, DEGC, 5, 30, 0.5);
    }
    const PreparedDefinition* tp = by_model("TP-WGZBA");
    if (tp) {
        t6_num(*tp, "occupied_heating_setpoint", SW, DEGC, 5, 30, 0.5);
        t6_num(*tp, "local_temperature_calibration", SW, DEGC, -10, 10, 0.2);
        t6_num(*tp, "frost_protection_temperature", SW, DEGC, 5, 15, 0.5);
        t6_num(*tp, "ntc_overheat_protection_temperature", SW, DEGC, 20, 50, 0.5);
        t6_num(*tp, "hysteresis_low", SW, DEGC, -2.6, -0.2, 0.2);
        t6_num(*tp, "hysteresis_high", SW, DEGC, 0, 2.6, 0.2);
        t6_num(*tp, "temporary_mode_target_temperature", SW, DEGC, 5, 30, 0.5);
        t6_num(*tp, "external_temperature_input", SW, DEGC, 0, 99.9, 0.1);
        for (const char* k : {"standby_brightness", "active_brightness", "night_brightness"}) t6_num(*tp, k, SW, nullptr, 0, 8, 1);
    }
}

// Configure reads the Task 6 review left over (M2 / M3): ZBM5 reads networkLed / deviceWorkMode on every endpoint that lists
// 0xFC11 (m.binary / m.enumLookup without endpointName), BASIC-ZB1GSP reads the output-energy numerics too (the extends' reads run
// on every firmware, only their exposes are gated).
void t7_reads() {
    for (const char* m : {"ZBM5-1C-120", "ZBM5-1C-80/86", "ZBM5-2C-120", "ZBM5-2C-80/86", "ZBM5-3C-120", "ZBM5-3C-80/86"}) {
        const PreparedDefinition* d = by_model(m);
        if (!d) continue;
        char w[100];
        std::snprintf(w, sizeof w, "T7 %s: networkLed / deviceWorkMode read on every endpoint with 0xFC11", m);
        check(reads_ep(*d, 0, kEw, {0x0001, 0x0018}), w);
    }
    // Task 6 review M1: the two-channel inching expose names the suffixed members the writer accepts.
    if (const PreparedDefinition* z = by_model("MINI-ZB2GS")) {
        for (const char* ch : {"l1", "l2"}) {
            char key[40], member[40];
            std::snprintf(key, sizeof key, "inching_control_set_%s", ch);
            std::snprintf(member, sizeof member, "inching_time_%s ", ch);
            const Expose* e = find_expose(*z, key);
            check(e && e->description && std::strstr(e->description, member), "T7 MINI-ZB2GS: inching_control_set_lN description names the suffixed members");
        }
    }
    const PreparedDefinition* b = by_model("BASIC-ZB1GSP");
    if (b) check(reads_ep(*b, 1, kEw, {0x7018, 0x7019, 0x701F}), "T7 BASIC-ZB1GSP: reads the output energies 0x7018 / 0x7019 / 0x701F");
    check(never_reads(*by_model("S61SZBTPB"), kEw, 0x7018), "T7 S61SZBTPB: no output-energy read (z2m has none there)");
}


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
    t5_exposes();
    t5_settings_decode();
    t5_settings_encode();
    t5_battery();
    t5_dew_point();
    t5_snzb02_sane();
    t5_configure();
    t5_ssz2n();
    t5_ul_remote_weather();
    t5_dr2_remote_source();
    t6_zbmicro();
    t6_zbminir2();
    t6_zbm5();
    t6_detach_clears();
    t6_zbrbs();
    t6_zb2gs();
    t6_zbdim();
    t6_zb1gs();
    t6_zb1gsp_gp();
    t6_basic_s61();
    t6_sensors();
    t6_swv();
    t7_vendor();
    t7_identity();
    t7_power_source();
    t7_skip_duplicate();
    t7_onoff_configure();
    t7_zbminil2();
    t7_curtain();
    t7_sensors();
    t7_trv();
    t7_reads();
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("zhc_parity_sonoff_miboxer_tests: all checks passed\n");
    return 0;
}
