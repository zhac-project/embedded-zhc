// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider MEG5126-0300/MEG5172-0000 — auto-generated.
// Merten MEG5172 PlusLink Dimmer insert with Merten Wiser System M Push Button (2fold)
// z2m-source: schneider_electric.ts #MEG5126-0300/MEG5172-0000
//   fz [wiser_lighting_ballast_configuration], tz [ballast_config, wiser_dimmer_mode],
//   m.deviceEndpoints({endpoints: {left: 4, right: 3, left_btn: 22, right_btn: 21}}),
//   m.light({endpointNames: ["left", "right"], configureReporting: true}),
//   switchActions("left_btn"), switchActions("right_btn"), indicatorMode("left_btn")
//
// Per dimmer (left 4, right 3): state / brightness / effect / power_on_behavior. ballast min / max and
// dimmer_mode (auto / rc / rl / rl_led, manufacturer 0x105E) bare as z2m exposes them (its ballast
// decoder does not postfix). Button settings per button endpoint (0xFF17). Configure: genOnOff +
// genLevelCtrl bound with onOff {0, 65000, 1} / currentLevel {5 s, 65000, 1} on 3 / 4 (the port
// bound endpoint 1, which the insert does not have).
#include "definitions/_generic/_shared.hpp"
#include "definitions/schneider/_shared.hpp"

namespace zhc::devices::schneider {
namespace {
const FzConverter* const kFz_MEG5126_0300_MEG5172_0000[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::schneider::kFzSchneiderBallast,
    &::zhc::schneider::kFzSchneiderLightSwitchConfig,
};
const TzConverter* const kTz_MEG5126_0300_MEG5172_0000[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::schneider::kTzSchneiderBallastMin,
    &::zhc::schneider::kTzSchneiderBallastMax,
    &::zhc::schneider::kTzSchneiderDimmerMode,
    &::zhc::schneider::kTzSchneiderLsIndicatorMode,
    &::zhc::schneider::kTzSchneiderSwitchActions,
};
constexpr const char* kModels_MEG5126_0300_MEG5172_0000[] = { "2GANG/DIMMER/2" };
constexpr ::zhc::EndpointLabel kEndpoints_MEG5126_0300_MEG5172_0000[] = { {"left", 4}, {"right", 3}, {"left_btn", 22}, {"right_btn", 21} };
constexpr const char* kSkip_MEG5126_0300_MEG5172_0000[] = { "ballast_minimum_level", "ballast_maximum_level", "dimmer_mode" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
constexpr Expose kExposes_MEG5126_0300_MEG5172_0000[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_left", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_right", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"effect_left", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"effect_right", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"ballast_minimum_level", ExposeType::Numeric, Access::StateSet, nullptr,
     "Specifies the minimum light output of the ballast", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"ballast_maximum_level", ExposeType::Numeric, Access::StateSet, nullptr,
     "Specifies the maximum light output of the ballast", nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"dimmer_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Sets dimming mode to autodetect or fixed RC/RL/RL_LED mode (max load is reduced in RL_LED)",
     ::zhc::schneider::kWiserDimmerModeValues,
     sizeof(::zhc::schneider::kWiserDimmerModeValues) / sizeof(::zhc::schneider::kWiserDimmerModeValues[0])},
    {"switch_actions_left_btn", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Switch Action for left_btn Button.",
     ::zhc::schneider::kSwitchActionsValues,
     sizeof(::zhc::schneider::kSwitchActionsValues) / sizeof(::zhc::schneider::kSwitchActionsValues[0])},
    {"switch_actions_right_btn", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Switch Action for right_btn Button.",
     ::zhc::schneider::kSwitchActionsValues,
     sizeof(::zhc::schneider::kSwitchActionsValues) / sizeof(::zhc::schneider::kSwitchActionsValues[0])},
    {"indicator_mode_left_btn", ExposeType::Enum, Access::StateSet, nullptr,
     "Set Indicator Mode for left_btn switch.",
     ::zhc::schneider::kLsIndicatorModeValues,
     sizeof(::zhc::schneider::kLsIndicatorModeValues) / sizeof(::zhc::schneider::kLsIndicatorModeValues[0])},
};
constexpr BindingSpec kBindings_MEG5126_0300_MEG5172_0000[] = { {4, 0x0006}, {4, 0x0008}, {3, 0x0006}, {3, 0x0008} };
constexpr ReportingSpec kReports_MEG5126_0300_MEG5172_0000[] = {
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {3, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_MEG5126_0300_MEG5172_0000{
    .zigbee_models=kModels_MEG5126_0300_MEG5172_0000, .zigbee_models_count=sizeof(kModels_MEG5126_0300_MEG5172_0000)/sizeof(kModels_MEG5126_0300_MEG5172_0000[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MEG5126-0300/MEG5172-0000", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_MEG5126_0300_MEG5172_0000, .exposes_count=sizeof(kExposes_MEG5126_0300_MEG5172_0000)/sizeof(kExposes_MEG5126_0300_MEG5172_0000[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MEG5126_0300_MEG5172_0000, .from_zigbee_count=sizeof(kFz_MEG5126_0300_MEG5172_0000)/sizeof(kFz_MEG5126_0300_MEG5172_0000[0]),
    .to_zigbee=kTz_MEG5126_0300_MEG5172_0000, .to_zigbee_count=sizeof(kTz_MEG5126_0300_MEG5172_0000)/sizeof(kTz_MEG5126_0300_MEG5172_0000[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_MEG5126_0300_MEG5172_0000, .bindings_count=sizeof(kBindings_MEG5126_0300_MEG5172_0000)/sizeof(kBindings_MEG5126_0300_MEG5172_0000[0]),
    .reports=kReports_MEG5126_0300_MEG5172_0000, .reports_count=sizeof(kReports_MEG5126_0300_MEG5172_0000)/sizeof(kReports_MEG5126_0300_MEG5172_0000[0]),
    .endpoint_map=kEndpoints_MEG5126_0300_MEG5172_0000, .endpoint_map_count=sizeof(kEndpoints_MEG5126_0300_MEG5172_0000)/sizeof(kEndpoints_MEG5126_0300_MEG5172_0000[0]),
    .endpoint_skip_keys=kSkip_MEG5126_0300_MEG5172_0000, .endpoint_skip_keys_count=sizeof(kSkip_MEG5126_0300_MEG5172_0000)/sizeof(kSkip_MEG5126_0300_MEG5172_0000[0]),
};

}  // namespace zhc::devices::schneider
