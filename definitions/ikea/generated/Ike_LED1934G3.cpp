// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Ikea LED1934G3 — auto-generated.
// TRADFRI bulb E26/E27, warm white, globe, clear, 250 lm
// z2m-source: ikea.ts #LED1934G3.
#include "definitions/_generic/_shared.hpp"
#include "definitions/ikea/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::ikea {
namespace {


constexpr const char* kModels_LED1934G3[] = { "TRADFRIbulbE27WWclear250lm", "TRADFRIbulbE26WWclear250lm" };

}  // namespace

// W3-T2: kTzIkeaWhiteLight with this model's z2m m.light() meta / settings (turnsOffAtBrightness1).
const ::zhc::TzConverter* const kTzIkeaWhiteLight_LED1934G3[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};
extern const PreparedDefinition kDef_LED1934G3{
    .zigbee_models=kModels_LED1934G3, .zigbee_models_count=sizeof(kModels_LED1934G3)/sizeof(kModels_LED1934G3[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="LED1934G3", .vendor="Ikea",
    .meta=nullptr, .exposes=kExposesIkeaWhiteLight, .exposes_count=kExposesIkeaWhiteLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzIkeaWhiteLight, .from_zigbee_count=kFzIkeaWhiteLightCount,
    .to_zigbee=kTzIkeaWhiteLight_LED1934G3, .to_zigbee_count=sizeof(kTzIkeaWhiteLight_LED1934G3) / sizeof(kTzIkeaWhiteLight_LED1934G3[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsIkeaWhiteLight,
    .bindings_count           = kBindingsIkeaWhiteLightCount,
    .reports                  = kReportsIkeaWhiteLight,
    .reports_count            = kReportsIkeaWhiteLightCount,
};

}  // namespace zhc::devices::ikea
