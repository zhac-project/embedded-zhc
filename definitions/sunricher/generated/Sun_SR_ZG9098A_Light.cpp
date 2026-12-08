// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9098A-Light — 2ch relay + electricity meter (z2m v26.139.0 parity).
// Zigbee 2ch smart relay
// z2m-source: sunricher.ts #SR-ZG9098A-Light
//   sunricher.extend.configureReadModelID(), m.identify(), m.commandsScenes({endpointNames: ["1", "2"]}),
//   m.deviceEndpoints({"1": 1, "2": 2, "3": 3}),
//   m.onOff({powerOnBehavior: false, endpointNames: ["1", "2"], configureReporting: true}),
//   m.electricityMeter({endpointNames: ["3"]}), m.enumLookup dev_mode (genBasic 0x0001 enum8, manufacturer
//   code 0x1224: curtain / light), meta {multiEndpoint}
//
// state_1 / state_2; meter power_3 / voltage_3 / current_3 / energy_3; dev_mode (bare); scene actions
// recall_<scene>_<endpoint> / store_<scene>_<endpoint>. Configure: genOnOff bound and onOff
// {0, 65000, 1} reported on 1 / 2, genScenes on 1 / 2, meter clusters (optional) on every endpoint
// that lists them, as z2m (the port bound seMetering on 1), with the multiplier / divisor reads and the
// meter reporting there (metering.hpp). Not ported: configureReadModelID (re-interview when dev_mode
// changes the model ID), identify, scene add / remove actions.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/sunricher/_shared.hpp"

namespace zhc::devices::sunricher {
namespace {
const FzConverter* const kFz_SR_ZG9098A_Light[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzCommandStore,
    &::zhc::sunricher::kFzDevMode,
};
const TzConverter* const kTz_SR_ZG9098A_Light[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::sunricher::kTzDevMode,
};
constexpr const char* kModels_SR_ZG9098A_Light[] = { "ZG9098A-Light", "ZG9098A-WinLight" };

constexpr ::zhc::EndpointLabel kEndpoints_SR_ZG9098A_Light[] = { {"1", 1}, {"2", 2}, {"3", 3} };
constexpr const char* kSkip_SR_ZG9098A_Light[] = { "dev_mode" };
constexpr const char* kActions[] = { "recall_1", "recall_2", "store_1", "store_2" };
constexpr Expose kExposes_SR_ZG9098A_Light[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_3", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage_3", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current_3", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy_3", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"dev_mode", ExposeType::Enum, Access::StateSet, nullptr, "Set device type (curtain/light)",
     ::zhc::sunricher::kDevModeValues,
     sizeof(::zhc::sunricher::kDevModeValues) / sizeof(::zhc::sunricher::kDevModeValues[0]), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered scene action (e.g. recall a scene)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr BindingSpec kBindings_SR_ZG9098A_Light[] = {
    {1, 0x0006}, {2, 0x0006}, {1, 0x0005}, {2, 0x0005}, {0, 0x0B04}, {0, 0x0702},
};
constexpr ReportingSpec kReports_SR_ZG9098A_Light[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ConfigStep kSteps_SR_ZG9098A_Light[] = { ZHC_METER_READS_DEFAULT };
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9098A_Light{
    .zigbee_models=kModels_SR_ZG9098A_Light, .zigbee_models_count=sizeof(kModels_SR_ZG9098A_Light)/sizeof(kModels_SR_ZG9098A_Light[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9098A-Light", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9098A_Light, .exposes_count=sizeof(kExposes_SR_ZG9098A_Light)/sizeof(kExposes_SR_ZG9098A_Light[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9098A_Light, .from_zigbee_count=sizeof(kFz_SR_ZG9098A_Light)/sizeof(kFz_SR_ZG9098A_Light[0]),
    .to_zigbee=kTz_SR_ZG9098A_Light, .to_zigbee_count=sizeof(kTz_SR_ZG9098A_Light)/sizeof(kTz_SR_ZG9098A_Light[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9098A_Light, .bindings_count=sizeof(kBindings_SR_ZG9098A_Light)/sizeof(kBindings_SR_ZG9098A_Light[0]),
    .bindings_optional_count=2,   // the meter rows (endpoint 0: every endpoint with the cluster)
    .reports=kReports_SR_ZG9098A_Light, .reports_count=sizeof(kReports_SR_ZG9098A_Light)/sizeof(kReports_SR_ZG9098A_Light[0]),
    .config_steps=kSteps_SR_ZG9098A_Light, .config_steps_count=sizeof(kSteps_SR_ZG9098A_Light)/sizeof(kSteps_SR_ZG9098A_Light[0]),
    .endpoint_map=kEndpoints_SR_ZG9098A_Light, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9098A_Light)/sizeof(kEndpoints_SR_ZG9098A_Light[0]),
    .endpoint_skip_keys=kSkip_SR_ZG9098A_Light, .endpoint_skip_keys_count=sizeof(kSkip_SR_ZG9098A_Light)/sizeof(kSkip_SR_ZG9098A_Light[0]),
    .endpoint_suffix_globals=kEpSuffixVoltage,   // the meter's voltage_3 (z2m), not a bare voltage
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::sunricher
