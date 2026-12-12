// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TE-1Z thermostat (_TZE284_khah2lkr) — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen__TZE284_khah2lkr.cpp — z2m parity v26.92.0.
//
// Reason: local_temperature_calibration (DP109) was generated with divisor 1,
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
// Originally auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_khah2lkr).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

// z2m TE-1Z (tuya.ts:23253-23358), Task 49: DP102 running_state (a bool datapoint, "data type 1"), DP116 sensor_mode (read only: z2m lets the
// hub read it but not set it back) and DP128 preset (plain-number lookups: read from a value or an enum datapoint, written as an enum
// datapoint by the Task 39 house rule). DP130 error_status stays as before (its wire type needs a hardware capture).
constexpr ::zhc::tuya::TuyaEnumEntry kRunning_TZE284_khah2lkr[] = { { 0, "idle" }, { 1, "heat" } };
constexpr ::zhc::tuya::TuyaEnumEntry kSensorMode_TZE284_khah2lkr[] = { { 0, "IN" }, { 1, "OU" }, { 2, "AL" } };
constexpr ::zhc::tuya::TuyaEnumEntry kPreset_TZE284_khah2lkr[] = { { 1, "auto" }, { 0, "manual" }, { 3, "mixed" } };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_khah2lkr[] = {
    { 16, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 50, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "running_state", ::zhc::TuyaDpType::Bool, 1, kRunning_TZE284_khah2lkr, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum | ::zhc::tuya::kTuyaDpFlagDecodeOnly },
    { 103, "temperature_sensor", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "high_temperature_protection_state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "low_temperature_protection_state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 109, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 110, "temperature_return_difference", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 111, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "high_temperature_protection_setting", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 113, "low_temperature_protection_setting", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 114, "max_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 116, "sensor_mode", ::zhc::TuyaDpType::Enum, 1, kSensorMode_TZE284_khah2lkr, 3, ::zhc::tuya::kTuyaDpFlagDecodeOnly },
    { 116, "sensor_mode", ::zhc::TuyaDpType::Numeric, 1, kSensorMode_TZE284_khah2lkr, 3, ::zhc::tuya::kTuyaDpFlagNumericLookup | ::zhc::tuya::kTuyaDpFlagDecodeOnly },
    { 125, "system_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 125, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::enum_lookup(128, "preset", kPreset_TZE284_khah2lkr, 3),
    ::zhc::tuya::dp::lookup_twin(128, "preset", kPreset_TZE284_khah2lkr, 3, ::zhc::TuyaDpType::Numeric),
    { 129, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 130, "error_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_khah2lkr{ kEntries__TZE284_khah2lkr, sizeof(kEntries__TZE284_khah2lkr)/sizeof(kEntries__TZE284_khah2lkr[0]) };
constexpr FzConverter kFzDp__TZE284_khah2lkr{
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
    .user_config       = &kMap__TZE284_khah2lkr,
};
const FzConverter* const kFz__TZE284_khah2lkr[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_khah2lkr,
};
constexpr TzConverter kTzDp__TZE284_khah2lkr{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_khah2lkr,
};
const TzConverter* const kTz__TZE284_khah2lkr[] = { &kTzDp__TZE284_khah2lkr };
constexpr const char* kM__TZE284_khah2lkr[] = { "TS0601" };
constexpr const char* kN__TZE284_khah2lkr[] = { "_TZE284_khah2lkr" };
// Exposes: z2m's own list (tuya.ts #TE-1Z), the keys this definition has a converter for (Task 36; Task 49 adds running_state, preset, sensor_mode).
constexpr const char* kRunningOpts_TZE284_khah2lkr[] = {"idle", "heat"};
constexpr const char* kPresetOpts_TZE284_khah2lkr[] = {"auto", "manual", "mixed"};
constexpr const char* kSensorModeOpts_TZE284_khah2lkr[] = {"IN", "OU", "AL"};
constexpr Expose kExposes_TZE284_khah2lkr[] = {
    { "state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1 },
    { "running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kRunningOpts_TZE284_khah2lkr, 2 },
    { "preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPresetOpts_TZE284_khah2lkr, 3 },
    { "local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -9, 9, 1 },
    { "local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0 },
    { "child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "sensor_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kSensorModeOpts_TZE284_khah2lkr, 3 },
    { "high_temperature_protection_state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "low_temperature_protection_state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "high_temperature_protection_setting", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 20, 70, 0 },
    { "low_temperature_protection_setting", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 1, 10, 0 },
    { "temperature_sensor", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0 },
    { "deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 1, 9, 1 },
    { "max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 20, 70, 0 },
    { "error_status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0 },
};
}  // namespace
extern const PreparedDefinition kDef__TZE284_khah2lkr{
    .zigbee_models=kM__TZE284_khah2lkr,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_khah2lkr,.manufacturer_names_count=1,
    .model="TE-1Z",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes_TZE284_khah2lkr,.exposes_count=sizeof(kExposes_TZE284_khah2lkr)/sizeof(kExposes_TZE284_khah2lkr[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_khah2lkr,
    .from_zigbee_count=sizeof(kFz__TZE284_khah2lkr)/sizeof(kFz__TZE284_khah2lkr[0]),
    .to_zigbee=kTz__TZE284_khah2lkr,
    .to_zigbee_count=sizeof(kTz__TZE284_khah2lkr)/sizeof(kTz__TZE284_khah2lkr[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
