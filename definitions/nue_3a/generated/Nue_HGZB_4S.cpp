// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a HGZB-4S — auto-generated.
// Smart light switch - 4 gang v2.0
// z2m-source: nue_3a.ts #HGZB-4S
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4}})
//   m.onOff({endpointNames: ["l1", "l2", "l3", "l4"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::nue_3a {
namespace {
const FzConverter* const kFz_HGZB_4S[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_HGZB_4S[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_HGZB_4S[] = { "LXN-4S27LX1.0" };

constexpr ::zhc::EndpointLabel kEndpoints_HGZB_4S[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_HGZB_4S[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_HGZB_4S[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006} };
constexpr ReportingSpec kReports_HGZB_4S[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_HGZB_4S{
    .zigbee_models=kModels_HGZB_4S, .zigbee_models_count=sizeof(kModels_HGZB_4S)/sizeof(kModels_HGZB_4S[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HGZB-4S", .vendor="Nue3a",
    .meta=nullptr, .exposes=kExposes_HGZB_4S, .exposes_count=sizeof(kExposes_HGZB_4S)/sizeof(kExposes_HGZB_4S[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HGZB_4S, .from_zigbee_count=sizeof(kFz_HGZB_4S)/sizeof(kFz_HGZB_4S[0]),
    .to_zigbee=kTz_HGZB_4S, .to_zigbee_count=sizeof(kTz_HGZB_4S)/sizeof(kTz_HGZB_4S[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_HGZB_4S, .bindings_count=sizeof(kBindings_HGZB_4S)/sizeof(kBindings_HGZB_4S[0]),
    .reports=kReports_HGZB_4S, .reports_count=sizeof(kReports_HGZB_4S)/sizeof(kReports_HGZB_4S[0]),
    .endpoint_map=kEndpoints_HGZB_4S, .endpoint_map_count=sizeof(kEndpoints_HGZB_4S)/sizeof(kEndpoints_HGZB_4S[0]),
};

}  // namespace zhc::devices::nue_3a
