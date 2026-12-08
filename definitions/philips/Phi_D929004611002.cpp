// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: hand-authored z2m v26.76.0 parity port (Phase B2 — graduated generated stub).
// Philips 929004611002 — Hue Flux Outdoor strip light (6m)
// z2m-source: philips.ts #929004611002
#include "definitions/_generic/_shared.hpp"
#include "definitions/philips/_shared.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D929004611002[] = { "929004610902", "929004611002", "929004611102" };
// 929004610902 (Hue Flux 5 m) joined in z2m v26.132.0 (R10 P2).
constexpr WhiteLabel kWL_D929004611002[] = { {"Philips", "929004610902"}, {"Philips", "929004611102"} };

}  // namespace

extern const PreparedDefinition kDef_D929004611002{
    .zigbee_models           = kModels_D929004611002,
    .zigbee_models_count     = sizeof(kModels_D929004611002)/sizeof(kModels_D929004611002[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "929004611002",
    .vendor                  = "Philips",
    .meta                    = nullptr,
    .exposes                 = kExposesPhilipsGradientLight,
    .exposes_count           = kExposesPhilipsGradientLightCount,
    .white_labels            = kWL_D929004611002,
    .white_labels_count      = 2,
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
