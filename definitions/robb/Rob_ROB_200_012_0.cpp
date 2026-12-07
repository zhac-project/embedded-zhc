// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: ROBB ROB_200-012-0 dual phase-cut dimmer.
// z2m-source: robb.ts #ROB_200-012-0
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}}), m.light({endpointNames: ["l1", "l2"], configureReporting: true})
//
// Per channel: state_lN, brightness_lN, effect_lN (genIdentify triggerEffect) and
// power_on_behavior_lN. Configure: genOnOff + genLevelCtrl bound on both, onOff {0, 65000, 1} and
// currentLevel {5 s, 65000, 1} reported.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::robb {
namespace {
const FzConverter* const kFz_ROB_200_012_0[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_ROB_200_012_0[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_ROB_200_012_0[] = { "ROB_200-012-0" };
constexpr ::zhc::EndpointLabel kEndpoints_ROB_200_012_0[] = { {"l1", 1}, {"l2", 2} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
constexpr Expose kExposes_ROB_200_012_0[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"effect_l1", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"effect_l2", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_ROB_200_012_0[] = { {1, 0x0006}, {1, 0x0008}, {2, 0x0006}, {2, 0x0008} };
constexpr ReportingSpec kReports_ROB_200_012_0[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {2, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_ROB_200_012_0{
    .zigbee_models=kModels_ROB_200_012_0, .zigbee_models_count=sizeof(kModels_ROB_200_012_0)/sizeof(kModels_ROB_200_012_0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ROB_200-012-0", .vendor="Robb",
    .meta=nullptr, .exposes=kExposes_ROB_200_012_0, .exposes_count=sizeof(kExposes_ROB_200_012_0)/sizeof(kExposes_ROB_200_012_0[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ROB_200_012_0, .from_zigbee_count=sizeof(kFz_ROB_200_012_0)/sizeof(kFz_ROB_200_012_0[0]),
    .to_zigbee=kTz_ROB_200_012_0, .to_zigbee_count=sizeof(kTz_ROB_200_012_0)/sizeof(kTz_ROB_200_012_0[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ROB_200_012_0, .bindings_count=sizeof(kBindings_ROB_200_012_0)/sizeof(kBindings_ROB_200_012_0[0]),
    .reports=kReports_ROB_200_012_0, .reports_count=sizeof(kReports_ROB_200_012_0)/sizeof(kReports_ROB_200_012_0[0]),
    .endpoint_map=kEndpoints_ROB_200_012_0, .endpoint_map_count=sizeof(kEndpoints_ROB_200_012_0)/sizeof(kEndpoints_ROB_200_012_0[0]),
};

}  // namespace zhc::devices::robb
