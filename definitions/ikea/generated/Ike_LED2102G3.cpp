// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Ikea LED2102G3 — auto-generated.
// TRADFRI bulb E26/E27, warm white, globe, clear, 440/450/470 lm
// z2m-source: ikea.ts #LED2102G3.
#include "definitions/_generic/_shared.hpp"
#include "definitions/ikea/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::ikea {
namespace {


constexpr const char* kModels_LED2102G3[] = { "TRADFRI bulb E27 WW G95 CL 470lm", "TRADFRI bulb E26 WW G95 CL 450lm", "TRADFRI bulb E26 WW G95 CL 440lm", "TRADFRI bulb E26 WW G95 CL 470lm" };

}  // namespace

extern const PreparedDefinition kDef_LED2102G3{
    .zigbee_models=kModels_LED2102G3, .zigbee_models_count=sizeof(kModels_LED2102G3)/sizeof(kModels_LED2102G3[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="LED2102G3", .vendor="Ikea",
    .meta=nullptr, .exposes=kExposesIkeaWhiteLight, .exposes_count=kExposesIkeaWhiteLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzIkeaWhiteLight, .from_zigbee_count=kFzIkeaWhiteLightCount,
    .to_zigbee=kTzIkeaWhiteLight, .to_zigbee_count=kTzIkeaWhiteLightCount,
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsIkeaWhiteLight,
    .bindings_count           = kBindingsIkeaWhiteLightCount,
    .reports                  = kReportsIkeaWhiteLight,
    .reports_count            = kReportsIkeaWhiteLightCount,
};

}  // namespace zhc::devices::ikea
