// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Atlantic Group 100050060900, Galapagos electric radiator.
// z2m: fz.thermostat / fz.occupancy / fz.metering; writes occupied_heating_setpoint (5..30, 0.5 steps) and
//   system_mode (off / heat); energy STATE_GET. configure binds hvacThermostat, msOccupancySensing,
//   seMetering; reports localTemp {0, 1 h, 10}, occupiedHeatingSetpoint {0, 1 h, 10}, systemMode {10, 1 h},
//   occupancy {0, 1 h, 0}, currentSummDelivered {5, 1 h, 257}; saves the seMetering pair multiplier 1 /
//   divisor 1000 (the device announces 1000 / 1000 while it counts Wh) — pinned here.
// The second zigbeeModel carries a trailing space, kept as the hub stores Basic text.
// z2m-source: atlantic.ts #100050060900
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::atlantic {
namespace {
namespace g = ::zhc::generic;
constexpr g::MeterPin kPin[] = { {0x0302, 1, 1000, 0} };
constexpr g::MeterPins kPins{ kPin, sizeof(kPin) / sizeof(kPin[0]) };
constexpr FzConverter kFzEnergy = g::metering_fz(&kPins);
const FzConverter* const kFz[] = { &g::kFzThermostatZ2m, &g::kFzOccupancy, &kFzEnergy };
const TzConverter* const kTz[] = {
    &g::kTzThermostatOccupiedHeatingSetpoint,   // before kTzThermostat, which also claims it
    &g::kTzThermostat,                          // system_mode
};
constexpr const char* kModes[] = { "off", "heat" };
constexpr Expose kExp[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C", "Current temperature measured on the device",
     nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", "Temperature setpoint", nullptr,
     0, ExposeCategory::State, 5, 30, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kModes,
     sizeof(kModes) / sizeof(kModes[0])},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr,
     0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
};
constexpr const char* kModels[] = { "100050060900", "100050060900 " };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_c945280ee643;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_e3f38c5b0fa3;
}  // namespace

extern const PreparedDefinition kDef_D100050060900{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="100050060900", .vendor="Atlantic Group",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::atlantic
