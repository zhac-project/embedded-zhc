// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Ikea L1529 — auto-generated.
// FLOALT light panel, white spectrum, 60x60 cm
// z2m-source: ikea.ts #L1529.
#include "definitions/_generic/_shared.hpp"
#include "definitions/ikea/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::ikea {
namespace {


constexpr const char* kModels_L1529[] = { "FLOALT panel WS 60x60" };

}  // namespace

// W3-T2: kTzIkeaLight with this model's z2m m.light() meta / settings (turnsOffAtBrightness1).
const ::zhc::TzConverter* const kTzIkeaLight_L1529[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::generic::kTzColorOptionsExecuteIfOff,
};
extern const PreparedDefinition kDef_L1529{
    .zigbee_models=kModels_L1529, .zigbee_models_count=sizeof(kModels_L1529)/sizeof(kModels_L1529[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="L1529", .vendor="Ikea",
    .meta=nullptr, .exposes=kExposesIkeaLight, .exposes_count=kExposesIkeaLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzIkeaLight, .from_zigbee_count=kFzIkeaLightCount,
    .to_zigbee=kTzIkeaLight_L1529, .to_zigbee_count=sizeof(kTzIkeaLight_L1529) / sizeof(kTzIkeaLight_L1529[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsIkeaLight,
    .bindings_count           = kBindingsIkeaLightCount,
    .reports                  = kReportsIkeaLight,
    .reports_count            = kReportsIkeaLightCount,
};

}  // namespace zhc::devices::ikea
