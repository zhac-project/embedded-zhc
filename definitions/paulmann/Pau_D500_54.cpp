// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Paulmann 500.54 SmartHome E27 bulb opal 7.5 W, RGB + tunable white 2700-6500 K.
// z2m identifies it by the fingerprint modelID "RGBW light " / manufacturerName "Paulmann Licht GmbH "
// (both with a trailing space; priority 1 over 50049/500.63's zigbeeModel "RGBW light"). The hub keeps
// the spaces, so the exact pair matches here first; before, the modelID fell through to 50049/500.63 by
// substring.
// z2m: m.identify(); m.light({powerOnBehavior: false, colorTemp: {range: [153, 370], startup: false},
//   color: {modes: ["xy", "hs"], enhancedHue: true}}) — state, brightness, color_temp, colour (xy + hs,
//   flattened to color_x / color_y / hue / saturation), effect (with colorloop); hs writes as
//   enhancedMoveToHueAndSaturation. No configure binds or reports (m.light configureReporting false).
// Deferred: identify (round class), the configure read of the colour capabilities.
// z2m-source: paulmann.ts #500.54
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::paulmann {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = { &g::kFzOnOff, &g::kFzBrightness, &g::kFzColor };
const TzConverter* const kTz[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzColorTemp, &g::kTzColorEnhancedHue, &g::kTzEffect,
    &g::kTzEffectColorLoop, &g::kTzBrightnessMove, &g::kTzBrightnessStep, &g::kTzColorTempMove,
    &g::kTzColorTempStep, &g::kTzHueSatMove, &g::kTzHueSatStep,
};
constexpr const char* kEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, nullptr, kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
};
constexpr FingerprintPair kFp[] = { {"RGBW light ", "Paulmann Licht GmbH "} };
}  // namespace

extern const PreparedDefinition kDef_D500_54{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="500.54", .vendor="Paulmann",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .fingerprints=kFp, .fingerprints_count=sizeof(kFp)/sizeof(kFp[0]),
};

}  // namespace zhc::devices::paulmann
