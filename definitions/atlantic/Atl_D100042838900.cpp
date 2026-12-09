// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Atlantic Group 100042838900, Thermor Equateur 5 radiator (z2m v26.115.1 window).
// hvacThermostat (local temperature, heating setpoint 7..28, system mode off/heat),
// occupancy and seMetering energy in Wh. The model id also arrives with a trailing
// space.
// z2m-source: atlantic.ts #100042838900.
// W6-T4: z2m fz.thermostat names / tz.thermostat_* writers (z2m-source: atlantic.ts #100042838900).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::atlantic {
namespace {
// currentSummDelivered is in Wh (z2m forces multiplier 1 / divisor 1000).
constexpr ::zhc::generic::ZclAttrRow kMeterRows[] = { { 0x0000, "energy", 1000 } };
constexpr ::zhc::generic::ZclAttrMap kMeterMap{ kMeterRows, 1 };
constexpr FzConverter kFzEnergyWh = ::zhc::generic::zcl_attr_fz("seMetering", &kMeterMap);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::generic::kFzOccupancy,
    &kFzEnergyWh,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_e0868bfd0e1b;
constexpr const char* kOpts2[] = { "off", "heat" };
constexpr const char* kW6V_100042838900_sm_system_mode[] = {"off", "heat"};
constexpr Expose kExp[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kW6V_100042838900_sm_system_mode, sizeof(kW6V_100042838900_sm_system_mode) / sizeof(kW6V_100042838900_sm_system_mode[0])},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr const char* kM[] = { "100042838900", "100042838900 " };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_c945280ee643;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_e3f38c5b0fa3;
}  // namespace

extern const PreparedDefinition kDef_D100042838900{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="100042838900", .vendor="Atlantic",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::atlantic
