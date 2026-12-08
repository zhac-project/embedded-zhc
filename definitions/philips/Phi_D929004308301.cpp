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
};

}  // namespace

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
    .from_zigbee             = kFzPhilipsLight,
    .from_zigbee_count       = kFzPhilipsLightCount,
    .to_zigbee               = kTzPhilipsLight,
    .to_zigbee_count         = kTzPhilipsLightCount,
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindingsPhilipsLight,
    .bindings_count          = kBindingsPhilipsLightCount,
};

}  // namespace zhc::devices::philips
