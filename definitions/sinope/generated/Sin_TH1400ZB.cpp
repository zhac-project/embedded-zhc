// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sinope TH1400ZB — uses shared sinope converters.
// Zigbee low volt thermostat
// W6-T6a2: written from the z2m v26.139.0 run on this model (w6t5b/run.js): fzLocal.thermostat, fzLocal.sinope,
// fz.hvac_user_interface, fz.ignore_temperature_report; tz.thermostat_* and the sinope.ts tzLocal writers its
// toZigbee lists; exposes and configure = z2m (the m.electricityMeter part as W6-T3b ported it).
// Not ported: tzLocal.thermostat_time (no expose); the 0.5 expose steps (int bounds).
// z2m-source: sinope.ts #TH1400ZB.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/sinope/_shared.hpp"

namespace zhc::devices::sinope {
namespace {

constexpr const char* kV_system_mode[] = { "off", "heat" };
constexpr const char* kV_running_state[] = { "idle", "heat" };
constexpr const char* kV_thermostat_occupancy[] = { "unoccupied", "occupied" };
constexpr const char* kV_second_display_mode[] = { "auto", "setpoint", "outdoor temp" };
constexpr const char* kV_temperature_display_mode[] = { "celsius", "fahrenheit" };
constexpr const char* kV_time_format[] = { "24h", "12h" };
constexpr const char* kV_backlight_auto_dim[] = { "on_demand", "sensing" };
constexpr const char* kV_keypad_lockout[] = { "unlock", "lock1" };
constexpr const char* kV_floor_control_mode[] = { "ambiant", "floor" };
constexpr const char* kV_floor_temperature_sensor[] = { "10k", "12k" };
constexpr const char* kV_main_cycle_output[] = { "15_sec", "5_min", "10_min", "15_min", "20_min", "30_min" };
constexpr const char* kV_aux_cycle_output[] = { "off", "15_sec", "5_min", "10_min", "15_min", "20_min", "30_min" };
const FzConverter* const kFz[] = {
    &::zhc::sinope::kFzSinopeThermostat,
    &::zhc::sinope::kFzSinopeManu,
    &::zhc::generic::kFzHvacUserInterface,
    &::zhc::sinope::kFzSinopeIgnoreTemperature,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
    &::zhc::sinope::kFzSinopeFloorRoomRefresh,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatUnoccupiedHeatingSetpoint,
    &::zhc::generic::kTzTemperatureDisplayMode,
    &::zhc::generic::kTzKeypadLockout,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::sinope::kTzSinopeBacklightAutoDim,
    &::zhc::sinope::kTzSinopeTimeFormat,
    &::zhc::sinope::kTzSinopeEnableOutdoorTemperature,
    &::zhc::sinope::kTzSinopeSecondDisplayMode,
    &::zhc::sinope::kTzSinopeOutdoorTemperature,
    &::zhc::sinope::kTzSinopeOutdoorTempTimeout,
    &::zhc::sinope::kTzSinopeOccupancy,
    &::zhc::sinope::kTzSinopeFloorControlMode,
    &::zhc::sinope::kTzSinopeAmbiantMaxHeatSetpoint,
    &::zhc::sinope::kTzSinopeFloorMinHeatSetpoint,
    &::zhc::sinope::kTzSinopeFloorMaxHeatSetpoint,
    &::zhc::sinope::kTzSinopeFloorTemperatureSensor,
    &::zhc::generic::kTzMinHeatSetpointLimit,
    &::zhc::generic::kTzMaxHeatSetpointLimit,
    &::zhc::sinope::kTzSinopeConnectedLoad,
    &::zhc::sinope::kTzSinopeAuxConnectedLoad,
    &::zhc::sinope::kTzSinopeMainCycleOutput,
    &::zhc::sinope::kTzSinopeAuxCycleOutput,
    &::zhc::sinope::kTzSinopePumpProtection,
};
constexpr Expose kExp[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 36, 0},
    {"unoccupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 36, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"pi_heating_demand", ExposeType::Numeric, Access::State, "%", "Position of the valve (= demanded heat) where 0% is fully closed and 100% is fully open", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 36, 0},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 36, 0},
    {"thermostat_occupancy", ExposeType::Enum, Access::StateSet, nullptr, "Occupancy state of the thermostat", kV_thermostat_occupancy, sizeof(kV_thermostat_occupancy) / sizeof(kV_thermostat_occupancy[0]), ExposeCategory::State},
    {"second_display_mode", ExposeType::Enum, Access::StateSet, nullptr, "Displays the outdoor temperature and then returns to the set point in \"auto\" mode, or clears in \"outdoor temp\" mode when expired.", kV_second_display_mode, sizeof(kV_second_display_mode) / sizeof(kV_second_display_mode[0]), ExposeCategory::State},
    {"thermostat_outdoor_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Outdoor temperature for the secondary display", nullptr, 0, ExposeCategory::State},
    {"outdoor_temperature_timeout", ExposeType::Numeric, Access::StateSet, "s", "Time in seconds after which the outdoor temperature is considered to have expired", nullptr, 0, ExposeCategory::State, 30, 64800, 0},
    {"enable_outdoor_temperature", ExposeType::Binary, Access::StateSet, nullptr, "DEPRECATED: Use second_display_mode or control via outdoor_temperature_timeout", nullptr, 0, ExposeCategory::State},
    {"temperature_display_mode", ExposeType::Enum, Access::StateSet, nullptr, "The temperature format displayed on the thermostat screen", kV_temperature_display_mode, sizeof(kV_temperature_display_mode) / sizeof(kV_temperature_display_mode[0]), ExposeCategory::State},
    {"time_format", ExposeType::Enum, Access::StateSet, nullptr, "The time format featured on the thermostat display", kV_time_format, sizeof(kV_time_format) / sizeof(kV_time_format[0]), ExposeCategory::State},
    {"backlight_auto_dim", ExposeType::Enum, Access::StateSet, nullptr, "The display backlight behavior", kV_backlight_auto_dim, sizeof(kV_backlight_auto_dim) / sizeof(kV_backlight_auto_dim[0]), ExposeCategory::State},
    {"keypad_lockout", ExposeType::Enum, Access::StateSet, nullptr, "Enables or disables the device’s buttons", kV_keypad_lockout, sizeof(kV_keypad_lockout) / sizeof(kV_keypad_lockout[0]), ExposeCategory::State},
    {"connected_load", ExposeType::Numeric, Access::StateSet, "W", "The power in watts of the electrical load connected to the device", nullptr, 0, ExposeCategory::State, 1, 20000, 0},
    {"floor_control_mode", ExposeType::Enum, Access::StateSet, nullptr, "Control mode using floor or ambient temperature", kV_floor_control_mode, sizeof(kV_floor_control_mode) / sizeof(kV_floor_control_mode[0]), ExposeCategory::State},
    {"floor_max_heat_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "The maximum floor temperature limit of the floor when in ambient control mode", nullptr, 0, ExposeCategory::State, 7, 36, 0},
    {"floor_min_heat_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "The minimum floor temperature limit of the floor when in ambient control mode", nullptr, 0, ExposeCategory::State, 5, 34, 0},
    {"ambiant_max_heat_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "The maximum ambient temperature limit when in floor control mode", nullptr, 0, ExposeCategory::State, 5, 36, 0},
    {"floor_temperature_sensor", ExposeType::Enum, Access::StateSet, nullptr, "The floor sensor", kV_floor_temperature_sensor, sizeof(kV_floor_temperature_sensor) / sizeof(kV_floor_temperature_sensor[0]), ExposeCategory::State},
    {"main_cycle_output", ExposeType::Enum, Access::StateSet, nullptr, "The length of the control cycle according to the type of load connected to the thermostats", kV_main_cycle_output, sizeof(kV_main_cycle_output) / sizeof(kV_main_cycle_output[0]), ExposeCategory::State},
    {"aux_cycle_output", ExposeType::Enum, Access::StateSet, nullptr, "The length of the control cycle according to the type of auxiliary load connected to the thermostats", kV_aux_cycle_output, sizeof(kV_aux_cycle_output) / sizeof(kV_aux_cycle_output[0]), ExposeCategory::State},
    {"pump_protection", ExposeType::Binary, Access::StateSet, nullptr, "This function prevents the seizure of the pump", nullptr, 0, ExposeCategory::State},
    {"aux_connected_load", ExposeType::Numeric, Access::StateSet, "W", "The power in watts of the heater connected to the auxiliary output of the thermostat", nullptr, 0, ExposeCategory::State, 0, 20000, 0},
    {"floor_temperature", ExposeType::Numeric, Access::State, "°C", "Floor temperature (read-only, poll on demand)", nullptr, 0, ExposeCategory::State},
    {"room_temperature", ExposeType::Numeric, Access::State, "°C", "Room temperature (read-only, poll on demand)", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0000}, {1, 0x0003}, {1, 0x0004}, {1, 0x0201}, {1, 0x0204}, {1, 0x0402}, {1, 0xFF01} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0008, 0x20, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 1, 65535, 100, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x12, 0x00, 0x00, 0x00, 0x1C, 0x00, 0x08, 0x00, 0x16, 0x00, 0x15, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x02, 0x04, 0x01, 0x04, 0x04, 0x04 };
constexpr std::uint8_t kRead2[] = { 0x01, 0x00, 0x00, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x14, 0x01, 0x19, 0x01, 0x18, 0x01, 0x05, 0x01, 0x09, 0x01, 0x0A, 0x01, 0x08, 0x01, 0x11, 0x00, 0x0B, 0x01, 0x28, 0x01 };
constexpr std::uint8_t kRead4[] = { 0x07, 0x01, 0x0D, 0x01 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x119C},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0xFF01, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x119C},
    {ConfigStepOp::Read, 1, 0xFF01, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x119C},
};
constexpr const char* kModels[] = { "TH1400ZB" };

}  // namespace

extern const PreparedDefinition kDef_TH1400ZB{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TH1400ZB", .vendor="Sinope",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sinope
