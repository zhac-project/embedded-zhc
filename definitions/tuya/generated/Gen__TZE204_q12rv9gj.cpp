// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_q12rv9gj).
// HeatHUB HHST001. Hand-edited for z2m v26.133.0 (R10 W2, #13569): 4 manus, timeStart
// 1970, DP46 unit enum, DP101 "Temporary", DP114-117/119 settings. _6l44ypoc/_qvmmpbye
// (hhst001DeadzoneScale 10) get a twin def with DP104 /10. Not ported: the DP19/26
// conditional /10.
#include <array>
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_q12rv9gj_system_mode_dp2[] = {
    { 0, "cool" },
    { 1, "heat" },
    { 2, "fan_only" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_q12rv9gj_fan_mode_dp28[] = {
    { 0, "auto" },
    { 1, "high" },
    { 2, "medium" },
    { 3, "low" },
    { 4, "off" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_q12rv9gj_manual_mode_dp101[] = {
    { 0, "Auto" },
    { 1, "Manual" },
    { 2, "Temporary" },
};

static constexpr const auto& kEnum__TZE204_q12rv9gj_temperature_scale_dp46 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_q12rv9gj_lock_mode_dp119[] = {
    { 0, "semi_locked" },
    { 1, "full_locked" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_q12rv9gj[] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_q12rv9gj_system_mode_dp2, sizeof(kEnum__TZE204_q12rv9gj_system_mode_dp2)/sizeof(kEnum__TZE204_q12rv9gj_system_mode_dp2[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 18, "max_temperature_f", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 20, "min_temperature_f", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 21, "local_temperature_f", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 102, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "local_temperature_calibration_f", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "deadzone_temperature_f", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 28, "fan_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_q12rv9gj_fan_mode_dp28, sizeof(kEnum__TZE204_q12rv9gj_fan_mode_dp28)/sizeof(kEnum__TZE204_q12rv9gj_fan_mode_dp28[0]) },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 44, "current_heating_setpoint_f", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 46, "temperature_scale", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_q12rv9gj_temperature_scale_dp46, 2 },
    { 101, "manual_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_q12rv9gj_manual_mode_dp101, sizeof(kEnum__TZE204_q12rv9gj_manual_mode_dp101)/sizeof(kEnum__TZE204_q12rv9gj_manual_mode_dp101[0]) },
    { 113, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    // z2m v26.126.0 (#13569) settings
    { 114, "water_drop_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 115, "day_standby_brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 116, "night_standby_brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 117, "humidity_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 119, "lock_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_q12rv9gj_lock_mode_dp119, 2 },
    // hhst001Schedule(day) (tuya.ts:2748-2767, :25107-25113): WithDayNumber(day, 4); Celsius up to 45 or Fahrenheit 32..104 as `temperature_scale` says
    ::zhc::tuya::dp::schedule_day_by_unit(112, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day_by_unit(111, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day_by_unit(110, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day_by_unit(109, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day_by_unit(108, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day_by_unit(107, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day_by_unit(106, "schedule_sunday", 4, 7),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_q12rv9gj{ kEntries__TZE204_q12rv9gj, sizeof(kEntries__TZE204_q12rv9gj)/sizeof(kEntries__TZE204_q12rv9gj[0]) };
constexpr FzConverter kFzDp__TZE204_q12rv9gj{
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
    .user_config       = &kMap__TZE204_q12rv9gj,
};
const FzConverter* const kFz__TZE204_q12rv9gj[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_q12rv9gj,
};
constexpr TzConverter kTzDp__TZE204_q12rv9gj{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_q12rv9gj,
};
const TzConverter* const kTz__TZE204_q12rv9gj[] = { &kTzDp__TZE204_q12rv9gj };
constexpr const char* kM__TZE204_q12rv9gj[] = { "TS0601" };
constexpr const char* kN__TZE204_q12rv9gj[] = {
    "_TZE204_q12rv9gj", "_TZE284_zgisddrg", "_TZE284_ksqviprv" };
// hhst001DeadzoneScale = 10: the same table with DP104 deadzone_temperature /10.
constexpr std::size_t kNEntries__TZE204_q12rv9gj = sizeof(kEntries__TZE204_q12rv9gj)/sizeof(kEntries__TZE204_q12rv9gj[0]);
constexpr auto kEntriesDz10__TZE204_q12rv9gj = [] {
    std::array<::zhc::tuya::TuyaDpMapEntry, kNEntries__TZE204_q12rv9gj> a{};
    for (std::size_t i = 0; i < a.size(); ++i) {
        a[i] = kEntries__TZE204_q12rv9gj[i];
        if (a[i].dp_id == 104) a[i].divisor = 10;
    }
    return a;
}();
constexpr ::zhc::tuya::TuyaDatapointMap kMapDz10__TZE204_q12rv9gj{ kEntriesDz10__TZE204_q12rv9gj.data(), kNEntries__TZE204_q12rv9gj };
constexpr FzConverter kFzDpDz10__TZE204_q12rv9gj = [] { FzConverter c = kFzDp__TZE204_q12rv9gj; c.user_config = &kMapDz10__TZE204_q12rv9gj; return c; }();
constexpr TzConverter kTzDpDz10__TZE204_q12rv9gj = [] { TzConverter c = kTzDp__TZE204_q12rv9gj; c.user_config = &kMapDz10__TZE204_q12rv9gj; return c; }();
const FzConverter* const kFzDz10__TZE204_q12rv9gj[] = { &::zhc::tuya::kFzTuyaMcuSyncTime, &kFzDpDz10__TZE204_q12rv9gj };
const TzConverter* const kTzDz10__TZE204_q12rv9gj[] = { &kTzDpDz10__TZE204_q12rv9gj };
constexpr const char* kNDz10__TZE204_q12rv9gj[] = { "_TZE284_6l44ypoc", "_TZE284_qvmmpbye" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_q12rv9gj_2[] = {"cool", "heat", "fan_only"};
constexpr const char* kAutoOpts__TZE204_q12rv9gj_4[] = {"auto", "high", "medium", "low", "off"};
constexpr const char* kOptsManualMode[]  = {"Auto", "Manual", "Temporary"};
constexpr const char* kOptsTempScale[]   = {"celsius", "fahrenheit"};
constexpr const char* kOptsLockMode[]    = {"semi_locked", "full_locked"};
constexpr Expose kAutoExposes__TZE204_q12rv9gj[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_q12rv9gj_2, 3},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_q12rv9gj_4, 5},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -90, 90, 1, 1},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 15, 0},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 35, 45, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"manual_mode", ExposeType::Enum, Access::StateSet, nullptr, "Schedule, manual or temporary mode", kOptsManualMode, 3},
    {"temperature_scale", ExposeType::Enum, Access::StateSet, nullptr, "Display and schedule unit", kOptsTempScale, 2},
    {"water_drop_switch", ExposeType::Binary, Access::StateSet, nullptr, "Water-drop switch", nullptr, 0},
    {"day_standby_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Daytime standby brightness", nullptr, 0, ExposeCategory::State, 0, 8, 1},
    {"night_standby_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Nighttime standby brightness", nullptr, 0, ExposeCategory::State, 0, 8, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, nullptr, "Humidity calibration, each step is 3%", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"lock_mode", ExposeType::Enum, Access::StateSet, nullptr, "Child lock mode", kOptsLockMode, 2},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
};
constexpr Expose kAutoExposes__TZE204_q12rv9gj_HHST001_S11[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_q12rv9gj_2, 3},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_q12rv9gj_4, 5},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -90, 90, 1, 1},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 50, 1, 1},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 15, 0},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 35, 45, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"manual_mode", ExposeType::Enum, Access::StateSet, nullptr, "Schedule, manual or temporary mode", kOptsManualMode, 3},
    {"temperature_scale", ExposeType::Enum, Access::StateSet, nullptr, "Display and schedule unit", kOptsTempScale, 2},
    {"water_drop_switch", ExposeType::Binary, Access::StateSet, nullptr, "Water-drop switch", nullptr, 0},
    {"day_standby_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Daytime standby brightness", nullptr, 0, ExposeCategory::State, 0, 8, 1},
    {"night_standby_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Nighttime standby brightness", nullptr, 0, ExposeCategory::State, 0, 8, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, nullptr, "Humidity calibration, each step is 3%", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"lock_mode", ExposeType::Enum, Access::StateSet, nullptr, "Child lock mode", kOptsLockMode, 2},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0\"", nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_q12rv9gj{
    .zigbee_models=kM__TZE204_q12rv9gj,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_q12rv9gj,.manufacturer_names_count=sizeof(kN__TZE204_q12rv9gj)/sizeof(kN__TZE204_q12rv9gj[0]),
    .model="HHST001",.vendor="HeatHUB",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_q12rv9gj,.exposes_count=sizeof(kAutoExposes__TZE204_q12rv9gj)/sizeof(kAutoExposes__TZE204_q12rv9gj[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_q12rv9gj,
    .from_zigbee_count=sizeof(kFz__TZE204_q12rv9gj)/sizeof(kFz__TZE204_q12rv9gj[0]),
    .to_zigbee=kTz__TZE204_q12rv9gj,
    .to_zigbee_count=sizeof(kTz__TZE204_q12rv9gj)/sizeof(kTz__TZE204_q12rv9gj[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .tuya_time_start=1 };   // timeStart "1970" (z2m v26.126.0)
// HHST001 _TZE284_6l44ypoc / _TZE284_qvmmpbye: deadzone x10 (z2m hhst001DeadzoneScale).
extern const PreparedDefinition kDefGen__TZE284_6l44ypoc{
    .zigbee_models=kM__TZE204_q12rv9gj,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNDz10__TZE204_q12rv9gj,.manufacturer_names_count=sizeof(kNDz10__TZE204_q12rv9gj)/sizeof(kNDz10__TZE204_q12rv9gj[0]),
    .model="HHST001",.vendor="HeatHUB",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_q12rv9gj_HHST001_S11,.exposes_count=sizeof(kAutoExposes__TZE204_q12rv9gj_HHST001_S11)/sizeof(kAutoExposes__TZE204_q12rv9gj_HHST001_S11[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzDz10__TZE204_q12rv9gj,
    .from_zigbee_count=sizeof(kFzDz10__TZE204_q12rv9gj)/sizeof(kFzDz10__TZE204_q12rv9gj[0]),
    .to_zigbee=kTzDz10__TZE204_q12rv9gj,
    .to_zigbee_count=sizeof(kTzDz10__TZE204_q12rv9gj)/sizeof(kTzDz10__TZE204_q12rv9gj[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .tuya_time_start=1 };
}  // namespace zhc::devices::tuya
