// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_py4cm3he).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/tv02_frost.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_py4cm3he_preset_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_194998109966;

static constexpr const auto& kEnum__TZE200_py4cm3he_working_day_dp31 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d770e51a7df9;

static constexpr const auto& kEnum__TZE200_py4cm3he_system_mode_dp107 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_78acccfd248f;

static constexpr const auto& kEnum__TZE200_py4cm3he_heating_stop_dp107 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_78acccfd248f;

static constexpr const auto& kEntries__TZE200_py4cm3he = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d81ed6db9c49;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_py4cm3he{ kEntries__TZE200_py4cm3he, 26 };
constexpr FzConverter kFzDp__TZE200_py4cm3he{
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
    .user_config       = &kMap__TZE200_py4cm3he,
};
const FzConverter* const kFz__TZE200_py4cm3he[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_py4cm3he,
};
constexpr TzConverter kTzDp__TZE200_py4cm3he{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tv02_datapoints,   // frost_protection: TV02FrostProtection (W6-T7c2 fix round 1)
    .user_config = &kMap__TZE200_py4cm3he,
};
const TzConverter* const kTz__TZE200_py4cm3he[] = { &kTzDp__TZE200_py4cm3he };
constexpr const char* kM__TZE200_py4cm3he[] = { "TS0601" };
constexpr const char* kN__TZE200_py4cm3he[] = { "_TZE200_py4cm3he" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_py4cm3he_6[] = {"auto", "manual", "holiday"};
constexpr const char* kAutoOpts__TZE200_py4cm3he_10[] = {"off", "heat"};
constexpr const char* kAutoOpts__TZE200_py4cm3he_16[] = {"mon_sun", "mon_fri+sat+sun", "separate"};
constexpr Expose kAutoExposes__TZE200_py4cm3he[] = {
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"open_window", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"open_window_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_py4cm3he_6, 3},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -5, 5, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_py4cm3he_10, 2},
    {"heating_stop", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"boost_timeset_countdown", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 465, 0},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"holiday_start_stop", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"working_day", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_py4cm3he_16, 3},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"online", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"error_status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_py4cm3he = ::zhc::shared_tables::kTbl_WhiteLabel_bf3f7ec3e6df;
extern const PreparedDefinition kDefGen__TZE200_py4cm3he{
    .zigbee_models=kM__TZE200_py4cm3he,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_py4cm3he,.manufacturer_names_count=1,
    .model="TS0601__TZE200_py4cm3he",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_py4cm3he,.exposes_count=sizeof(kAutoExposes__TZE200_py4cm3he)/sizeof(kAutoExposes__TZE200_py4cm3he[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_py4cm3he, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_py4cm3he)/sizeof(kWhiteLabels_Gen_TZE200_py4cm3he[0]),
    .from_zigbee=kFz__TZE200_py4cm3he,
    .from_zigbee_count=sizeof(kFz__TZE200_py4cm3he)/sizeof(kFz__TZE200_py4cm3he[0]),
    .to_zigbee=kTz__TZE200_py4cm3he,
    .to_zigbee_count=sizeof(kTz__TZE200_py4cm3he)/sizeof(kTz__TZE200_py4cm3he[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
