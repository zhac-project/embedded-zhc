// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// The `current_heating_setpoint` write of the Tuya radiator valves whose z2m converter clamps the value by the preset the device is in.
//
//   AR331     (tuya.ts:6432-6446)  `if (v < 5) v = 5; if (preset === "leave" && v > 15) v = 15; Math.round(v * 10)`; nothing caps it from above (z2m sends 41 degrees as 410).
//   AR331Pro  (tuya.ts:6609-6624)  `if (v < 5) v = 5; if (v > 40) v = 40; holiday: v > 15 -> 15; eco: v > 18 -> 18; comfort: v < 18.5 -> 18.5; Math.round(v * 10)`.
//
// z2m reads the preset from `meta.state.preset`, the state it keeps for the device; here that is the hub's shadow (RuntimeContext::state_text). A preset the
// hub has not kept (or one no rule names) leaves only the bounds that do not depend on it. The clamped number then goes through the definition's own datapoint
// row of the key (tz_tuya_datapoints: x10, rounded as Math.round).
//
// z2m-source: devices/tuya.ts #AR331, #AR331Pro (tuyaDatapoints row 4).

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>

#include "definitions/tuya/_shared.hpp"

namespace zhc::tuya {

struct TuyaPresetCap {
    const char* preset;
    double      max;    // NAN: no upper cap in this preset
    double      min;    // NAN: no lower cap in this preset
};
struct TuyaPresetSetpointRule {
    double               lo;        // `if (v < lo) v = lo`
    double               hi;        // `if (v > hi) v = hi`; NAN: none
    const TuyaPresetCap* caps;
    std::uint8_t         n_caps;
};

inline bool tz_preset_setpoint(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                               std::span<std::uint8_t> out, std::size_t& n, const TuyaPresetSetpointRule& rule) {
    n = 0;
    double v = 0.0;
    if      (in.type == ValueType::Float) v = static_cast<double>(in.f);
    else if (in.type == ValueType::Int)   v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint)  v = static_cast<double>(in.u);
    else return false;
    if (v != v) return false;                                       // NaN
    const double was = v;
    if (v < rule.lo) v = rule.lo;
    if (!std::isnan(rule.hi) && v > rule.hi) v = rule.hi;
    char kept[48];
    if (ctx.state_text && ctx.state_text(ctx.device_index, "preset", kept, sizeof kept)) {
        kept[sizeof kept - 1] = '\0';
        for (std::uint8_t i = 0; i < rule.n_caps; ++i) {
            if (std::strcmp(kept, rule.caps[i].preset) != 0) continue;
            if (!std::isnan(rule.caps[i].max) && v > rule.caps[i].max) v = rule.caps[i].max;
            if (!std::isnan(rule.caps[i].min) && v < rule.caps[i].min) v = rule.caps[i].min;
        }
    }
    Value w = in;
    if (v != was) { w = Value{}; w.type = ValueType::Float; w.f = static_cast<float>(v); }
    // The definition's own row of the key writes it (the catch-all leaves a key a converter of its own names; this wrapper is that converter).
    TzConverter inner = self;
    inner.key = nullptr;
    inner.fn = &tz_tuya_datapoints;
    return tz_tuya_datapoints(key, w, inner, def, ctx, out, n);
}

}  // namespace zhc::tuya
