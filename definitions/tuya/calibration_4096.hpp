// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m tuya.valueConverter.localTemperatureCalibration (and legacy moes_thermostat_calibration): a 12-bit offset —
// from: v > 4000 ? v - 4096 : v; to: v < 0 ? 4096 + v : v (node: -3 → DP value 4093 = 00 00 0F FD). W6-T6a2: one copy
// for Moes BHT-002 and ZHT-002. Tuya parity round (Task 15): dp::calibration_4096 + Calibration4096<Dp> for the fan coils
// (fancoil DP44, BAC-002-ALZB / TYBAC-006 DP27); the write rounds the 4096-based sum as z2m does.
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
    if (!std::isfinite(v)) return false;
    // z2m `to` is v < 0 ? 4096 + v : v, and the frame builder rounds that sum (convertDecimalValueTo4ByteHexArray,
    // Math.round: a half goes up): -1.5 -> 4094.5 -> 4095, 2.5 -> 3.
    const double sum = std::floor((v < 0 ? 4096.0 + v : v) + 0.5);
    // The device value is 32 bits: a number beyond it is refused (the cast below was undefined for 1e30; Task 35, M2 of the Task 15 review).
    if (!(sum >= -2147483648.0 && sum <= 2147483647.0)) return false;
    Value w{}; w.type = ValueType::Int; w.i = static_cast<std::int64_t>(sum);
    return tz_tuya_datapoints(key, w, self, def, ctx, out, out_size);
}

namespace dp {
// The decode row of a 12-bit calibration datapoint (fz_calibration_4096 is the expander; the divisor is not used).
constexpr TuyaDpMapEntry calibration_4096(std::uint8_t dp_id) {
    return { dp_id, "local_temperature_calibration", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &fz_calibration_4096 };
}
}  // namespace dp

// The write side for a definition whose table carries dp::calibration_4096(Dp): `Calibration4096<Dp>::tz` is a keyed
// converter that goes BEFORE the definition's wildcard DP writer in to_zigbee.
template <std::uint8_t Dp>
struct Calibration4096 {
    static constexpr TuyaDpMapEntry entry[] = { { Dp, "local_temperature_calibration", TuyaDpType::Numeric, 1, nullptr, 0 } };
    static constexpr TuyaDatapointMap map{ entry, 1 };
    static constexpr TzConverter tz{ .key = "local_temperature_calibration", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
                                     .command_id = 0x00, .fn = &tz_calibration_4096, .user_config = &map };
};

}  // namespace zhc::tuya
