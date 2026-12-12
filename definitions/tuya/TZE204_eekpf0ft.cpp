// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TR-M3Z thermostat (_TZE204_eekpf0ft) — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen__TZE204_eekpf0ft.cpp — z2m parity v26.92.0.
//
// Reason: local_temperature_calibration (DP47) was generated with divisor 1,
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
// Originally auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_eekpf0ft).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_eekpf0ft_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_543404f75779;

static constexpr const auto& kEnum__TZE204_eekpf0ft_running_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427;

static constexpr const auto& kEnum__TZE204_eekpf0ft_window_open_dp15 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e0822009490b;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_eekpf0ft[] = {
    { 101, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_eekpf0ft_preset_dp2, sizeof(kEnum__TZE204_eekpf0ft_preset_dp2)/sizeof(kEnum__TZE204_eekpf0ft_preset_dp2[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_eekpf0ft_running_state_dp3, sizeof(kEnum__TZE204_eekpf0ft_running_state_dp3)/sizeof(kEnum__TZE204_eekpf0ft_running_state_dp3[0]) },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 14, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "window_open", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_eekpf0ft_window_open_dp15, sizeof(kEnum__TZE204_eekpf0ft_window_open_dp15)/sizeof(kEnum__TZE204_eekpf0ft_window_open_dp15[0]) },
    { 21, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 6, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 6, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 6, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 6, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 6, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 6, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 6, 7),
    ::zhc::tuya::dp::error_or_battery_low(35, "fault_alarm"),
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 39, "scale_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "temperature_accuracy", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "frost_protection_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_eekpf0ft{ kEntries__TZE204_eekpf0ft, sizeof(kEntries__TZE204_eekpf0ft)/sizeof(kEntries__TZE204_eekpf0ft[0]) };
constexpr FzConverter kFzDp__TZE204_eekpf0ft{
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
    .user_config       = &kMap__TZE204_eekpf0ft,
};
const FzConverter* const kFz__TZE204_eekpf0ft[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_eekpf0ft,
};
constexpr TzConverter kTzDp__TZE204_eekpf0ft{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_eekpf0ft,
};
const TzConverter* const kTz__TZE204_eekpf0ft[] = { &kTzDp__TZE204_eekpf0ft };
constexpr const char* kM__TZE204_eekpf0ft[] = { "TS0601" };
constexpr const char* kN__TZE204_eekpf0ft[] = { "_TZE204_eekpf0ft" };
// Exposes: z2m's own list (tuya.ts #TR-M3Z), the keys this definition has a converter for (Task 36).
constexpr const char* kExposeOpts_TZE204_eekpf0ft_preset[] = {"manual", "schedule", "eco", "comfort", "frost_protection", "holiday", "off"};
constexpr const char* kExposeOpts_TZE204_eekpf0ft_system_mode[] = {"off", "heat"};
constexpr const char* kExposeOpts_TZE204_eekpf0ft_running_state[] = {"idle", "heat"};
constexpr const char* kExposeOpts_TZE204_eekpf0ft_window_open[] = {"CLOSE", "OPEN"};
constexpr Expose kExposes_TZE204_eekpf0ft[] = {
    { "child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0 },
    { "current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1 },
    { "local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0 },
    { "preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE204_eekpf0ft_preset, 7 },
    { "system_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kExposeOpts_TZE204_eekpf0ft_system_mode, 2 },
    { "running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kExposeOpts_TZE204_eekpf0ft_running_state, 2 },
    { "local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -95, 95, 5, 1 },
    { "schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1 },
    { "comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1 },
    { "holiday_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1 },
    { "window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "window_open", ExposeType::Enum, Access::State, nullptr, nullptr, kExposeOpts_TZE204_eekpf0ft_window_open, 2 },
    { "scale_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "frost_protection_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1 },
    { "temperature_accuracy", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 50, 5, 1 },
    { "error", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0 },
};
}  // namespace
extern const PreparedDefinition kDef__TZE204_eekpf0ft{
    .zigbee_models=kM__TZE204_eekpf0ft,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_eekpf0ft,.manufacturer_names_count=1,
    .model="TR-M3Z",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes_TZE204_eekpf0ft,.exposes_count=sizeof(kExposes_TZE204_eekpf0ft)/sizeof(kExposes_TZE204_eekpf0ft[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_eekpf0ft,
    .from_zigbee_count=sizeof(kFz__TZE204_eekpf0ft)/sizeof(kFz__TZE204_eekpf0ft[0]),
    .to_zigbee=kTz__TZE204_eekpf0ft,
    .to_zigbee_count=sizeof(kTz__TZE204_eekpf0ft)/sizeof(kTz__TZE204_eekpf0ft[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
