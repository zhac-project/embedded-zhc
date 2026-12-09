// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Moes SR-ZS — smart switch (light + scene), TS0726 `_TZ3002_vaq2bfcu` (W6-T7c2 port; was a bare `state`).
// z2m: tuyaBase() + m.deviceEndpoints({l1: 1, l2: 2, l3: 3}) +
//      tuyaOnOff({endpoints [l1, l2, l3], powerOnBehavior2, switchMode}) — per gang state, power_on_behavior
//      (manuSpecificTuya3 0xD010) and switch_mode (0xD020 {switch, scene});
//      m.actionEnumLookup(genOnOff commandTuyaAction, actionLookup {button: 0}, buttonLookup 1_up 4 / 1_down 1 / …)
//      — action button_<n>_<up|down> (tuya/scene_button.hpp);
//      tuyaLedIndicator() — backlight_mode (genOnOff 0x8001 {off, normal, inverted}), one per device.
// Configure as z2m's dump: magic packet only (no binds).
// z2m-source: moes.ts #SR-ZS
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/scene_button.hpp"
#include "definitions/tuya/scene_switch.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::moes {
namespace {
const FzConverter* const kFz_SR_ZS[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaSwitchMode,
    &::zhc::tuya::kFzTuyaSceneButton,
    &::zhc::tuya::kFzTuyaBacklightMode,
};
const TzConverter* const kTz_SR_ZS[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaSwitchMode,
    &::zhc::tuya::kTzTuyaBacklightMode,
};
constexpr const char* kModels_SR_ZS[] = { "TS0726" };
constexpr const char* kManus_SR_ZS[] = { "_TZ3002_vaq2bfcu" };
static constexpr const auto& kEndpoints_SR_ZS = ::zhc::shared_tables::kTbl_EndpointLabel_987a836e801f;
constexpr const char* kPob[] = { "off", "previous", "on" };
constexpr const char* kSwitchMode[] = { "switch", "scene" };
constexpr const char* kBacklight[] = { "off", "normal", "inverted" };
#define SR_GANG(n) \
    {"state_" n, ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0}, \
    {"power_on_behavior_" n, ExposeType::Enum, Access::StateSet, nullptr, \
     "Controls the behavior when the device is powered on after power loss", kPob, sizeof(kPob) / sizeof(kPob[0]), \
     ExposeCategory::Config}, \
    {"switch_mode_" n, ExposeType::Enum, Access::StateSet, nullptr, "Switch mode " n, kSwitchMode, \
     sizeof(kSwitchMode) / sizeof(kSwitchMode[0]), ExposeCategory::Config}
constexpr Expose kExposes_SR_ZS[] = {
    SR_GANG("l1"), SR_GANG("l2"), SR_GANG("l3"),
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the backlight", kBacklight,
     sizeof(kBacklight) / sizeof(kBacklight[0]), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)",
     ::zhc::tuya::kSceneButtonActions,
     sizeof(::zhc::tuya::kSceneButtonActions) / sizeof(::zhc::tuya::kSceneButtonActions[0])},
};
#undef SR_GANG
constexpr const char* kSkip_SR_ZS[] = { "action", "backlight_mode" };
}  // namespace

extern const PreparedDefinition kDef_SR_ZS{
    .zigbee_models=kModels_SR_ZS, .zigbee_models_count=sizeof(kModels_SR_ZS)/sizeof(kModels_SR_ZS[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_SR_ZS, .manufacturer_names_count=sizeof(kManus_SR_ZS)/sizeof(kManus_SR_ZS[0]),
    .model="SR-ZS", .vendor="Moes",
    .meta=nullptr, .exposes=kExposes_SR_ZS, .exposes_count=sizeof(kExposes_SR_ZS)/sizeof(kExposes_SR_ZS[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZS, .from_zigbee_count=sizeof(kFz_SR_ZS)/sizeof(kFz_SR_ZS[0]),
    .to_zigbee=kTz_SR_ZS, .to_zigbee_count=sizeof(kTz_SR_ZS)/sizeof(kTz_SR_ZS[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_SR_ZS,
    .endpoint_map_count = sizeof(kEndpoints_SR_ZS)/sizeof(kEndpoints_SR_ZS[0]),
    .endpoint_skip_keys=kSkip_SR_ZS, .endpoint_skip_keys_count=sizeof(kSkip_SR_ZS)/sizeof(kSkip_SR_ZS[0]),
};

}  // namespace zhc::devices::moes
