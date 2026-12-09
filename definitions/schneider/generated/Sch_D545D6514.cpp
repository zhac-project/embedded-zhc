// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider 545D6514 — auto-generated.
// LK FUGA wiser wireless double relay
// z2m-source: schneider_electric.ts #545D6514
//   fz [on_off, command_on, command_off], endpoint {l1: 1, l2: 2, s1: 21, s2: 22, s3: 23, s4: 24},
//   meta {multiEndpoint}, addSchneiderLightSwitchConfigurationCluster(), indicatorMode("s1".."s4"),
//   switchActions("s1".."s4"), exposes switch l1 / l2, action ["on_s*", "off_s*"]
//
// state_l1 / state_l2; indicator_mode_sN / switch_actions_sN per front button (0xFF17, manufacturer
// 0x105E); action on_sN / off_sN (fz.command_on / off postfixed with the button endpoint).
// Configure as z2m: genOnOff bound on 1 / 2 with onOff {0, 1 h, 0}; the buttons 21-24 that have a
// genOnOff client are found at run time (optional binds).
#include "definitions/_generic/_shared.hpp"
#include "definitions/schneider/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schneider {
namespace {
constexpr const char* kActions[] = { "on_s1", "on_s2", "on_s3", "on_s4", "off_s1", "off_s2", "off_s3", "off_s4" };
const FzConverter* const kFz_D545D6514[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::schneider::kFzSchneiderLightSwitchConfig,
};
const TzConverter* const kTz_D545D6514[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::schneider::kTzSchneiderLsIndicatorMode,
    &::zhc::schneider::kTzSchneiderSwitchActions,
};
constexpr const char* kModels_D545D6514[] = { "LK Switch" };
constexpr ::zhc::EndpointLabel kEndpoints_D545D6514[] = { {"l1", 1}, {"l2", 2}, {"s1", 21}, {"s2", 22}, {"s3", 23}, {"s4", 24} };
constexpr Expose kExposes_D545D6514[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"indicator_mode_s1", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Indicator Mode for s1 switch.",
     ::zhc::schneider::kLsIndicatorModeValues,
     sizeof(::zhc::schneider::kLsIndicatorModeValues) / sizeof(::zhc::schneider::kLsIndicatorModeValues[0])},
    {"indicator_mode_s2", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Indicator Mode for s2 switch.",
     ::zhc::schneider::kLsIndicatorModeValues,
     sizeof(::zhc::schneider::kLsIndicatorModeValues) / sizeof(::zhc::schneider::kLsIndicatorModeValues[0])},
    {"indicator_mode_s3", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Indicator Mode for s3 switch.",
     ::zhc::schneider::kLsIndicatorModeValues,
     sizeof(::zhc::schneider::kLsIndicatorModeValues) / sizeof(::zhc::schneider::kLsIndicatorModeValues[0])},
    {"indicator_mode_s4", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Indicator Mode for s4 switch.",
     ::zhc::schneider::kLsIndicatorModeValues,
     sizeof(::zhc::schneider::kLsIndicatorModeValues) / sizeof(::zhc::schneider::kLsIndicatorModeValues[0])},
    {"switch_actions_s1", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Switch Action for s1 Button.",
     ::zhc::schneider::kSwitchActionsValues,
     sizeof(::zhc::schneider::kSwitchActionsValues) / sizeof(::zhc::schneider::kSwitchActionsValues[0])},
    {"switch_actions_s2", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Switch Action for s2 Button.",
     ::zhc::schneider::kSwitchActionsValues,
     sizeof(::zhc::schneider::kSwitchActionsValues) / sizeof(::zhc::schneider::kSwitchActionsValues[0])},
    {"switch_actions_s3", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Switch Action for s3 Button.",
     ::zhc::schneider::kSwitchActionsValues,
     sizeof(::zhc::schneider::kSwitchActionsValues) / sizeof(::zhc::schneider::kSwitchActionsValues[0])},
    {"switch_actions_s4", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Switch Action for s4 Button.",
     ::zhc::schneider::kSwitchActionsValues,
     sizeof(::zhc::schneider::kSwitchActionsValues) / sizeof(::zhc::schneider::kSwitchActionsValues[0])},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, sizeof(kActions) / sizeof(kActions[0])},
};
constexpr BindingSpec kBindings_D545D6514[] = { {1, 0x0006}, {2, 0x0006}, {21, 0x0006}, {22, 0x0006}, {23, 0x0006}, {24, 0x0006} };
static constexpr const auto& kReports_D545D6514 = ::zhc::shared_tables::kTbl_ReportingSpec_dbdfe188fa2a;
}  // namespace

extern const PreparedDefinition kDef_D545D6514{
    .zigbee_models=kModels_D545D6514, .zigbee_models_count=sizeof(kModels_D545D6514)/sizeof(kModels_D545D6514[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="545D6514", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_D545D6514, .exposes_count=sizeof(kExposes_D545D6514)/sizeof(kExposes_D545D6514[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D545D6514, .from_zigbee_count=sizeof(kFz_D545D6514)/sizeof(kFz_D545D6514[0]),
    .to_zigbee=kTz_D545D6514, .to_zigbee_count=sizeof(kTz_D545D6514)/sizeof(kTz_D545D6514[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D545D6514, .bindings_count=sizeof(kBindings_D545D6514)/sizeof(kBindings_D545D6514[0]),
    .bindings_optional_count=4,
    .reports=kReports_D545D6514, .reports_count=sizeof(kReports_D545D6514)/sizeof(kReports_D545D6514[0]),
    .endpoint_map=kEndpoints_D545D6514, .endpoint_map_count=sizeof(kEndpoints_D545D6514)/sizeof(kEndpoints_D545D6514[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::schneider
