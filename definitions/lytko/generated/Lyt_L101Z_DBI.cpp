// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Lytko L101Z-DBI — Dual channel Zigbee thermostat.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js): exposes with their endpoints, converters
// lytko.ts fz.thermostat + fzLocal.thermostat(_ui) / tz.thermostat_* + tzLocal (attributes 0x7700 / 0x7701 read
// and written with code 0x7777, decoded whatever the frame carries: z2m has no custom cluster here),
// configure = z2m's configure (binds, reporting, reads; endpoint 0 = every endpoint with the cluster).
// z2m fz.thermostat also publishes min_setpoint_dead_band (unexposed, /100): not ported.
// z2m-source: lytko.ts #L101Z-DBI.
#include "definitions/lytko/_shared.hpp"

namespace zhc::devices::lytko {
namespace {

constexpr const char* kV_system_mode[] = { "off", "heat" };
constexpr const char* kV_running_mode[] = { "off", "heat" };
constexpr const char* kV_sensor_type[] = { "3.3", "5", "6.8", "10", "12", "14.8", "15", "20", "33", "47" };
constexpr const char* kV_keypad_lockout[] = { "unlock", "lock1" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzThermostatZ2m,
    &kFzLytkoThermostat,
    &kFzLytkoThermostatUi,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzKeypadLockout,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibration,
    &kTzLytkoMinSetpointDeadband,
    &kTzLytkoSensorType,
    &kTzLytkoTargetTempFirst,
    &kTzLytkoBrightness,
    &kTzLytkoBrightnessStandby,
};
constexpr Expose kExp[] = {
    {"temperature_l2", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity_l2", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"local_temperature_l3", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"occupied_heating_setpoint_l3", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 15, 35, 0},
    {"system_mode_l3", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"running_mode_l3", ExposeType::Enum, Access::State, nullptr, "The current running mode", kV_running_mode, sizeof(kV_running_mode) / sizeof(kV_running_mode[0]), ExposeCategory::State},
    {"local_temperature_calibration_l3", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -3, 3, 0},
    {"min_setpoint_deadband_l3", ExposeType::Numeric, Access::StateSet, "°C", "Hysteresis setting", nullptr, 0, ExposeCategory::State, 0, 3, 0},
    {"sensor_type_l3", ExposeType::Enum, Access::StateSet, nullptr, "Type of sensor. Sensor resistance value (kOhm)", kV_sensor_type, sizeof(kV_sensor_type) / sizeof(kV_sensor_type[0]), ExposeCategory::State},
    {"target_temp_first_l3", ExposeType::Binary, Access::StateSet, nullptr, "Display current temperature or target temperature", nullptr, 0, ExposeCategory::State},
    {"local_temperature_l4", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"occupied_heating_setpoint_l4", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 15, 35, 0},
    {"system_mode_l4", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"running_mode_l4", ExposeType::Enum, Access::State, nullptr, "The current running mode", kV_running_mode, sizeof(kV_running_mode) / sizeof(kV_running_mode[0]), ExposeCategory::State},
    {"local_temperature_calibration_l4", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -3, 3, 0},
    {"min_setpoint_deadband_l4", ExposeType::Numeric, Access::StateSet, "°C", "Hysteresis setting", nullptr, 0, ExposeCategory::State, 0, 3, 0},
    {"sensor_type_l4", ExposeType::Enum, Access::StateSet, nullptr, "Type of sensor. Sensor resistance value (kOhm)", kV_sensor_type, sizeof(kV_sensor_type) / sizeof(kV_sensor_type[0]), ExposeCategory::State},
    {"target_temp_first_l4", ExposeType::Binary, Access::StateSet, nullptr, "Display current temperature or target temperature", nullptr, 0, ExposeCategory::State},
    {"keypad_lockout_l1", ExposeType::Enum, Access::StateSet, nullptr, "Enables/disables physical input on the device", kV_keypad_lockout, sizeof(kV_keypad_lockout) / sizeof(kV_keypad_lockout[0]), ExposeCategory::State},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, "%", "Display brightness", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"brightness_standby_l1", ExposeType::Numeric, Access::StateSet, "%", "Display brightness in standby mode", nullptr, 0, ExposeCategory::State, 0, 100, 1},
};
constexpr BindingSpec kBind[] = { {2, 0x0402}, {2, 0x0405}, {3, 0x0201} };
constexpr ReportingSpec kRep[] = {
    {3, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {3, 0x0201, 0x0000, 0x29, 60, 120, 50, 0x0000},
    {3, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {3, 0x0201, 0x0012, 0x29, 1, 120, 50, 0x0000},
    {3, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {3, 0x0201, 0x001C, 0x30, 1, 120, 1, 0x0000},
    {3, 0x0201, 0x001E, 0x30, 10, 3600, 0, 0x0000},
    {3, 0x0201, 0x001E, 0x30, 1, 120, 1, 0x0000},
    {4, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {4, 0x0201, 0x0000, 0x29, 60, 120, 50, 0x0000},
    {4, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {4, 0x0201, 0x0012, 0x29, 1, 120, 50, 0x0000},
    {4, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {4, 0x0201, 0x001C, 0x30, 1, 120, 1, 0x0000},
    {4, 0x0201, 0x001E, 0x30, 10, 3600, 0, 0x0000},
    {4, 0x0201, 0x001E, 0x30, 1, 120, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00, 0x12, 0x00, 0x1C, 0x00, 0x1E, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x77, 0x01, 0x77 };
constexpr std::uint8_t kRead4[] = { 0x00, 0x00, 0x12, 0x00, 0x1C, 0x00, 0x1E, 0x00 };
constexpr std::uint8_t kRead5[] = { 0x00, 0x77, 0x01, 0x77 };
constexpr std::uint8_t kRead6[] = { 0x01, 0x00 };
constexpr std::uint8_t kRead7[] = { 0x00, 0x77, 0x01, 0x77 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 2, 0x0405, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 2, 0x0402, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 3, 0x0201, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 3, 0x0201, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x7777},
    {ConfigStepOp::Read, 4, 0x0201, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
    {ConfigStepOp::Read, 4, 0x0201, 0x00, 0, kRead5, sizeof(kRead5), 0, 0x7777},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead6, sizeof(kRead6), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead7, sizeof(kRead7), 0, 0x7777},
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4} };
constexpr const char* kModels[] = { "L101Z-DBI" };

}  // namespace

extern const PreparedDefinition kDef_L101Z_DBI{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="L101Z-DBI", .vendor="Lytko",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

}  // namespace zhc::devices::lytko
