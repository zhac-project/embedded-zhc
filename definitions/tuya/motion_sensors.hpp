// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// MIR-HE200-TY (`_TZE200_lu01t0zl`, `_vrfecyku`, `_ypprdwsl`, `_jkbljri7`; z2m tuya.ts:16598-16690): the datapoint rows and the configure step. They were the
// shared kTbl_TuyaDpMapEntry_MIR_HE200_TY_S27 (copied here verbatim; removed from tables_tuya.cpp once nothing used it). Task 53 adds DP12 illuminance, DP105 tumble_switch as z2m's plus1 (read raw + 1, write value - 1; a value row and its enum twin),
// DP112 radar_scene / DP114 motion_direction / DP116 fall_down_status (plain-number lookups: a value row and an enum twin, Task 16 rule), and the configure
// write of DP105 enum 0 (z2m `sendDataPointEnum(endpoint, trsfTumbleSwitch, 0)`). Written by zhac-tools/parity/tuya_2026_12_11/scripts/t53_motion_tables.py.
// z2m-source: tuya.ts #MIR-HE200-TY

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/plus1.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::tuya {

inline constexpr TuyaEnumEntry kMirRadarScene[] = { {0,"default"}, {1,"area"}, {2,"toilet"}, {3,"bedroom"}, {4,"parlour"}, {5,"office"}, {6,"hotel"} };
inline constexpr TuyaEnumEntry kMirMotionDirection[] = { {0,"standing_still"}, {1,"moving_forward"}, {2,"moving_backward"} };
inline constexpr TuyaEnumEntry kMirFallDownStatus[] = { {0,"none"}, {1,"maybe_fall"}, {2,"fall"} };

inline constexpr TuyaDpMapEntry kMirHe200Rows[] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "radar_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "occupancy", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    // z2m lists DP12 before DP103 for `illuminance` and tz.datapoints writes the FIRST (datapoints.find): DP12 first, as the hub's writer takes the first row of a key (F3b).
    { 12, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "tumble_alarm_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 115, "motion_speed", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "static_dwell_alarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 118, "fall_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::ignored(104),   // z2m `[104, null, null]` (tuya.ts:16676, MIR-HE200-TY): detection_flag_code
    ::zhc::tuya::dp::ignored(107),   // z2m `[107, null, null]` (tuya.ts:16677, MIR-HE200-TY): radar_check_end_code
    ::zhc::tuya::dp::ignored(108),   // z2m `[108, null, null]` (tuya.ts:16678, MIR-HE200-TY): radar_check_start_code
    ::zhc::tuya::dp::ignored(109),   // z2m `[109, null, null]` (tuya.ts:16679, MIR-HE200-TY): hw_version_code
    ::zhc::tuya::dp::ignored(110),   // z2m `[110, null, null]` (tuya.ts:16680, MIR-HE200-TY): sw_version_code
    ::zhc::tuya::dp::ignored(111),   // z2m `[111, null, null]` (tuya.ts:16681, MIR-HE200-TY): radar_id_code
    { 105, "tumble_switch", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_plus1, nullptr },
    { 105, "tumble_switch", ::zhc::TuyaDpType::Enum, 1, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &tuya_dp_expand_plus1, nullptr },
    // Task 39 house rule (PROGRESS.md): a plain-number lookup row writes an enum datapoint, the value-typed twin only decodes (z2m writes type 2).
    dp::enum_lookup(112, "radar_scene", kMirRadarScene, 7),
    dp::lookup_twin(112, "radar_scene", kMirRadarScene, 7, ::zhc::TuyaDpType::Numeric),
    dp::numeric_lookup(114, "motion_direction", kMirMotionDirection, 3),
    dp::lookup_twin(114, "motion_direction", kMirMotionDirection, 3, ::zhc::TuyaDpType::Enum),
    dp::numeric_lookup(116, "fall_down_status", kMirFallDownStatus, 3),
    dp::lookup_twin(116, "fall_down_status", kMirFallDownStatus, 3, ::zhc::TuyaDpType::Enum),
};

// sendDataPointEnum(endpoint, 105, 0): dataRequest, Tuya seq 1, DP105 enum, one byte, value 0.
inline bool mir_send_tumble_off(RuntimeContext& ctx, std::uint8_t endpoint) {
    static constexpr std::uint8_t kBody[] = { 0x00, 0x01, 105, 0x04, 0x00, 0x01, 0x00 };
    return ctx.configure_cmd &&
           ctx.configure_cmd(ctx.device_index, endpoint, 0xEF00, 0x00, kBody, sizeof(kBody), kStepFlagDisableDefaultResponse, 0, 0);
}
inline bool mir_cb_tumble_off(std::uint16_t, std::uint8_t endpoint, RuntimeContext& ctx) { return mir_send_tumble_off(ctx, endpoint); }
inline constexpr ConfigCallbackFn kMirConfigCallbacks[] = { &mir_cb_tumble_off };
inline constexpr ConfigStep kMirConfigSteps[] = { { ConfigStepOp::Callback, 1, 0, 0, 0, nullptr, 0, 0 } };

}  // namespace zhc::tuya
