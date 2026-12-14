// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TYBAC-006 fan-coil thermostat — z2m parity v26.95.0.
// GRADUATED from definitions/tuya/generated/Gen__TZE204_mpbki2zm.cpp: z2m v26.94.0 detect: _TZE204_qujphad5 is the same device.
// Otherwise a verbatim copy of the generated file.
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_mpbki2zm).
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: schedule_monday, schedule_tuesday, schedule_wednesday, schedule_thursday, schedule_friday, schedule_saturday, schedule_sunday.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/calibration_4096.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_mpbki2zm_fan_mode_dp28 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb;

// z2m tuya.ts:21934-21987: DP1 power + DP2 mode are one `system_mode` (decoded and written; the expose waits for t36_explicit_exposes.py to know the cross-DP helpers, then it is listed) (the mode while on, default cool; a DP2 report is the mode whatever the power).
constexpr ::zhc::tuya::TuyaSystemModeCfg kSysMode__TZE204_mpbki2zm{ 1, 2, ::zhc::tuya::kTuyaFcuSystemModes, 3, "cool", false };
// DP36 valve: lookup({OPEN: 0, CLOSE: 1}) with plain numbers (tuya.ts:22005), a Binary State expose: true = OPEN, read from a value or an enum datapoint.
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_mpbki2zm_valve_open[] = { { 0, "true" } };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_mpbki2zm[] = {
    ::zhc::tuya::dp::system_mode_power(kSysMode__TZE204_mpbki2zm),
    ::zhc::tuya::dp::system_mode_mode(kSysMode__TZE204_mpbki2zm),
    { 36, "valve", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_mpbki2zm_valve_open, 1, ::zhc::tuya::kTuyaDpFlagEnumBool | ::zhc::tuya::kTuyaDpFlagDecodeOnly },
    ::zhc::tuya::dp::value_is(36, "valve", kEnum__TZE204_mpbki2zm_valve_open, 1),
    { 4, "eco_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::calibration_4096(27),   // z2m localTemperatureCalibration: 12-bit wrap, no divisor
    { 28, "fan_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_mpbki2zm_fan_mode_dp28, sizeof(kEnum__TZE204_mpbki2zm_fan_mode_dp28)/sizeof(kEnum__TZE204_mpbki2zm_fan_mode_dp28[0]) },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "deadzone_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "min_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "max_temperature_limit", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(106, "schedule_sunday", 4, 7),
    ::zhc::tuya::dp::schedule_day(107, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(108, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(109, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(110, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(111, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(112, "schedule_monday", 4, 1),
    { 101, "manual_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_mpbki2zm{ kEntries__TZE204_mpbki2zm, sizeof(kEntries__TZE204_mpbki2zm)/sizeof(kEntries__TZE204_mpbki2zm[0]) };
constexpr FzConverter kFzDp__TZE204_mpbki2zm{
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
    .user_config       = &kMap__TZE204_mpbki2zm,
};
const FzConverter* const kFz__TZE204_mpbki2zm[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_mpbki2zm,
};
constexpr TzConverter kTzDp__TZE204_mpbki2zm{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_mpbki2zm,
};
// Keyed before the wildcard writer (a negative would go out as s32): the 12-bit write.
const TzConverter* const kTz__TZE204_mpbki2zm[] = { &::zhc::tuya::Calibration4096<27>::tz, &kTzDp__TZE204_mpbki2zm };
constexpr const char* kM__TZE204_mpbki2zm[] = { "TS0601" };
constexpr const char* kN__TZE204_mpbki2zm[] = { "_TZE204_mpbki2zm", "_TZE204_qujphad5" };
// Exposes: z2m's own list (tuya.ts #TYBAC-006), the keys this definition has a converter for (Task 36).
constexpr const char* kEnum_TZE204_mpbki2zm_system_mode[] = { "off", "cool", "heat", "fan_only" };
constexpr const char* kEnum_TZE204_mpbki2zm_fan_mode[] = { "low", "medium", "high", "auto" };
constexpr Expose kExposes_TZE204_mpbki2zm[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Current temperature measured on the device", nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kEnum_TZE204_mpbki2zm_system_mode, 4},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the fan", kEnum_TZE204_mpbki2zm_fan_mode, 4},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -90, 90, 5, 1},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Minimum temperature", nullptr, 0, ExposeCategory::State, 5, 15},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Maximum temperature", nullptr, 0, ExposeCategory::State, 15, 45},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "ECO mode ON/OFF", nullptr, 0},
    {"max_temperature_limit", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "ECO Heating energy-saving temperature (default: 20 \xc2\xba""C)", nullptr, 0, ExposeCategory::State, 15, 30},
    {"min_temperature_limit", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "ECO Cooling energy-saving temperature (default: 26 \xc2\xba""C)", nullptr, 0, ExposeCategory::State, 15, 30},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "The delta between local_temperature and current_heating_setpoint to trigger Heat", nullptr, 0, ExposeCategory::State, 0, 5, 1},
    {"valve", ExposeType::Binary, Access::State, nullptr, "3-Way Valve State", nullptr, 0},
    {"manual_mode", ExposeType::Binary, Access::StateSet, nullptr, "Manual = ON or Schedule = OFF", nullptr, 0},
    { "schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
    { "schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0 },
};
}  // namespace
extern const PreparedDefinition kDef__TZE204_mpbki2zm{
    .zigbee_models=kM__TZE204_mpbki2zm,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_mpbki2zm,.manufacturer_names_count=sizeof(kN__TZE204_mpbki2zm)/sizeof(kN__TZE204_mpbki2zm[0]),
    .model="TYBAC-006",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes_TZE204_mpbki2zm,.exposes_count=sizeof(kExposes_TZE204_mpbki2zm)/sizeof(kExposes_TZE204_mpbki2zm[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_mpbki2zm,
    .from_zigbee_count=sizeof(kFz__TZE204_mpbki2zm)/sizeof(kFz__TZE204_mpbki2zm[0]),
    .to_zigbee=kTz__TZE204_mpbki2zm,
    .to_zigbee_count=sizeof(kTz__TZE204_mpbki2zm)/sizeof(kTz__TZE204_mpbki2zm[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .publish_duplicate_transaction=true };   // z2m meta.publishDuplicateTransaction (W6-H2)
}  // namespace zhc::devices::tuya
