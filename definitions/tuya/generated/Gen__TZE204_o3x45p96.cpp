// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_o3x45p96).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_o3x45p96_system_mode_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25057b60a27a;

static constexpr const auto& kEnum__TZE204_o3x45p96_running_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470;

static constexpr const auto& kEntries__TZE204_o3x45p96 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_bfa3c875dcb5;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_o3x45p96{ kEntries__TZE204_o3x45p96, 17 };
constexpr FzConverter kFzDp__TZE204_o3x45p96{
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
    .user_config       = &kMap__TZE204_o3x45p96,
};
const FzConverter* const kFz__TZE204_o3x45p96[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_o3x45p96,
};
constexpr TzConverter kTzDp__TZE204_o3x45p96{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_o3x45p96,
};
const TzConverter* const kTz__TZE204_o3x45p96[] = { &kTzDp__TZE204_o3x45p96 };
constexpr const char* kM__TZE204_o3x45p96[] = { "TS0601" };
constexpr const char* kN__TZE204_o3x45p96[] = { "_TZE204_o3x45p96" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_o3x45p96_4[] = {"auto", "heat", "off"};
constexpr const char* kAutoOpts__TZE204_o3x45p96_5[] = {"idle", "heat"};
constexpr Expose kAutoExposes__TZE204_o3x45p96[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_o3x45p96_4, 3},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_o3x45p96_5, 2},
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

static constexpr const auto& kWhiteLabels_Gen_TZE204_o3x45p96 = ::zhc::shared_tables::kTbl_WhiteLabel_0e674dc2b140;
extern const PreparedDefinition kDefGen__TZE204_o3x45p96{
    .zigbee_models=kM__TZE204_o3x45p96,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_o3x45p96,.manufacturer_names_count=1,
    .model="TS0601_thermostat_3",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_o3x45p96,.exposes_count=sizeof(kAutoExposes__TZE204_o3x45p96)/sizeof(kAutoExposes__TZE204_o3x45p96[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_o3x45p96, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_o3x45p96)/sizeof(kWhiteLabels_Gen_TZE204_o3x45p96[0]),
    .from_zigbee=kFz__TZE204_o3x45p96,
    .from_zigbee_count=sizeof(kFz__TZE204_o3x45p96)/sizeof(kFz__TZE204_o3x45p96[0]),
    .to_zigbee=kTz__TZE204_o3x45p96,
    .to_zigbee_count=sizeof(kTz__TZE204_o3x45p96)/sizeof(kTz__TZE204_o3x45p96[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
