// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/engo.ts (fingerprint TS0601 / _TZE204_ca3i8m8p).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::engo {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_system_mode_dp2[] = {
    { 0, "heat" },
    { 1, "cool" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_running_state_dp3[] = {
    { 1, "heat" },
    { 2, "idle" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_sensor_choose_dp43[] = {
    { 0, "internal" },
    { 1, "floor_temp" },
    { 2, "external" },
    { 3, "external_on_off" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_preset_dp58[] = {
    { 0, "manual" },
    { 1, "schedule" },
    { 2, "holiday" },
    { 5, "frost" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_control_algorithm_dp101[] = {
    { 0, "TPI_UFH" },
    { 1, "TPI_RAD" },
    { 2, "TPI_ELE" },
    { 3, "HIS_02" },
    { 4, "HIS_04" },
    { 5, "HIS_06" },
    { 6, "HIS_08" },
    { 7, "HIS_10" },
    { 8, "HIS_20" },
    { 9, "HIS_30" },
    { 10, "HIS_40" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_relay_mode_dp108[] = {
    { 0, "NO" },
    { 1, "NC" },
    { 2, "OFF" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_temp_resolution_dp117[] = {
    { 0, "one" },
    { 1, "five" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_comfort_warm_floor_dp118[] = {
    { 0, "OFF" },
    { 1, "LEVEL1" },
    { 2, "LEVEL2" },
    { 3, "LEVEL3" },
    { 4, "LEVEL4" },
    { 5, "LEVEL5" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_sensor_error_dp120[] = {
    { 0, "normal" },
    { 1, "E1" },
    { 2, "E2" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_ca3i8m8p_valve_protection_dp122[] = {
    { 0, "off" },
    { 1, "on" },
    { 2, "anti_stop" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_ca3i8m8p[] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_system_mode_dp2, sizeof(kEnum__TZE204_ca3i8m8p_system_mode_dp2)/sizeof(kEnum__TZE204_ca3i8m8p_system_mode_dp2[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_running_state_dp3, sizeof(kEnum__TZE204_ca3i8m8p_running_state_dp3)/sizeof(kEnum__TZE204_ca3i8m8p_running_state_dp3[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 19, "max_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 26, "min_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 32, "holiday_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 33, "holiday_days", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 34, "humidity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 43, "sensor_choose", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_sensor_choose_dp43, sizeof(kEnum__TZE204_ca3i8m8p_sensor_choose_dp43)/sizeof(kEnum__TZE204_ca3i8m8p_sensor_choose_dp43[0]) },
    { 44, "backlight", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 58, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_preset_dp58, sizeof(kEnum__TZE204_ca3i8m8p_preset_dp58)/sizeof(kEnum__TZE204_ca3i8m8p_preset_dp58[0]) },
    { 101, "control_algorithm", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_control_algorithm_dp101, sizeof(kEnum__TZE204_ca3i8m8p_control_algorithm_dp101)/sizeof(kEnum__TZE204_ca3i8m8p_control_algorithm_dp101[0]) },
    { 102, "max_floor_temp_heating", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 103, "min_floor_temp_heating", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 104, "max_floor_temp_cooling", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 105, "min_floor_temp_cooling", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 106, "frost_set", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 108, "relay_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_relay_mode_dp108, sizeof(kEnum__TZE204_ca3i8m8p_relay_mode_dp108)/sizeof(kEnum__TZE204_ca3i8m8p_relay_mode_dp108[0]) },
    { 109, "schedule_monday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagScheduleDay },
    { 110, "schedule_tuesday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagScheduleDay },
    { 111, "schedule_wednesday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagScheduleDay },
    { 112, "schedule_thursday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagScheduleDay },
    { 113, "schedule_friday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagScheduleDay },
    { 114, "schedule_saturday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagScheduleDay },
    { 115, "schedule_sunday", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagScheduleDay },
    { 116, "floor_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 117, "temp_resolution", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_temp_resolution_dp117, sizeof(kEnum__TZE204_ca3i8m8p_temp_resolution_dp117)/sizeof(kEnum__TZE204_ca3i8m8p_temp_resolution_dp117[0]) },
    { 118, "comfort_warm_floor", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_comfort_warm_floor_dp118, sizeof(kEnum__TZE204_ca3i8m8p_comfort_warm_floor_dp118)/sizeof(kEnum__TZE204_ca3i8m8p_comfort_warm_floor_dp118[0]) },
    { 120, "sensor_error", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_sensor_error_dp120, sizeof(kEnum__TZE204_ca3i8m8p_sensor_error_dp120)/sizeof(kEnum__TZE204_ca3i8m8p_sensor_error_dp120[0]) },
    { 122, "valve_protection", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_ca3i8m8p_valve_protection_dp122, sizeof(kEnum__TZE204_ca3i8m8p_valve_protection_dp122)/sizeof(kEnum__TZE204_ca3i8m8p_valve_protection_dp122[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_ca3i8m8p{ kEntries__TZE204_ca3i8m8p, 34 };
constexpr FzConverter kFzDp__TZE204_ca3i8m8p{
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
    .user_config       = &kMap__TZE204_ca3i8m8p,
};
const FzConverter* const kFz__TZE204_ca3i8m8p[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_ca3i8m8p,
};
constexpr TzConverter kTzDp__TZE204_ca3i8m8p{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_ca3i8m8p,
};
const TzConverter* const kTz__TZE204_ca3i8m8p[] = { &kTzDp__TZE204_ca3i8m8p };
constexpr const char* kM__TZE204_ca3i8m8p[] = { "TS0601" };
constexpr const char* kN__TZE204_ca3i8m8p[] = { "_TZE204_ca3i8m8p" };
}  // namespace

// --- auto-generated by emit_expose_bindings.py ---
constexpr const char* kAutoExposes_comfort_warm_floor_values[] = { "OFF", "LEVEL1", "LEVEL2", "LEVEL3", "LEVEL4", "LEVEL5" };
constexpr const char* kAutoExposes_control_algorithm_values[] = { "TPI_UFH", "TPI_RAD", "TPI_ELE", "HIS_02", "HIS_04", "HIS_06", "HIS_08", "HIS_10", "HIS_20", "HIS_30", "HIS_40" };
constexpr const char* kAutoExposes_preset_values[] = { "manual", "schedule", "holiday", "frost" };
constexpr const char* kAutoExposes_relay_mode_values[] = { "NO", "NC", "OFF" };
constexpr const char* kAutoExposes_running_state_values[] = { "idle", "heat", "cool" };
constexpr const char* kAutoExposes_sensor_choose_values[] = { "internal", "floor_temp", "external", "external_on_off" };
constexpr const char* kAutoExposes_sensor_error_values[] = { "normal", "E1", "E2" };
constexpr const char* kAutoExposes_system_mode_values[] = { "heat", "cool" };
constexpr const char* kAutoExposes_temp_resolution_values[] = { "one", "five" };
constexpr const char* kAutoExposes_valve_protection_values[] = { "off", "on", "anti_stop" };
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_system_mode_values, sizeof(kAutoExposes_system_mode_values)/sizeof(kAutoExposes_system_mode_values[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoExposes_running_state_values, sizeof(kAutoExposes_running_state_values)/sizeof(kAutoExposes_running_state_values[0])},
    {"current_heating_setpoint", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"max_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"min_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"holiday_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"holiday_days", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"sensor_choose", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_sensor_choose_values, sizeof(kAutoExposes_sensor_choose_values)/sizeof(kAutoExposes_sensor_choose_values[0])},
    {"backlight", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_preset_values, sizeof(kAutoExposes_preset_values)/sizeof(kAutoExposes_preset_values[0])},
    {"control_algorithm", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_control_algorithm_values, sizeof(kAutoExposes_control_algorithm_values)/sizeof(kAutoExposes_control_algorithm_values[0])},
    {"max_floor_temp_heating", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"min_floor_temp_heating", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"max_floor_temp_cooling", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"min_floor_temp_cooling", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"frost_set", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"relay_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_relay_mode_values, sizeof(kAutoExposes_relay_mode_values)/sizeof(kAutoExposes_relay_mode_values[0])},
    {"schedule_monday", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_tuesday", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_wednesday", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_thursday", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_friday", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_saturday", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"schedule_sunday", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"floor_temperature", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"temp_resolution", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_temp_resolution_values, sizeof(kAutoExposes_temp_resolution_values)/sizeof(kAutoExposes_temp_resolution_values[0])},
    {"comfort_warm_floor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_comfort_warm_floor_values, sizeof(kAutoExposes_comfort_warm_floor_values)/sizeof(kAutoExposes_comfort_warm_floor_values[0])},
    {"sensor_error", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoExposes_sensor_error_values, sizeof(kAutoExposes_sensor_error_values)/sizeof(kAutoExposes_sensor_error_values[0])},
    {"valve_protection", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_valve_protection_values, sizeof(kAutoExposes_valve_protection_values)/sizeof(kAutoExposes_valve_protection_values[0])},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0xEF00},
};
// --- end auto-generated block ---

extern const PreparedDefinition kDefEng__TZE204_ca3i8m8p{
    .zigbee_models=kM__TZE204_ca3i8m8p,.zigbee_models_count=sizeof(kM__TZE204_ca3i8m8p)/sizeof(kM__TZE204_ca3i8m8p[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_ca3i8m8p,.manufacturer_names_count=1,
    .model="EONE-230W",.vendor="Engo",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_ca3i8m8p,
    .from_zigbee_count=sizeof(kFz__TZE204_ca3i8m8p)/sizeof(kFz__TZE204_ca3i8m8p[0]),
    .to_zigbee=kTz__TZE204_ca3i8m8p,
    .to_zigbee_count=sizeof(kTz__TZE204_ca3i8m8p)/sizeof(kTz__TZE204_ca3i8m8p[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::engo
