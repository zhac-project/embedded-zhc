// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Philips 8719514440937/8719514440999 — Hue Tap dial switch.
// W6-T7a: action as z2m; no voltage expose (z2m has none) (hueNotification decoders in philips/_shared); the generated `state` expose + genOnOff
// state / write converters are gone (a remote: z2m has none). Not ported: z2m action_duration (press-start memory).
// z2m: hueNotification (buttons 1-4, dial = button 20), fz.command_step (brightness_step_up / _down). Not ported:
// simulated_brightness (a z2m option).
// z2m-source: philips.ts #8719514440937/8719514440999
#include "definitions/philips/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::philips {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = {
    &kFzHueTapDial, &g::kFzCommandStep, &g::kFzCommandStepWithOnOff,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "RDM002" };
constexpr const char* kActions[] = {
    "button_1_press", "button_1_press_release", "button_1_hold", "button_1_hold_release", "button_2_press",
    "button_2_press_release", "button_2_hold", "button_2_hold_release", "button_3_press", "button_3_press_release",
    "button_3_hold", "button_3_hold_release", "button_4_press", "button_4_press_release", "button_4_hold",
    "button_4_hold_release", "dial_rotate_left_step", "dial_rotate_left_slow", "dial_rotate_left_fast", "dial_rotate_right_step",
    "dial_rotate_right_slow", "dial_rotate_right_fast", "brightness_step_up", "brightness_step_down" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_28d39564c16a;
}  // namespace

extern const PreparedDefinition kDef_D8719514440937_8719514440999{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="8719514440937/8719514440999", .vendor="Philips",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::philips
