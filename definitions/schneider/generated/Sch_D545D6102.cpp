// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider 545D6102 — auto-generated.
// LK FUGA wiser wireless dimmer
// z2m-source: schneider_electric.ts #545D6102
//   fz [schneider_lighting_ballast_configuration, command_recall / on / off / move / stop],
//   tz [ballast_config, schneider_dimmer_mode], endpoint {l1: 3, s1: 21, s2: 22, s3: 23, s4: 24},
//   meta {multiEndpoint}, m.light({endpointNames: ["l1"], configureReporting: true, levelConfig: {}}),
//   addSchneiderLightSwitchConfigurationCluster(), indicatorMode / switchActions("s1".."s4")
//
// The dimmer (endpoint 3, l1): state / brightness / effect / power_on_behavior, the level_config
// features as flat keys, ballast min / max and dimmer_mode (RC 1 / RL 2, manufacturer 0x105E).
// Front buttons 21-24: indicator_mode_sN / switch_actions_sN, and their commands as action
// <command>_sN. Configure as z2m: lightingBallastCfg bound on 3, genOnOff + genLevelCtrl bound with
// onOff {0, 65000, 1} / currentLevel {5 s, 65000, 1} on 3; genOnOff + genLevelCtrl on 21 / 22 and
// genScenes on 23 / 24 where the device has them (optional rows). The onEvent factory-binding
// records (z2m bookkeeping only) are not ported.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/schneider/_shared.hpp"

namespace zhc::devices::schneider {
namespace {
// e.action(["on", "off", "brightness_move_up", "brightness_move_down", "brightness_stop", "recall_*"])
// postfixed with the button endpoint (meta.multiEndpoint): the on/off/level buttons s1 / s2 as below,
// the scene buttons s3 / s4 publish recall_<scene id>_s3 / _s4 (z2m "recall_*", not enumerable).
constexpr const char* kActions[] = {
    "on_s1", "on_s2", "off_s1", "off_s2", "brightness_move_up_s1", "brightness_move_up_s2",
    "brightness_move_down_s1", "brightness_move_down_s2", "brightness_stop_s1", "brightness_stop_s2" };
const FzConverter* const kFz_D545D6102[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzLevelConfig,
    &::zhc::schneider::kFzSchneiderBallastLk,
    &::zhc::schneider::kFzSchneiderLightSwitchConfig,
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandMove,
    &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop,
    &::zhc::generic::kFzCommandStopWithOnOff,
};
const TzConverter* const kTz_D545D6102[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::schneider::kTzSchneiderBallastMin,
    &::zhc::schneider::kTzSchneiderBallastMax,
    &::zhc::schneider::kTzSchneiderDimmerModeLk,
    &::zhc::schneider::kTzSchneiderLsIndicatorMode,
    &::zhc::schneider::kTzSchneiderSwitchActions,
};
constexpr const char* kModels_D545D6102[] = { "LK Dimmer" };
constexpr ::zhc::EndpointLabel kEndpoints_D545D6102[] = { {"l1", 3}, {"s1", 21}, {"s2", 22}, {"s3", 23}, {"s4", 24} };
constexpr const char* kSkip_D545D6102[] = { "action_rate" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
// withLevelConfig presets on the numeric features (light.hpp, W3-T2 ruling): the row's enum_values, which the
// level_config writer takes as words — on_level previous = 255, current_level_startup minimum = 0 /
// previous = 255, on / off_transition_time disabled = 65535 (W2-T4 review M6, W3-T3).
constexpr auto& kPresetDisabled = ::zhc::generic::kLevelPresetDisabled;
constexpr auto& kPresetPrevious = ::zhc::generic::kLevelPresetPrevious;
constexpr auto& kPresetsStartup = ::zhc::generic::kLevelPresetsStartup;
constexpr Expose kExposes_D545D6102[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"effect_l1", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"ballast_minimum_level_l1", ExposeType::Numeric, Access::StateSet, nullptr,
     "Specifies the minimum light output of the ballast", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"ballast_maximum_level_l1", ExposeType::Numeric, Access::StateSet, nullptr,
     "Specifies the maximum light output of the ballast", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"dimmer_mode_l1", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls Capacitive or Inductive Dimming Mode",
     ::zhc::schneider::kLkDimmerModeValues,
     sizeof(::zhc::schneider::kLkDimmerModeValues) / sizeof(::zhc::schneider::kLkDimmerModeValues[0])},
    {"on_off_transition_time_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Config},
    {"on_transition_time_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, kPresetDisabled,
     sizeof(kPresetDisabled) / sizeof(kPresetDisabled[0]), ExposeCategory::Config},
    {"off_transition_time_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, kPresetDisabled,
     sizeof(kPresetDisabled) / sizeof(kPresetDisabled[0]), ExposeCategory::Config},
    {"execute_if_off_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"on_level_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, kPresetPrevious,
     sizeof(kPresetPrevious) / sizeof(kPresetPrevious[0]), ExposeCategory::Config, 1, 254, 1},
    {"current_level_startup_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, kPresetsStartup,
     sizeof(kPresetsStartup) / sizeof(kPresetsStartup[0]), ExposeCategory::Config, 1, 254, 1},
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
constexpr BindingSpec kBindings_D545D6102[] = { {3, 0x0006}, {3, 0x0008}, {3, 0x0301}, {21, 0x0006}, {21, 0x0008}, {22, 0x0006}, {22, 0x0008}, {23, 0x0005}, {24, 0x0005} };
constexpr ReportingSpec kReports_D545D6102[] = {
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_D545D6102{
    .zigbee_models=kModels_D545D6102, .zigbee_models_count=sizeof(kModels_D545D6102)/sizeof(kModels_D545D6102[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="545D6102", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_D545D6102, .exposes_count=sizeof(kExposes_D545D6102)/sizeof(kExposes_D545D6102[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D545D6102, .from_zigbee_count=sizeof(kFz_D545D6102)/sizeof(kFz_D545D6102[0]),
    .to_zigbee=kTz_D545D6102, .to_zigbee_count=sizeof(kTz_D545D6102)/sizeof(kTz_D545D6102[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D545D6102, .bindings_count=sizeof(kBindings_D545D6102)/sizeof(kBindings_D545D6102[0]),
    .bindings_optional_count=6,
    .reports=kReports_D545D6102, .reports_count=sizeof(kReports_D545D6102)/sizeof(kReports_D545D6102[0]),
    .endpoint_map=kEndpoints_D545D6102, .endpoint_map_count=sizeof(kEndpoints_D545D6102)/sizeof(kEndpoints_D545D6102[0]),
    .endpoint_skip_keys=kSkip_D545D6102, .endpoint_skip_keys_count=sizeof(kSkip_D545D6102)/sizeof(kSkip_D545D6102[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::schneider
