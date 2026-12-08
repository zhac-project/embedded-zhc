// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Philips 912401483126 — auto-generated.
// Signify rectangle panel light
// z2m-source: philips.ts #912401483126.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/philips/_shared.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D912401483126[] = { "Xi InterAct" };

// W3: not the PhilipsCTLight bundle's light settings — m.light, not philips.m.light: no turnsOffAtBrightness1.
const ::zhc::TzConverter* const kTz_D912401483126[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzEffect,   // W4: e.effect() (m.light effect: true)
};
}  // namespace

extern const PreparedDefinition kDef_D912401483126{
    .zigbee_models           = kModels_D912401483126,
    .zigbee_models_count     = sizeof(kModels_D912401483126)/sizeof(kModels_D912401483126[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "912401483126",
    .vendor                  = "Philips",
    .meta                    = nullptr,
    .exposes                 = kExposesPhilipsCTLightPlain,
    .exposes_count           = kExposesPhilipsCTLightPlainCount,
    .white_labels            = nullptr,
    .white_labels_count      = 0,
    .from_zigbee             = kFzPhilipsCTLightPlain,
    .from_zigbee_count       = kFzPhilipsCTLightPlainCount,
    .to_zigbee               = kTz_D912401483126,
    .to_zigbee_count         = sizeof(kTz_D912401483126) / sizeof(kTz_D912401483126[0]),
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindingsPhilipsCTLight,
    .bindings_count          = kBindingsPhilipsCTLightCount,
};

}  // namespace zhc::devices::philips
