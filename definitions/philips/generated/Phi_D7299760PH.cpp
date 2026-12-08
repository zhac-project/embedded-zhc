// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Philips 7299760PH — auto-generated.
// Hue Bloom
// z2m-source: philips.ts #7299760PH.
#include "definitions/_generic/_shared.hpp"
#include "definitions/philips/_shared.hpp"
#include "definitions/philips/hue_effects.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D7299760PH[] = { "LLC012", "LLC011", "LLC013" };

}  // namespace

// W3-T2: kExposesPhilipsColorLight with this model's z2m m.light() meta / settings (ColorTempStartup).
const ::zhc::Expose kExposesPhilipsColorLight_D7299760PH[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
    kExposeHueEffectColor,
    kExposeEffectSpeed,
    kExposeEffectColor,
    ::zhc::generic::kExposeColorTempStartup,
};
// W3-T2: kFzPhilipsColorLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzPhilipsColorLight_D7299760PH[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzPhilips2State,
    &::zhc::generic::kFzColorTempStartup,
};
// W3-T2: kTzPhilipsColorLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzPhilipsColorLight_D7299760PH[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
    &::zhc::generic::kTzColorTempStartup,
};
extern const PreparedDefinition kDef_D7299760PH{
    .zigbee_models           = kModels_D7299760PH,
    .zigbee_models_count     = sizeof(kModels_D7299760PH)/sizeof(kModels_D7299760PH[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "7299760PH",
    .vendor                  = "Philips",
    .meta                    = nullptr,
    .exposes                 = kExposesPhilipsColorLight_D7299760PH,
    .exposes_count           = sizeof(kExposesPhilipsColorLight_D7299760PH) / sizeof(kExposesPhilipsColorLight_D7299760PH[0]),
    .white_labels            = nullptr,
    .white_labels_count      = 0,
    .from_zigbee             = kFzPhilipsColorLight_D7299760PH,
    .from_zigbee_count       = sizeof(kFzPhilipsColorLight_D7299760PH) / sizeof(kFzPhilipsColorLight_D7299760PH[0]),
    .to_zigbee               = kTzPhilipsColorLight_D7299760PH,
    .to_zigbee_count         = sizeof(kTzPhilipsColorLight_D7299760PH) / sizeof(kTzPhilipsColorLight_D7299760PH[0]),
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindingsPhilipsCTLight,
    .bindings_count          = kBindingsPhilipsCTLightCount,
};

}  // namespace zhc::devices::philips
