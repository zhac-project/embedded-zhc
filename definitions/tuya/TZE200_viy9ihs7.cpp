// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya ZWT198/ZWT100-BH thermostat (_TZE200_viy9ihs7) — z2m parity v26.92.0.
// GRADUATED from definitions/tuya/generated/Gen__TZE200_viy9ihs7.cpp — z2m parity v26.92.0.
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
// Originally auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_viy9ihs7).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_viy9ihs7_running_state_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a;

static constexpr const auto& kEnum__TZE200_viy9ihs7_sensor_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184;

static constexpr const auto& kEnum__TZE200_viy9ihs7_backlight_mode_dp110 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ca95426924a;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE200_viy9ihs7_working_day_dp104[] = { { 0, "disabled" }, { 1, "6-1" }, { 2, "5-2" }, { 3, "7" } };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_viy9ihs7[] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 3, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    // z2m tuya.ts:16051-16106, _TZE200_viy9ihs7: preset {auto 0, manual 1, temporary_manual 2}, working_day {disabled 0, 6-1 1, 5-2 2, 7 3}.
    { 4, "preset", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ZWT198_preset_auto, 3 },
    { 9, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 11, "faultalarm", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 15, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_viy9ihs7_running_state_dp101, sizeof(kEnum__TZE200_viy9ihs7_running_state_dp101)/sizeof(kEnum__TZE200_viy9ihs7_running_state_dp101[0]) },
    { 102, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "factory_reset", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 106, "sensor", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_viy9ihs7_sensor_dp106, sizeof(kEnum__TZE200_viy9ihs7_sensor_dp106)/sizeof(kEnum__TZE200_viy9ihs7_sensor_dp106[0]) },
    { 107, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_zwt198(109, "schedule_weekday", false),
    ::zhc::tuya::dp::schedule_zwt198(109, "schedule_holiday", true),
    { 104, "working_day", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_viy9ihs7_working_day_dp104, sizeof(kEnum__TZE200_viy9ihs7_working_day_dp104)/sizeof(kEnum__TZE200_viy9ihs7_working_day_dp104[0]) },
    { 110, "backlight_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_viy9ihs7_backlight_mode_dp110, sizeof(kEnum__TZE200_viy9ihs7_backlight_mode_dp110)/sizeof(kEnum__TZE200_viy9ihs7_backlight_mode_dp110[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_viy9ihs7{ kEntries__TZE200_viy9ihs7, sizeof(kEntries__TZE200_viy9ihs7)/sizeof(kEntries__TZE200_viy9ihs7[0]) };
constexpr FzConverter kFzDp__TZE200_viy9ihs7{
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
    .user_config       = &kMap__TZE200_viy9ihs7,
};
const FzConverter* const kFz__TZE200_viy9ihs7[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_viy9ihs7,
};
constexpr TzConverter kTzDp__TZE200_viy9ihs7{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_viy9ihs7,
};
const TzConverter* const kTz__TZE200_viy9ihs7[] = { &kTzDp__TZE200_viy9ihs7 };
constexpr const char* kM__TZE200_viy9ihs7[] = { "TS0601" };
constexpr const char* kN__TZE200_viy9ihs7[] = { "_TZE200_viy9ihs7" };
// Exposes: z2m's own list (tuya.ts #ZWT198/ZWT100-BH), the keys this definition has a converter for (Task 36).
constexpr const char* kExposeOpts_TZE200_viy9ihs7_sensor[] = {"internal", "external", "both"};
constexpr const char* kExposeOpts_TZE200_viy9ihs7_system_mode[] = {"off", "heat"};
constexpr const char* kExposeOpts_TZE200_viy9ihs7_running_state[] = {"idle", "heat"};
constexpr const char* kExposeOpts_TZE200_viy9ihs7_backlight_mode[] = {"off", "low", "medium", "high"};
constexpr const char* kExposeOpts_TZE200_viy9ihs7_preset[] = {"manual", "auto", "temporary_manual"};
constexpr const char* kExposeOpts_TZE200_viy9ihs7_working_day[] = {"disabled", "6-1", "5-2", "7"};
constexpr Expose kExposes_TZE200_viy9ihs7[] = {
    { "factory_reset", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "sensor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE200_viy9ihs7_sensor, 3 },
    { "system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE200_viy9ihs7_system_mode, 2 },
    { "preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE200_viy9ihs7_preset, 3 },
    { "current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1 },
    { "running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kExposeOpts_TZE200_viy9ihs7_running_state, 2 },
    { "local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0 },
    { "local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -99, 99, 1, 1 },
    { "frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "max_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 150, 900, 5, 1 },
    { "deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 1, 100, 1, 1 },
    { "backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE200_viy9ihs7_backlight_mode, 4 },
    { "working_day", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExposeOpts_TZE200_viy9ihs7_working_day, 4 },
    { "schedule_weekday", ExposeType::String, Access::StateSet, nullptr, "Workdays (6 times `hh:mm/cc.c°C`)", nullptr, 0 },
    { "schedule_holiday", ExposeType::String, Access::StateSet, nullptr, "Holidays (2 times `hh:mm/cc.c°C)`", nullptr, 0 },
};
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_viy9ihs7 = ::zhc::shared_tables::kTbl_WhiteLabel_4e5c2c145bc8;
extern const PreparedDefinition kDef__TZE200_viy9ihs7{
    .zigbee_models=kM__TZE200_viy9ihs7,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_viy9ihs7,.manufacturer_names_count=1,
    .model="ZWT198/ZWT100-BH",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes_TZE200_viy9ihs7,.exposes_count=sizeof(kExposes_TZE200_viy9ihs7)/sizeof(kExposes_TZE200_viy9ihs7[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_viy9ihs7, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_viy9ihs7)/sizeof(kWhiteLabels_Gen_TZE200_viy9ihs7[0]),
    .from_zigbee=kFz__TZE200_viy9ihs7,
    .from_zigbee_count=sizeof(kFz__TZE200_viy9ihs7)/sizeof(kFz__TZE200_viy9ihs7[0]),
    .to_zigbee=kTz__TZE200_viy9ihs7,
    .to_zigbee_count=sizeof(kTz__TZE200_viy9ihs7)/sizeof(kTz__TZE200_viy9ihs7[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
