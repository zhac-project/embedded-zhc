// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9041A-2R — 2ch relay + electricity meter (z2m v26.139.0 parity).
// Zigbee 2ch smart relay
// z2m-source: sunricher.ts #SR-ZG9041A-2R
//   m.identify(), m.commandsScenes({endpointNames: ["1", "2"]}), m.deviceEndpoints({"1": 1, "2": 2, "3": 3}),
//   m.onOff({powerOnBehavior: false, endpointNames: ["1", "2"], configureReporting: true}),
//   m.electricityMeter({endpointNames: ["3"]}), meta {multiEndpoint}
//
// state_1 / state_2; the meter on endpoint 3 publishes power_3 / voltage_3 / current_3 / energy_3
// (haElectricalMeasurement + seMetering); scene commands publish recall_<scene>_<endpoint> /
// store_<scene>_<endpoint>. Configure: genOnOff bound and onOff {0, 65000, 1} reported on 1 / 2,
// genScenes bound on 1 / 2, the meter clusters bound (optional) on every endpoint that lists them, as
// z2m (the port bound seMetering on 1).
// The meter also reads its multiplier / divisor pairs and reports there (metering.hpp).
// Not ported: identify, scene add / remove actions.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
static constexpr const auto& kFz_SR_ZG9041A_2R = ::zhc::shared_tables::kTbl_FzPtr_35d02adf4feb;
static constexpr const auto& kTz_SR_ZG9041A_2R = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_SR_ZG9041A_2R[] = { "ZG9041A-2R" };

static constexpr const auto& kEndpoints_SR_ZG9041A_2R = ::zhc::shared_tables::kTbl_EndpointLabel_8a5c716889b4;
constexpr const char* kActions[] = { "recall_1", "recall_2", "store_1", "store_2" };
constexpr Expose kExposes_SR_ZG9041A_2R[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_3", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage_3", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current_3", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy_3", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered scene action (e.g. recall a scene)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
static constexpr const auto& kBindings_SR_ZG9041A_2R = ::zhc::shared_tables::kTbl_BindingSpec_06d107a64163;
static constexpr const auto& kReports_SR_ZG9041A_2R = ::zhc::shared_tables::kTbl_ReportingSpec_bfab3a8a009a;
static constexpr const auto& kSteps_SR_ZG9041A_2R = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9041A_2R{
    .zigbee_models=kModels_SR_ZG9041A_2R, .zigbee_models_count=sizeof(kModels_SR_ZG9041A_2R)/sizeof(kModels_SR_ZG9041A_2R[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9041A-2R", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9041A_2R, .exposes_count=sizeof(kExposes_SR_ZG9041A_2R)/sizeof(kExposes_SR_ZG9041A_2R[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9041A_2R, .from_zigbee_count=sizeof(kFz_SR_ZG9041A_2R)/sizeof(kFz_SR_ZG9041A_2R[0]),
    .to_zigbee=kTz_SR_ZG9041A_2R, .to_zigbee_count=sizeof(kTz_SR_ZG9041A_2R)/sizeof(kTz_SR_ZG9041A_2R[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9041A_2R, .bindings_count=sizeof(kBindings_SR_ZG9041A_2R)/sizeof(kBindings_SR_ZG9041A_2R[0]),
    .bindings_optional_count=2,   // the meter rows (endpoint 0: every endpoint with the cluster)
    .reports=kReports_SR_ZG9041A_2R, .reports_count=sizeof(kReports_SR_ZG9041A_2R)/sizeof(kReports_SR_ZG9041A_2R[0]),
    .config_steps=kSteps_SR_ZG9041A_2R, .config_steps_count=sizeof(kSteps_SR_ZG9041A_2R)/sizeof(kSteps_SR_ZG9041A_2R[0]),
    .endpoint_map=kEndpoints_SR_ZG9041A_2R, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9041A_2R)/sizeof(kEndpoints_SR_ZG9041A_2R[0]),
    .endpoint_suffix_globals=kEpSuffixVoltage,   // the meter's voltage_3 (z2m), not a bare voltage
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::sunricher
