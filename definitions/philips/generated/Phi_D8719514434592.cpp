// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Philips 8719514434592 — auto-generated.
// Hue Play gradient lightstrip for PC 3x 24/27
// z2m-source: philips.ts #8719514434592.
#include "definitions/_generic/_shared.hpp"
#include "definitions/philips/_shared.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D8719514434592[] = { "LCX007" };

}  // namespace

extern const PreparedDefinition kDef_D8719514434592{
    .zigbee_models           = kModels_D8719514434592,
    .zigbee_models_count     = sizeof(kModels_D8719514434592)/sizeof(kModels_D8719514434592[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "8719514434592",
    .vendor                  = "Philips",
    .meta                    = nullptr,
    .exposes                 = kExposesPhilipsGradientLight,
    .exposes_count           = kExposesPhilipsGradientLightCount,
    .white_labels            = nullptr,
    .white_labels_count      = 0,
    .from_zigbee             = kFzPhilipsColorCTLight,
    .from_zigbee_count       = kFzPhilipsColorCTLightCount,
    .to_zigbee               = kTzPhilipsGradientLight,
    .to_zigbee_count         = kTzPhilipsGradientLightCount,
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindingsPhilipsCTLight,
    .bindings_count          = kBindingsPhilipsCTLightCount,
};

}  // namespace zhc::devices::philips
