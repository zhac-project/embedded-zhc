// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Philips 929003017102 — Hue wall switch module.
// W6-T7a: action as z2m; no voltage expose (z2m has none) (hueNotification decoders in philips/_shared); the generated `state` expose + genOnOff
// state / write converters are gone (a remote: z2m has none). Not ported: z2m action_duration (press-start memory).
// z2m: hueNotification left / right, fz.command_toggle / command_move / command_stop. device_mode (genBasic
// 0x0034) not in this slice (setting; 9290042970A has it).
// z2m-source: philips.ts #929003017102
#include "definitions/philips/_shared.hpp"

namespace zhc::devices::philips {
namespace {
namespace g = ::zhc::generic;
constexpr const char* kWallSwitch[8] = {"left_press", "left_hold", "left_press_release", "left_hold_release",
                                         "right_press", "right_hold", "right_press_release", "right_hold_release"};
constexpr HueNotifyConfig kNotifyCfg{kWallSwitch, 2, 1, false};
constexpr FzConverter kFzNotify = hue_notification_fz(&kNotifyCfg);
const FzConverter* const kFz[] = {
    &kFzNotify, &g::kFzCommandToggle, &g::kFzCommandMove, &g::kFzCommandMoveWithOnOff, &g::kFzCommandStop,
    &g::kFzCommandStopWithOnOff,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "RDM001", "9290030171", "RDM004" };
constexpr const char* kActions[] = {
    "left_press", "left_press_release", "right_press", "right_press_release", "left_hold",
    "left_hold_release", "right_hold", "right_hold_release", "toggle", "brightness_move_up",
    "brightness_move_down", "brightness_stop" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0006}, {1, 0xFC00} };
}  // namespace

extern const PreparedDefinition kDef_D929003017102{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="929003017102", .vendor="Philips",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::philips
