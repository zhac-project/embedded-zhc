// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Envilar 2CH-ZG-BOX-RELAY — per-channel hand port (z2m v26.139.0 parity).
// 2 channel box relay
// z2m-source: envilar.ts #2CH-ZG-BOX-RELAY
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.onOff({endpointNames: ["l1", "l2"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::envilar {
namespace {
const FzConverter* const kFz_D2CH_ZG_BOX_RELAY[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_D2CH_ZG_BOX_RELAY[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_D2CH_ZG_BOX_RELAY[] = { "2CH-ZG-BOX-RELAY" };

constexpr ::zhc::EndpointLabel kEndpoints_D2CH_ZG_BOX_RELAY[] = { {"l1", 1}, {"l2", 2} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_D2CH_ZG_BOX_RELAY[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_D2CH_ZG_BOX_RELAY[] = { {1, 0x0006}, {2, 0x0006} };
constexpr ReportingSpec kReports_D2CH_ZG_BOX_RELAY[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_D2CH_ZG_BOX_RELAY{
    .zigbee_models=kModels_D2CH_ZG_BOX_RELAY, .zigbee_models_count=sizeof(kModels_D2CH_ZG_BOX_RELAY)/sizeof(kModels_D2CH_ZG_BOX_RELAY[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="2CH-ZG-BOX-RELAY", .vendor="Envilar",
    .meta=nullptr, .exposes=kExposes_D2CH_ZG_BOX_RELAY, .exposes_count=sizeof(kExposes_D2CH_ZG_BOX_RELAY)/sizeof(kExposes_D2CH_ZG_BOX_RELAY[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D2CH_ZG_BOX_RELAY, .from_zigbee_count=sizeof(kFz_D2CH_ZG_BOX_RELAY)/sizeof(kFz_D2CH_ZG_BOX_RELAY[0]),
    .to_zigbee=kTz_D2CH_ZG_BOX_RELAY, .to_zigbee_count=sizeof(kTz_D2CH_ZG_BOX_RELAY)/sizeof(kTz_D2CH_ZG_BOX_RELAY[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D2CH_ZG_BOX_RELAY, .bindings_count=sizeof(kBindings_D2CH_ZG_BOX_RELAY)/sizeof(kBindings_D2CH_ZG_BOX_RELAY[0]),
    .reports=kReports_D2CH_ZG_BOX_RELAY, .reports_count=sizeof(kReports_D2CH_ZG_BOX_RELAY)/sizeof(kReports_D2CH_ZG_BOX_RELAY[0]),
    .endpoint_map=kEndpoints_D2CH_ZG_BOX_RELAY, .endpoint_map_count=sizeof(kEndpoints_D2CH_ZG_BOX_RELAY)/sizeof(kEndpoints_D2CH_ZG_BOX_RELAY[0]),
};

}  // namespace zhc::devices::envilar
