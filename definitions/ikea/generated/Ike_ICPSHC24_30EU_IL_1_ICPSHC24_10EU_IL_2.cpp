// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Ikea ICPSHC24-30EU-IL-1/ICPSHC24-10EU-IL-2 — auto-generated.
// TRADFRI LED driver, 30 w
// z2m-source: ikea.ts #ICPSHC24-30EU-IL-1/ICPSHC24-10EU-IL-2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/ikea/_shared.hpp"

namespace zhc::devices::ikea {
namespace {


constexpr const char* kModels_ICPSHC24_30EU_IL_1_ICPSHC24_10EU_IL_2[] = { "TRADFRI transformer 30W", "TRADFRI Driver 30W" };

}  // namespace

extern const PreparedDefinition kDef_ICPSHC24_30EU_IL_1_ICPSHC24_10EU_IL_2{
    .zigbee_models=kModels_ICPSHC24_30EU_IL_1_ICPSHC24_10EU_IL_2, .zigbee_models_count=sizeof(kModels_ICPSHC24_30EU_IL_1_ICPSHC24_10EU_IL_2)/sizeof(kModels_ICPSHC24_30EU_IL_1_ICPSHC24_10EU_IL_2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ICPSHC24-30EU-IL-1/ICPSHC24-10EU-IL-2", .vendor="Ikea",
    .meta=nullptr, .exposes=kExposesIkeaWhiteLight, .exposes_count=kExposesIkeaWhiteLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzIkeaWhiteLight, .from_zigbee_count=kFzIkeaWhiteLightCount,
    .to_zigbee=kTzIkeaWhiteLight, .to_zigbee_count=kTzIkeaWhiteLightCount,
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsIkeaLight,
    .bindings_count           = kBindingsIkeaLightCount,
    .reports                  = kReportsIkeaLight,
    .reports_count            = kReportsIkeaLightCount,
};

}  // namespace zhc::devices::ikea
