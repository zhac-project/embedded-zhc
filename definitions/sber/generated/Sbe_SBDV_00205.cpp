// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Sber SBDV-00205 — Smart Thermostat.
// T6b-sber: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: sber.ts #SBDV-00205.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/bit_flags.hpp"

namespace zhc::devices::sber {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclWriteLookup kLk_0[] = { {"off", 0}, {"heat", 4}, {"sleep", 9} };
constexpr ZclWriteLookup kLk_1[] = { {"heat", 4}, {"off", 0}, {"sleep", 9} };
constexpr ZclWriteLookup kLk_2[] = { {"heating_only", 2} };
// W6-T6b: z2m fz.thermostat decodes every control sequence (constants.thermostatControlSequenceOfOperations); the
// expose / write keep z2m's one value.
constexpr ZclWriteLookup kLkCtrlSeq[] = { {"cooling_only", 0}, {"cooling_with_reheat", 1}, {"heating_only", 2},
    {"heating_with_reheat", 3}, {"cooling_and_heating_4-pipes", 4}, {"cooling_and_heating_4-pipes_with_reheat", 5} };
constexpr ZclWriteLookup kLk_4[] = { {"off", 0}, {"heat", 4} };
constexpr ZclWriteLookup kLk_5[] = { {"idle", 0}, {"heat", 1} };
constexpr ZclWriteLookup kLk_6[] = { {"setpoint", 0}, {"schedule", 1} };
constexpr ZclWriteLookup kLk_8[] = { {"4p7K", 0}, {"6p8K", 1}, {"10K", 2}, {"12K", 3}, {"15K", 4}, {"33K", 5}, {"47K", 6} };
constexpr ZclWriteLookup kLk_10[] = { {"local", 0}, {"remote", 1}, {"both", 2} };
constexpr ZclWriteLookup kLk_12[] = { {"normal", 0}, {"inverted", 1} };
constexpr ZclWriteLookup kLk_14[] = { {"0", 0}, {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10}, {"100", 100}, {"200", 200}, {"255", 255}, {"1234", 1234}, {"30000", 30000} };
constexpr ZclAttrRow kRows0[] = { {0x0012, "occupied_heating_setpoint", 100}, {0x0000, "local_temperature", 100}, {0x001C, "system_mode", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x0010, "local_temperature_calibration", 10}, {0x001B, "control_sequence_of_operation", 1, kLkCtrlSeq, sizeof(kLkCtrlSeq) / sizeof(kLkCtrlSeq[0])}, {0x001E, "running_mode", 1, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])}, {0x0029, "running_state", 1, kLk_5, sizeof(kLk_5) / sizeof(kLk_5[0])}, {0x0025, "programming_operation_mode", 1, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])}, {0x0003, "abs_min_heat_setpoint_limit", 100}, {0x0004, "abs_max_heat_setpoint_limit", 100}, {0x0015, "min_heat_setpoint_limit", 100}, {0x0016, "max_heat_setpoint_limit", 100} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("hvacThermostat", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x40F0, "min_local_temperature_limit", 100}, {0x40F1, "max_local_temperature_limit", 100}, {0x4019, "heating_hysteresis", 10}, {0x4101, "sensor_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x4003, "sensor_mode", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])}, {0x4001, "remote_temperature", 100}, {0x4002, "remote_temperature_calibration", 10}, {0x4203, "remote_sensor_timeout"}, {0x4100, "output_mode", 1, kLk_12, sizeof(kLk_12) / sizeof(kLk_12[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x152F};
constexpr FzConverter kFzA1 = zcl_attr_fz("hvacThermostat", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x0000, "device_temperature"} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("genDeviceTempCfg", &kMap2);
constexpr ZclAttrRow kRows3[] = { {0x4001, "voltage", 1000}, {0x4002, "current", 1000}, {0x4003, "power", 1000}, {0x3013, "upper_current_threshold"}, {0x3014, "temperature_threshold"} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x152F};
constexpr FzConverter kFzA3 = zcl_attr_fz("manuSpecificSDevices", &kMap3);
constexpr ZclAttrRow kRows4[] = { {0x2001, "brightness_operations_mode"}, {0x2002, "brightness_steady_mode"} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x152F};
constexpr FzConverter kFzA4 = zcl_attr_fz("hvacUserInterfaceCfg", &kMap4);
constexpr ZclAttrRow kRows5[] = { {0x000D, "serial_number", 1, kLk_14, sizeof(kLk_14) / sizeof(kLk_14[0])} };
constexpr ZclAttrMap kMap5{kRows5, sizeof(kRows5) / sizeof(kRows5[0]), 0x0000};
constexpr FzConverter kFzA5 = zcl_attr_fz("genBasic", &kMap5);
constexpr ZclAttrRow kRows6[] = { {0x0000, "resets_count"} };
constexpr ZclAttrMap kMap6{kRows6, sizeof(kRows6) / sizeof(kRows6[0]), 0x0000};
constexpr FzConverter kFzA6 = zcl_attr_fz("haDiagnostic", &kMap6);
constexpr ZclAttrRow kRows7[] = { {0x1001, "uptime"}, {0x1002, "button_clicks_count_1"}, {0x1003, "button_clicks_count_2"}, {0x1004, "button_clicks_count_3"}, {0x1005, "relay_switches_count_1"} };
constexpr ZclAttrMap kMap7{kRows7, sizeof(kRows7) / sizeof(kRows7[0]), 0x152F};
constexpr FzConverter kFzA7 = zcl_attr_fz("haDiagnostic", &kMap7);
constexpr ZclWriteSpec kSpec0{"occupied_heating_setpoint", 0x0012, 0x29, 0x0000, nullptr, 0, ::zhc::generic::kZclWriteHalfStep, 100, -32768, 32767};
constexpr TzConverter kTzA0 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec0);
// z2m-source: v26.139.0 tz.thermostat_system_mode: constants.thermostatSystemModes, then legacy (W6-H3 fix 1: the
// full table, not the expose words).
constexpr ::zhc::generic::ZclWriteLookup kH3Lk_kSpec1_0[] = {{"heat", 4}, {"off", 0}, {"auto", 1}, {"cool", 3},
    {"emergency_heating", 5}, {"precooling", 6}, {"fan_only", 7}, {"dry", 8}, {"sleep", 9}, {"emergency heating", 5},
    {"Sleep", 9}};
constexpr ZclWriteSpec kSpec1{"system_mode", 0x001C, 0x30, 0x0000, kH3Lk_kSpec1_0, sizeof(kH3Lk_kSpec1_0) / sizeof(kH3Lk_kSpec1_0[0]), ::zhc::generic::kZclWriteGetKey};
constexpr TzConverter kTzA1 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec1);
constexpr ZclWriteSpec kSpec2{"local_temperature_calibration", 0x0010, 0x28, 0x0000, nullptr, 0, 0, 10, -25, 25};
constexpr TzConverter kTzA2 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec2);
constexpr ZclWriteSpec kSpec3{"control_sequence_of_operation", 0x001B, 0x30, 0x0000, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0]), ::zhc::generic::kZclWriteGetKey};
constexpr TzConverter kTzA3 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec3);
constexpr ZclWriteSpec kSpec4{"programming_operation_mode", 0x0025, 0x18, 0x0000, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0]), ::zhc::generic::kZclWriteExact};
constexpr TzConverter kTzA4 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec4);
constexpr ZclWriteSpec kSpec5{"min_heat_setpoint_limit", 0x0015, 0x29, 0x0000, nullptr, 0, ::zhc::generic::kZclWriteHalfStep, 100, -32768, 32767};
constexpr TzConverter kTzA5 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec5);
constexpr ZclWriteSpec kSpec6{"max_heat_setpoint_limit", 0x0016, 0x29, 0x0000, nullptr, 0, ::zhc::generic::kZclWriteHalfStep, 100, -32768, 32767};
constexpr TzConverter kTzA6 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec6);
constexpr ZclWriteSpec kSpec7{"min_local_temperature_limit", 0x40F0, 0x29, 0x152F, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA7 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec7);
constexpr ZclWriteSpec kSpec8{"max_local_temperature_limit", 0x40F1, 0x29, 0x152F, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA8 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec8);
constexpr ZclWriteSpec kSpec9{"heating_hysteresis", 0x4019, 0x28, 0x152F, nullptr, 0, 0, 10, -128, 127};
constexpr TzConverter kTzA9 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec9);
constexpr ZclWriteSpec kSpec10{"upper_current_threshold", 0x3013, 0x23, 0x152F, nullptr, 0};
constexpr TzConverter kTzA10 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec10);
constexpr ZclWriteSpec kSpec11{"temperature_threshold", 0x3014, 0x29, 0x152F, nullptr, 0};
constexpr TzConverter kTzA11 = type_range_write_tz("manuSpecificSDevices", 0xFCCF, &kSpec11);
constexpr ZclWriteSpec kSpec12{"sensor_type", 0x4101, 0x30, 0x152F, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])};
constexpr TzConverter kTzA12 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec12);
constexpr ZclWriteSpec kSpec13{"sensor_mode", 0x4003, 0x30, 0x152F, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])};
constexpr TzConverter kTzA13 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec13);
constexpr ZclWriteSpec kSpec14{"remote_temperature", 0x4001, 0x29, 0x152F, nullptr, 0, 0, 100, -32768, 32767};
constexpr TzConverter kTzA14 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec14);
constexpr ZclWriteSpec kSpec15{"remote_temperature_calibration", 0x4002, 0x28, 0x152F, nullptr, 0, 0, 10, -128, 127};
constexpr TzConverter kTzA15 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec15);
constexpr ZclWriteSpec kSpec16{"remote_sensor_timeout", 0x4203, 0x21, 0x152F, nullptr, 0};
constexpr TzConverter kTzA16 = type_range_write_tz("hvacThermostat", 0x0201, &kSpec16);
constexpr ZclWriteSpec kSpec17{"output_mode", 0x4100, 0x30, 0x152F, kLk_12, sizeof(kLk_12) / sizeof(kLk_12[0])};
constexpr TzConverter kTzA17 = zcl_write_tz("hvacThermostat", 0x0201, &kSpec17);
constexpr ZclWriteSpec kSpec18{"brightness_operations_mode", 0x2001, 0x21, 0x152F, nullptr, 0};
constexpr TzConverter kTzA18 = type_range_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpec18);
constexpr ZclWriteSpec kSpec19{"brightness_steady_mode", 0x2002, 0x21, 0x152F, nullptr, 0};
constexpr TzConverter kTzA19 = type_range_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpec19);
constexpr const char* kV_system_mode[] = { "heat", "off", "sleep" };
constexpr const char* kV_control_sequence_of_operation[] = { "heating_only" };
constexpr const char* kV_running_mode[] = { "off", "heat" };
constexpr const char* kV_running_state[] = { "idle", "heat" };
constexpr const char* kV_programming_operation_mode[] = { "setpoint", "schedule" };
constexpr const char* kV_sensor_type[] = { "4p7K", "6p8K", "10K", "12K", "15K", "33K", "47K" };
constexpr const char* kV_sensor_mode[] = { "local", "remote", "both" };
constexpr const char* kV_output_mode[] = { "normal", "inverted" };
// W6-T7b2: sdevices.fz.emergency_shutoff_state_v2 (0x3001) / sensor_error (hvacThermostat 0x4102) / event_status
// (0x4103) — bitmap16 attributes split into Bools.
constexpr ::zhc::generic::BitFlagRow kEmergencyRows[] = {
    {0x3001, 0x04, "emergency_overcurrent"}, {0x3001, 0x08, "emergency_overheat"}, {0x3001, 0x10, "emergency_no_load"} };
// emergencyShutoffState has no per-attribute manufacturerCode in sber.ts: herdsman decodes it with any code or none
// (W6-T7b2 fix round 1, m-1), so no code gate here.
constexpr ::zhc::generic::BitFlagMap kEmergencyMap{ kEmergencyRows, sizeof(kEmergencyRows) / sizeof(kEmergencyRows[0]), 0 };
constexpr FzConverter kFzEmergency = ::zhc::generic::bit_flags_fz("manuSpecificSDevices", &kEmergencyMap);
constexpr ::zhc::generic::BitFlagRow kThermoFlagRows[] = {
    {0x4102, 0x01, "sensor_error_remote_disconnected"}, {0x4102, 0x02, "sensor_error_local_disconnected"},
    {0x4102, 0x04, "sensor_error_short_circuit"}, {0x4103, 0x01, "status_heat_inefficient"},
    {0x4103, 0x02, "status_antifrost"}, {0x4103, 0x08, "status_invalid_time"} };
constexpr ::zhc::generic::BitFlagMap kThermoFlagMap{ kThermoFlagRows, sizeof(kThermoFlagRows) / sizeof(kThermoFlagRows[0]), 0x152F };
constexpr FzConverter kFzThermoFlags = ::zhc::generic::bit_flags_fz("hvacThermostat", &kThermoFlagMap);
const FzConverter* const kFz[] = {
    &kFzEmergency,
    &::zhc::generic::kFzHvacUserInterface,   // W6-T7b2: fz.hvac_user_interface -> keypad_lockout
    &kFzThermoFlags,
    &::zhc::generic::kFzTemperature,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
    &kFzA5,
    &kFzA6,
    &kFzA7,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzKeypadLockout,   // W6-T7b2: tz.thermostat_keypad_lockout
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
    &kTzA6,
    &kTzA7,
    &kTzA8,
    &kTzA9,
    &kTzA10,
    &kTzA11,
    &kTzA12,
    &kTzA13,
    &kTzA14,
    &kTzA15,
    &kTzA16,
    &kTzA17,
    &kTzA18,
    &kTzA19,
};
constexpr const char* kKeypadLockout[] = { "unlock", "lock1" };
constexpr Expose kExp[] = {
    {"keypad_lockout", ExposeType::Enum, Access::StateSet, nullptr, "Enables/disables physical input on the device", kKeypadLockout, 2},
    {"emergency_overcurrent", ExposeType::Binary, Access::State, nullptr, "Overcurrent alarm is triggered", nullptr, 0, ExposeCategory::Diagnostic},
    {"emergency_overheat", ExposeType::Binary, Access::State, nullptr, "Overheat alarm is triggered", nullptr, 0, ExposeCategory::Diagnostic},
    {"emergency_no_load", ExposeType::Binary, Access::State, nullptr, "No load alarm is triggered", nullptr, 0, ExposeCategory::Diagnostic},
    {"sensor_error_remote_disconnected", ExposeType::Binary, Access::State, nullptr, "Remote sensor is disconnected", nullptr, 0, ExposeCategory::Diagnostic},
    {"sensor_error_local_disconnected", ExposeType::Binary, Access::State, nullptr, "Wired sensor is disconnected", nullptr, 0, ExposeCategory::Diagnostic},
    {"sensor_error_short_circuit", ExposeType::Binary, Access::State, nullptr, "Wired sensor short circuit", nullptr, 0, ExposeCategory::Diagnostic},
    {"status_heat_inefficient", ExposeType::Binary, Access::State, nullptr, "Heating is inefficient", nullptr, 0, ExposeCategory::Diagnostic},
    {"status_antifrost", ExposeType::Binary, Access::State, nullptr, "Antifrost mode is active", nullptr, 0, ExposeCategory::Diagnostic},
    {"status_invalid_time", ExposeType::Binary, Access::State, nullptr, "Time is invalid", nullptr, 0, ExposeCategory::Diagnostic},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 1, 50, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature value used by thermostat", nullptr, 0, ExposeCategory::State},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State},
    {"control_sequence_of_operation", ExposeType::Enum, Access::StateSet, nullptr, "Operating environment of the thermostat", kV_control_sequence_of_operation, sizeof(kV_control_sequence_of_operation) / sizeof(kV_control_sequence_of_operation[0]), ExposeCategory::State},
    {"running_mode", ExposeType::Enum, Access::State, nullptr, "The current running mode", kV_running_mode, sizeof(kV_running_mode) / sizeof(kV_running_mode[0]), ExposeCategory::State},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Controls how programming affects the thermostat. Possible values: setpoint (only use specified setpoint), schedule (follow programmed setpoint schedule)", kV_programming_operation_mode, sizeof(kV_programming_operation_mode) / sizeof(kV_programming_operation_mode[0]), ExposeCategory::State},
    {"abs_min_heat_setpoint_limit", ExposeType::Numeric, Access::State, "°C", "Absolute min temperature allowed on the device", nullptr, 0, ExposeCategory::State},
    {"abs_max_heat_setpoint_limit", ExposeType::Numeric, Access::State, "°C", "Absolute max temperature allowed on the device", nullptr, 0, ExposeCategory::State},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 1, 35, 0},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 50, 0},
    {"min_local_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", "Min Local Temperature Threshold", nullptr, 0, ExposeCategory::State, 1, 35, 0},
    {"max_local_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", "Max Local Temperature Threshold", nullptr, 0, ExposeCategory::State, 5, 50, 0},
    {"heating_hysteresis", ExposeType::Numeric, Access::StateSet, "°C", "Heating hysteresis", nullptr, 0, ExposeCategory::State, 1, 10, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", "Temperature of the device", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Temperature from wired NTC sensor", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"upper_current_threshold", ExposeType::Numeric, Access::StateSet, "mA", "Upper current threshold", nullptr, 0, ExposeCategory::State, 100, 16000, 100},
    {"temperature_threshold", ExposeType::Numeric, Access::StateSet, "°C", "Overtemperature threshold (use with caution)", nullptr, 0, ExposeCategory::State, 10, 85, 1},
    {"sensor_type", ExposeType::Enum, Access::StateSet, nullptr, "Resistance of NTC sensor, default is 10 kOhm", kV_sensor_type, sizeof(kV_sensor_type) / sizeof(kV_sensor_type[0]), ExposeCategory::State},
    {"sensor_mode", ExposeType::Enum, Access::StateSet, nullptr, "Sensor mode selects active temperature sensor: local (wired), remote (wireless), or combined logic which uses both sensors", kV_sensor_mode, sizeof(kV_sensor_mode) / sizeof(kV_sensor_mode[0]), ExposeCategory::State},
    {"remote_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Remote Temperature", nullptr, 0, ExposeCategory::State},
    {"remote_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Remote Temperature Calibration", nullptr, 0, ExposeCategory::State},
    {"remote_sensor_timeout", ExposeType::Numeric, Access::StateSet, nullptr, "Timeout of remote temperature sensor (in seconds)", nullptr, 0, ExposeCategory::State, 1, 65535, 0},
    {"output_mode", ExposeType::Enum, Access::StateSet, nullptr, "Output mode: normal or inverted logic of relay", kV_output_mode, sizeof(kV_output_mode) / sizeof(kV_output_mode[0]), ExposeCategory::State},
    {"brightness_operations_mode", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness (active mode)", nullptr, 0, ExposeCategory::State, 0, 1000, 0},
    {"brightness_steady_mode", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness (steady mode)", nullptr, 0, ExposeCategory::State, 0, 1000, 0},
    {"serial_number", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"resets_count", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Number of resets", nullptr, 0, ExposeCategory::Diagnostic},
    {"uptime", ExposeType::Numeric, Access::State, "s", "(telemetry) Device uptime, in seconds", nullptr, 0, ExposeCategory::Diagnostic},
    {"button_clicks_count_1", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total clicks count of button 1", nullptr, 0, ExposeCategory::Diagnostic},
    {"button_clicks_count_2", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total clicks count of button 2", nullptr, 0, ExposeCategory::Diagnostic},
    {"button_clicks_count_3", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total clicks count of button 3", nullptr, 0, ExposeCategory::Diagnostic},
    {"relay_switches_count_1", ExposeType::Numeric, Access::State, nullptr, "(telemetry) Total toggle count of relay 1", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBind[] = { {1, 0x0002}, {1, 0x0402}, {1, 0x0201}, {1, 0x0204}, {1, 0xFCCF}, {1, 0x0B05} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x0D, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x01, 0x40, 0x02, 0x40, 0x03, 0x40, 0x01, 0x30, 0x13, 0x30, 0x14, 0x30, 0x01, 0x50 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead4[] = { 0x12, 0x00, 0x00, 0x00, 0x10, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x1B, 0x00, 0x1C, 0x00, 0x1E, 0x00, 0x20, 0x00, 0x21, 0x00, 0x22, 0x00, 0x25, 0x00, 0x29, 0x00 };
constexpr std::uint8_t kRead5[] = { 0x01, 0x40, 0x02, 0x40, 0x19, 0x40, 0xF0, 0x40, 0xF1, 0x40, 0x02, 0x41, 0x03, 0x41, 0x03, 0x42 };
constexpr std::uint8_t kRead6[] = { 0x01, 0x00 };
constexpr std::uint8_t kRead7[] = { 0x01, 0x20, 0x02, 0x20 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0000, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0xFCCF, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x152F},
    {ConfigStepOp::Read, 1, 0x0002, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0402, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead5, sizeof(kRead5), 0, 0x152F},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead6, sizeof(kRead6), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead7, sizeof(kRead7), 0, 0x152F},
};
constexpr const char* kModels[] = { "SBDV-00205" };

}  // namespace

extern const PreparedDefinition kDef_SBDV_00205{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SBDV-00205", .vendor="Sber",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sber
