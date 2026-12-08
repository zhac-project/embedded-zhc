// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Paulmann 500.47 — hand-rewritten to use shared ColorCTLight bundle.
// SmartHome Zigbee MaxLED RGBW controller
// z2m-source: paulmann.ts #500.47.
#include "definitions/_generic/_shared.hpp"
#include "definitions/paulmann/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::paulmann {
namespace {
constexpr const char* kModels_D500_47[] = { "500.47" };
}  // namespace

// W3-T2: kTzPaulmannColorCTLight with this model's z2m m.light() meta / settings (enhancedHue + applyRedFix).
const ::zhc::TzConverter* const kTzPaulmannColorCTLight_D500_47[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHueRedFix,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
extern const PreparedDefinition kDef_D500_47{
    .zigbee_models=kModels_D500_47, .zigbee_models_count=sizeof(kModels_D500_47)/sizeof(kModels_D500_47[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="500.47", .vendor="Paulmann",
    .meta=nullptr, .exposes=kExposesPaulmannColorCTLight, .exposes_count=kExposesPaulmannColorCTLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzPaulmannColorCTLight, .from_zigbee_count=kFzPaulmannColorCTLightCount,
    .to_zigbee=kTzPaulmannColorCTLight_D500_47, .to_zigbee_count=sizeof(kTzPaulmannColorCTLight_D500_47) / sizeof(kTzPaulmannColorCTLight_D500_47[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsPaulmannColorCTLight, .bindings_count=kBindingsPaulmannColorCTLightCount,
};

}  // namespace zhc::devices::paulmann
