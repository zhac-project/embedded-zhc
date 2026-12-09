// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9101SAC-HP-SWITCH-2CH — per-channel hand port (z2m v26.139.0 parity).
// Zigbee 2 channels switch
// z2m-source: sunricher.ts #SR-ZG9101SAC-HP-SWITCH-2CH
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}, multiEndpointSkip: ["power", "energy", "current", "voltage"]}),
//   m.onOff({endpointNames: ["l1", "l2"]}), m.electricityMeter(), m.identify(),
//   m.commandsOnOff({endpointNames: ["l1", "l2"]}), sunricher.extend.externalSwitchType()
//
// state_l1 / state_l2, power_on_behavior_l1 / _l2; one bare meter (power / voltage / current /
// energy, multiEndpointSkip) and external_switch_type; action on_l1 … toggle_l2. Configure: genOnOff
// bound and onOff {0, 65000, 1} reported on both channels; the meter clusters bound (optional) on
// every endpoint that lists them, as z2m (the port bound seMetering on 1 only), with the multiplier /
// divisor reads and the meter reporting there (metering.hpp). Not ported: identify, the configure-time
// external switch type read.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/sunricher/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
const FzConverter* const kFz_SR_ZG9101SAC_HP_SWITCH_2CH[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandOffWithEffect,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::sunricher::kFzExternalSwitchType,
};
const TzConverter* const kTz_SR_ZG9101SAC_HP_SWITCH_2CH[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::sunricher::kTzExternalSwitchType,
};

static constexpr const auto& kEndpoints_SR_ZG9101SAC_HP_SWITCH_2CH = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr const char* kSkip_SR_ZG9101SAC_HP_SWITCH_2CH[] = { "power", "energy", "current", "voltage",
                                                             "external_switch_type" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr const char* kActions[] = { "on_l1", "on_l2", "off_l1", "off_l2", "toggle_l1", "toggle_l2" };
constexpr Expose kExposes_SR_ZG9101SAC_HP_SWITCH_2CH[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    ::zhc::sunricher::kExternalSwitchTypeExpose,
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr BindingSpec kBindings_SR_ZG9101SAC_HP_SWITCH_2CH[] = {
    {1, 0x0006}, {2, 0x0006}, {0, 0x0B04}, {0, 0x0702},
};
static constexpr const auto& kReports_SR_ZG9101SAC_HP_SWITCH_2CH = ::zhc::shared_tables::kTbl_ReportingSpec_bfab3a8a009a;
static constexpr const auto& kSteps_SR_ZG9101SAC_HP_SWITCH_2CH = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
constexpr WhiteLabel kWhiteLabels_SR_ZG9101SAC_HP_SWITCH_2CH[] = {
    {"LED-Trading","UP-SA-9127D"},
};
constexpr FingerprintPair kFp_SR_ZG9101SAC_HP_SWITCH_2CH[] = { {"ON/OFF(2CH)", "Sunricher"} };
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9101SAC_HP_SWITCH_2CH{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9101SAC-HP-SWITCH-2CH", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9101SAC_HP_SWITCH_2CH, .exposes_count=sizeof(kExposes_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kExposes_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
    .white_labels=kWhiteLabels_SR_ZG9101SAC_HP_SWITCH_2CH, .white_labels_count=sizeof(kWhiteLabels_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kWhiteLabels_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
    .from_zigbee=kFz_SR_ZG9101SAC_HP_SWITCH_2CH, .from_zigbee_count=sizeof(kFz_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kFz_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
    .to_zigbee=kTz_SR_ZG9101SAC_HP_SWITCH_2CH, .to_zigbee_count=sizeof(kTz_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kTz_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9101SAC_HP_SWITCH_2CH, .bindings_count=sizeof(kBindings_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kBindings_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
    .bindings_optional_count=2,   // the meter rows (endpoint 0: every endpoint with the cluster)
    .reports=kReports_SR_ZG9101SAC_HP_SWITCH_2CH, .reports_count=sizeof(kReports_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kReports_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
    .config_steps=kSteps_SR_ZG9101SAC_HP_SWITCH_2CH, .config_steps_count=sizeof(kSteps_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kSteps_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
    .endpoint_map=kEndpoints_SR_ZG9101SAC_HP_SWITCH_2CH, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kEndpoints_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
    .endpoint_skip_keys=kSkip_SR_ZG9101SAC_HP_SWITCH_2CH, .endpoint_skip_keys_count=sizeof(kSkip_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kSkip_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
    .endpoint_action_value_suffix=true,
    .fingerprints=kFp_SR_ZG9101SAC_HP_SWITCH_2CH, .fingerprints_count=sizeof(kFp_SR_ZG9101SAC_HP_SWITCH_2CH)/sizeof(kFp_SR_ZG9101SAC_HP_SWITCH_2CH[0]),
};

}  // namespace zhc::devices::sunricher
