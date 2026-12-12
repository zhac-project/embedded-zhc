// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Task 56 (z2m tuya.ts:21580 MTD285-ZB, :29103 MSA201Z): the datapoint rows of two radars, copied verbatim from the shared tables
// kTbl_TuyaDpMapEntry_719a31140a98 (35 rows, `_TZE204_aai5grix`, `_TZE284_aai5grix`) and kTbl_TuyaDpMapEntry_c55d3a50fd1d (20 rows, `_TZE284_ajuasrmx`,
// `_TZE200_hyhl5y36`, `_TZE284_ozf4e02o`) plus the rows Task 56 adds. A changed row count in the shared tables would rebuild every file that includes
// tables_tuya.hpp. Generated once by zhac-tools/parity/tuya_2026_12_11/scripts/t56_radar_tables.py, then edited by hand.
// z2m-source: tuya.ts #MTD285-ZB #MSA201Z

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::tuya {

// MTD285-ZB DP1 (tuya.ts:21669-21680): ONE datapoint, two keys, `{presence: v !== 0, state: v === 0 ? "none" : v === 1 ? "presence" : "move"}`.
inline bool tuya_dp_expand_presence_ne0(const TuyaDpMapEntry&, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::int64_t n;
    if      (raw.type == ValueType::Uint) n = raw.u > 3 ? 3 : static_cast<std::int64_t>(raw.u);   // anything above 1 is "move"
    else if (raw.type == ValueType::Int)  n = raw.i;
    else if (raw.type == ValueType::Bool) n = raw.b ? 1 : 0;
    else return false;
    Value state{}; state.type = ValueType::StringRef; state.str = n == 0 ? "none" : n == 1 ? "presence" : "move";
    Value presence{}; presence.type = ValueType::Bool; presence.b = n != 0;
    out.put("state", state);
    out.put("presence", presence);
    return true;
}

inline constexpr TuyaEnumEntry kStartNoiseCollect[] = { {0, "start"} };
inline constexpr TuyaEnumEntry kMsa201zState[] = { {0, "absence"}, {1, "presence"}, {2, "disabled"} };
inline constexpr TuyaEnumEntry kMsa201zPresent[] = { {1, "presence"} };

inline constexpr TuyaDpMapEntry kMtd285Rows[] = {
    { 3, "min_distance", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 4, "max_distance", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 9, "target_distance", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "gate_enable_01", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 102, "gate_enable_02", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 103, "gate_enable_03", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 104, "gate_enable_04", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 105, "gate_enable_05", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 106, "gate_enable_06", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 107, "gate_enable_07", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 108, "gate_enable_08", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 109, "gate_enable_09", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 110, "gate_enable_10", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 111, "gate_enable_11", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1f64d1d3cc43[0]) },
    { 112, "configuration_gate", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 113, "move_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "presence_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "nearest_target_gate", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 116, "target_countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "target_velocity", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 118, "debug_switch", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 119, "led_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_a358b5c0cbae, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a358b5c0cbae)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_a358b5c0cbae[0]) },
    { 120, "delay_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 121, "block_time", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 122, "judge_logic", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_8cd977b917c7, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8cd977b917c7)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_8cd977b917c7[0]) },
    { 123, "noise_collect_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5dbcf07b70fb, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5dbcf07b70fb)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5dbcf07b70fb[0]) },
    { 124, "device_control", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_d1363d651a0b, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d1363d651a0b)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_d1363d651a0b[0]) },
    { 125, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 126, "presence_sensitivity", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_424d04ec0448, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_424d04ec0448)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_424d04ec0448[0]) },
    { 127, "move_sensitivity", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_424d04ec0448, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_424d04ec0448)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_424d04ec0448[0]) },
    { 128, "scene_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b3859f4947d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7b3859f4947d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_7b3859f4947d[0]) },
    { 129, "illuminance_report", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 130, "move_detect", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 131, "distance_report", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 132, "speed_report", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_274321251be0, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    // Task 56: DP1 has no key in z2m (tuya.ts:21669); DP123 `start_noise_collect` is z2m's write-only button row, listed AFTER the status row (tuya.ts:21707-21715):
    // `to: enum(0)`. It never decodes (the ignore expander claims the report), so `noise_collect_status` above keeps the datapoint.
    { 1, nullptr, ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_presence_ne0, nullptr },
    { 123, "start_noise_collect", ::zhc::TuyaDpType::Enum, 1, kStartNoiseCollect, 1, 0, 0.0f, &tuya_dp_expand_ignore, nullptr },
};

inline constexpr TuyaDpMapEntry kMsa201zRows[] = {
    { 2, "trigger_distance", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "lux_difference_value", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 107, "indicator", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "hold_delay_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "current_status", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_11e8b7e43424, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_11e8b7e43424)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_11e8b7e43424[0]) },
    { 109, "enable_sensor", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 110, "sensitivity", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_cdd0502b0adc, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_cdd0502b0adc)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_cdd0502b0adc[0]) },
    { 112, "status_flip", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 113, "interference_positions", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "forbidden_area", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 115, "daylight_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "single_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 118, "find_device", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 119, "lux_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_dffdce39dee7, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_dffdce39dee7)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_dffdce39dee7[0]) },
    { 120, "lux_report_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_56996e194e06, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_56996e194e06)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_56996e194e06[0]) },
    { 121, "lux_difference_threshold", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 122, "lux_timed_interval", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 123, "absence_circling_report", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 124, "absence_circling_interval", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    // Task 56: DP1 (tuya.ts:29271-29301): `state` {0 absence, 1 presence, 2 disabled} (a value row and an enum twin, both read only: z2m refuses a write of
    // `state`, "No datapoint defined") and `presence` true only for 1 (an enum row through kTuyaDpFlagEnumBool and a value row through value_is).
    dp::lookup_twin(1, "state", kMsa201zState, 3, ::zhc::TuyaDpType::Numeric),
    dp::lookup_twin(1, "state", kMsa201zState, 3, ::zhc::TuyaDpType::Enum),
    { 1, "presence", ::zhc::TuyaDpType::Enum, 1, kMsa201zPresent, 1, kTuyaDpFlagEnumBool },
    dp::value_is(1, "presence", kMsa201zPresent, 1),
};

}  // namespace zhc::tuya
