// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: MullerLicht 404062 — auto-generated.
// Kea RGB+CCT
// z2m-source: muller_licht.ts #404062.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/muller_licht/_shared.hpp"

namespace zhc::devices::muller_licht {
namespace {


constexpr const char* kModels_D404062[] = { "TS0505B" };
constexpr const char* kManus_D404062[] = { "_TZ3210_mntza0sw", "_TZ3210_r0vzq1oj" };
// W3: not the MullerLichtColorCTLight bundle's light settings — z2m exposes neither power_on_behavior nor color_temp_startup for it.
const ::zhc::Expose kExposes_D404062[] = {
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
};
const ::zhc::FzConverter* const kFz_D404062[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
};
const ::zhc::TzConverter* const kTz_D404062[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorRedFix,
};
}  // namespace

extern const PreparedDefinition kDef_D404062{
    .zigbee_models=kModels_D404062, .zigbee_models_count=sizeof(kModels_D404062)/sizeof(kModels_D404062[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_D404062, .manufacturer_names_count=sizeof(kManus_D404062)/sizeof(kManus_D404062[0]),
    .model="404062", .vendor="MullerLicht",
    .meta=nullptr, .exposes=kExposes_D404062, .exposes_count=sizeof(kExposes_D404062) / sizeof(kExposes_D404062[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D404062, .from_zigbee_count=sizeof(kFz_D404062) / sizeof(kFz_D404062[0]),
    .to_zigbee=kTz_D404062, .to_zigbee_count=sizeof(kTz_D404062) / sizeof(kTz_D404062[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsMullerLichtColorCTLight,
    .bindings_count           = kBindingsMullerLichtColorCTLightCount,
};

}  // namespace zhc::devices::muller_licht
