// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_qyr2m29i).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_qyr2m29i_window_dp15_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b694e61ab62e;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEnum__TZE204_qyr2m29i_motor_thrust_dp110 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0a984b01d947;

static constexpr const auto& kEnum__TZE204_qyr2m29i_display_brightness_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25d16ab7d8e3;

static constexpr const auto& kEnum__TZE204_qyr2m29i_screen_orientation_dp113 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_da5ccbd5fa5e;

static constexpr const auto& kEnum__TZE204_qyr2m29i_hysteresis_dp127 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9c7a3f9bf3f9;

static constexpr const auto& kEntries__TZE204_qyr2m29i = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_5326d21bae8b;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_qyr2m29i{ kEntries__TZE204_qyr2m29i, sizeof(kEntries__TZE204_qyr2m29i)/sizeof(kEntries__TZE204_qyr2m29i[0]) };
constexpr FzConverter kFzDp__TZE204_qyr2m29i{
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
    .user_config       = &kMap__TZE204_qyr2m29i,
};
const FzConverter* const kFz__TZE204_qyr2m29i[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_qyr2m29i,
};
constexpr TzConverter kTzDp__TZE204_qyr2m29i{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_qyr2m29i,
};
const TzConverter* const kTz__TZE204_qyr2m29i[] = { &kTzDp__TZE204_qyr2m29i };
constexpr const char* kM__TZE204_qyr2m29i[] = { "TS0601" };
constexpr const char* kN__TZE204_qyr2m29i[] = { "_TZE204_qyr2m29i" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_qyr2m29i_12[] = {"off", "antifrost", "eco", "comfort", "auto", "on"};
constexpr const char* kAutoOpts__TZE204_qyr2m29i_13[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE204_qyr2m29i_14[] = {"auto", "heat", "off"};
constexpr const char* kAutoOpts__TZE204_qyr2m29i_25[] = {"high", "medium", "low"};
constexpr const char* kAutoOpts__TZE204_qyr2m29i_26[] = {"up", "down"};
constexpr const char* kAutoOpts__TZE204_qyr2m29i_27[] = {"comfort", "eco"};
constexpr const char* kAutoOpts__TZE204_qyr2m29i_28[] = {"strong", "middle", "weak"};
constexpr Expose kAutoExposes__TZE204_qyr2m29i[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 15, 35, 0},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 1, 15, 0},
    {"position", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"boost_timeset_countdown", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 120, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"window", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -10, 10, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_qyr2m29i_12, 6},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_qyr2m29i_13, 2},
    {"system_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_qyr2m29i_14, 3},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P\"", nullptr, 0},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"display_brightness", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_qyr2m29i_25, 3},
    {"screen_orientation", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_qyr2m29i_26, 2},
    {"hysteresis", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_qyr2m29i_27, 2},
    {"motor_thrust", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_qyr2m29i_28, 3},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE204_qyr2m29i = ::zhc::shared_tables::kTbl_WhiteLabel_5c01d2694562;
extern const PreparedDefinition kDefGen__TZE204_qyr2m29i{
    .zigbee_models=kM__TZE204_qyr2m29i,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_qyr2m29i,.manufacturer_names_count=1,
    .model="TS0601__TZE204_qyr2m29i",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_qyr2m29i,.exposes_count=sizeof(kAutoExposes__TZE204_qyr2m29i)/sizeof(kAutoExposes__TZE204_qyr2m29i[0]),
    .white_labels=kWhiteLabels_Gen_TZE204_qyr2m29i, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE204_qyr2m29i)/sizeof(kWhiteLabels_Gen_TZE204_qyr2m29i[0]),
    .from_zigbee=kFz__TZE204_qyr2m29i,
    .from_zigbee_count=sizeof(kFz__TZE204_qyr2m29i)/sizeof(kFz__TZE204_qyr2m29i[0]),
    .to_zigbee=kTz__TZE204_qyr2m29i,
    .to_zigbee_count=sizeof(kTz__TZE204_qyr2m29i)/sizeof(kTz__TZE204_qyr2m29i[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
