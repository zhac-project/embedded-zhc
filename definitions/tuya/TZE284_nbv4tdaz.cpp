// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya AR331Pro thermostat (_TZE284_nbv4tdaz) — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen__TZE284_nbv4tdaz.cpp — z2m parity v26.92.0.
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
// Originally auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_nbv4tdaz).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_nbv4tdaz_preset_dp2[] = {
    { 0, "auto" },
    { 1, "manual" },
    { 2, "holiday" },
    { 3, "eco" },
    { 4, "comfort" },
    { 5, "standby" },
};

static constexpr const auto& kEnum__TZE284_nbv4tdaz_running_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_nbv4tdaz_window_open_dp15[] = {
    { 0, "open" },
    { 1, "closed" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_nbv4tdaz_valve_state_dp49[] = {
    { 0, "open" },
    { 1, "close" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_nbv4tdaz[] = {
    { 1, "preheat", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_nbv4tdaz_preset_dp2, sizeof(kEnum__TZE284_nbv4tdaz_preset_dp2)/sizeof(kEnum__TZE284_nbv4tdaz_preset_dp2[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_nbv4tdaz_running_state_dp3, sizeof(kEnum__TZE284_nbv4tdaz_running_state_dp3)/sizeof(kEnum__TZE284_nbv4tdaz_running_state_dp3[0]) },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 15, "window_open", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_nbv4tdaz_window_open_dp15, sizeof(kEnum__TZE284_nbv4tdaz_window_open_dp15)/sizeof(kEnum__TZE284_nbv4tdaz_window_open_dp15[0]) },
    { 16, "window_temp", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 18, "display_brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 35, "fault_code", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 49, "valve_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_nbv4tdaz_valve_state_dp49, sizeof(kEnum__TZE284_nbv4tdaz_valve_state_dp49)/sizeof(kEnum__TZE284_nbv4tdaz_valve_state_dp49[0]) },
    { 101, "boost_heating", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "eco_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "comfort_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 107, "frost_protection_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 110, "battery_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 113, "summer_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 115, "override_active", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 8, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 8, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 8, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 8, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 8, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 8, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 8, 7),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_nbv4tdaz{ kEntries__TZE284_nbv4tdaz, 25 };
constexpr FzConverter kFzDp__TZE284_nbv4tdaz{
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
    .user_config       = &kMap__TZE284_nbv4tdaz,
};
const FzConverter* const kFz__TZE284_nbv4tdaz[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_nbv4tdaz,
};
constexpr TzConverter kTzDp__TZE284_nbv4tdaz{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_nbv4tdaz,
};
const TzConverter* const kTz__TZE284_nbv4tdaz[] = { &kTzDp__TZE284_nbv4tdaz };
constexpr const char* kM__TZE284_nbv4tdaz[] = { "TS0601" };
constexpr const char* kN__TZE284_nbv4tdaz[] = { "_TZE284_nbv4tdaz" };
// Exposes: z2m's own list (tuya.ts #AR331Pro), the keys this definition has a converter for (Task 36).
constexpr const char* kExposeOpts_TZE284_nbv4tdaz_preset[] = {"auto", "manual", "holiday", "comfort", "eco", "standby"};
constexpr const char* kExposeOpts_TZE284_nbv4tdaz_running_state[] = {"idle", "heat"};
constexpr const char* kExposeOpts_TZE284_nbv4tdaz_window_open[] = {"open", "closed"};
constexpr const char* kExposeOpts_TZE284_nbv4tdaz_valve_state[] = {"open", "close"};
constexpr Expose kExposes_TZE284_nbv4tdaz[] = {
    { "battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0 },
    { "battery_status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0 },
    { "preheat", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0 },
    { "preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE284_nbv4tdaz_preset, 6 },
    { "local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -70, 70, 5, 1 },
    { "running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kExposeOpts_TZE284_nbv4tdaz_running_state, 2 },
    { "summer_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 200, 5, 1 },
    { "comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 400, 5, 1 },
    { "frost_protection_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 0, 150, 5, 1 },
    { "boost_heating", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "window_open", ExposeType::Enum, Access::State, nullptr, nullptr, kExposeOpts_TZE284_nbv4tdaz_window_open, 2 },
    { "window_temp", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 400, 5, 1 },
    { "valve_state", ExposeType::Enum, Access::State, nullptr, nullptr, kExposeOpts_TZE284_nbv4tdaz_valve_state, 2 },
    { "fault_code", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0 },
    { "display_brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 7, 1 },
    { "override_active", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
};
}  // namespace
extern const PreparedDefinition kDef__TZE284_nbv4tdaz{
    .zigbee_models=kM__TZE284_nbv4tdaz,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_nbv4tdaz,.manufacturer_names_count=1,
    .model="AR331Pro",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes_TZE284_nbv4tdaz,.exposes_count=sizeof(kExposes_TZE284_nbv4tdaz)/sizeof(kExposes_TZE284_nbv4tdaz[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_nbv4tdaz,
    .from_zigbee_count=sizeof(kFz__TZE284_nbv4tdaz)/sizeof(kFz__TZE284_nbv4tdaz[0]),
    .to_zigbee=kTz__TZE284_nbv4tdaz,
    .to_zigbee_count=sizeof(kTz__TZE284_nbv4tdaz)/sizeof(kTz__TZE284_nbv4tdaz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
