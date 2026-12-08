// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: DresdenElektronik FLS-H — hand-edited 2026-04-29c.
// Zigbee Light Link wireless electronic ballast (color + CT).
// z2m: m.light({colorTemp:[153,500], color:true})  → ColorCTLight.
// z2m-source: dresden_elektronik.ts #FLS-H.
#include "definitions/dresden_elektronik/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::dresden_elektronik {
namespace {
constexpr const char* kModels_FLS_H[] = { "FLS-H3" };
}  // namespace

// W3-T2: kExposesDresdenColorCTLight with this model's z2m m.light() meta / settings (PowerOnBehavior, ColorTempStartup).
const ::zhc::Expose kExposesDresdenColorCTLight_FLS_H[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      "mired", nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
// W3-T2: kFzDresdenColorCTLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzDresdenColorCTLight_FLS_H[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
// W3-T2: kTzDresdenColorCTLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzDresdenColorCTLight_FLS_H[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
extern const PreparedDefinition kDef_FLS_H{
    .zigbee_models=kModels_FLS_H, .zigbee_models_count=sizeof(kModels_FLS_H)/sizeof(kModels_FLS_H[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FLS-H", .vendor="DresdenElektronik",
    .meta=nullptr,
    .exposes=kExposesDresdenColorCTLight_FLS_H, .exposes_count=sizeof(kExposesDresdenColorCTLight_FLS_H) / sizeof(kExposesDresdenColorCTLight_FLS_H[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzDresdenColorCTLight_FLS_H, .from_zigbee_count=sizeof(kFzDresdenColorCTLight_FLS_H) / sizeof(kFzDresdenColorCTLight_FLS_H[0]),
    .to_zigbee=kTzDresdenColorCTLight_FLS_H, .to_zigbee_count=sizeof(kTzDresdenColorCTLight_FLS_H) / sizeof(kTzDresdenColorCTLight_FLS_H[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsDresdenColorCTLight, .bindings_count=kBindingsDresdenColorCTLightCount,
};

}  // namespace zhc::devices::dresden_elektronik
