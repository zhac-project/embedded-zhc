// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Hive SLR2c — Dual channel heating and hot water thermostat.
// W6-T6a2: written from the z2m v26.139.0 run on this model (w6t5b/run.js): fz.thermostat and tz.thermostat_*
// (occupied_heating_setpoint, system_mode, temperature_setpoint_hold / _duration) on the heat (5) and water (6)
// endpoints, keys suffixed _heat / _water as z2m; configure = z2m's (both endpoints).
// Not ported: fz.thermostat_weekly_schedule / tz.thermostat_weekly_schedule / clear (no expose); the 0.5 setpoint step.
// z2m-source: hive.ts #SLR2c.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"

namespace zhc::devices::hive {
namespace {

constexpr const char* kV_system_mode[] = { "off", "auto", "heat" };
constexpr const char* kV_running_state[] = { "idle", "heat" };
constexpr const char* kV_system_mode_2[] = { "off", "auto", "heat", "emergency_heating" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzThermostatZ2m,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatTemperatureSetpointHold,
    &::zhc::generic::kTzThermostatTemperatureSetpointHoldDuration,
};
constexpr Expose kExp[] = {
    {"occupied_heating_setpoint_heat", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 32, 0},
    {"local_temperature_heat", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"system_mode_heat", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"running_state_heat", ExposeType::Enum, Access::State, nullptr, "The current running state", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"temperature_setpoint_hold_heat", ExposeType::Binary, Access::StateSet, nullptr, "Prevent changes. `false` = run normally. `true` = prevent from making changes. Must be set to `false` when system_mode = off or `true` for heat", nullptr, 0, ExposeCategory::State},
    {"temperature_setpoint_hold_duration_heat", ExposeType::Numeric, Access::StateSet, nullptr, "Period in minutes for which the setpoint hold will be active. 65535 = attribute not used. 0 to 360 to match the remote display", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
    {"occupied_heating_setpoint_water", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 22, 22, 1},
    {"local_temperature_water", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"system_mode_water", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode_2, sizeof(kV_system_mode_2) / sizeof(kV_system_mode_2[0]), ExposeCategory::State},
    {"running_state_water", ExposeType::Enum, Access::State, nullptr, "The current running state", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"temperature_setpoint_hold_water", ExposeType::Binary, Access::StateSet, nullptr, "Prevent changes. `false` = run normally. `true` = prevent from making changes. Must be set to `false` when system_mode = off or `true` for heat", nullptr, 0, ExposeCategory::State},
    {"temperature_setpoint_hold_duration_water", ExposeType::Numeric, Access::StateSet, nullptr, "Period in minutes for which the setpoint hold will be active. 65535 = attribute not used. 0 to 360 to match the remote display", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
};
constexpr BindingSpec kBind[] = { {5, 0x0000}, {5, 0x0003}, {5, 0x0009}, {5, 0x000A}, {5, 0x0201}, {6, 0x0000}, {6, 0x0003}, {6, 0x0009}, {6, 0x000A}, {6, 0x0201} };
constexpr ReportingSpec kRep[] = {
    {5, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {5, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0x0000},
    {5, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {5, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {5, 0x0201, 0x0023, 0x30, 0, 3600, 0, 0x0000},
    {5, 0x0201, 0x0024, 0x21, 0, 3600, 10, 0x0000},
    {6, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {6, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0x0000},
    {6, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {6, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {6, 0x0201, 0x0023, 0x30, 0, 3600, 0, 0x0000},
    {6, 0x0201, 0x0024, 0x21, 0, 3600, 10, 0x0000},
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"heat", 5}, {"water", 6} };
constexpr const char* kModels[] = { "SLR2c", "SLR2d" };

}  // namespace

extern const PreparedDefinition kDef_SLR2c{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SLR2c", .vendor="Hive",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

}  // namespace zhc::devices::hive
