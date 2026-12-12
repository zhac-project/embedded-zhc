// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_ha0vwoew).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE200_ha0vwoew_boost_dp4[] = {
    { 1, "OFF" },
    { 2, "ON" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE200_ha0vwoew_sensor_mode_dp43[] = {
    { 0, "room_temperature" },
    { 1, "floor_temperature" },
    { 2, "room_with_floor_limit" },
};

// DP1 `system_mode` (tuya.ts:24622): lookup({off: false, auto: true}) over a Bool datapoint.
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE200_ha0vwoew_system_mode_dp1[] = {
    { 0, "off" },
    { 1, "auto" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_ha0vwoew[] = {
    { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, kEnum__TZE200_ha0vwoew_system_mode_dp1, sizeof(kEnum__TZE200_ha0vwoew_system_mode_dp1)/sizeof(kEnum__TZE200_ha0vwoew_system_mode_dp1[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 2, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 4, "boost", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_ha0vwoew_boost_dp4, sizeof(kEnum__TZE200_ha0vwoew_boost_dp4)/sizeof(kEnum__TZE200_ha0vwoew_boost_dp4[0]) },
    { 18, "open_window_active", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },   // Task 49: z2m tuya.ts:24624-24655 rows that had an expose and no decoder
    { 37, "adaptive_start", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 40, "open_window_sensing_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 41, "holiday_start_stop", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 47, "open_window_off_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 50, "power_rating", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 52, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 54, "switch_delay", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 55, "display_brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 45, "open_window_drop_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 38, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 39, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 42, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 43, "sensor_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_ha0vwoew_sensor_mode_dp43, sizeof(kEnum__TZE200_ha0vwoew_sensor_mode_dp43)/sizeof(kEnum__TZE200_ha0vwoew_sensor_mode_dp43[0]) },
    { 53, "min_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_thermosphere(16),   // DP16: the seven schedule_<day> keys (thermosphereScheduleDatapoints)
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_ha0vwoew{ kEntries__TZE200_ha0vwoew, sizeof(kEntries__TZE200_ha0vwoew)/sizeof(kEntries__TZE200_ha0vwoew[0]) };
constexpr FzConverter kFzDp__TZE200_ha0vwoew{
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
    .user_config       = &kMap__TZE200_ha0vwoew,
};
const FzConverter* const kFz__TZE200_ha0vwoew[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_ha0vwoew,
};
constexpr TzConverter kTzDp__TZE200_ha0vwoew{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_ha0vwoew,
};
const TzConverter* const kTz__TZE200_ha0vwoew[] = { &kTzDp__TZE200_ha0vwoew };
constexpr const char* kM__TZE200_ha0vwoew[] = { "TS0601" };
constexpr const char* kN__TZE200_ha0vwoew[] = { "_TZE200_ha0vwoew" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_ha0vwoew_0[] = {"off", "auto"};
constexpr const char* kAutoOpts__TZE200_ha0vwoew_3[] = {"room_temperature", "floor_temperature", "room_with_floor_limit"};
constexpr const char* kAutoOpts__TZE200_ha0vwoew_7[] = {"ON", "OFF"};
constexpr Expose kAutoExposes__TZE200_ha0vwoew[] = {
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ha0vwoew_0, 2},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"sensor_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ha0vwoew_3, 3},
    {"adaptive_start", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"max_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"min_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 1, 5, 0},
    {"boost", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_ha0vwoew_7, 2},
    {"display_brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"holiday_start_stop", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 99, 0},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"switch_delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 10, 90, 10},
    {"power_rating", ExposeType::Numeric, Access::StateSet, "W", nullptr, nullptr, 0, ExposeCategory::State, 0, 4500, 100},
    {"open_window_active", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"open_window_sensing_time", ExposeType::Numeric, Access::StateSet, "minutes", nullptr, nullptr, 0, ExposeCategory::State, 1, 30, 1},
    {"open_window_drop_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 2, 4, 1},
    {"open_window_off_time", ExposeType::Numeric, Access::StateSet, "minutes", nullptr, nullptr, 0, ExposeCategory::State, 10, 60, 5},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0\"", nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_ha0vwoew{
    .zigbee_models=kM__TZE200_ha0vwoew,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_ha0vwoew,.manufacturer_names_count=1,
    .model="TS0601_thermostat_thermosphere",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_ha0vwoew,.exposes_count=sizeof(kAutoExposes__TZE200_ha0vwoew)/sizeof(kAutoExposes__TZE200_ha0vwoew[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_ha0vwoew,
    .from_zigbee_count=sizeof(kFz__TZE200_ha0vwoew)/sizeof(kFz__TZE200_ha0vwoew[0]),
    .to_zigbee=kTz__TZE200_ha0vwoew,
    .to_zigbee_count=sizeof(kTz__TZE200_ha0vwoew)/sizeof(kTz__TZE200_ha0vwoew[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .publish_duplicate_transaction=true };   // z2m meta.publishDuplicateTransaction (W6-H2)
}  // namespace zhc::devices::tuya
