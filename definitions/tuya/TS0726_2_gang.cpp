// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0726_2_gang — 2 gang switch with neutral wire.
// z2m-source: tuya.ts #TS0726_2_gang
//   tuyaBase() + fz on_off / tuya power_on_behavior_2 / fzLocal.TS0726_action (scene_<endpoint>);
//   tz on_off / tuya power_on_behavior_2 / tzLocal.TS0726_switch_mode (0xE001 0xD020, set only) + m.enumLookup indicator_mode (genOnOff 0x8001 none / relay / pos).
//   configure: magic packet + bind genOnOff on every endpoint z2m lists.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/scene_switch.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure: magic packet; the indicator_mode enumLookup reads genOnOff 0x8001.
constexpr std::uint8_t kIndicatorAttr[] = { 0x01, 0x80 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Read, 1, 0x0006, 0, 0, kIndicatorAttr, sizeof(kIndicatorAttr), 0 },
};
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaSceneAction,
    &::zhc::tuya::kFzTuyaIndicatorNoneRelayPos,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaSwitchMode,
    &::zhc::tuya::kTzTuyaIndicatorNoneRelayPos,
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "switch", "scene" };
constexpr const char* kEnum2[] = { "none", "relay", "pos" };
constexpr const char* kEnum3[] = { "scene_1", "scene_2" };
constexpr const char* kModels[] = { "TS0726" };
constexpr const char* kManus[] = {
    "_TZ3002_1s0vfmtv", "_TZ3002_gdwja9a7", "_TZ3002_u7d3nes3", "_TZ3000_icoxotza",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_mode_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
    {"switch_mode_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the indicator light", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::State},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kEnum3, sizeof(kEnum3) / sizeof(kEnum3[0]), ExposeCategory::Diagnostic},
};
constexpr const char* kSkip[] = { "action", "indicator_mode" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {2, 0x0006} };
}  // namespace

extern const PreparedDefinition kDef_TS0726_2_gang{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0726_2_gang", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};
}  // namespace zhc::devices::tuya
