// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ubisys H10 heating control, 10-way: 10 thermostat endpoints th1 … th10 (1-10) and 10 switch
// endpoints l1 … l10 (11-20).
// z2m-source: ubisys.ts #H10
//   fromZigbee: fz.on_off, fz.thermostat (meta.thermostat.dontMapPIHeatingDemand), fz.thermostat_weekly_schedule
//   exposes: e.switch().withEndpoint("lN"); e.climate().withEndpoint("thN") with system_mode off / heat / cool
//   (ALL), running_mode off / heat / cool, occupied_heating_setpoint 7-30 °C step 0.5, local_temperature,
//   pi_heating_demand (STATE_GET)
//   configure: per thermostat endpoint 1-10 bind hvacThermostat + report systemMode {10, 1 h},
//   localTemp / occupied heating + cooling setpoint {0, 1 h, 50}, PI heating + cooling demand {15, 1 h, 1};
//   per switch endpoint 11-20 bind genOnOff + reporting.onOff {0, 1 h, 0}.
//
// The thermostat keys come out per endpoint through the map (fz.thermostat postfixes them). PI heating
// demand is published as reported (dontMapPIHeatingDemand: 0-100, not 0-255). Not ported: the weekly
// schedule (fz / tz.thermostat_weekly_schedule) and the setpoint / running-mode writes z2m's tz list has
// but does not expose. 60 exposes: an exposes-JSON-size candidate for task C4.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::ubisys {
namespace {
// fz.thermostat pIHeatingDemand (as reported: dontMapPIHeatingDemand) and runningMode
// (constants.thermostatRunningMode {0 off, 3 cool, 4 heat}).
constexpr ::zhc::generic::ZclWriteLookup kRunningModes[] = { {"off", 0}, {"cool", 3}, {"heat", 4} };
constexpr ::zhc::generic::ZclAttrRow kThermostatRows[] = {
    { 0x0008, "pi_heating_demand" },
    { 0x001E, "running_mode", 1, kRunningModes, sizeof(kRunningModes) / sizeof(kRunningModes[0]) },
};
constexpr ::zhc::generic::ZclAttrMap kThermostatMap{ kThermostatRows, sizeof(kThermostatRows) / sizeof(kThermostatRows[0]) };
constexpr FzConverter kFzThermostatH10 = ::zhc::generic::zcl_attr_fz("hvacThermostat", &kThermostatMap);

const FzConverter* const kFz_H10[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzThermostatZ2m,
    &kFzThermostatH10,
};
const TzConverter* const kTz_H10[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,   // before kTzThermostat, which also claims it
    &::zhc::generic::kTzThermostat,                          // system_mode
};
constexpr const char* kModels_H10[] = { "H10" };

constexpr ::zhc::EndpointLabel kEndpoints_H10[] = { {"th1", 1}, {"th2", 2}, {"th3", 3}, {"th4", 4}, {"th5", 5}, {"th6", 6}, {"th7", 7}, {"th8", 8}, {"th9", 9}, {"th10", 10}, {"l1", 11}, {"l2", 12}, {"l3", 13}, {"l4", 14}, {"l5", 15}, {"l6", 16}, {"l7", 17}, {"l8", 18}, {"l9", 19}, {"l10", 20}, {"default", 21} };

constexpr const char* kModes[] = { "off", "heat", "cool" };
#define SWITCH(n) {"state_l" #n, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}
#define CLIMATE(n) \
    {"system_mode_th" #n, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kModes, \
     sizeof(kModes) / sizeof(kModes[0])}, \
    {"running_mode_th" #n, ExposeType::Enum, Access::State, nullptr, nullptr, kModes, \
     sizeof(kModes) / sizeof(kModes[0])}, \
    {"occupied_heating_setpoint_th" #n, ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, \
     ExposeCategory::State, 7, 30, 0}, \
    {"local_temperature_th" #n, ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0}, \
    {"pi_heating_demand_th" #n, ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 100, 1}
constexpr Expose kExposes_H10[] = {
    SWITCH(1), SWITCH(2), SWITCH(3), SWITCH(4), SWITCH(5), SWITCH(6), SWITCH(7), SWITCH(8), SWITCH(9), SWITCH(10),
    CLIMATE(1), CLIMATE(2), CLIMATE(3), CLIMATE(4), CLIMATE(5), CLIMATE(6), CLIMATE(7), CLIMATE(8), CLIMATE(9),
    CLIMATE(10),
};
#undef SWITCH
#undef CLIMATE

#define TH_BIND(n) {n, 0x0201}
#define SW_BIND(n) {n, 0x0006}
constexpr BindingSpec kBindings_H10[] = {
    TH_BIND(1), TH_BIND(2), TH_BIND(3), TH_BIND(4), TH_BIND(5), TH_BIND(6), TH_BIND(7), TH_BIND(8), TH_BIND(9),
    TH_BIND(10),
    SW_BIND(11), SW_BIND(12), SW_BIND(13), SW_BIND(14), SW_BIND(15), SW_BIND(16), SW_BIND(17), SW_BIND(18),
    SW_BIND(19), SW_BIND(20),
};
#undef TH_BIND
#undef SW_BIND
// reporting.thermostatSystemMode / thermostatTemperature / thermostatOccupiedHeatingSetpoint /
// thermostatOccupiedCoolingSetpoint / thermostatPIHeatingDemand / thermostatPICoolingDemand with the
// definition's overrides; reporting.onOff on the switches.
#define TH_REPORTS(n) \
    {n, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0}, \
    {n, 0x0201, 0x0000, 0x29, 0, 3600, 50, 0}, \
    {n, 0x0201, 0x0012, 0x29, 0, 3600, 50, 0}, \
    {n, 0x0201, 0x0011, 0x29, 0, 3600, 50, 0}, \
    {n, 0x0201, 0x0008, 0x20, 15, 3600, 1, 0}, \
    {n, 0x0201, 0x0007, 0x20, 15, 3600, 1, 0}
#define SW_REPORT(n) {n, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0}
constexpr ReportingSpec kReports_H10[] = {
    TH_REPORTS(1), TH_REPORTS(2), TH_REPORTS(3), TH_REPORTS(4), TH_REPORTS(5), TH_REPORTS(6), TH_REPORTS(7),
    TH_REPORTS(8), TH_REPORTS(9), TH_REPORTS(10),
    SW_REPORT(11), SW_REPORT(12), SW_REPORT(13), SW_REPORT(14), SW_REPORT(15), SW_REPORT(16), SW_REPORT(17),
    SW_REPORT(18), SW_REPORT(19), SW_REPORT(20),
};
#undef TH_REPORTS
#undef SW_REPORT

}  // namespace

extern const PreparedDefinition kDef_H10{
    .zigbee_models=kModels_H10, .zigbee_models_count=sizeof(kModels_H10)/sizeof(kModels_H10[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="H10", .vendor="Ubisys",
    .meta=nullptr, .exposes=kExposes_H10, .exposes_count=sizeof(kExposes_H10)/sizeof(kExposes_H10[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_H10, .from_zigbee_count=sizeof(kFz_H10)/sizeof(kFz_H10[0]),
    .to_zigbee=kTz_H10, .to_zigbee_count=sizeof(kTz_H10)/sizeof(kTz_H10[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_H10, .bindings_count=sizeof(kBindings_H10)/sizeof(kBindings_H10[0]),
    .reports=kReports_H10, .reports_count=sizeof(kReports_H10)/sizeof(kReports_H10[0]),
    .endpoint_map       = kEndpoints_H10,
    .endpoint_map_count = sizeof(kEndpoints_H10)/sizeof(kEndpoints_H10[0]),
};

}  // namespace zhc::devices::ubisys
