// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Philips 3216331P5 — auto-generated.
// Hue white ambiance Aurelle rectangle panel light
// z2m-source: philips.ts #3216331P5.
#include "definitions/_generic/_shared.hpp"
#include "definitions/philips/_shared.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D3216331P5[] = { "LTC015" };

}  // namespace

extern const PreparedDefinition kDef_D3216331P5{
    .zigbee_models           = kModels_D3216331P5,
    .zigbee_models_count     = sizeof(kModels_D3216331P5)/sizeof(kModels_D3216331P5[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "3216331P5",
    .vendor                  = "Philips",
    .meta                    = nullptr,
    .exposes                 = kExposesPhilipsCTLightPlain,
    .exposes_count           = kExposesPhilipsCTLightPlainCount,
    .white_labels            = nullptr,
    .white_labels_count      = 0,
    .from_zigbee             = kFzPhilipsCTLightPlain,
    .from_zigbee_count       = kFzPhilipsCTLightPlainCount,
    .to_zigbee               = kTzPhilipsCTLightPlain,
    .to_zigbee_count         = kTzPhilipsCTLightPlainCount,
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindingsPhilipsCTLight,
    .bindings_count          = kBindingsPhilipsCTLightCount,
};

}  // namespace zhc::devices::philips
