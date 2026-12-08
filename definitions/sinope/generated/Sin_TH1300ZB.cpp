// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sinope TH1300ZB — uses shared sinope converters.
// Zigbee smart floor heating thermostat
// W6-T6a2: written from the z2m v26.139.0 run on this model (w6t5b/run.js): fzLocal.thermostat, fzLocal.sinope,
// fz.hvac_user_interface, fz.ignore_temperature_report; tz.thermostat_* and the sinope.ts tzLocal writers its
// toZigbee lists; exposes and configure = z2m (the m.electricityMeter part as W6-T3b ported it).
// Not ported: tzLocal.thermostat_time (no expose); the 0.5 expose steps (int bounds).
// z2m-source: sinope.ts #TH1300ZB.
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
};
constexpr Expose kExp[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 36, 0},
    {"unoccupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 36, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the thermostat", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"pi_heating_demand", ExposeType::Numeric, Access::State, "%", "Position of the valve (= demanded heat) where 0% is fully closed and 100% is fully open", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"thermostat_occupancy", ExposeType::Enum, Access::StateSet, nullptr, "Occupancy state of the thermostat", kV_thermostat_occupancy, sizeof(kV_thermostat_occupancy) / sizeof(kV_thermostat_occupancy[0]), ExposeCategory::State},
    {"second_display_mode", ExposeType::Enum, Access::StateSet, nullptr, "Displays the outdoor temperature and then returns to the set point in \"auto\" mode, or clears in \"outdoor temp\" mode when expired.", kV_second_display_mode, sizeof(kV_second_display_mode) / sizeof(kV_second_display_mode[0]), ExposeCategory::State},
    {"thermostat_outdoor_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Outdoor temperature for the secondary display", nullptr, 0, ExposeCategory::State},
    {"outdoor_temperature_timeout", ExposeType::Numeric, Access::StateSet, "s", "Time in seconds after which the outdoor temperature is considered to have expired", nullptr, 0, ExposeCategory::State, 30, 64800, 0},
    {"enable_outdoor_temperature", ExposeType::Binary, Access::StateSet, nullptr, "DEPRECATED: Use second_display_mode or control via outdoor_temperature_timeout", nullptr, 0, ExposeCategory::State},
    {"temperature_display_mode", ExposeType::Enum, Access::StateSet, nullptr, "The temperature format displayed on the thermostat screen", kV_temperature_display_mode, sizeof(kV_temperature_display_mode) / sizeof(kV_temperature_display_mode[0]), ExposeCategory::State},
    {"time_format", ExposeType::Enum, Access::StateSet, nullptr, "The time format featured on the thermostat display", kV_time_format, sizeof(kV_time_format) / sizeof(kV_time_format[0]), ExposeCategory::State},
    {"backlight_auto_dim", ExposeType::Enum, Access::StateSet, nullptr, "Control backlight dimming behavior", kV_backlight_auto_dim, sizeof(kV_backlight_auto_dim) / sizeof(kV_backlight_auto_dim[0]), ExposeCategory::State},
    {"keypad_lockout", ExposeType::Enum, Access::StateSet, nullptr, "Enables or disables the device’s buttons", kV_keypad_lockout, sizeof(kV_keypad_lockout) / sizeof(kV_keypad_lockout[0]), ExposeCategory::State},
    {"floor_temperature", ExposeType::Numeric, Access::State, "°C", "Floor temperature (read-only, poll on demand)", nullptr, 0, ExposeCategory::State},
    {"room_temperature", ExposeType::Numeric, Access::State, "°C", "Room temperature (read-only, poll on demand)", nullptr, 0, ExposeCategory::State},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0000}, {1, 0x0003}, {1, 0x0004}, {1, 0x0201}, {1, 0x0204}, {1, 0x0402}, {1, 0xFF01}, ZHC_METER_BIND };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0008, 0x20, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0204, 0x0001, 0x30, 10, 3600, 0, 0x0000},
    {1, 0xFF01, 0x0115, 0x30, 1, 3600, 1, 0x119C},
    {1, 0xFF01, 0x010C, 0x30, 1, 3600, 1, 0x119C},
    {1, 0x0402, 0x0000, 0x29, 1, 65535, 100, 0x0000},
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr std::uint8_t kRead0[] = { 0x07, 0x01, 0x0D, 0x01 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0xFF01, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x119C},
    ZHC_METER_READS_DEFAULT,
};
constexpr const char* kModels[] = { "TH1300ZB", "TH1320ZB-04" };

}  // namespace

extern const PreparedDefinition kDef_TH1300ZB{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TH1300ZB", .vendor="Sinope",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=2,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sinope
