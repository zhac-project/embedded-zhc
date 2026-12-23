// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Behavioural-parity fixture tests for Moes BHT-002 thermostat.
//
// Goal: prove ZHC's decode output matches z2m for the wire frames a real
// BHT-002 emits via the Tuya DP stream (cluster 0xEF00 cmd 0x02). Three
// representative datapoints are exercised:
//
//   * dp_id 24  localTemperature  Numeric, divisor 10 → "local_temperature"
//   * dp_id 40  childLock         Bool                → "child_lock"
//   * dp_id 43  sensor            Enum 0/1/2          → "sensor" = "OU"
//
// z2m-source: zigbee-herdsman-converters/src/lib/legacy.ts
//             `fz.moes_thermostat` switch table (lines 1876-2010, commit
//             2025-Q1) — see Moe_BHT_002.cpp header comment.
//
// Family parity (z2m v26.105.0, second half of this file): the nine
// manufacturer IDs land on three definitions by scaling group; running_state
// is inverted (DP36 true = idle), preset reads DP2 and DP3 and writes both,
// calibration counts negatives down from 4096, the sensor enum lists its
// values, the setpoint range is 5-90, local_temperature follows z2m per ID,
// every ID has the DP101 program, and pairing sends the magic packet and
// answers the MCU clock in the 1970 epoch.

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <span>
#include <string>
#include <vector>

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "zhc/devices/moes_registry.hpp"
#include "zhc/devices/tuya_registry.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/definition_runtime.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::moes {
extern const PreparedDefinition kDef_BHT_002;           // aoclfnxz, u9bfwha0
extern const PreparedDefinition kDef_BHT_002_5toc8efa;  // DP16-26 in tenths
extern const PreparedDefinition kDef_BHT_002_rawtemp;   // ztvwu4nk, ye5jkfsb
}

using namespace zhc;

namespace {

bool approx(float a, float b, float eps) {
    return std::fabs(a - b) <= eps;
}

// Build the DecodedMessage + InboundApsFrame pair the dispatcher expects
// for an inbound Tuya DP report on cluster 0xEF00 cmd 0x02.
DecodedMessage make_msg() {
    DecodedMessage msg{};
    msg.family       = FrameFamily::TuyaDp;
    msg.type         = MessageType::Command;
    msg.cluster      = "manuSpecificTuya";
    msg.direction    = Direction::ServerToClient;
    msg.command_id   = 0x02;
    msg.src_endpoint = 1;
    msg.dst_endpoint = 1;
    return msg;
}

InboundApsFrame make_raw() {
    InboundApsFrame raw{};
    raw.cluster_id   = 0xEF00;
    raw.src_endpoint = 1;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;
    return raw;
}

}  // namespace

// dp_id=24 (localTemperature) Numeric=235 with divisor 10 → 23.5 °C.
// z2m emits `local_temperature: 23.5`.
static void test_local_temperature_decode() {
    // Big-endian 4-byte numeric: 235 = 0x000000EB.
    const std::uint8_t kRaw235[] = { 0x00, 0x00, 0x00, 0xEB };
    const TuyaDpRecord recs[] = {
        { 24, 0x02, std::span<const std::uint8_t>(kRaw235, 4) },
    };

    auto msg = make_msg();
    auto raw = make_raw();
    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(
        msg, std::span<const TuyaDpRecord>(recs, 1),
        devices::moes::kDef_BHT_002, raw, ctx);
    assert(result.any_matched);

    const Value* lt = result.merged.find("local_temperature");
    assert(lt && lt->type == ValueType::Float);
    assert(approx(lt->f, 23.5f, 0.001f));
}

// dp_id=40 (childLock) Bool=true → child_lock=true.
// z2m emits `child_lock: 'LOCK'`; ZHC surfaces as Bool — adapter does the
// LOCK/UNLOCK string mapping when shadow-formatting.
static void test_child_lock_decode() {
    const std::uint8_t kBoolOn[] = { 0x01 };
    const TuyaDpRecord recs[] = {
        { 40, 0x01, std::span<const std::uint8_t>(kBoolOn, 1) },
    };

    auto msg = make_msg();
    auto raw = make_raw();
    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(
        msg, std::span<const TuyaDpRecord>(recs, 1),
        devices::moes::kDef_BHT_002, raw, ctx);
    assert(result.any_matched);

    const Value* cl = result.merged.find("child_lock");
    assert(cl && cl->type == ValueType::Bool);
    assert(cl->b == true);
}

// dp_id=43 (sensor) Enum=2 → sensor="OU".
// z2m's lookup: { IN: 0, AL: 1, OU: 2 } — see legacy.ts moes_thermostat.
static void test_sensor_enum_decode() {
    const std::uint8_t kEnum2[] = { 0x02 };
    const TuyaDpRecord recs[] = {
        { 43, 0x04, std::span<const std::uint8_t>(kEnum2, 1) },
    };

    auto msg = make_msg();
    auto raw = make_raw();
    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(
        msg, std::span<const TuyaDpRecord>(recs, 1),
        devices::moes::kDef_BHT_002, raw, ctx);
    assert(result.any_matched);

    const Value* s = result.merged.find("sensor");
    assert(s && s->type == ValueType::StringRef);
    assert(s->str && std::strcmp(s->str, "OU") == 0);
}

// Bonus: multi-DP frame (system_mode+sensor) decodes both keys in one pass.
// Mirrors the wire shape z2m sees when the device batches several DPs.
static void test_multi_dp_frame_decodes_all_keys() {
    const std::uint8_t kBoolOff[] = { 0x00 };
    const std::uint8_t kEnum0[]   = { 0x00 };
    const TuyaDpRecord recs[] = {
        { 1,  0x01, std::span<const std::uint8_t>(kBoolOff, 1) },  // system_mode=off
        { 43, 0x04, std::span<const std::uint8_t>(kEnum0,   1) },  // sensor=IN
    };

    auto msg = make_msg();
    auto raw = make_raw();
    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(
        msg, std::span<const TuyaDpRecord>(recs, 2),
        devices::moes::kDef_BHT_002, raw, ctx);
    assert(result.any_matched);

    const Value* sm = result.merged.find("system_mode");
    assert(sm && sm->type == ValueType::StringRef && std::strcmp(sm->str, "off") == 0);
    assert(!result.merged.find("state"));

    const Value* s  = result.merged.find("sensor");
    assert(s && s->type == ValueType::StringRef);
    assert(std::strcmp(s->str, "IN") == 0);
}

// ── DP101 moesSchedule weekly program (W6-T6a2: z2m's composite) ─────
//
// DP101 is a 36-byte Raw payload = 3 day-groups [weekdays, saturday, sunday], each 4 periods × [hour, minute,
// temp*2]. z2m (legacy.fz.moes_thermostat) publishes `program` as an object {weekdays_p1_hour, …_minute,
// …_temperature (byte / 2), …}; ZHC publishes the same as JSON text (kJsonTextMark first). A write
// (moes_thermostat_program_schedule) merges the object into the kept program — none kept: nothing sent — and sends
// all 36 bytes (Math.floor hour / minute, Math.round(temperature * 2)).

static const std::uint8_t kSchedule36[36] = {
    6, 0, 40,   8, 0, 30,   11, 30, 30,   12, 30, 30,
    6, 0, 40,   8, 0, 30,   11, 30, 30,   12, 30, 30,
    6, 0, 40,   8, 0, 31,   11, 30, 30,   12, 30, 30,
};

static const char* g_kept = nullptr;
static bool kept_program(std::uint16_t, const char* key, char* out, std::size_t cap) {
    if (!g_kept || std::strcmp(key, "program") != 0 || std::strlen(g_kept) + 1 > cap) return false;
    std::memcpy(out, g_kept, std::strlen(g_kept) + 1);
    return true;
}

// (1) DECODE: a DP101 Raw frame → the program object as JSON text.
static void test_program_decode() {
    const TuyaDpRecord recs[] = {
        { 101, 0x00, std::span<const std::uint8_t>(kSchedule36, 36) },
    };
    auto msg = make_msg();
    auto raw = make_raw();
    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(
        msg, std::span<const TuyaDpRecord>(recs, 1),
        devices::moes::kDef_BHT_002, raw, ctx);
    assert(result.any_matched);
    const Value* prog = result.merged.find("program");
    assert(prog && prog->type == ValueType::StringRef && prog->str && prog->str[0] == '\x1D');
    assert(std::strstr(prog->str, "{\"weekdays_p1_hour\":6,\"weekdays_p1_minute\":0,\"weekdays_p1_temperature\":20,"));
    assert(std::strstr(prog->str, "\"sunday_p2_temperature\":15.5,"));
    assert(std::strstr(prog->str, "\"sunday_p4_temperature\":15}"));
}

// (2) ROUND-TRIP: the decoded object kept, an empty object set → the same 36 bytes in the 45-byte DP101 frame.
static void test_program_round_trip() {
    const TuyaDpRecord recs[] = {
        { 101, 0x00, std::span<const std::uint8_t>(kSchedule36, 36) },
    };
    auto msg = make_msg();
    auto raw = make_raw();
    RuntimeContext dctx{};
    const auto dec = dispatch_from_zigbee(
        msg, std::span<const TuyaDpRecord>(recs, 1),
        devices::moes::kDef_BHT_002, raw, dctx);
    const Value* prog = dec.merged.find("program");
    assert(prog && prog->type == ValueType::StringRef && prog->str);
    static char kept[1100];
    std::snprintf(kept, sizeof kept, "%s", prog->str);
    g_kept = kept;
    RuntimeContext ectx{};
    ectx.state_text = kept_program;
    std::uint8_t frame[64]{};
    Value v{}; v.type = ValueType::StringRef; v.str = "{}";
    auto r = dispatch_to_zigbee(devices::moes::kDef_BHT_002, "program", v, ectx, frame);
    assert(r.ok && r.cluster_id == 0xEF00 && r.frame_size == 45);
    const std::uint8_t want_hdr[9] = {0x01, 0x00, 0x00, 0x00, 0x01, 0x65, 0x00, 0x00, 0x24};
    assert(std::memcmp(frame, want_hdr, 9) == 0);
    assert(std::memcmp(frame + 9, kSchedule36, 36) == 0);
    // one period changed: sunday_p2_temperature 18.5 → 37
    v.str = "{\"sunday_p2_temperature\":18.5}";
    r = dispatch_to_zigbee(devices::moes::kDef_BHT_002, "program", v, ectx, frame);
    assert(r.ok && frame[9 + 29] == 37 && frame[9 + 28] == 0);
    g_kept = nullptr;
}

// (3) REFUSED: no kept program (z2m: "Existing program state not set"), not an object, not a string.
static void test_program_encode_refused() {
    RuntimeContext ctx{};
    ctx.state_text = kept_program;   // keeps nothing
    std::uint8_t frame[64]{};
    for (const char* s : {"{\"weekdays_p1_hour\":7}", "[1,2]", "06:00/20.0"}) {
        Value v{}; v.type = ValueType::StringRef; v.str = s;
        auto r = dispatch_to_zigbee(devices::moes::kDef_BHT_002, "program", v, ctx, frame);
        assert(!r.ok && r.frame_size == 0);
    }
    Value vi{}; vi.type = ValueType::Int; vi.i = 42;
    auto r = dispatch_to_zigbee(devices::moes::kDef_BHT_002, "program", vi, ctx, frame);
    assert(!r.ok);
}

// ── Family parity (z2m v26.105.0) ────────────────────────────────────

namespace {

using devices::moes::kDef_BHT_002;
using devices::moes::kDef_BHT_002_5toc8efa;
using devices::moes::kDef_BHT_002_rawtemp;
using Bytes = std::vector<std::uint8_t>;

const PreparedDefinition* const kFamily[] = {
    &kDef_BHT_002, &kDef_BHT_002_5toc8efa, &kDef_BHT_002_rawtemp,
};

Bytes be32(std::int32_t v) {
    const auto u = static_cast<std::uint32_t>(v);
    return {static_cast<std::uint8_t>(u >> 24), static_cast<std::uint8_t>(u >> 16),
            static_cast<std::uint8_t>(u >> 8), static_cast<std::uint8_t>(u)};
}

// setData frame carrying one datapoint, as tz_tuya_datapoints builds it.
Bytes dp_frame(std::uint8_t dp, std::uint8_t type, const Bytes& value) {
    Bytes f = {0x01, 0x00, 0x00, 0x00, 0x01, dp, type, 0x00,
               static_cast<std::uint8_t>(value.size())};
    f.insert(f.end(), value.begin(), value.end());
    return f;
}

// Decodes one datapoint; `found` is false when `key` was not emitted.
struct Decoded { bool found; Value v; };
Decoded decode_dp(const PreparedDefinition& def, std::uint8_t dp, std::uint8_t type,
                  const Bytes& value, const char* key) {
    const TuyaDpRecord recs[] = {{dp, type, std::span<const std::uint8_t>(value)}};
    auto msg = make_msg();
    auto raw = make_raw();
    RuntimeContext ctx{};
    const auto r = dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs, 1), def, raw, ctx);
    const Value* v = r.merged.find(key);
    return {v != nullptr, v ? *v : Value{}};
}

bool is_str(const Decoded& d, const char* want) {
    return d.found && d.v.type == ValueType::StringRef && d.v.str && std::strcmp(d.v.str, want) == 0;
}

bool is_float(const Decoded& d, float want) {
    return d.found && d.v.type == ValueType::Float && approx(d.v.f, want, 0.001f);
}

// Encoded setData frame for `key` = `v`; empty when no converter takes it.
Bytes encode(const PreparedDefinition& def, const char* key, const Value& v) {
    RuntimeContext ctx{};
    std::uint8_t frame[64]{};
    const auto r = dispatch_to_zigbee(def, key, v, ctx, frame);
    if (!r.ok) return {};
    assert(r.cluster_id == 0xEF00 && r.command_id == 0x00);
    Bytes b(frame, frame + r.frame_size);
    // Extra frames (z2m sends preset's DP2 and DP3 as two dataRequests): their datapoints appended after frame 0's.
    for (std::uint8_t f = 1; f <= r.frames_after; ++f) {
        ctx.tz_frame = f;
        std::uint8_t more[64]{};
        const auto x = dispatch_to_zigbee(def, key, v, ctx, more);
        assert(x.ok && x.frame_size > 5);
        b.insert(b.end(), more + 5, more + x.frame_size);
    }
    return b;
}

Value str_v(const char* s) { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
Value int_v(std::int64_t i) { Value v{}; v.type = ValueType::Int; v.i = i; return v; }
Value float_v(float f)      { Value v{}; v.type = ValueType::Float; v.f = f; return v; }

const Expose* find_expose(const PreparedDefinition& def, const char* name) {
    for (std::size_t i = 0; i < def.exposes_count; ++i)
        if (std::strcmp(def.exposes[i].name, name) == 0) return &def.exposes[i];
    return nullptr;
}

}  // namespace

// DP36 moesValve: z2m `running_state: value ? "idle" : "heat"` — true means idle.
static void test_running_state_inverted() {
    for (const auto* def : kFamily) {
        assert(is_str(decode_dp(*def, 36, 0x01, {0x01}, "running_state"), "idle"));
        assert(is_str(decode_dp(*def, 36, 0x01, {0x00}, "running_state"), "heat"));
        const Expose* x = find_expose(*def, "running_state");
        assert(x && x->type == ExposeType::Enum && x->access == Access::State);
        assert(x->enum_count == 2 && std::strcmp(x->enum_values[0], "idle") == 0 &&
               std::strcmp(x->enum_values[1], "heat") == 0);
    }
}

// DP1 `state`: z2m (legacy.ts:1902-1909) `system_mode: value ? "heat" : "off"`,
// written by moes_thermostat_standby as sendDataPointBool(state, value === "heat").
// The key is `system_mode` only; no `state` is decoded, written or exposed.
static void test_dp1_true_decodes_system_mode_heat() {
    for (const auto* def : kFamily) {
        assert(is_str(decode_dp(*def, 1, 0x01, {0x01}, "system_mode"), "heat"));
        assert(!decode_dp(*def, 1, 0x01, {0x01}, "state").found);
    }
}

static void test_dp1_false_decodes_system_mode_off() {
    for (const auto* def : kFamily) {
        assert(is_str(decode_dp(*def, 1, 0x01, {0x00}, "system_mode"), "off"));
        assert(!decode_dp(*def, 1, 0x01, {0x00}, "state").found);
    }
}

static void test_system_mode_heat_encodes_dp1_true() {
    for (const auto* def : kFamily)
        assert(encode(*def, "system_mode", str_v("heat")) == dp_frame(1, 0x01, {0x01}));
}

static void test_system_mode_off_encodes_dp1_false() {
    for (const auto* def : kFamily)
        assert(encode(*def, "system_mode", str_v("off")) == dp_frame(1, 0x01, {0x00}));
}

// z2m legacy moes_thermostat_standby: sendDataPointBool(1, value === "heat") — any other value (`cool`, `auto`,
// `HEAT`, true) sends DP1 false (W6-H3 fix 4).
static void test_system_mode_cool_refused() {
    for (const auto* def : kFamily) {
        assert(encode(*def, "system_mode", str_v("cool")) == dp_frame(1, 0x01, {0x00}));
        assert(encode(*def, "system_mode", str_v("auto")) == dp_frame(1, 0x01, {0x00}));
        assert(encode(*def, "system_mode", str_v("HEAT")) == dp_frame(1, 0x01, {0x00}));
    }
}

static void test_bht002_defs_expose_system_mode_not_state() {
    for (const auto* def : kFamily) {
        const Expose* x = find_expose(*def, "system_mode");
        assert(x && x->type == ExposeType::Enum && x->access == Access::StateSet);
        assert(x->enum_count == 2 && std::strcmp(x->enum_values[0], "off") == 0 &&
               std::strcmp(x->enum_values[1], "heat") == 0);
        assert(!find_expose(*def, "state"));
        assert(encode(*def, "state", str_v("ON")).empty());
        Value on{}; on.type = ValueType::Bool; on.b = true;
        assert(encode(*def, "state", on).empty());
    }
}

// DP2 moesHold: truthy = program. DP3 moesScheduleEnable: inverted. The
// write sends both as enums (z2m moes_thermostat_mode), here in one frame.
static void test_preset() {
    const Bytes hold    = {0x01, 0x00, 0x00, 0x00, 0x01,
                           0x02, 0x04, 0x00, 0x01, 0x00,    // DP2 = 0
                           0x03, 0x04, 0x00, 0x01, 0x01};   // DP3 = 1
    const Bytes program = {0x01, 0x00, 0x00, 0x00, 0x01,
                           0x02, 0x04, 0x00, 0x01, 0x01,    // DP2 = 1
                           0x03, 0x04, 0x00, 0x01, 0x00};   // DP3 = 0
    for (const auto* def : kFamily) {
        assert(is_str(decode_dp(*def, 2, 0x04, {0x01}, "preset"), "program"));
        assert(is_str(decode_dp(*def, 2, 0x01, {0x00}, "preset"), "hold"));
        assert(is_str(decode_dp(*def, 3, 0x04, {0x01}, "preset"), "hold"));
        assert(is_str(decode_dp(*def, 3, 0x04, {0x00}, "preset"), "program"));
        const Expose* x = find_expose(*def, "preset");
        assert(x && x->type == ExposeType::Enum && x->access == Access::StateSet &&
               x->enum_count == 2);
        assert(encode(*def, "preset", str_v("hold")) == hold);
        assert(encode(*def, "preset", str_v("program")) == program);
        // z2m moes_thermostat_mode: any other value sends DP2 1 + DP3 1 (W6-H3 fix 3, F2-2).
        const Bytes neither = {0x01, 0x00, 0x00, 0x00, 0x01, 0x02, 0x04, 0x00, 0x01, 0x01, 0x03, 0x04, 0x00, 0x01, 0x01};
        assert(encode(*def, "preset", str_v("auto")) == neither);
    }
}

// DP27: z2m decodes `v > 4000 ? v - 4096 : v` and writes `v < 0 ? 4096 + v : v`.
static void test_calibration() {
    for (const auto* def : kFamily) {
        const auto neg = decode_dp(*def, 27, 0x02, be32(4094), "local_temperature_calibration");
        assert(neg.found && neg.v.type == ValueType::Int && neg.v.i == -2);
        const auto pos = decode_dp(*def, 27, 0x02, be32(3), "local_temperature_calibration");
        assert(pos.found && pos.v.type == ValueType::Int && pos.v.i == 3);
        assert(encode(*def, "local_temperature_calibration", int_v(-2)) == dp_frame(27, 0x02, be32(4094)));
        assert(encode(*def, "local_temperature_calibration", float_v(-3.0f)) == dp_frame(27, 0x02, be32(4093)));
        assert(encode(*def, "local_temperature_calibration", int_v(5)) == dp_frame(27, 0x02, be32(5)));
        const Expose* x = find_expose(*def, "local_temperature_calibration");
        assert(x && x->access == Access::StateSet && x->value_min == -30 && x->value_max == 30);
    }
}

// Sensor enum carries its values (the UI had no options), config category;
// setpoint 5-90 (26.105.0) and z2m's limit ranges.
static void test_exposes() {
    for (const auto* def : kFamily) {
        const Expose* s = find_expose(*def, "sensor");
        assert(s && s->type == ExposeType::Enum && s->access == Access::StateSet &&
               s->category == ExposeCategory::Config && s->enum_count == 3);
        assert(std::strcmp(s->enum_values[0], "IN") == 0 && std::strcmp(s->enum_values[1], "AL") == 0 &&
               std::strcmp(s->enum_values[2], "OU") == 0);
        assert(encode(*def, "sensor", str_v("AL")) == dp_frame(43, 0x04, {0x01}));

        const Expose* sp = find_expose(*def, "current_heating_setpoint");
        assert(sp && sp->access == Access::StateSet && sp->value_min == 5 && sp->value_max == 90);
        // The 5toc8efa pair carries tenths (z2m: 0.5 steps on _TZE204_), the rest whole degrees.
        assert(sp->value_step == (def == &kDef_BHT_002_5toc8efa ? 0 : 1));
        const Expose* mx = find_expose(*def, "max_temperature_limit");
        assert(mx && mx->value_min == 0 && mx->value_max == 80);
        const Expose* mn = find_expose(*def, "min_temperature_limit");
        assert(mn && mn->value_min == 1 && mn->value_max == 10);   // 5 -> 10 in R10 (R165)
        const Expose* dz = find_expose(*def, "deadzone_temperature");
        assert(dz && dz->value_min == 0 && dz->value_max == 5 && dz->value_step == 1);
        assert(find_expose(*def, "program") && find_expose(*def, "local_temperature"));
        assert(std::strcmp(def->model, "BHT-002") == 0 && std::strcmp(def->vendor, "Moes") == 0);
    }
}

// Setpoint and limits: tenths on 5toc8efa, whole degrees elsewhere.
static void test_setpoint_scaling() {
    assert(is_float(decode_dp(kDef_BHT_002_5toc8efa, 16, 0x02, be32(215), "current_heating_setpoint"), 21.5f));
    assert(encode(kDef_BHT_002_5toc8efa, "current_heating_setpoint", float_v(21.5f)) == dp_frame(16, 0x02, be32(215)));
    for (const auto* def : {&kDef_BHT_002, &kDef_BHT_002_rawtemp}) {
        const auto sp = decode_dp(*def, 16, 0x02, be32(21), "current_heating_setpoint");
        assert(sp.found && sp.v.type == ValueType::Int && sp.v.i == 21);
        assert(encode(*def, "current_heating_setpoint", int_v(21)) == dp_frame(16, 0x02, be32(21)));
    }
}

// DP24 per z2m: 5toc8efa ÷10; the rest wrap 16-bit negatives the z2m way
// (`v - 65536 + 1`), then ÷10 except ztvwu4nk / ye5jkfsb (raw); ≥ 100 °C dropped.
// The DP is signed 32-bit (z2m decodes it signed too), so a negative sent in all
// four bytes stays as it is in every group; z2m's wrap turned it into -6554.5.
static void test_local_temperature_groups() {
    auto temp = [](const PreparedDefinition& def, std::int32_t raw) {
        return decode_dp(def, 24, 0x02, be32(raw), "local_temperature");
    };
    assert(is_float(temp(kDef_BHT_002, 235), 23.5f));
    assert(is_float(temp(kDef_BHT_002, 0xFFF6), -0.9f));
    assert(!temp(kDef_BHT_002, 1000).found);
    assert(is_float(temp(kDef_BHT_002_5toc8efa, 235), 23.5f));
    assert(!temp(kDef_BHT_002_5toc8efa, 0xFFF6).found);         // 6552.6 → dropped, no wrap
    assert(is_float(temp(kDef_BHT_002_rawtemp, 23), 23.0f));     // was 2.3 (÷10)
    assert(is_float(temp(kDef_BHT_002_rawtemp, 0xFFFE), -1.0f));
    assert(!temp(kDef_BHT_002_rawtemp, 235).found);
    assert(is_float(temp(kDef_BHT_002, -10), -1.0f));              // 0xFFFFFFF6
    assert(is_float(temp(kDef_BHT_002_5toc8efa, -10), -1.0f));
    assert(is_float(temp(kDef_BHT_002_rawtemp, -3), -3.0f));       // 0xFFFFFFFD
}

// DP101 weekly program on every group (was aoclfnxz only).
static void test_program_everywhere() {
    for (const auto* def : kFamily) {
        const Bytes sched(kSchedule36, kSchedule36 + 36);
        const TuyaDpRecord recs[] = {{101, 0x00, std::span<const std::uint8_t>(sched)}};
        auto msg = make_msg();
        auto raw = make_raw();
        RuntimeContext ctx{};
        const auto r = dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs, 1), *def, raw, ctx);
        const Value* p = r.merged.find("program");
        assert(p && p->type == ValueType::StringRef && std::strstr(p->str, "\"sunday_p2_temperature\":15.5,"));
        static char kept[1100];
        std::snprintf(kept, sizeof kept, "%s", p->str);
        g_kept = kept;
        RuntimeContext ectx{};
        ectx.state_text = kept_program;
        std::uint8_t frame[64]{};
        const auto e = dispatch_to_zigbee(*def, "program", str_v("{}"), ectx, frame);
        assert(e.ok && e.frame_size == 45 && std::memcmp(frame + 9, kSchedule36, 36) == 0);
        g_kept = nullptr;
    }
}

// All 36 values in one write need no kept program (z2m sends nothing then): a thermostat that has not reported its
// program since the hub started can still be given one. A value that is in neither the write nor the kept program is
// refused, never sent as 00:00 and 0 degrees: the hub keeps a write as it was sent until the thermostat reports.
static void test_program_whole_or_refused() {
    std::string all;
    for (const char* day : {"weekdays", "saturday", "sunday"})
        for (int p = 1; p <= 4; ++p) {
            char b[128];
            std::snprintf(b, sizeof b, ",\"%s_p%d_hour\":%d,\"%s_p%d_minute\":30,\"%s_p%d_temperature\":20.5",
                          day, p, 5 + p, day, p, day, p);
            all += b;
        }
    all[0] = '{';
    const std::string cut  = all.substr(0, all.rfind(',')) + "}";   // the last temperature is missing
    const std::string null = all.substr(0, all.rfind(':')) + ":null}";
    all += "}";
    std::uint8_t frame[64]{};
    for (const auto* def : kFamily) {
        RuntimeContext ctx{};
        auto r = dispatch_to_zigbee(*def, "program", str_v(all.c_str()), ctx, frame);
        assert(r.ok && r.frame_size == 45 && frame[8] == 36);
        for (int i = 0; i < 12; ++i)
            assert(frame[9 + i * 3] == 6 + i % 4 && frame[10 + i * 3] == 30 && frame[11 + i * 3] == 41);
        ctx.state_text = kept_program;   // keeps nothing
        assert(dispatch_to_zigbee(*def, "program", str_v(all.c_str()), ctx, frame).ok);
        assert(!dispatch_to_zigbee(*def, "program", str_v(cut.c_str()), ctx, frame).ok);
        assert(!dispatch_to_zigbee(*def, "program", str_v(null.c_str()), ctx, frame).ok);
        g_kept = "{\"weekdays_p1_hour\":7}";
        assert(!dispatch_to_zigbee(*def, "program", str_v("{\"weekdays_p1_minute\":30}"), ctx, frame).ok);
        assert(dispatch_to_zigbee(*def, "program", str_v(all.c_str()), ctx, frame).ok);
        g_kept = nullptr;
    }
}

// The one read the ConfigureFn sends while the definition is configured.
struct BhtRead { int n = 0; std::uint8_t ep = 0; std::uint16_t cluster = 0xFFFF; std::uint8_t count = 0; std::uint16_t manu = 1;
                 std::vector<std::uint8_t> ids; };
static BhtRead g_bht_read;
static bool bht_read(std::uint16_t, std::uint8_t ep, std::uint16_t cl, const std::uint8_t* ids, std::uint8_t n, std::uint16_t manu) {
    ++g_bht_read.n; g_bht_read.ep = ep; g_bht_read.cluster = cl; g_bht_read.count = n; g_bht_read.manu = manu;
    g_bht_read.ids.assign(ids, ids + 2 * n);
    return true;
}

// Pairing: tuyaBase magic packet (moes.ts:1510-1593, tuyaBase({forceTimeUpdates: true, timeStart: "1970"}); lib/tuya.ts:1345-1348);
// the MCU clock answered in the 1970 epoch. The packet is sent once, by the ConfigureFn (Task 11), no config step beside it.
static void test_configure() {
    const std::uint8_t kMagic[] = {0x04, 0x00, 0x00, 0x00, 0x01, 0x00,
                                   0x05, 0x00, 0x07, 0x00, 0xFE, 0xFF};
    for (const auto* def : kFamily) {
        assert(def->tuya_time_start == 1);
        assert(def->configure == ::zhc::tuya::extend::tuya_base_configure());
        assert(def->config_steps_count == 0);
        g_bht_read = BhtRead{};
        RuntimeContext ctx{};
        ctx.configure_read = bht_read;
        def->configure(0, ctx);
        assert(g_bht_read.n == 1 && g_bht_read.ep == 1 && g_bht_read.cluster == 0x0000 && g_bht_read.manu == 0 && g_bht_read.count == 6);
        assert(g_bht_read.ids.size() == sizeof(kMagic) && std::memcmp(g_bht_read.ids.data(), kMagic, sizeof(kMagic)) == 0);
    }
}

// Every z2m fingerprint lands on its group over the tuya + moes registries in
// adapter order; `_TZE200_ztvwu4nk` is no longer taken by a Tuya fan-coil def.
static void test_matcher() {
    std::vector<const PreparedDefinition*> merged(devices::tuya::kTuyaRegistry,
        devices::tuya::kTuyaRegistry + devices::tuya::kTuyaRegistryCount);
    merged.insert(merged.end(), devices::moes::kMoesRegistry,
                  devices::moes::kMoesRegistry + devices::moes::kMoesRegistryCount);
    const std::span<const PreparedDefinition* const> reg(merged.data(), merged.size());
    const struct { const char* manu; const PreparedDefinition* def; } kIds[] = {
        {"_TZE200_aoclfnxz", &kDef_BHT_002},          {"_TZE204_aoclfnxz", &kDef_BHT_002},
        {"_TZE200_u9bfwha0", &kDef_BHT_002},          {"_TZE204_u9bfwha0", &kDef_BHT_002},
        {"_TZE200_5toc8efa", &kDef_BHT_002_5toc8efa}, {"_TZE204_5toc8efa", &kDef_BHT_002_5toc8efa},
        {"_TZE200_ztvwu4nk", &kDef_BHT_002_rawtemp},  {"_TZE200_ye5jkfsb", &kDef_BHT_002_rawtemp},
        {"_TZE284_ye5jkfsb", &kDef_BHT_002_rawtemp},
    };
    for (const auto& id : kIds) assert(find_definition("TS0601", id.manu, reg) == id.def);
}

int main() {
    test_local_temperature_decode();
    test_child_lock_decode();
    test_sensor_enum_decode();
    test_multi_dp_frame_decodes_all_keys();
    test_program_decode();
    test_program_round_trip();
    test_program_encode_refused();
    test_running_state_inverted();
    test_dp1_true_decodes_system_mode_heat();
    test_dp1_false_decodes_system_mode_off();
    test_system_mode_heat_encodes_dp1_true();
    test_system_mode_off_encodes_dp1_false();
    test_system_mode_cool_refused();
    test_bht002_defs_expose_system_mode_not_state();
    test_preset();
    test_calibration();
    test_exposes();
    test_setpoint_scaling();
    test_local_temperature_groups();
    test_program_everywhere();
    test_program_whole_or_refused();
    test_configure();
    test_matcher();
    return 0;
}
