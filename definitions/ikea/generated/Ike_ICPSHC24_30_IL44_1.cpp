// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Ikea ICPSHC24-30-IL44-1 — auto-generated.
// SILVERGLANS LED driver, 30 w, IP44
// z2m-source: ikea.ts #ICPSHC24-30-IL44-1.
#include "definitions/_generic/_shared.hpp"
#include "definitions/ikea/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::ikea {
namespace {


constexpr const char* kModels_ICPSHC24_30_IL44_1[] = { "SILVERGLANS IP44 LED driver" };

}  // namespace

// W3-T2: kTzIkeaWhiteLight with this model's z2m m.light() meta / settings (turnsOffAtBrightness1).
const ::zhc::TzConverter* const kTzIkeaWhiteLight_ICPSHC24_30_IL44_1[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};
extern const PreparedDefinition kDef_ICPSHC24_30_IL44_1{
    .zigbee_models=kModels_ICPSHC24_30_IL44_1, .zigbee_models_count=sizeof(kModels_ICPSHC24_30_IL44_1)/sizeof(kModels_ICPSHC24_30_IL44_1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ICPSHC24-30-IL44-1", .vendor="Ikea",
    .meta=nullptr, .exposes=kExposesIkeaWhiteLight, .exposes_count=kExposesIkeaWhiteLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzIkeaWhiteLight, .from_zigbee_count=kFzIkeaWhiteLightCount,
    .to_zigbee=kTzIkeaWhiteLight_ICPSHC24_30_IL44_1, .to_zigbee_count=sizeof(kTzIkeaWhiteLight_ICPSHC24_30_IL44_1) / sizeof(kTzIkeaWhiteLight_ICPSHC24_30_IL44_1[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsIkeaWhiteLight,
    .bindings_count           = kBindingsIkeaWhiteLightCount,
    .reports                  = kReportsIkeaWhiteLight,
    .reports_count            = kReportsIkeaWhiteLightCount,
};

}  // namespace zhc::devices::ikea
