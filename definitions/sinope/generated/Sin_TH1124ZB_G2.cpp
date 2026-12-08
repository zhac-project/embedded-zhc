// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sinope TH1124ZB-G2 — uses shared sinope converters.
// Zigbee line volt thermostat
// W6-T6a2: written from the z2m v26.139.0 run on this model (w6t5b/run.js): fzLocal.thermostat, fzLocal.sinope,
// fz.hvac_user_interface, fz.ignore_temperature_report; tz.thermostat_* and the sinope.ts tzLocal writers its
// toZigbee lists; exposes and configure = z2m (the m.electricityMeter part as W6-T3b ported it).
// Not ported: tzLocal.thermostat_time (no expose); the 0.5 expose steps (int bounds).
// z2m-source: sinope.ts #TH1124ZB-G2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/sinope/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::sinope {
namespace {

constexpr ::zhc::generic::MeterPin kMeterPinRows[] = { {0x0302, 1, 1000, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins{kMeterPinRows, sizeof(kMeterPinRows) / sizeof(kMeterPinRows[0])};
constexpr FzConverter kFzMeteringPinned = ::zhc::generic::metering_fz(&kMeterPins);
constexpr FzConverter kFzElectricalPinned = ::zhc::generic::electrical_measurement_fz(&kMeterPins);   // cluster "both" (W6-T3b)
// configure (G2): currentTimeToDisplay = local time in seconds since 2000-01-01 (z2m: Date.now() less the zone offset
// less 946684800) written with the Sinope code; nothing while the hub clock is unset. Then secondScreenBehavior 0.
bool cfg_time(std::uint16_t, std::uint8_t, RuntimeContext& ctx) {
    ::zhc::TimeAttrs t{};
    if (!ctx.wall_clock || !ctx.wall_clock(t)) return true;
    if (!ctx.configure_cmd) return false;
    const std::uint8_t p[] = {0x20, 0x00, 0x23, static_cast<std::uint8_t>(t.local_time), static_cast<std::uint8_t>(t.local_time >> 8),
                              static_cast<std::uint8_t>(t.local_time >> 16), static_cast<std::uint8_t>(t.local_time >> 24)};
    return ctx.configure_cmd(ctx.device_index, 1, 0xFF01, 0x02, p, sizeof p,
                             ::zhc::kStepFlagProfileWide | ::zhc::kStepFlagDisableDefaultResponse, 0x119C, 0);
}
constexpr ::zhc::ConfigCallbackFn kCallbacks[] = { cfg_time };
constexpr std::uint8_t kZero[] = { 0x00 };
constexpr const char* kV_system_mode[] = { "off", "heat" };
constexpr const char* kV_running_state[] = { "idle", "heat" };
constexpr const char* kV_thermostat_occupancy[] = { "unoccupied", "occupied" };
constexpr const char* kV_second_display_mode[] = { "auto", "setpoint", "outdoor temp" };
constexpr const char* kV_temperature_display_mode[] = { "celsius", "fahrenheit" };
constexpr const char* kV_time_format[] = { "24h", "12h" };
constexpr const char* kV_backlight_auto_dim[] = { "on_demand", "sensing", "off" };
constexpr const char* kV_keypad_lockout[] = { "unlock", "lock1" };
constexpr const char* kV_main_cycle_output[] = { "15_sec", "15_min" };
const FzConverter* const kFz[] = {
    &::zhc::sinope::kFzSinopeThermostatAltBacklight,
    &::zhc::sinope::kFzSinopeManu,
    &::zhc::generic::kFzHvacUserInterface,
    &::zhc::sinope::kFzSinopeIgnoreTemperature,
    &kFzElectricalPinned,
    &kFzMeteringPinned,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatUnoccupiedHeatingSetpoint,
    &::zhc::generic::kTzTemperatureDisplayMode,
    &::zhc::generic::kTzKeypadLockout,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::sinope::kTzSinopeBacklightAutoDimAlt,
    &::zhc::sinope::kTzSinopeTimeFormat,
    &::zhc::sinope::kTzSinopeEnableOutdoorTemperature,
    &::zhc::sinope::kTzSinopeSecondDisplayMode,
    &::zhc::sinope::kTzSinopeOutdoorTemperature,
    &::zhc::sinope::kTzSinopeOutdoorTempTimeout,
    &::zhc::sinope::kTzSinopeOccupancy,
    &::zhc::sinope::kTzSinopeMainCycleOutput,
    &::zhc::sinope::kTzSinopeEcoMode,
};
constexpr Expose kExp[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 30, 0},
    {"unoccupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 30, 0},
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
    {"main_cycle_output", ExposeType::Enum, Access::StateSet, nullptr, "The length of the control cycle: 15_sec=normal 15_min=fan", kV_main_cycle_output, sizeof(kV_main_cycle_output) / sizeof(kV_main_cycle_output[0]), ExposeCategory::State},
    {"eco_mode", ExposeType::Numeric, Access::StateSet, "°C", "Adjusts temperature setpoint to fulfill demand response", nullptr, 0, ExposeCategory::State, -10, 10, 0},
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
    {1, 0x0201, 0x0029, 0x19, 1, 65535, 0, 0x0000},
    {1, 0x0402, 0x0003, 0x21, 1, 65535, 1, 0x0000},
    {1, 0x0201, 0x0014, 0x29, 0, 3600, 10, 0x0000},
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 100),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000),
};
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Callback, 1, 0, 0, 0, nullptr, 0, 0, 0},
    {ConfigStepOp::Write, 1, 0xFF01, 0, 0, kZero, sizeof(kZero), 0, 0x119C, 0x0012, 0x30},
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ_EP(1, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr const char* kModels[] = { "TH1124ZB-G2" };

}  // namespace

extern const PreparedDefinition kDef_TH1124ZB_G2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TH1124ZB-G2", .vendor="Sinope",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=2,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .config_callbacks=kCallbacks, .config_callbacks_count=sizeof(kCallbacks)/sizeof(kCallbacks[0]),
};

}  // namespace zhc::devices::sinope
