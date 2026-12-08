// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: hand-authored z2m v26.76.0 parity port (Phase A).
// Philips 929004308301 — Hue Turaco outdoor wall light
// z2m-source: philips.ts #929004308301
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/philips/_shared.hpp"
#include "definitions/philips/hue_effects.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D929004308301[] = { "929004308301" };

// W4: the PhilipsLight bundle's rows, with z2m's colour effect list (philips.m.light({colorTemp, color})); the
// rest of its colour surface is W3-T2's.
constexpr Expose kExposes_D929004308301[] = {
    { "state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
    kExposeHueEffectColor,
    kExposeEffectSpeed,
    kExposeEffectColor,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 50, 1000},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};

}  // namespace

// W3-T2: kFzPhilipsLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzPhilipsLight_D929004308301[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzPhilips2State,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
};
// W3-T2: kTzPhilipsLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzPhilipsLight_D929004308301[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzColorTempStartup,
};
// W3-T2: colour temperature now handled by the definition itself (color_temp_startup), so it binds 0x0300
// as the hub's fill-in did.
const ::zhc::BindingSpec kBindings_D929004308301[] = {
    { 1, 0x0006 }, { 1, 0x0008 }, { 1, 0x0300 },
};
extern const PreparedDefinition kDef_D929004308301{
    .zigbee_models           = kModels_D929004308301,
    .zigbee_models_count     = sizeof(kModels_D929004308301)/sizeof(kModels_D929004308301[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "929004308301",
    .vendor                  = "Philips",
    .meta                    = nullptr,
    .exposes                 = kExposes_D929004308301,
    .exposes_count           = sizeof(kExposes_D929004308301) / sizeof(kExposes_D929004308301[0]),
    .white_labels            = nullptr,
    .white_labels_count      = 0,
    .from_zigbee             = kFzPhilipsLight_D929004308301,
    .from_zigbee_count       = sizeof(kFzPhilipsLight_D929004308301) / sizeof(kFzPhilipsLight_D929004308301[0]),
    .to_zigbee               = kTzPhilipsLight_D929004308301,
    .to_zigbee_count         = sizeof(kTzPhilipsLight_D929004308301) / sizeof(kTzPhilipsLight_D929004308301[0]),
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindings_D929004308301,
    .bindings_count          = sizeof(kBindings_D929004308301) / sizeof(kBindings_D929004308301[0]),
};

}  // namespace zhc::devices::philips
