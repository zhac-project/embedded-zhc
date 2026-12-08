// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Leviton DG3HL-1BW — m.light({powerOnBehavior: false}): no power_on_behavior (W3-T2).
// Indoor Decora smart Zigbee 3.0 certified plug-in dimmer
// z2m-source: leviton.ts #DG3HL-1BW.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ballast.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::leviton {
namespace {
const FzConverter* const kFz_DG3HL_1BW[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzLevelConfig,
    &::zhc::generic::kFzLightingBallast,
};
const TzConverter* const kTz_DG3HL_1BW[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::generic::kTzBallastMinimumLevel,
    &::zhc::generic::kTzBallastMaximumLevel,
    &::zhc::generic::kTzBallastPowerOnLevel,
};
constexpr const char* kModels_DG3HL_1BW[] = { "DG3HL" };

}  // namespace


constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposeOnTransitionTime,
    ::zhc::generic::kExposeOffTransitionTime,
    ::zhc::generic::kExposeExecuteIfOff,
    ::zhc::generic::kExposeOnLevel,
    ::zhc::generic::kExposeBallastMinimumLevel,
    ::zhc::generic::kExposeBallastMaximumLevel,
    ::zhc::generic::kExposeBallastPowerOnLevel,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
};
// --- end auto-generated block ---

extern const PreparedDefinition kDef_DG3HL_1BW{
    .zigbee_models=kModels_DG3HL_1BW, .zigbee_models_count=sizeof(kModels_DG3HL_1BW)/sizeof(kModels_DG3HL_1BW[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DG3HL-1BW", .vendor="Leviton",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_DG3HL_1BW, .from_zigbee_count=sizeof(kFz_DG3HL_1BW)/sizeof(kFz_DG3HL_1BW[0]),
    .to_zigbee=kTz_DG3HL_1BW, .to_zigbee_count=sizeof(kTz_DG3HL_1BW)/sizeof(kTz_DG3HL_1BW[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::leviton
