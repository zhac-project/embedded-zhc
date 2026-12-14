// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/engo.ts (fingerprint TS0601 / _TZE204_djurk6p5).
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: schedule_monday, schedule_tuesday, schedule_wednesday, schedule_thursday, schedule_friday, schedule_saturday, schedule_sunday; z2m also lists system_mode, which no datapoint here decodes (not exposed).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::engo {
namespace {

// z2m: lookup({heat: enum(1), cool: enum(3)}, "idle") — every other raw value is idle (read-only key).
// The last row is the fallback word (kTuyaDpFlagLookupFallback, W6-H): any other raw value publishes idle.
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_djurk6p5_running_state_dp3[] = {
    { 1, "heat" },
    { 3, "cool" },
    { 0, "idle" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_djurk6p5_sensor_choose_dp43[] = {
    { 0, "internal" },
    { 1, "floor" },
    { 2, "external" },
    { 3, "occupancy" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_djurk6p5_preset_dp58[] = {
    { 0, "manual" },
    { 1, "schedule" },
    { 2, "holiday" },
    { 3, "temporary" },
    { 4, "occupancy_off" },
    { 5, "frost" },
};

static constexpr const auto& kEnum__TZE204_djurk6p5_control_algorithm_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5c40a27a5c8d;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_djurk6p5_warm_floor_dp118[] = {
    { 0, "OFF" },
    { 1, "7_min" },
    { 2, "11_min" },
    { 3, "15_min" },
    { 4, "19_min" },
    { 5, "23_min" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_djurk6p5_sensor_error_dp120[] = {
    { 0, "Normal" },
    { 1, "E1" },
    { 2, "E2" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_djurk6p5[] = {
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_djurk6p5_running_state_dp3, sizeof(kEnum__TZE204_djurk6p5_running_state_dp3)/sizeof(kEnum__TZE204_djurk6p5_running_state_dp3[0]), ::zhc::tuya::kTuyaDpFlagLookupFallback },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 32, "holiday_temp_set", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 33, "holiday_days_set", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 34, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 35, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 43, "sensor_choose", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_djurk6p5_sensor_choose_dp43, sizeof(kEnum__TZE204_djurk6p5_sensor_choose_dp43)/sizeof(kEnum__TZE204_djurk6p5_sensor_choose_dp43[0]) },
    { 44, "brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 58, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_djurk6p5_preset_dp58, sizeof(kEnum__TZE204_djurk6p5_preset_dp58)/sizeof(kEnum__TZE204_djurk6p5_preset_dp58[0]) },
    { 101, "control_algorithm", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_djurk6p5_control_algorithm_dp101, sizeof(kEnum__TZE204_djurk6p5_control_algorithm_dp101)/sizeof(kEnum__TZE204_djurk6p5_control_algorithm_dp101[0]) },
    { 106, "frost_set", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 107, "valve_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::schedule_day(109, "schedule_monday", 6, 0),
    ::zhc::tuya::dp::schedule_day(110, "schedule_tuesday", 6, 0),
    ::zhc::tuya::dp::schedule_day(111, "schedule_wednesday", 6, 0),
    ::zhc::tuya::dp::schedule_day(112, "schedule_thursday", 6, 0),
    ::zhc::tuya::dp::schedule_day(113, "schedule_friday", 6, 0),
    ::zhc::tuya::dp::schedule_day(114, "schedule_saturday", 6, 0),
    ::zhc::tuya::dp::schedule_day(115, "schedule_sunday", 6, 0),
    { 118, "warm_floor", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_djurk6p5_warm_floor_dp118, sizeof(kEnum__TZE204_djurk6p5_warm_floor_dp118)/sizeof(kEnum__TZE204_djurk6p5_warm_floor_dp118[0]) },
    { 120, "sensor_error", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_djurk6p5_sensor_error_dp120, sizeof(kEnum__TZE204_djurk6p5_sensor_error_dp120)/sizeof(kEnum__TZE204_djurk6p5_sensor_error_dp120[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_djurk6p5{ kEntries__TZE204_djurk6p5, 26 };
constexpr FzConverter kFzDp__TZE204_djurk6p5{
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
    .user_config       = &kMap__TZE204_djurk6p5,
};
const FzConverter* const kFz__TZE204_djurk6p5[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_djurk6p5,
};
constexpr TzConverter kTzDp__TZE204_djurk6p5{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_djurk6p5,
};
const TzConverter* const kTz__TZE204_djurk6p5[] = { &kTzDp__TZE204_djurk6p5 };
constexpr const char* kM__TZE204_djurk6p5[] = { "TS0601" };
constexpr const char* kN__TZE204_djurk6p5[] = { "_TZE204_djurk6p5" };
}  // namespace

// --- auto-generated by emit_expose_bindings.py ---
constexpr const char* kEnum_TZE204_djurk6p5_running_state[] = { "idle", "heat", "cool" };
constexpr const char* kEnum_TZE204_djurk6p5_preset[] = { "manual", "schedule", "holiday", "temporary", "occupancy_off", "frost" };
constexpr const char* kEnum_TZE204_djurk6p5_sensor_choose[] = { "internal", "floor", "external", "occupancy" };
constexpr const char* kEnum_TZE204_djurk6p5_control_algorithm[] = { "TPI_UFH", "TPI_RAD", "TPI_ELE", "HIS_02", "HIS_04", "HIS_06", "HIS_08", "HIS_10", "HIS_20", "HIS_30", "HIS_40" };
constexpr const char* kEnum_TZE204_djurk6p5_warm_floor[] = { "OFF", "7_min", "11_min", "15_min", "19_min", "23_min" };
constexpr const char* kEnum_TZE204_djurk6p5_sensor_error[] = { "Normal", "E1", "E2" };
constexpr Expose kAutoExposes[] = {
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Current temperature measured on the device", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -35, 35, 5, 1},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kEnum_TZE204_djurk6p5_running_state, 3},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kEnum_TZE204_djurk6p5_preset, 6},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Maximum temperature", nullptr, 0, ExposeCategory::State, 5, 45},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Minimum temperature", nullptr, 0, ExposeCategory::State, 5, 45},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"sensor_choose", ExposeType::Enum, Access::StateSet, nullptr, "Temperature input source", kEnum_TZE204_djurk6p5_sensor_choose, 4},
    {"brightness", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 10, 100, 10},
    {"control_algorithm", ExposeType::Enum, Access::StateSet, nullptr, "Control algorithm used to regulate temperature", kEnum_TZE204_djurk6p5_control_algorithm, 11},
    {"frost_set", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Frost protection setpoint", nullptr, 0, ExposeCategory::State, 50, 170, 5, 1},
    {"holiday_temp_set", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Target temperature during holiday mode", nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"holiday_days_set", ExposeType::Numeric, Access::StateSet, "day", "Number of days for holiday", nullptr, 0, ExposeCategory::State, 1, 30, 1},
    {"valve_protection", ExposeType::Binary, Access::StateSet, nullptr, "Prevents valve blockage during long periods of inactivity.", nullptr, 0},
    {"warm_floor", ExposeType::Enum, Access::StateSet, nullptr, "Automatically warms the floor every 60 minutes.", kEnum_TZE204_djurk6p5_warm_floor, 6},
    {"sensor_error", ExposeType::Enum, Access::State, nullptr, "Sensor error indicator.", kEnum_TZE204_djurk6p5_sensor_error, 3},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
// --- end auto-generated block ---

extern const PreparedDefinition kDefEng__TZE204_djurk6p5{
    .zigbee_models=kM__TZE204_djurk6p5,.zigbee_models_count=sizeof(kM__TZE204_djurk6p5)/sizeof(kM__TZE204_djurk6p5[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_djurk6p5,.manufacturer_names_count=1,
    .model="EONE",.vendor="Engo",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_djurk6p5,
    .from_zigbee_count=sizeof(kFz__TZE204_djurk6p5)/sizeof(kFz__TZE204_djurk6p5[0]),
    .to_zigbee=kTz__TZE204_djurk6p5,
    .to_zigbee_count=sizeof(kTz__TZE204_djurk6p5)/sizeof(kTz__TZE204_djurk6p5[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}  // namespace zhc::devices::engo
