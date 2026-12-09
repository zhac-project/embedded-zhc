// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Bosch BTH-RM — Room thermostat II (battery).
// W6-T6a: written from z2m v26.139.0 run on this model (w6t5b/run.js): m.thermostat (fz.thermostat) +
// boschThermostatExtend.* (custom hvacThermostat / hvacUserInterfaceCfg attributes, code 0x1209, shared in
// bosch/_shared). configure = z2m's (binds, reporting, reads).
// Binary exposes publish true / false (ON / LOCK = true). Not ported: the 0.5 / 0.1 / 0.2 expose steps (int bounds),
// valveAdaptation's automatic calibrateValve on a status report while automatic_valve_adapt is set
// (a send from the decoder).
// z2m-source: bosch.ts #BTH-RM.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/bosch/_shared.hpp"

namespace zhc::devices::bosch {
namespace {

// rmBattery: batteryVoltage → voltage + battery on 4400..6400 mV (m.battery voltageToPercentage).
constexpr ::zhc::generic::BatteryVoltageRange kRange{4400, 6400};
constexpr FzConverter kFzBatteryVoltage = ::zhc::generic::battery_voltage_pct_fz(&kRange);
constexpr const char* kV_operating_mode[] = { "schedule", "manual", "pause" };
constexpr const char* kV_system_mode[] = { "off", "heat", "cool" };
constexpr const char* kV_running_state[] = { "idle", "heat", "cool" };
constexpr const char* kV_control_sequence_of_operation[] = { "cooling_only", "heating_only" };
constexpr const char* kV_setpoint_change_source[] = { "manual", "schedule", "externally" };
constexpr const char* kV_cable_sensor_mode[] = { "not_used", "cable_sensor_without_regulation", "cable_sensor_with_regulation" };
constexpr const char* kV_activity_led[] = { "off", "auto", "on" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::generic::kFzBattery,
    &kFzBatteryVoltage,
    &::zhc::generic::kFzHumidity,
    &kFzBoschThermostat,
    &kFzBoschErrorState,
    &kFzBoschUiAttrs,
    &kFzBoschUi,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatOccupiedCoolingSetpoint,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibrationPm5,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &kTzBoschOperatingMode,
    &kTzBoschCableSensorMode,
    &kTzBoschWindowDetection,
    &kTzBoschBoostHeating,
    &kTzBoschChildLock,
    &kTzBoschDisplayBrightness,
    &kTzBoschDisplaySwitchOnDuration,
    &kTzBoschActivityLed,
};
constexpr Expose kExp[] = {
    {"operating_mode", ExposeType::Enum, Access::StateSet, nullptr, "Bosch-specific operating mode", kV_operating_mode, sizeof(kV_operating_mode) / sizeof(kV_operating_mode[0]), ExposeCategory::Config},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -5, 5, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"occupied_cooling_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"control_sequence_of_operation", ExposeType::Enum, Access::State, nullptr, "Operating environment of the thermostat", kV_control_sequence_of_operation, sizeof(kV_control_sequence_of_operation) / sizeof(kV_control_sequence_of_operation[0]), ExposeCategory::State},
    {"setpoint_change_source", ExposeType::Enum, Access::State, nullptr, "Source of the current setpoint temperature", kV_setpoint_change_source, sizeof(kV_setpoint_change_source) / sizeof(kV_setpoint_change_source[0]), ExposeCategory::Diagnostic},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"cable_sensor_mode", ExposeType::Enum, Access::StateSet, nullptr, "Select a configuration for the sensor connection. If you select \"with_regulation\", the measured temperature on the cable sensor is used by the heating/cooling algorithm instead of the local temperature.", kV_cable_sensor_mode, sizeof(kV_cable_sensor_mode) / sizeof(kV_cable_sensor_mode[0]), ExposeCategory::Config},
    {"cable_sensor_temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value on the cable sensor (if enabled)", nullptr, 0, ExposeCategory::State},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Activates the window open mode, where the thermostat disables any heating/cooling to prevent unnecessary energy consumption. Please keep in mind that the device itself does not detect any open windows!", nullptr, 0, ExposeCategory::State},
    {"boost_heating", ExposeType::Binary, Access::StateSet, nullptr, "Activate boost heating (opens TRV for 5 minutes)", nullptr, 0, ExposeCategory::State},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the thermostat", nullptr, 0, ExposeCategory::State},
    {"display_brightness", ExposeType::Numeric, Access::StateSet, "%", "Sets brightness of the display", nullptr, 0, ExposeCategory::Config, 0, 100, 10},
    {"display_switch_on_duration", ExposeType::Numeric, Access::StateSet, "s", "Sets the time before the display is automatically switched off", nullptr, 0, ExposeCategory::Config, 5, 30, 0},
    {"activity_led", ExposeType::Enum, Access::StateSet, nullptr, "Determines the state of the little dot on the display next to the heating/cooling symbol", kV_activity_led, sizeof(kV_activity_led) / sizeof(kV_activity_led[0]), ExposeCategory::Config},
    {"error_state", ExposeType::String, Access::State, nullptr, "Indicates whether the device encounters any errors or not", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBind[] = { {1, 0x0201}, {1, 0x0405}, {1, 0x0204}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x4007, 0x30, 0, 65000, 0, 0x1209},
    {1, 0x0201, 0x0000, 0x29, 60, 3600, 10, 0x0000},
    {1, 0x0201, 0x0012, 0x29, 10, 65000, 50, 0x0000},
    {1, 0x0201, 0x0011, 0x29, 10, 65000, 50, 0x0000},
    {1, 0x0201, 0x001C, 0x30, 0, 65000, 0, 0x0000},
    {1, 0x0201, 0x0029, 0x19, 0, 65000, 0, 0x0000},
    {1, 0x0201, 0x001B, 0x30, 0, 65000, 0, 0x0000},
    {1, 0x0201, 0x0030, 0x30, 0, 65000, 0, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 60, 3600, 100, 0x0000},
    {1, 0x0201, 0x4052, 0x29, 30, 65000, 20, 0x1209},
    {1, 0x0204, 0x0001, 0x30, 0, 65000, 0, 0x0000},
    {1, 0x0201, 0x5000, 0x18, 0, 65000, 0, 0x1209},
    {1, 0x0001, 0x003E, 0x1B, 0, 65000, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x07, 0x40 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x10, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x12, 0x00 };
constexpr std::uint8_t kRead4[] = { 0x11, 0x00 };
constexpr std::uint8_t kRead5[] = { 0x1C, 0x00 };
constexpr std::uint8_t kRead6[] = { 0x29, 0x00 };
constexpr std::uint8_t kRead7[] = { 0x1B, 0x00 };
constexpr std::uint8_t kRead8[] = { 0x30, 0x00 };
constexpr std::uint8_t kRead9[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead10[] = { 0x62, 0x40 };
constexpr std::uint8_t kRead11[] = { 0x52, 0x40 };
constexpr std::uint8_t kRead12[] = { 0x42, 0x40 };
constexpr std::uint8_t kRead13[] = { 0x43, 0x40 };
constexpr std::uint8_t kRead14[] = { 0x01, 0x00 };
constexpr std::uint8_t kRead15[] = { 0x3B, 0x40 };
constexpr std::uint8_t kRead16[] = { 0x3A, 0x40 };
constexpr std::uint8_t kRead17[] = { 0x33, 0x40 };
constexpr std::uint8_t kRead18[] = { 0x00, 0x50 };
constexpr std::uint8_t kRead19[] = { 0x20, 0x00 };
constexpr std::uint8_t kRead20[] = { 0x3E, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead5, sizeof(kRead5), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead6, sizeof(kRead6), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead7, sizeof(kRead7), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead8, sizeof(kRead8), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0405, 0x00, 0, kRead9, sizeof(kRead9), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead10, sizeof(kRead10), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead11, sizeof(kRead11), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead12, sizeof(kRead12), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead13, sizeof(kRead13), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead14, sizeof(kRead14), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead15, sizeof(kRead15), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead16, sizeof(kRead16), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead17, sizeof(kRead17), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead18, sizeof(kRead18), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead19, sizeof(kRead19), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead20, sizeof(kRead20), 0, 0x0000},
};
constexpr const char* kModels[] = { "RBSH-RTH0-BAT-ZB-EU" };

}  // namespace

extern const PreparedDefinition kDef_BTH_RM{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="BTH-RM", .vendor="Bosch",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::bosch
