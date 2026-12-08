// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: hand-authored z2m v26.76.0 parity port (Phase B).
// Somfy 1241755 — Sonesse 28 WF Li-Ion roller shades (z2m v26.76.0 parity).
//
// z2m-source: somfy.ts #1241755. Graduated from the generated stub to add the
// third zigbeeModel spelling "Sonesse 28 WF Li-Ion Zebra" (delta v26.35->
// v26.76 added it to the def's zigbeeModel list). Converter surface unchanged:
// z2m uses m.battery() + m.windowCovering({controls:["lift"]}) -> battery/
// voltage report + cover lift position.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::somfy {
namespace {
const FzConverter* const kFz_D1241755[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzCoverPositionTiltZ2m,
};
const TzConverter* const kTz_D1241755[] = {
    &::zhc::generic::kTzCoverPositionZ2m,
    &::zhc::generic::kTzCoverState,
};
constexpr const char* kModels_D1241755[] = { "Sonesse 28 WF Li-Ion Roller", "Sonesse 28 WF Roller", "Sonesse 28 WF Li-Ion Zebra" };

}  // namespace

constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };   // z2m cover state (C3 fix round 1)
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates,
     sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0001},
    {1, 0x0102},
};

extern const PreparedDefinition kDef_D1241755{
    .zigbee_models=kModels_D1241755, .zigbee_models_count=sizeof(kModels_D1241755)/sizeof(kModels_D1241755[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="1241755", .vendor="Somfy",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D1241755, .from_zigbee_count=sizeof(kFz_D1241755)/sizeof(kFz_D1241755[0]),
    .to_zigbee=kTz_D1241755, .to_zigbee_count=sizeof(kTz_D1241755)/sizeof(kTz_D1241755[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::somfy
