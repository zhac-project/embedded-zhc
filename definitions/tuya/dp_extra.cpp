// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared Tuya datapoint shapes (scale0_254to0_1000, text).
// z2m-source: lib/tuya.ts valueConverter.scale0_254to0_1000 / valueConverter.raw / valueConverter.static / valueConverter.errorOrBatteryLow, getDataValue.
#include "definitions/tuya/dp_extra.hpp"

#include "zhc/runtime/dispatch.hpp"   // RuntimeContext::alloc_str

#include <cmath>
#include <cstring>

namespace zhc::tuya {

bool tuya_dp_expand_round_scaled(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || e.divisor_f == 0.0f || !e.out_key) return false;
    Value v{}; v.type = ValueType::Int;
    // z2m mapNumberRange: (raw * 254) / device_max, then Math.round (halves round up, towards +inf). divisor_f is
    // device_max / 254 as a float; take the whole device_max back out of it so the halves (250 -> 63.5 -> 64 on a
    // 0..1000 datapoint) are exact instead of 63.4999995 -> 63.
    const double device_max = std::round(static_cast<double>(e.divisor_f) * 254.0);
    v.i = static_cast<std::int64_t>(std::floor(static_cast<double>(raw.i) * 254.0 / device_max + 0.5));
    out.put(e.out_key, v);
    return true;
}

namespace {
// z2m tuya.ts:18489-18509.
constexpr std::int64_t kStepsDevice[] = {300, 410, 520, 650, 1000};
constexpr std::int64_t kStepsBrightness[] = {51, 102, 153, 203, 254};
constexpr double kStepsBrightnessLimit[] = {25.0, 76.0, 127.0, 178.0};
}  // namespace

bool tuya_dp_expand_brightness_steps(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    Value v{}; v.type = ValueType::Int;
    v.i = kStepsBrightness[4];
    for (std::size_t i = 0; i < 4; ++i)
        if (raw.i <= kStepsDevice[i]) { v.i = kStepsBrightness[i]; break; }
    out.put(e.out_key, v);
    return true;
}

std::int64_t tuya_brightness_steps_to_device(double brightness) {
    for (std::size_t i = 0; i < 4; ++i)
        if (brightness <= kStepsBrightnessLimit[i]) return kStepsDevice[i];
    return kStepsDevice[4];
}

bool tuya_dp_expand_minutes(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    Value v{}; v.type = ValueType::Int;
    v.i = static_cast<std::int64_t>(std::floor(static_cast<double>(raw.i) / 60.0 + 0.5));   // Math.round: a half goes up
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_battery_minus_50(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    Value v{}; v.type = ValueType::Int;
    v.i = raw.i - 50;   // z2m scale(0, 100, 50, 150) from(): mapNumberRange(v, 50, 150, 0, 100) = v - 50, no clamp (utils.ts:98)
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_clamped(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key || !e.expand_cfg || e.divisor < 2) return false;
    const TuyaClampCfg& c = *static_cast<const TuyaClampCfg*>(e.expand_cfg);
    double v = static_cast<double>(raw.i) / static_cast<double>(e.divisor);
    v = v > c.max ? c.max : (v < c.min ? c.min : v);   // divideByWithLimits from(): v / value > max ? max : Math.max(v / value, min)
    Value r{}; r.type = ValueType::Float; r.f = static_cast<float>(v);
    out.put(e.out_key, r);
    return true;
}

bool tuya_dp_expand_div10_above(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    Value v{};
    if (raw.i > e.divisor) { v.type = ValueType::Float; v.f = static_cast<float>(static_cast<double>(raw.i) / 10.0); }   // `v > limit ? v / 10 : v`
    else                   { v.type = ValueType::Int;   v.i = raw.i; }
    out.put(e.out_key, v);
    return true;
}

bool tuya_minutes_to_seconds(const Value& in, std::int64_t& seconds) {
    double m = 0.0;
    if      (in.type == ValueType::Float) m = static_cast<double>(in.f);
    else if (in.type == ValueType::Int)   m = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint)  m = static_cast<double>(in.u);
    else return false;
    if (m != m) return false;                                       // NaN
    const double s = std::floor(m + 0.5) * 60.0;                    // Math.round(v) * 60
    if      (s >= 2147483647.0)  seconds = 2147483647;
    else if (s <= -2147483648.0) seconds = -2147483647 - 1;
    else                         seconds = static_cast<std::int64_t>(s);
    return true;
}

bool tuya_dp_expand_override_temperature(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!e.out_key) return false;
    std::int64_t r = 0;
    if (raw.type == ValueType::Int) r = raw.i;
    else if (raw.type == ValueType::Uint && raw.u <= 0x7FFFFFFFu) r = static_cast<std::int64_t>(raw.u);
    else if (raw.type == ValueType::BytesRef) {
        if (raw.bytes.size() < 2) return false;                     // z2m: `if (v.length < 2) return null`
        r = static_cast<std::int64_t>(raw.bytes[0]) | (static_cast<std::int64_t>(raw.bytes[1]) << 8);   // readUInt16LE(0)
    } else return false;
    if (r > 32767) r -= 65536;
    double t = static_cast<double>(r) / 10.0;
    if (t > 40.0) t = 40.0;                                          // Math.max(5, Math.min(40, raw / 10))
    if (t < 5.0)  t = 5.0;
    Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(t);
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_cover_position(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    out.put(e.out_key, raw);
    Value st{}; st.type = ValueType::StringRef; st.str = raw.i == 0 ? "CLOSE" : "OPEN";
    out.put("state", st);
    return true;
}

bool tuya_dp_expand_cover_position_inv(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    // z2m coverPositionInverted.from: position = 100 - v, then publish({state}) from that position. The clamp is the
    // one the plain kTuyaDpFlagInvertPosition decode has: a malformed report is not a negative percent.
    Value p{}; p.type = ValueType::Int;
    p.i = 100 - (raw.i < 0 ? 0 : (raw.i > 100 ? 100 : raw.i));
    out.put(e.out_key, p);
    Value st{}; st.type = ValueType::StringRef; st.str = p.i == 0 ? "CLOSE" : "OPEN";
    out.put("state", st);
    return true;
}

bool tuya_dp_expand_text(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || !e.out_key) return false;
    const char* s = ctx.alloc_str(reinterpret_cast<const char*>(raw.bytes.data()), raw.bytes.size());
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_first_byte_lookup(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* c = static_cast<const TuyaFirstByteCfg*>(e.expand_cfg);
    if (!c || !e.out_key) return false;
    std::uint64_t b = 0;
    if (raw.type == ValueType::BytesRef && !raw.bytes.empty()) b = raw.bytes[0];
    else if (raw.type == ValueType::Uint)                      b = raw.u;
    else if (raw.type == ValueType::Int && raw.i >= 0)         b = static_cast<std::uint64_t>(raw.i);
    else return false;
    for (std::uint8_t i = 0; i < c->n; ++i) {
        if (c->tbl[i].value == b) {
            Value v{}; v.type = ValueType::StringRef; v.str = c->tbl[i].label;
            out.put(e.out_key, v);
            return true;
        }
    }
    return false;   // an unmapped byte publishes nothing, as z2m (undefined)
}

bool tuya_dp_expand_value_is(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.enum_table || !e.out_key) return false;
    Value v{}; v.type = ValueType::Bool; v.b = raw.i == static_cast<std::int64_t>(e.enum_table[0].value);
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_static_label(const TuyaDpMapEntry& e, const Value&, RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!e.expand_cfg || !e.out_key) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = static_cast<const char*>(e.expand_cfg);
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_none_presence_move(const TuyaDpMapEntry&, const Value& raw, RuntimeContext&,
                                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::int64_t n;
    if (raw.type == ValueType::Uint)      n = raw.u > 3 ? 3 : static_cast<std::int64_t>(raw.u);   // anything above 2 is "none" / false
    else if (raw.type == ValueType::Int)  n = raw.i;
    else if (raw.type == ValueType::Bool) n = raw.b ? 1 : 0;
    else return false;
    Value state{}; state.type = ValueType::StringRef; state.str = n == 1 ? "presence" : n == 2 ? "move" : "none";
    Value presence{}; presence.type = ValueType::Bool; presence.b = n == 1 || n == 2;
    out.put("state", state);
    out.put("presence", presence);
    return true;
}

bool tuya_dp_expand_error_or_battery_low(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::int64_t n;
    if (raw.type == ValueType::Int)       n = raw.i;
    else if (raw.type == ValueType::Uint) n = static_cast<std::int64_t>(raw.u);
    else if (raw.type == ValueType::Bool) n = raw.b ? 1 : 0;
    else return false;
    Value err{}; err.type = ValueType::Int; err.i = n;
    out.put("error", err);
    if (e.out_key) {
        Value low{}; low.type = ValueType::Bool; low.b = n == 1;
        out.put(e.out_key, low);
    }
    return true;
}

namespace {
// The numeric emit of a value datapoint: an Int for divisor 0 / 1, a Float n / divisor above.
void put_scaled(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::int64_t n, std::int32_t divisor) {
    Value v{};
    if (divisor > 1) { v.type = ValueType::Float; v.f = static_cast<float>(n) / static_cast<float>(divisor); }
    else             { v.type = ValueType::Int;   v.i = n; }
    out.put(key, v);
}
}  // namespace

bool tuya_dp_expand_power_signed(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    // lib/tuya.ts:1905: `v > 0x0fffffff ? (0x1999999c - v) * -1 : v`.
    put_scaled(out, e.out_key, raw.i > 0x0fffffff ? raw.i - 0x1999999c : raw.i, e.divisor);
    return true;
}

bool tuya_dp_expand_legacy_sign(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    // lib/legacy.ts:2061 / :3119: `(value > 0x2000 ? value - 0xffff : value) / 10` (0xFFF6 = 65526 -> -9 -> -0.9).
    put_scaled(out, e.out_key, raw.i > 0x2000 ? raw.i - 0xffff : raw.i, e.divisor);
    return true;
}

bool tuya_dp_expand_sdm01_v2_only(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    if (DeviceRuntimeState* st = ctx.device_state()) st->scratch[kSdm01V2Slot] = 1;
    put_scaled(out, e.out_key, raw.i, e.divisor);
    return true;
}

bool tuya_dp_expand_sdm01_variant(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* v2 = static_cast<const TuyaSdm01V2*>(e.expand_cfg);
    if (raw.type != ValueType::Int || !e.out_key || !v2) return false;
    DeviceRuntimeState* st = ctx.device_state();
    if (st && st->scratch[kSdm01V2Slot]) put_scaled(out, v2->key, raw.i, v2->divisor);
    else                                 put_scaled(out, e.out_key, raw.i, e.divisor);
    return true;
}

// ── system_mode from a power datapoint and a mode datapoint (see dp_extra.hpp) ──
namespace {
constexpr const char* kKeyMode  = "system_mode_device";   // z2m meta.state.system_mode_device
constexpr const char* kKeyPower = "power_state_device";   // z2m meta.state.power_state_device

// The last value this report put under `key` (z2m runs the datapoints of one report in order on one meta.state; see dp_extra.hpp for the one order that differs).
const Value* last_put(const FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key) {
    for (int i = static_cast<int>(out.count) - 1; i >= 0; --i)
        if (out.items[i].key && std::strcmp(out.items[i].key, key) == 0) return &out.items[i].value;
    return nullptr;
}

// The kept mode as the row's own word (static text), nullptr when none is kept or the kept text names no mode.
const char* kept_mode(const TuyaSystemModeCfg& c, RuntimeContext& ctx, const FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (const Value* v = last_put(out, kKeyMode); v && v->type == ValueType::StringRef) return v->str;
    char b[48];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, kKeyMode, b, sizeof b)) return nullptr;
    b[sizeof b - 1] = '\0';
    for (std::uint8_t i = 0; i < c.n; ++i)
        if (std::strcmp(b, c.modes[i].label) == 0) return c.modes[i].label;
    return nullptr;
}

// z2m `meta.state.power_state_device === false`: only a power state KNOWN to be off counts, an unknown one is on.
bool power_known_off(RuntimeContext& ctx, const FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (const Value* v = last_put(out, kKeyPower); v && v->type == ValueType::Bool) return !v->b;
    char b[8];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, kKeyPower, b, sizeof b)) return false;
    b[sizeof b - 1] = '\0';
    return b[0] == '0' && b[1] == '\0';   // the shadow answers a Bool as "1" / "0"
}

Value word(const char* s) { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }

bool put_frame(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t dp, TuyaDpType type, std::uint8_t v) {
    if (out.size() < 10) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = 0x00; out[3] = 0x00; out[4] = 0x01;   // as tz_tuya_datapoints: setData, tuya seq 1
    out[5] = dp; out[6] = static_cast<std::uint8_t>(type); out[7] = 0x00; out[8] = 0x01; out[9] = v;
    n = 10;
    return true;
}
}  // namespace

bool tuya_dp_expand_system_mode_power(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* c = static_cast<const TuyaSystemModeCfg*>(e.expand_cfg);
    if (!c) return false;
    bool on;
    switch (raw.type) {
        case ValueType::Bool: on = raw.b; break;
        case ValueType::Uint: on = raw.u != 0; break;
        case ValueType::Int:  on = raw.i != 0; break;
        default: return false;
    }
    if (c->follows_power) { Value p{}; p.type = ValueType::Bool; p.b = on; out.put(kKeyPower, p); }
    const char* kept = on ? kept_mode(*c, ctx, out) : nullptr;
    out.put("system_mode", word(!on ? "off" : kept ? kept : c->fallback));
    return true;
}

bool tuya_dp_expand_system_mode_mode(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* c = static_cast<const TuyaSystemModeCfg*>(e.expand_cfg);
    if (!c || raw.type != ValueType::Uint) return false;
    const TuyaEnumEntry* m = nullptr;
    for (std::uint8_t i = 0; i < c->n && !m; ++i)
        if (c->modes[i].value == raw.u) m = &c->modes[i];
    if (!m) return false;
    out.put(kKeyMode, word(m->label));
    out.put("system_mode", word(c->follows_power && power_known_off(ctx, out) ? "off" : m->label));
    return true;
}

bool tz_tuya_system_mode(const TuyaDpMapEntry& e, const Value& in, RuntimeContext& ctx, std::span<std::uint8_t> out,
                         std::size_t& out_size) {
    out_size = 0;
    const auto* c = static_cast<const TuyaSystemModeCfg*>(e.expand_cfg);
    if (!c || in.type != ValueType::StringRef || !in.str) return false;
    const bool off = std::strcmp(in.str, "off") == 0;
    const TuyaEnumEntry* m = nullptr;
    for (std::uint8_t i = 0; i < c->n && !off && !m; ++i)
        if (std::strcmp(in.str, c->modes[i].label) == 0) m = &c->modes[i];
    if (!off && !m) return false;   // z2m BAC-001 sends DP1 true and then throws, BAC-002 / L2-T-F-MF send DP1 true alone: nothing goes here
    if (ctx.tz_frame == 0) {
        if (!put_frame(out, out_size, c->power_dp, TuyaDpType::Bool, off ? 0 : 1)) return false;
        if (!off) ctx.tz_frames_after = 1;
        return true;
    }
    return ctx.tz_frame == 1 && !off && put_frame(out, out_size, c->mode_dp, TuyaDpType::Enum, static_cast<std::uint8_t>(m->value));
}

// z2m me201wzSetting (see TuyaValueTwinCfg): Math.round(v * scale) as an s32 value datapoint, on the twin datapoint first and then on the row's.
bool tz_tuya_value_twin(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                        std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    const auto* c = static_cast<const TuyaValueTwinCfg*>(self.user_config);
    if (!c || key != c->key) return false;
    double d = 0.0;
    if (in.type == ValueType::Uint)       d = static_cast<double>(in.u);
    else if (in.type == ValueType::Int)   d = static_cast<double>(in.i);
    else if (in.type == ValueType::Float) d = static_cast<double>(in.f);
    else return false;
    const double r = std::floor(d * static_cast<double>(c->scale) + 0.5);   // Math.round: half up
    if (!(r >= -2147483648.0 && r <= 2147483647.0) || out.size() < 13) return false;
    const std::uint32_t u = static_cast<std::uint32_t>(static_cast<std::int32_t>(r));
    const std::uint8_t dp = ctx.tz_frame == 0 ? c->dp : c->twin_dp;
    if (ctx.tz_frame > 1) return false;
    if (ctx.tz_frame == 0) ctx.tz_frames_before = 1;
    const std::uint8_t frame[] = { 0x01, 0x00, 0x00, 0x00, 0x01, dp, static_cast<std::uint8_t>(TuyaDpType::Numeric), 0x00, 0x04,
                                   static_cast<std::uint8_t>(u >> 24), static_cast<std::uint8_t>(u >> 16), static_cast<std::uint8_t>(u >> 8), static_cast<std::uint8_t>(u) };
    std::memcpy(out.data(), frame, sizeof frame);
    out_size = sizeof frame;
    return true;
}

// lib/tuya.ts:315-333.
extern const char* const kTuyaCircuitBreakerFaults[] = {
    "short_circuit", "surge", "overload", "leakage_current",
    "temperature", "fire", "high_power", "self_test",
    "over_current", "unbalance", "over_voltage", "under_voltage",
    "miss_phase", "outage", "magnetism", "credit",
    "no_balance",
};
extern const TuyaFaultTable kTuyaCircuitBreakerFaultTable{
    kTuyaCircuitBreakerFaults, sizeof(kTuyaCircuitBreakerFaults) / sizeof(kTuyaCircuitBreakerFaults[0]) };

}  // namespace zhc::tuya
