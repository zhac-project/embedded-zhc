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
#include "definitions/sonoff/ewelink.hpp"
#include "zhc/devices/miboxer_registry.hpp"
#include "zhc/devices/sonoff_registry.hpp"
#include "zhc/devices/tuya_registry.hpp"
#include "zhc/runtime/definition.hpp"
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
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("zhc_parity_sonoff_miboxer_tests: all checks passed\n");
    return 0;
}
