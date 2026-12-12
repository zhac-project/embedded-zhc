// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TGM50-ZB thermostat (_TZE204_mwomyz5n) — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen__TZE204_mwomyz5n.cpp — z2m parity v26.92.0.
//
// Reason: local_temperature_calibration (DP19) was generated with divisor 1,
// but z2m has always applied /10 here. Until this window the triple read
// `tuya.valueConverter.localTempCalibration3`, whose body is
//     from: v => (v > 0x7fffffff ? v - 0x100000000 : v) / 10
// i.e. signed AND divided by ten. The parity tool defaulted every
// localTempCalibrationN to /1 because it could not see inside the named
// helper, so the mismatch was written off as a false flag in the previous
// window's B3 triage. v26.92.0 deleted the five localTempCalibrationN helpers
// and the triple now reads plainly as `tuya.valueConverter.divideBy10`,
// which settles it: the ez divisor was wrong and every reported calibration
// value was 10x too large (a -3.0 C offset surfaced as -30).
//
// This file is otherwise a verbatim copy of the generated definition; the only
// change is that one divisor.
// Originally auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_mwomyz5n).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_mwomyz5n_preset_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_105bbff3b179;

static constexpr const auto& kEnum__TZE204_mwomyz5n_running_state_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a;

static constexpr const auto& kEnum__TZE204_mwomyz5n_sensor_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184;

static constexpr const auto& kEnum__TZE204_mwomyz5n_backlight_mode_dp110 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2f9884ab2966;

static constexpr const auto& kEntries__TZE204_mwomyz5n = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_6a80a3162e56;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_mwomyz5n{ kEntries__TZE204_mwomyz5n, sizeof(kEntries__TZE204_mwomyz5n)/sizeof(kEntries__TZE204_mwomyz5n[0]) };
constexpr FzConverter kFzDp__TZE204_mwomyz5n{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZE204_mwomyz5n,
};
const FzConverter* const kFz__TZE204_mwomyz5n[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_mwomyz5n,
};
constexpr TzConverter kTzDp__TZE204_mwomyz5n{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_mwomyz5n,
};
const TzConverter* const kTz__TZE204_mwomyz5n[] = { &kTzDp__TZE204_mwomyz5n };
constexpr const char* kM__TZE204_mwomyz5n[] = { "TS0601" };
constexpr const char* kN__TZE204_mwomyz5n[] = { "_TZE204_mwomyz5n" };
// Exposes: z2m's own list (tuya.ts #TGM50-ZB), the keys this definition has a converter for (Task 36).
constexpr const char* kExposeOpts_TZE204_mwomyz5n_sensor[] = {"internal", "external", "both"};
constexpr const char* kExposeOpts_TZE204_mwomyz5n_system_mode[] = {"off", "heat"};
constexpr const char* kExposeOpts_TZE204_mwomyz5n_preset[] = {"manual", "auto", "eco"};
constexpr const char* kExposeOpts_TZE204_mwomyz5n_running_state[] = {"idle", "heat"};
constexpr const char* kExposeOpts_TZE204_mwomyz5n_backlight_mode[] = {"off", "always_low", "always_mid", "always_high"};
constexpr Expose kExposes_TZE204_mwomyz5n[] = {
    { "child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "sensor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE204_mwomyz5n_sensor, 3 },
    { "system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE204_mwomyz5n_system_mode, 2 },
    { "preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE204_mwomyz5n_preset, 3 },
    { "current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1 },
    { "running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kExposeOpts_TZE204_mwomyz5n_running_state, 2 },
    { "local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0 },
    { "local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -99, 99, 1, 1 },
    { "backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE204_mwomyz5n_backlight_mode, 4 },
    { "frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "max_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 150, 900, 5, 1 },
    { "temperature_delta", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 100, 5, 1 },
    { "factory_reset", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
};
}  // namespace
extern const PreparedDefinition kDef__TZE204_mwomyz5n{
    .zigbee_models=kM__TZE204_mwomyz5n,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_mwomyz5n,.manufacturer_names_count=1,
    .model="TGM50-ZB",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes_TZE204_mwomyz5n,.exposes_count=sizeof(kExposes_TZE204_mwomyz5n)/sizeof(kExposes_TZE204_mwomyz5n[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_mwomyz5n,
    .from_zigbee_count=sizeof(kFz__TZE204_mwomyz5n)/sizeof(kFz__TZE204_mwomyz5n[0]),
    .to_zigbee=kTz__TZE204_mwomyz5n,
    .to_zigbee_count=sizeof(kTz__TZE204_mwomyz5n)/sizeof(kTz__TZE204_mwomyz5n[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
