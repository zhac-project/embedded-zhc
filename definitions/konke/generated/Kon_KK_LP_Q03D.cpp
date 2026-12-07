// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Konke KK-LP-Q03D — per-channel hand port (z2m v26.139.0 parity).
// Light years switch 3 gangs
// z2m-source: konke.ts #KK-LP-Q03D
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3}})
//   m.onOff({endpointNames: ["l1", "l2", "l3"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::konke {
namespace {
const FzConverter* const kFz_KK_LP_Q03D[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_KK_LP_Q03D[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_KK_LP_Q03D[] = { "3AFE292000068623" };

constexpr ::zhc::EndpointLabel kEndpoints_KK_LP_Q03D[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_KK_LP_Q03D[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_KK_LP_Q03D[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr ReportingSpec kReports_KK_LP_Q03D[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_KK_LP_Q03D{
    .zigbee_models=kModels_KK_LP_Q03D, .zigbee_models_count=sizeof(kModels_KK_LP_Q03D)/sizeof(kModels_KK_LP_Q03D[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="KK-LP-Q03D", .vendor="Konke",
    .meta=nullptr, .exposes=kExposes_KK_LP_Q03D, .exposes_count=sizeof(kExposes_KK_LP_Q03D)/sizeof(kExposes_KK_LP_Q03D[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_KK_LP_Q03D, .from_zigbee_count=sizeof(kFz_KK_LP_Q03D)/sizeof(kFz_KK_LP_Q03D[0]),
    .to_zigbee=kTz_KK_LP_Q03D, .to_zigbee_count=sizeof(kTz_KK_LP_Q03D)/sizeof(kTz_KK_LP_Q03D[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_KK_LP_Q03D, .bindings_count=sizeof(kBindings_KK_LP_Q03D)/sizeof(kBindings_KK_LP_Q03D[0]),
    .reports=kReports_KK_LP_Q03D, .reports_count=sizeof(kReports_KK_LP_Q03D)/sizeof(kReports_KK_LP_Q03D[0]),
    .endpoint_map=kEndpoints_KK_LP_Q03D, .endpoint_map_count=sizeof(kEndpoints_KK_LP_Q03D)/sizeof(kEndpoints_KK_LP_Q03D[0]),
};

}  // namespace zhc::devices::konke
