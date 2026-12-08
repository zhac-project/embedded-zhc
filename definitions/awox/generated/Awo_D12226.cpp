// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Awox 12226 — hand-rewritten to use awox/_shared Light bundle.
// Dimmable filament lamp (m.light()).
// z2m-source: awox.ts #12226.
#include "definitions/_generic/_shared.hpp"
#include "definitions/awox/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::awox {
namespace {

constexpr const char* kModels_D12226[] = { "ESMLFzm_w6_Dimm" };
constexpr WhiteLabel kWL_D12226[] = { {"EGLO", "12226"}, {"EGLO", "12224"} };   // R10 R099a

}  // namespace

// W3-T2: kExposesAwoxLight with this model's z2m m.light() meta / settings (CurrentLevelStartup).
const ::zhc::Expose kExposesAwoxLight_D12226[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeCurrentLevelStartup,
};
// W3-T2: kFzAwoxLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzAwoxLight_D12226[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzLevelConfig,
};
// W3-T2: kTzAwoxLight with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzAwoxLight_D12226[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};
extern const PreparedDefinition kDef_D12226{
    .zigbee_models=kModels_D12226, .zigbee_models_count=sizeof(kModels_D12226)/sizeof(kModels_D12226[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="12226", .vendor="Awox",
    .meta=nullptr,
    .exposes=kExposesAwoxLight_D12226, .exposes_count=sizeof(kExposesAwoxLight_D12226) / sizeof(kExposesAwoxLight_D12226[0]),
    .white_labels=kWL_D12226, .white_labels_count=2,
    .from_zigbee=kFzAwoxLight_D12226, .from_zigbee_count=sizeof(kFzAwoxLight_D12226) / sizeof(kFzAwoxLight_D12226[0]),
    .to_zigbee=kTzAwoxLight_D12226, .to_zigbee_count=sizeof(kTzAwoxLight_D12226) / sizeof(kTzAwoxLight_D12226[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsAwoxLight, .bindings_count=kBindingsAwoxLightCount,
};

}  // namespace zhc::devices::awox
