// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: MullerLicht MDGARD401 — auto-generated.
// tint Flores Gen2 garden light
// z2m-source: muller_licht.ts #MDGARD401.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/muller_licht/_shared.hpp"

namespace zhc::devices::muller_licht {
namespace {



// W3: not the MullerLichtColorCTLight bundle's light settings — z2m exposes color_temp_startup but no power_on_behavior for it.
const ::zhc::Expose kExposes_MDGARD401[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      "mired",  nullptr, nullptr, 0 },
    { "color_xy",   ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "color_hs",   ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
};
const ::zhc::FzConverter* const kFz_MDGARD401[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzColorTempStartup,
};
const ::zhc::TzConverter* const kTz_MDGARD401[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTempStartup,
};
}  // namespace

constexpr FingerprintPair kFp_MDGARD401[] = { {"Garden light", "MLI"} };

extern const PreparedDefinition kDef_MDGARD401{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MDGARD401", .vendor="MullerLicht",
    .meta=nullptr, .exposes=kExposes_MDGARD401, .exposes_count=sizeof(kExposes_MDGARD401) / sizeof(kExposes_MDGARD401[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MDGARD401, .from_zigbee_count=sizeof(kFz_MDGARD401) / sizeof(kFz_MDGARD401[0]),
    .to_zigbee=kTz_MDGARD401, .to_zigbee_count=sizeof(kTz_MDGARD401) / sizeof(kTz_MDGARD401[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsMullerLichtColorCTLight,
    .bindings_count           = kBindingsMullerLichtColorCTLightCount,
    .fingerprints=kFp_MDGARD401, .fingerprints_count=sizeof(kFp_MDGARD401)/sizeof(kFp_MDGARD401[0]),
};

}  // namespace zhc::devices::muller_licht
