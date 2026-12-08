// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0726_3_gang_scene_switch — 3 gang switch with scene and backlight.
// z2m-source: tuya.ts #TS0726_3_gang_scene_switch
//   fz fzLocal.TS0726_action (scene_<endpoint>) + tuyaBase() + tuyaOnOff({switchMode, powerOnBehavior2, backlightModeOffOn, indicatorModeNoneRelayPos, onOffCountdown, inchingSwitch, endpoints l1-l3}):
//   on_off, power_on_behavior_2 (0xE001 0xD010), backlight switch (genOnOff 0x5000), switch_mode (0xE001 0xD020)
//   configure: magic packet + bind genOnOff on every endpoint z2m lists.
//   + indicator_mode none / relay / pos (genOnOff 0x8001), countdown (onTime / onWithTimedOff).
// inching (definitions/tuya/inching.hpp, W6-T3): writers for every manufacturer, as z2m's toZigbee; the
// exposes z2m shows for _TZ300A_vqrs45nj only are deferred (one definition for all nine manufacturers).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/inching.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/scene_switch.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorNoneRelayPos,
    &::zhc::tuya::kFzTuyaSwitchMode,
    &::zhc::tuya::kFzTuyaSceneAction,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorNoneRelayPos,
    &::zhc::tuya::kTzTuyaSwitchMode,
    ZHC_TUYA_INCHING_TZ_3,
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "none", "relay", "pos" };
constexpr const char* kEnum2[] = { "switch", "scene" };
constexpr const char* kEnum3[] = { "scene_1", "scene_2", "scene_3" };
constexpr const char* kModels[] = { "TS0726" };
constexpr const char* kManus[] = {
    "_TZ3000_noru9tix", "_TZ3002_rbnycsav", "_TZ3002_kq3kqwjt", "_TZ3002_ybtqbyk3", "_TZ3002_iedhxgyi",
    "_TZ3002_vsom92pp", "_TZ3000_cziew6eu", "_TZ3000_r2fgo9ks", "_TZ300A_vqrs45nj",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l3", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the indicator light", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"switch_mode_l1", ExposeType::Enum, Access::StateSet, nullptr, "Switch mode l1", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"switch_mode_l2", ExposeType::Enum, Access::StateSet, nullptr, "Switch mode l2", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"switch_mode_l3", ExposeType::Enum, Access::StateSet, nullptr, "Switch mode l3", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kEnum3, sizeof(kEnum3) / sizeof(kEnum3[0]), ExposeCategory::Diagnostic},
};
constexpr const char* kSkip[] = { "action", "backlight_mode", "indicator_mode" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr WhiteLabel kWhiteLabels[] = {
    {"BSEED", "EC-GL86ZPCS31"},
    {"BSEED", "EC-SL-FK86ZPCS31"},
    {"Zemismart", "KES-606US-L3-EESS"},
    {"Mowe", "MW783Z"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0726_3_gang_scene_switch{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0726_3_gang_scene_switch", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};
}  // namespace zhc::devices::tuya
