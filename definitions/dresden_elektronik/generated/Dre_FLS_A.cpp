// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: DresdenElektronik FLS-A — per-channel hand port (z2m v26.139.0 parity).
// Zigbee controller for 1-10V/PWM
// z2m-source: dresden_elektronik.ts #FLS-A
//   m.deviceEndpoints({endpoints: {l1: 11, l2: 12, l3: 13, l4: 14}})
//   m.light({endpointNames: ["l1", "l2", "l3", "l4"]})   (effect, powerOnBehavior by default)
//
// Four channels on endpoints 11-14: state_lN, brightness_lN, effect_lN (genIdentify
// triggerEffect) and power_on_behavior_lN. m.light without configureReporting binds and
// reports nothing; the port bound endpoint 1, which this controller has not got.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::dresden_elektronik {
namespace {
const FzConverter* const kFz_FLS_A[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_FLS_A[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_FLS_A[] = { "FLS-A lp (1-10V)" };

constexpr ::zhc::EndpointLabel kEndpoints_FLS_A[] = { {"l1", 11}, {"l2", 12}, {"l3", 13}, {"l4", 14} };

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
#define FLS_CHANNEL(n) \
    {"state_l" #n, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_l" #n, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 254, 1}
#define FLS_SETTINGS(n) \
    {"effect_l" #n, ExposeType::Enum, Access::Set, nullptr, nullptr, kEffects, \
     sizeof(kEffects) / sizeof(kEffects[0])}, \
    {"power_on_behavior_l" #n, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_FLS_A[] = {
    FLS_CHANNEL(1), FLS_CHANNEL(2), FLS_CHANNEL(3), FLS_CHANNEL(4),
    FLS_SETTINGS(1), FLS_SETTINGS(2), FLS_SETTINGS(3), FLS_SETTINGS(4),
};
#undef FLS_CHANNEL
#undef FLS_SETTINGS

}  // namespace

extern const PreparedDefinition kDef_FLS_A{
    .zigbee_models=kModels_FLS_A, .zigbee_models_count=sizeof(kModels_FLS_A)/sizeof(kModels_FLS_A[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FLS-A", .vendor="DresdenElektronik",
    .meta=nullptr, .exposes=kExposes_FLS_A, .exposes_count=sizeof(kExposes_FLS_A)/sizeof(kExposes_FLS_A[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_FLS_A, .from_zigbee_count=sizeof(kFz_FLS_A)/sizeof(kFz_FLS_A[0]),
    .to_zigbee=kTz_FLS_A, .to_zigbee_count=sizeof(kTz_FLS_A)/sizeof(kTz_FLS_A[0]),
    .configure=nullptr, .on_event=nullptr,
    .endpoint_map       = kEndpoints_FLS_A,
    .endpoint_map_count = sizeof(kEndpoints_FLS_A)/sizeof(kEndpoints_FLS_A[0]),
};

}  // namespace zhc::devices::dresden_elektronik
