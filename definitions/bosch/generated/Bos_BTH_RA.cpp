// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Bosch BTH-RA — Radiator thermostat II.
// W6-T6a: written from z2m v26.139.0 run on this model (w6t5b/run.js): m.thermostat (fz.thermostat) +
// boschThermostatExtend.* (custom hvacThermostat / hvacUserInterfaceCfg attributes, code 0x1209, shared in
// bosch/_shared). configure = z2m's (binds, reporting, reads).
// Binary exposes publish true / false (ON / LOCK = true). Not ported: the 0.5 / 0.1 / 0.2 expose steps (int bounds),
// valveAdaptation's automatic calibrateValve on a status report while automatic_valve_adapt is set
// (a send from the decoder); weekly_schedule_<day> (raWeeklySchedule: per-day reads with retries) — deferred.
// z2m-source: bosch.ts #BTH-RA.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/bosch/_shared.hpp"

namespace zhc::devices::bosch {
namespace {

constexpr const char* kV_system_mode[] = { "heat" };
constexpr const char* kV_running_state[] = { "idle", "heat" };
constexpr const char* kV_setpoint_change_source[] = { "manual", "schedule", "externally" };
constexpr const char* kV_operating_mode[] = { "schedule", "manual", "pause" };
constexpr const char* kV_display_orientation[] = { "standard_arrangement", "rotated_by_180_degrees" };
constexpr const char* kV_displayed_temperature[] = { "set_temperature", "measured_temperature" };
constexpr const char* kV_valve_adapt_status[] = { "none", "ready_to_calibrate", "calibration_in_progress", "error", "success" };
constexpr const char* kV_valve_adapt_process[] = { "adapt" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::generic::kFzBattery,
    &kFzBoschThermostat,
    &kFzBoschErrorState,
    &kFzBoschHeatingDemand,
    &kFzBoschUiAttrs,
    &kFzBoschUi,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibrationPm5,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &kTzBoschHeatingDemand,
    &kTzBoschOperatingMode,
    &kTzBoschWindowDetection,
    &kTzBoschBoostHeating,
    &kTzBoschRemoteTemperature,
    &kTzBoschChildLock,
    &kTzBoschDisplayBrightness,
    &kTzBoschDisplaySwitchOnDuration,
    &kTzBoschDisplayOrientation,
    &kTzBoschDisplayedTemperature,
    &kTzBoschValveAdaptProcess,
};
constexpr Expose kExp[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Temperature used by the heating algorithm. This is the temperature measured on the device (by default) or the remote temperature (if set within the last 30 min).", nullptr, 0, ExposeCategory::State},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -5, 5, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"pi_heating_demand", ExposeType::Numeric, Access::StateSet, "%", "Position of the valve (= demanded heat) where 0% is fully closed and 100% is fully open", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"setpoint_change_source", ExposeType::Enum, Access::State, nullptr, "Source of the current setpoint temperature", kV_setpoint_change_source, sizeof(kV_setpoint_change_source) / sizeof(kV_setpoint_change_source[0]), ExposeCategory::Diagnostic},
    {"operating_mode", ExposeType::Enum, Access::StateSet, nullptr, "Bosch-specific operating mode", kV_operating_mode, sizeof(kV_operating_mode) / sizeof(kV_operating_mode[0]), ExposeCategory::Config},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Activates the window open mode, where the thermostat disables any heating/cooling to prevent unnecessary energy consumption. Please keep in mind that the device itself does not detect any open windows!", nullptr, 0, ExposeCategory::State},
    {"boost_heating", ExposeType::Binary, Access::StateSet, nullptr, "Activate boost heating (opens TRV for 5 minutes)", nullptr, 0, ExposeCategory::State},
    {"remote_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Input for remote temperature sensor. Required at least every 30 minutes to prevent fallback to the internal sensor!", nullptr, 0, ExposeCategory::Config, 0, 35, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the thermostat", nullptr, 0, ExposeCategory::State},
    {"display_brightness", ExposeType::Numeric, Access::StateSet, "%", "Sets brightness of the display", nullptr, 0, ExposeCategory::Config, 0, 100, 10},
    {"display_switch_on_duration", ExposeType::Numeric, Access::StateSet, "s", "Sets the time before the display is automatically switched off", nullptr, 0, ExposeCategory::Config, 5, 30, 0},
    {"display_orientation", ExposeType::Enum, Access::StateSet, nullptr, "You can rotate the display content by 180° here. This is recommended if your thermostat is fitted vertically, for instance.", kV_display_orientation, sizeof(kV_display_orientation) / sizeof(kV_display_orientation[0]), ExposeCategory::Config},
    {"displayed_temperature", ExposeType::Enum, Access::StateSet, nullptr, "Select which temperature should be displayed on your radiator thermostat display", kV_displayed_temperature, sizeof(kV_displayed_temperature) / sizeof(kV_displayed_temperature[0]), ExposeCategory::Config},
    {"valve_adapt_status", ExposeType::Enum, Access::State, nullptr, "Specifies the current status of the valve adaptation", kV_valve_adapt_status, sizeof(kV_valve_adapt_status) / sizeof(kV_valve_adapt_status[0]), ExposeCategory::Diagnostic},
    {"automatic_valve_adapt", ExposeType::Binary, Access::State, nullptr, "Specifies if an automatic valve adaptation is being requested by the thermostat (for example after a successful firmware upgrade). If this is the case, the valve adaptation will be automatically started as soon as the adaptation status is 'ready_to_calibrate' or 'error'.", nullptr, 0, ExposeCategory::Diagnostic},
    {"valve_adapt_process", ExposeType::Enum, Access::Set, nullptr, "Trigger the valve adaptation process. Only possible when the adaptation status is 'ready_to_calibrate' or 'error'.", kV_valve_adapt_process, sizeof(kV_valve_adapt_process) / sizeof(kV_valve_adapt_process[0]), ExposeCategory::Config},
    {"error_state", ExposeType::String, Access::State, nullptr, "Indicates whether the device encounters any errors or not", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBind[] = { {1, 0x0201}, {1, 0x0204}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 60, 3600, 10, 0x0000},
    {1, 0x0201, 0x0012, 0x29, 10, 65000, 50, 0x0000},
    {1, 0x0201, 0x4020, 0x30, 0, 65000, 0, 0x1209},
    {1, 0x0201, 0x0030, 0x30, 0, 65000, 0, 0x0000},
    {1, 0x0201, 0x4007, 0x30, 0, 65000, 0, 0x1209},
    {1, 0x0201, 0x4042, 0x30, 0, 65000, 0, 0x1209},
    {1, 0x0201, 0x4043, 0x30, 0, 65000, 0, 0x1209},
    {1, 0x0204, 0x0001, 0x30, 0, 65000, 0, 0x0000},
    {1, 0x0201, 0x4022, 0x30, 0, 65000, 0, 0x1209},
    {1, 0x0201, 0x5000, 0x18, 0, 65000, 0, 0x1209},
    {1, 0x0001, 0x003E, 0x1B, 0, 65000, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x10, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x12, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x1C, 0x00 };
constexpr std::uint8_t kRead4[] = { 0x29, 0x00 };
constexpr std::uint8_t kRead5[] = { 0x20, 0x40 };
constexpr std::uint8_t kRead6[] = { 0x30, 0x00 };
constexpr std::uint8_t kRead7[] = { 0x07, 0x40 };
constexpr std::uint8_t kRead8[] = { 0x42, 0x40 };
constexpr std::uint8_t kRead9[] = { 0x43, 0x40 };
constexpr std::uint8_t kRead10[] = { 0x40, 0x40 };
constexpr std::uint8_t kRead11[] = { 0x01, 0x00 };
constexpr std::uint8_t kRead12[] = { 0x3B, 0x40 };
constexpr std::uint8_t kRead13[] = { 0x3A, 0x40 };
constexpr std::uint8_t kRead14[] = { 0x0B, 0x40 };
constexpr std::uint8_t kRead15[] = { 0x39, 0x40 };
constexpr std::uint8_t kRead16[] = { 0x22, 0x40 };
constexpr std::uint8_t kRead17[] = { 0x10, 0x50 };
constexpr std::uint8_t kRead18[] = { 0x00, 0x50 };
constexpr std::uint8_t kRead19[] = { 0x21, 0x00 };
constexpr std::uint8_t kRead20[] = { 0x3E, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead5, sizeof(kRead5), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead6, sizeof(kRead6), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead7, sizeof(kRead7), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead8, sizeof(kRead8), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead9, sizeof(kRead9), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead10, sizeof(kRead10), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead11, sizeof(kRead11), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead12, sizeof(kRead12), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead13, sizeof(kRead13), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead14, sizeof(kRead14), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead15, sizeof(kRead15), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead16, sizeof(kRead16), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead17, sizeof(kRead17), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead18, sizeof(kRead18), 0, 0x1209},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead19, sizeof(kRead19), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead20, sizeof(kRead20), 0, 0x0000},
};
constexpr const char* kModels[] = { "RBSH-TRV0-ZB-EU", "RBSH-TRV1-ZB-EU" };

}  // namespace

extern const PreparedDefinition kDef_BTH_RA{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="BTH-RA", .vendor="Bosch",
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
