// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// ZY-M100 presence radar family (Task 55; z2m tuya.ts:17361 ZY-M100-S_2, :21076 ZY-M100-24G, :21133 ZY-M100-24GV2, :21182 ZY-M100-24GV3, :23668 RT_ZCZ03Z,
// :23907 ZY-M100-S_3). Header-only, so that no widely included header changes.
//   tuya_dp_expand_div10_read  - z2m `divideBy10FromOnly` (lib/tuya.ts:1655): read v / 10, write the number unchanged (the row's divisor stays 1, so the
//                                shared writer sends the value as given). ZY-M100-24G DP106 `motion_sensitivity`, DP111 `presence_sensitivity`.
//   tuya_dp_expand_drop_zero   - z2m `from: v === 0 ? undefined : v` (tuya.ts:21286, :21291): the firmware reports 0 now and then, the report is claimed and
//                                nothing is published. ZY-M100-24GV3 DP2 `move_sensitivity`, DP102 `presence_sensitivity` (the write is a plain number).
//   kZyM100S2Rows / kZyM100S2RowsInv - the 8 rows of the shared kTbl_TuyaDpMapEntry_5f3b81f32d11 (copied verbatim: a changed row count there would rebuild
//                                every file that includes tables_tuya.hpp) plus DP1 `presence` (z2m: `_TZE284_iadro9bf` trueFalse0, every other id trueFalse1).
// z2m-source: lib/tuya.ts valueConverter.divideBy10FromOnly, tuya.ts #ZY-M100-S_2 #ZY-M100-24GV3

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"

namespace zhc::tuya {

inline bool tuya_dp_expand_div10_read(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!e.out_key || (raw.type != ValueType::Int && raw.type != ValueType::Uint)) return false;
    const double v = raw.type == ValueType::Int ? static_cast<double>(raw.i) : static_cast<double>(raw.u);
    Value r{}; r.type = ValueType::Float; r.f = static_cast<float>(v / 10.0);
    out.put(e.out_key, r);
    return true;
}

inline bool tuya_dp_expand_drop_zero(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!e.out_key || (raw.type != ValueType::Int && raw.type != ValueType::Uint)) return false;
    const bool zero = raw.type == ValueType::Int ? raw.i == 0 : raw.u == 0;
    if (zero) return true;   // claimed, nothing published
    out.put(e.out_key, raw);
    return true;
}

namespace dp {
constexpr TuyaDpMapEntry numeric_div10_read(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_div10_read, nullptr };
}
constexpr TuyaDpMapEntry numeric_drop_zero(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_drop_zero, nullptr };
}
}  // namespace dp

inline constexpr TuyaEnumEntry kZyM100State[] = { {0, "none"}, {1, "presence"}, {2, "move"} };
// z2m trueFalse(4) (lib/tuya.ts:1579): true only when the datapoint is 4 (RT_ZCZ03Z DP1); an enum row reads it through kTuyaDpFlagEnumBool, a value row through value_is.
inline constexpr TuyaEnumEntry kZyM100Four[] = { {4, "presence"} };

#define ZHC_ZY_M100_S2_COMMON \
    { 9, "target_distance", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 }, \
    { 12, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 }, \
    { 104, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 }, \
    { 2, "radar_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 }, \
    { 4, "maximum_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 }, \
    { 3, "minimum_range", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 }, \
    { 102, "fading_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 }, \
    { 101, "detection_delay", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 }

inline constexpr TuyaDpMapEntry kZyM100S2Rows[] = { dp::binary(1, "presence"), ZHC_ZY_M100_S2_COMMON };
inline constexpr TuyaDpMapEntry kZyM100S2RowsInv[] = { dp::binary_inv(1, "presence"), ZHC_ZY_M100_S2_COMMON };
#undef ZHC_ZY_M100_S2_COMMON

}  // namespace zhc::tuya
