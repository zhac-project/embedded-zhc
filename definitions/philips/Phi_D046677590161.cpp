// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: hand-authored z2m v26.76.0 parity port (Phase B2 — graduated generated stub).
// Philips 046677590161 — Hue Play wall washer
// z2m-source: philips.ts #046677590161
#include "definitions/_generic/_shared.hpp"
#include "definitions/philips/_shared.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D046677590161[] = { "LGT009", "LGT010", "LGT012", "LGT016", "046677590161", "046677590130", "LGT011" };

}  // namespace

extern const PreparedDefinition kDef_D046677590161{
    .zigbee_models           = kModels_D046677590161,
    .zigbee_models_count     = sizeof(kModels_D046677590161)/sizeof(kModels_D046677590161[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "046677590161",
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
