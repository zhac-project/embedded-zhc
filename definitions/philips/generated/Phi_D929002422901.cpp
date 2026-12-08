// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Philips 929002422901 — auto-generated.
// Hue Play gradient lightstrip 75
// z2m-source: philips.ts #929002422901.
#include "definitions/_generic/_shared.hpp"
#include "definitions/philips/_shared.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D929002422901[] = { "LCX003" };

}  // namespace

extern const PreparedDefinition kDef_D929002422901{
    .zigbee_models           = kModels_D929002422901,
    .zigbee_models_count     = sizeof(kModels_D929002422901)/sizeof(kModels_D929002422901[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "929002422901",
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
