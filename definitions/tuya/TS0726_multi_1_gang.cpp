// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0726_multi_1_gang — multi 1 gang switch with backlight.
// z2m-source: tuya.ts #TS0726_multi_1_gang
//   tuyaBase() + fz on_off / tuya power_on_behavior_2 / fzLocal.TS0726_action (scene_<endpoint>);
//   tz on_off / tuya power_on_behavior_2 / tzLocal.TS0726_switch_mode (0xE001 0xD020, set only) + tuya backlight_indicator_mode_2 (genOnOff 0x5000, set only).
//   configure: magic packet + bind genOnOff on every endpoint z2m lists.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/scene_switch.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaSceneAction,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaSwitchMode,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
};
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "switch", "scene" };
constexpr const char* kEnum2[] = { "scene_1" };
constexpr const char* kModels[] = { "TS0726" };
constexpr const char* kManus[] = {
    "_TZ3002_9vcekkp1", "_TZ3000_m4ah6bcz",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBindings[] = { {1, 0x0006} };
}  // namespace

extern const PreparedDefinition kDef_TS0726_multi_1_gang{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0726_multi_1_gang", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}  // namespace zhc::devices::tuya
