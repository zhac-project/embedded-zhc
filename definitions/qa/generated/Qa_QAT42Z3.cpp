// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Qa QAT42Z3 — auto-generated.
// 3 channel scene switch
// z2m-source: qa.ts #QAT42Z3
//   fingerprint TS0726 _TZ3000_kt6xxa4o
//   tuya.clusters.addTuyaGenOnOffCluster(), m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3}}),
//   tuya.modernExtend.tuyaBase(),
//   tuya.modernExtend.tuyaOnOff({endpoints: ["l1", "l2", "l3"], powerOnBehavior2: true, backlightModeOffOn: true}),
//   m.actionEnumLookup(genOnOff commandTuyaAction, actionLookup {button: 0}, buttonLookup)
//
// state_lN and power_on_behavior_lN (manuSpecificTuya3 0xD010, per endpoint as z2m) per gang;
// backlight_mode (genOnOff 0x5000, binary) device-wide and bare; action button_<n>_<up|down>
// from the endpoint the button reports on (scene_button.hpp).
// configure: tuyaBase's magic packet; z2m binds nothing, the port's genOnOff bind on 1 stays.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/scene_button.hpp"

namespace zhc::devices::qa {
namespace {
const FzConverter* const kFz_QAT42Z3[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaSceneButton,
};
const TzConverter* const kTz_QAT42Z3[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
};
constexpr const char* kModels_QAT42Z3[] = { "TS0726" };
constexpr const char* kManus_QAT42Z3[] = { "_TZ3000_kt6xxa4o" };
constexpr ::zhc::EndpointLabel kEndpoints_QAT42Z3[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr const char* kSkip_QAT42Z3[] = { "backlight_mode" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
}  // namespace

constexpr Expose kAutoExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0,
     ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::tuya::kSceneButtonActions,
     sizeof(::zhc::tuya::kSceneButtonActions) / sizeof(::zhc::tuya::kSceneButtonActions[0])},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
};

extern const PreparedDefinition kDef_QAT42Z3{
    .zigbee_models=kModels_QAT42Z3, .zigbee_models_count=sizeof(kModels_QAT42Z3)/sizeof(kModels_QAT42Z3[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_QAT42Z3, .manufacturer_names_count=sizeof(kManus_QAT42Z3)/sizeof(kManus_QAT42Z3[0]),
    .model="QAT42Z3", .vendor="Qa",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QAT42Z3, .from_zigbee_count=sizeof(kFz_QAT42Z3)/sizeof(kFz_QAT42Z3[0]),
    .to_zigbee=kTz_QAT42Z3, .to_zigbee_count=sizeof(kTz_QAT42Z3)/sizeof(kTz_QAT42Z3[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_QAT42Z3,
    .endpoint_map_count = sizeof(kEndpoints_QAT42Z3)/sizeof(kEndpoints_QAT42Z3[0]),
    .endpoint_skip_keys=kSkip_QAT42Z3, .endpoint_skip_keys_count=sizeof(kSkip_QAT42Z3)/sizeof(kSkip_QAT42Z3[0]),
};

}  // namespace zhc::devices::qa
