// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Acova ALCANTARA3 heater.
// z2m: fz.thermostat, fz.hvac_user_interface, fz.electrical_measurement; climate with occupied and
//   unoccupied heating setpoints (7..28, 0.5 steps, both written rounded to half a degree), local
//   temperature, system_mode off / heat, running_state idle / heat; power_apparent (VA).
//   configure binds genPowerCfg / hvacThermostat / haElectricalMeasurement and reports localTemp
//   {0, 1 h, 10}, runningState {0, 1 h, 0}, occupied / unoccupied heating setpoint {0, 1 h, 10} and
//   apparentPower {5, 1 h, 1}.
// Deferred: m.poll of apparentPower every 60 s (the device ignores its reporting; the hub's meter poll
//   reads voltage / current / active power only, not apparent power).
// z2m-source: acova.ts #ALCANTARA3
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/thermostat_extra.hpp"

namespace zhc::devices::acova {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclAttrRow kRows[] = { {0x0014, "unoccupied_heating_setpoint", 100} };
constexpr g::ZclAttrMap kMap{ kRows, 1 };
constexpr FzConverter kFzUnoccupied = g::zcl_attr_fz("hvacThermostat", &kMap);
constexpr FzConverter kFzElectrical = g::electrical_measurement_fz(nullptr);
const FzConverter* const kFz[] = { &g::kFzThermostatZ2m, &kFzUnoccupied, &g::kFzHvacUserInterface, &kFzElectrical };
const TzConverter* const kTz[] = {
    &g::kTzThermostatOccupiedHeatingSetpoint,   // before kTzThermostat, which also claims it
    &g::kTzThermostatUnoccupiedHeatingSetpoint,
    &g::kTzThermostat,                          // system_mode
};
constexpr const char* kModes[] = { "off", "heat" };
constexpr const char* kRunning[] = { "idle", "heat" };
constexpr Expose kExp[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", "Temperature setpoint", nullptr,
     0, ExposeCategory::State, 7, 28, 0},
    {"unoccupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", "Temperature setpoint",
     nullptr, 0, ExposeCategory::State, 7, 28, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C", "Current temperature measured on the device",
     nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kModes,
     sizeof(kModes) / sizeof(kModes[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunning,
     sizeof(kRunning) / sizeof(kRunning[0])},
    {"power_apparent", ExposeType::Numeric, Access::State, "VA", "Instantaneous measured apparent power", nullptr, 0},
};
constexpr const char* kModels[] = { "ALCANTARA3" };
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0201}, {1, 0x0B04} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0},
    {1, 0x0201, 0x0014, 0x29, 0, 3600, 10, 0},
    {1, 0x0B04, 0x050F, 0x21, 5, 3600, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_ALCANTARA3{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ALCANTARA3", .vendor="Acova",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::acova
