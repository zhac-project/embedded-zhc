// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Eglo 12242 (ESMLFzm_w6_TW) — ST64 adjustable-white filament bulb.
//
// z2m models it with m.light({colorTemp:{range:[153,454]}}). The generated
// def wired on/off + brightness only — the lightingColorCtrl (0x0300)
// color_temp report was dead. Re-wired to the eglo/_shared tunable-white
// bundle so color_temp decodes and sets.
//
// z2m-source: eglo.ts #12242.
#include "definitions/eglo/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::eglo {
namespace {
constexpr const char* kModels_D12242[] = { "ESMLFzm_w6_TW" };
constexpr WhiteLabel kWL_D12242[] = { {"EGLO", "12245"} };   // R10 R099d
}  // namespace

// W3-T2: kExposesEgloCTLight with this model's z2m m.light() meta / settings (CurrentLevelStartup).
const ::zhc::Expose kExposesEgloCTLight_D12242[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeCurrentLevelStartup,
};
// W3-T2: kFzEgloCTLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzEgloCTLight_D12242[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzLevelConfig,
};
// W3-T2: kTzEgloCTLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzEgloCTLight_D12242[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
};
extern const PreparedDefinition kDef_D12242{
    .zigbee_models=kModels_D12242, .zigbee_models_count=sizeof(kModels_D12242)/sizeof(kModels_D12242[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="12242", .vendor="Eglo",
    .meta=nullptr, .exposes=kExposesEgloCTLight_D12242, .exposes_count=sizeof(kExposesEgloCTLight_D12242) / sizeof(kExposesEgloCTLight_D12242[0]),
    .white_labels=kWL_D12242, .white_labels_count=1,
    .from_zigbee=kFzEgloCTLight_D12242, .from_zigbee_count=sizeof(kFzEgloCTLight_D12242) / sizeof(kFzEgloCTLight_D12242[0]),
    .to_zigbee=kTzEgloCTLight_D12242, .to_zigbee_count=sizeof(kTzEgloCTLight_D12242) / sizeof(kTzEgloCTLight_D12242[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kBindingsEgloCTLight,.bindings_count=kBindingsEgloCTLightCount,
};

}  // namespace zhc::devices::eglo
