// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_hvaxb2tc).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_hvaxb2tc_system_mode_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25057b60a27a;

static constexpr const auto& kEnum__TZE200_hvaxb2tc_running_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_hvaxb2tc[] = {
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_hvaxb2tc_system_mode_dp2, sizeof(kEnum__TZE200_hvaxb2tc_system_mode_dp2)/sizeof(kEnum__TZE200_hvaxb2tc_system_mode_dp2[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_hvaxb2tc_running_state_dp3, sizeof(kEnum__TZE200_hvaxb2tc_running_state_dp3)/sizeof(kEnum__TZE200_hvaxb2tc_running_state_dp3[0]) },
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 7, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(28, "schedule_wednesday", 6, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_thursday", 6, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_friday", 6, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_saturday", 6, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_sunday", 6, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_monday", 6, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_tuesday", 6, 7),
    ::zhc::tuya::dp::error_or_battery_low(35, nullptr),   // z2m [35, null, errorOrBatteryLow]: `error` only
    { 36, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 39, "scale_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 47, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "pi_heating_demand", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_hvaxb2tc{ kEntries__TZE200_hvaxb2tc, 17 };
constexpr FzConverter kFzDp__TZE200_hvaxb2tc{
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
    .user_config       = &kMap__TZE200_hvaxb2tc,
};
const FzConverter* const kFz__TZE200_hvaxb2tc[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_hvaxb2tc,
};
constexpr TzConverter kTzDp__TZE200_hvaxb2tc{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_hvaxb2tc,
};
const TzConverter* const kTz__TZE200_hvaxb2tc[] = { &kTzDp__TZE200_hvaxb2tc };
constexpr const char* kM__TZE200_hvaxb2tc[] = { "TS0601" };
// z2m lists `_TZE200_p3dbf6qs` (AVATTO ME167_1) on this definition too (tuya.ts:12567); it was the infrared-heater stub (Task 42).
constexpr const char* kN__TZE200_hvaxb2tc[] = { "_TZE200_hvaxb2tc", "_TZE200_p3dbf6qs" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_hvaxb2tc_4[] = {"auto", "heat", "off"};
constexpr const char* kAutoOpts__TZE200_hvaxb2tc_5[] = {"idle", "heat"};
constexpr Expose kAutoExposes__TZE200_hvaxb2tc[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_hvaxb2tc_4, 3},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_hvaxb2tc_5, 2},
    {"pi_heating_demand", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -20, 20, 1},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"scale_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"error", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_hvaxb2tc = ::zhc::shared_tables::kTbl_WhiteLabel_12cd48365ff2;
extern const PreparedDefinition kDefGen__TZE200_hvaxb2tc{
    .zigbee_models=kM__TZE200_hvaxb2tc,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_hvaxb2tc,.manufacturer_names_count=sizeof(kN__TZE200_hvaxb2tc)/sizeof(kN__TZE200_hvaxb2tc[0]),
    .model="TS0601_thermostat_5",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_hvaxb2tc,.exposes_count=sizeof(kAutoExposes__TZE200_hvaxb2tc)/sizeof(kAutoExposes__TZE200_hvaxb2tc[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_hvaxb2tc, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_hvaxb2tc)/sizeof(kWhiteLabels_Gen_TZE200_hvaxb2tc[0]),
    .from_zigbee=kFz__TZE200_hvaxb2tc,
    .from_zigbee_count=sizeof(kFz__TZE200_hvaxb2tc)/sizeof(kFz__TZE200_hvaxb2tc[0]),
    .to_zigbee=kTz__TZE200_hvaxb2tc,
    .to_zigbee_count=sizeof(kTz__TZE200_hvaxb2tc)/sizeof(kTz__TZE200_hvaxb2tc[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
