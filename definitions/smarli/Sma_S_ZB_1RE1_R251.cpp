// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Smarli S-ZB-1RE1-R251 — 2ch relay + electricity meter (z2m v26.139.0 parity).
// z2m-source: smarli.ts #S-ZB-1RE1-R251
//   m.identify(), m.commandsScenes({endpointNames: ["1", "2"]}), m.deviceEndpoints({"1": 1, "2": 2, "3": 3}),
//   m.onOff({powerOnBehavior: false, endpointNames: ["1", "2"], configureReporting: true}),
//   m.electricityMeter({endpointNames: ["3"]})
//
// state_1 / state_2; the meter on endpoint 3 publishes power_3 / voltage_3 / current_3 / energy_3
// (haElectricalMeasurement + seMetering, z2m's "both"). Scene commands publish `action`
// recall_<scene>_<endpoint> / store_<scene>_<endpoint> (add / remove / remove_all: no decoder yet).
// Configure: genOnOff bound and onOff {0, 65000, 1} reported on 1 / 2, genScenes bound on 1 / 2,
// the meter clusters bound (optional) on every endpoint that lists them, as z2m, with its multiplier /
// divisor reads and reporting there (metering.hpp: the decoders scale by those pairs). Not ported: identify.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::smarli {
namespace {
const FzConverter* const kFz_S_ZB_1RE1_R251[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzCommandStore,
};
const TzConverter* const kTz_S_ZB_1RE1_R251[] = {
    &::zhc::generic::kTzOnOff,
};
constexpr const char* kModels_S_ZB_1RE1_R251[] = { "S-ZB-1RE1-R251" };

constexpr ::zhc::EndpointLabel kEndpoints_S_ZB_1RE1_R251[] = { {"1", 1}, {"2", 2}, {"3", 3} };
constexpr const char* kActions[] = { "recall_1", "recall_2", "store_1", "store_2" };
constexpr Expose kExposes_S_ZB_1RE1_R251[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_3", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage_3", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current_3", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy_3", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered scene action (e.g. recall a scene)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr BindingSpec kBindings_S_ZB_1RE1_R251[] = {
    {1, 0x0006}, {2, 0x0006}, {1, 0x0005}, {2, 0x0005}, {0, 0x0B04}, {0, 0x0702},
};
constexpr ReportingSpec kReports_S_ZB_1RE1_R251[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ConfigStep kSteps_S_ZB_1RE1_R251[] = { ZHC_METER_READS_DEFAULT };
}  // namespace

extern const PreparedDefinition kDef_S_ZB_1RE1_R251{
    .zigbee_models=kModels_S_ZB_1RE1_R251, .zigbee_models_count=sizeof(kModels_S_ZB_1RE1_R251)/sizeof(kModels_S_ZB_1RE1_R251[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="S-ZB-1RE1-R251", .vendor="Smarli",
    .meta=nullptr, .exposes=kExposes_S_ZB_1RE1_R251, .exposes_count=sizeof(kExposes_S_ZB_1RE1_R251)/sizeof(kExposes_S_ZB_1RE1_R251[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_S_ZB_1RE1_R251, .from_zigbee_count=sizeof(kFz_S_ZB_1RE1_R251)/sizeof(kFz_S_ZB_1RE1_R251[0]),
    .to_zigbee=kTz_S_ZB_1RE1_R251, .to_zigbee_count=sizeof(kTz_S_ZB_1RE1_R251)/sizeof(kTz_S_ZB_1RE1_R251[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_S_ZB_1RE1_R251, .bindings_count=sizeof(kBindings_S_ZB_1RE1_R251)/sizeof(kBindings_S_ZB_1RE1_R251[0]),
    .bindings_optional_count=2,   // the meter rows (endpoint 0: every endpoint with the cluster)
    .reports=kReports_S_ZB_1RE1_R251, .reports_count=sizeof(kReports_S_ZB_1RE1_R251)/sizeof(kReports_S_ZB_1RE1_R251[0]),
    .config_steps=kSteps_S_ZB_1RE1_R251, .config_steps_count=sizeof(kSteps_S_ZB_1RE1_R251)/sizeof(kSteps_S_ZB_1RE1_R251[0]),
    .endpoint_map=kEndpoints_S_ZB_1RE1_R251, .endpoint_map_count=sizeof(kEndpoints_S_ZB_1RE1_R251)/sizeof(kEndpoints_S_ZB_1RE1_R251[0]),
    .endpoint_suffix_globals=kEpSuffixVoltage,   // the meter's voltage_3 (z2m), not a bare voltage
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::smarli
