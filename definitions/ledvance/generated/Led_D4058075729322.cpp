// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Ledvance 4058075729322 — auto-generated.
// SMART+ Compact Outdoor Plug EU
// Bundle: OnOff (ON/OFF only).
// z2m-source: ledvance.ts #4058075729322.
#include "definitions/_generic/_shared.hpp"
#include "definitions/ledvance/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::ledvance {
namespace {

constexpr const char* kModels_D4058075729322[] = { "PLUG COMPACT EU T" };

}  // namespace

// W3-T2: kExposesLedvanceOnOff with this model's z2m m.light() meta / settings (PowerOnBehavior).
const ::zhc::Expose kExposesLedvanceOnOff_D4058075729322[] = {
    { "state", ::zhc::ExposeType::Binary, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
};
// W3-T2: kFzLedvanceOnOff with this model's z2m m.light() meta / settings (settings).
const ::zhc::FzConverter* const kFzLedvanceOnOff_D4058075729322[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
// W3-T2: kTzLedvanceOnOff with this model's z2m m.light() meta / settings (settings).
const ::zhc::TzConverter* const kTzLedvanceOnOff_D4058075729322[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
extern const PreparedDefinition kDef_D4058075729322{
    .zigbee_models=kModels_D4058075729322, .zigbee_models_count=sizeof(kModels_D4058075729322)/sizeof(kModels_D4058075729322[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4058075729322", .vendor="Ledvance",
    .meta=nullptr, .exposes=kExposesLedvanceOnOff_D4058075729322, .exposes_count=sizeof(kExposesLedvanceOnOff_D4058075729322) / sizeof(kExposesLedvanceOnOff_D4058075729322[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzLedvanceOnOff_D4058075729322, .from_zigbee_count=sizeof(kFzLedvanceOnOff_D4058075729322) / sizeof(kFzLedvanceOnOff_D4058075729322[0]),
    .to_zigbee=kTzLedvanceOnOff_D4058075729322, .to_zigbee_count=sizeof(kTzLedvanceOnOff_D4058075729322) / sizeof(kTzLedvanceOnOff_D4058075729322[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsLedvanceOnOff,
    .bindings_count           = kBindingsLedvanceOnOffCount,
};

}  // namespace zhc::devices::ledvance
