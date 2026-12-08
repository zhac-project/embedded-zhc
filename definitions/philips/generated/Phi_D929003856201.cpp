// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Philips 929003856201 — auto-generated.
// Hue White Ambiance — dimmable white light
// z2m-source: philips.ts #929003856201.
#include "definitions/_generic/_shared.hpp"
#include "definitions/philips/hue_effects.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/philips/_shared.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D929003856201[] = { "LWA034" };

// W3: not the PhilipsCTLight bundle's light settings — z2m exposes power_on_behavior but no color_temp_startup for it.
const ::zhc::Expose kExposes_D929003856201[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
    kExposeHueEffectWhite,
    kExposeEffectSpeed,
    kExposeEffectColor,
};
const ::zhc::FzConverter* const kFz_D929003856201[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzPhilips2State,
};
const ::zhc::TzConverter* const kTz_D929003856201[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
};
}  // namespace

extern const PreparedDefinition kDef_D929003856201{
    .zigbee_models           = kModels_D929003856201,
    .zigbee_models_count     = sizeof(kModels_D929003856201)/sizeof(kModels_D929003856201[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "929003856201",
    .vendor                  = "Philips",
    .meta                    = nullptr,
    .exposes                 = kExposes_D929003856201,
    .exposes_count           = sizeof(kExposes_D929003856201) / sizeof(kExposes_D929003856201[0]),
    .white_labels            = nullptr,
    .white_labels_count      = 0,
    .from_zigbee             = kFz_D929003856201,
    .from_zigbee_count       = sizeof(kFz_D929003856201) / sizeof(kFz_D929003856201[0]),
    .to_zigbee               = kTz_D929003856201,
    .to_zigbee_count         = sizeof(kTz_D929003856201) / sizeof(kTz_D929003856201[0]),
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindingsPhilipsCTLight,
    .bindings_count          = kBindingsPhilipsCTLightCount,
};

}  // namespace zhc::devices::philips
