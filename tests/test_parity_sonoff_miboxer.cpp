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
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <span>
#include <string>
#include <utility>
#include <vector>
#include "definitions/sonoff/ewelink.hpp"
#include "zhc/devices/sonoff_registry.hpp"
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
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("zhc_parity_sonoff_miboxer_tests: all checks passed\n");
    return 0;
}
