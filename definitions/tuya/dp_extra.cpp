// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared Tuya datapoint shapes (scale0_254to0_1000, text).
// z2m-source: lib/tuya.ts valueConverter.scale0_254to0_1000 / valueConverter.raw / valueConverter.static / valueConverter.errorOrBatteryLow, getDataValue.
#include "definitions/tuya/dp_extra.hpp"

#include "zhc/runtime/dispatch.hpp"   // RuntimeContext::alloc_str

#include <cmath>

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

}  // namespace zhc::tuya
