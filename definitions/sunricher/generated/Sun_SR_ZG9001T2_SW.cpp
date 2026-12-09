// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9001T2-SW — per-channel hand port (z2m v26.139.0 parity).
// Zigbee 2-gang touch panel
// z2m-source: sunricher.ts #SR-ZG9001T2-SW
//   m.deviceEndpoints({"1": 1, "2": 2}), m.onOff({endpointNames: ["1", "2"]}),
//   m.commandsOnOff({endpointNames: ["1", "2"]}), m.identify(), sunricher.extend.externalSwitchType()
//
// state_1 / state_2, power_on_behavior_1 / _2, external_switch_type (bare), action on_1 … toggle_2.
// Configure: genOnOff bound and onOff {0, 65000, 1} reported on both channels. Not ported: identify,
// the configure-time external switch type read.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sunricher/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
const FzConverter* const kFz_SR_ZG9001T2_SW[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandOffWithEffect,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::sunricher::kFzExternalSwitchType,
};
const TzConverter* const kTz_SR_ZG9001T2_SW[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::sunricher::kTzExternalSwitchType,
};

static constexpr const auto& kEndpoints_SR_ZG9001T2_SW = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr const char* kSkip_SR_ZG9001T2_SW[] = { "external_switch_type" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr const char* kActions[] = { "on_1", "on_2", "off_1", "off_2", "toggle_1", "toggle_2" };
constexpr Expose kExposes_SR_ZG9001T2_SW[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    ::zhc::sunricher::kExternalSwitchTypeExpose,
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
static constexpr const auto& kBindings_SR_ZG9001T2_SW = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_SR_ZG9001T2_SW = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
constexpr FingerprintPair kFp_SR_ZG9001T2_SW[] = { {"ON/OFF (2CH)", "Somfy"}, {"ON/OFF (2CH)", "Sunricher"} };
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9001T2_SW{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9001T2-SW", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9001T2_SW, .exposes_count=sizeof(kExposes_SR_ZG9001T2_SW)/sizeof(kExposes_SR_ZG9001T2_SW[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9001T2_SW, .from_zigbee_count=sizeof(kFz_SR_ZG9001T2_SW)/sizeof(kFz_SR_ZG9001T2_SW[0]),
    .to_zigbee=kTz_SR_ZG9001T2_SW, .to_zigbee_count=sizeof(kTz_SR_ZG9001T2_SW)/sizeof(kTz_SR_ZG9001T2_SW[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9001T2_SW, .bindings_count=sizeof(kBindings_SR_ZG9001T2_SW)/sizeof(kBindings_SR_ZG9001T2_SW[0]),
    .reports=kReports_SR_ZG9001T2_SW, .reports_count=sizeof(kReports_SR_ZG9001T2_SW)/sizeof(kReports_SR_ZG9001T2_SW[0]),
    .endpoint_map=kEndpoints_SR_ZG9001T2_SW, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9001T2_SW)/sizeof(kEndpoints_SR_ZG9001T2_SW[0]),
    .endpoint_skip_keys=kSkip_SR_ZG9001T2_SW, .endpoint_skip_keys_count=sizeof(kSkip_SR_ZG9001T2_SW)/sizeof(kSkip_SR_ZG9001T2_SW[0]),
    .endpoint_action_value_suffix=true,
    .fingerprints=kFp_SR_ZG9001T2_SW, .fingerprints_count=sizeof(kFp_SR_ZG9001T2_SW)/sizeof(kFp_SR_ZG9001T2_SW[0]),
};

}  // namespace zhc::devices::sunricher
