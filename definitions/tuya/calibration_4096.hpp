// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m tuya.valueConverter.localTemperatureCalibration (and legacy moes_thermostat_calibration): a 12-bit offset —
// from: v > 4000 ? v - 4096 : v; to: v < 0 ? 4096 + v : v (node: -3 → DP value 4093 = 00 00 0F FD). W6-T6a2: one copy
// for Moes BHT-002 and ZHT-002.
//   * fz: a TuyaDpMapEntry expand fn on the calibration DP (Numeric row).
//   * tz: a keyed TzConverter whose user_config is a TuyaDatapointMap holding that DP's Numeric row; list it before
//     the definition's DP writer (which would send a negative as s32).

#include <cmath>
#include <span>
#include <string_view>

#include "definitions/tuya/_shared.hpp"

namespace zhc::tuya {

inline bool fz_calibration_4096(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int) return false;
    Value v{}; v.type = ValueType::Int; v.i = raw.i > 4000 ? raw.i - 4096 : raw.i;
    out.put(e.out_key, v);
    return true;
}

inline bool tz_calibration_4096(std::string_view key, const Value& in, const TzConverter& self,
                                const PreparedDefinition& def, RuntimeContext& ctx,
                                std::span<std::uint8_t> out, std::size_t& out_size) {
    double v = 0;
    if      (in.type == ValueType::Int)   v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint)  v = static_cast<double>(in.u);
    else if (in.type == ValueType::Float) v = in.f;
    else return false;
    Value w{}; w.type = ValueType::Int; w.i = std::llround(v);
    if (w.i < 0) w.i += 4096;
    return tz_tuya_datapoints(key, w, self, def, ctx, out, out_size);
}

}  // namespace zhc::tuya
