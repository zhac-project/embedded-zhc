// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ewelink ZB-SW05 — per-channel hand port (z2m v26.139.0 parity).
// Smart light switch - 5 gang
// z2m-source: ewelink.ts #ZB-SW05
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4, l5: 5}})
//   m.onOff({endpointNames: ["l1" … "l5"], configureReporting: false}), m.skipDefaultResponse()
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// configureReporting: false — z2m configures nothing; the genOnOff bind is kept from the port.
// m.skipDefaultResponse has no hub equivalent.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::ewelink {
namespace {
const FzConverter* const kFz_ZB_SW05[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_ZB_SW05[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_ZB_SW05[] = { "ZB-SW05" };

constexpr ::zhc::EndpointLabel kEndpoints_ZB_SW05[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"l5", 5} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
#define SW05_CHANNEL(n) \
    {"state_l" #n, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_l" #n, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_ZB_SW05[] = {
    SW05_CHANNEL(1), SW05_CHANNEL(2), SW05_CHANNEL(3), SW05_CHANNEL(4), SW05_CHANNEL(5),
};
#undef SW05_CHANNEL
constexpr BindingSpec kBindings_ZB_SW05[] = { {1, 0x0006} };
}  // namespace

extern const PreparedDefinition kDef_ZB_SW05{
    .zigbee_models=kModels_ZB_SW05, .zigbee_models_count=sizeof(kModels_ZB_SW05)/sizeof(kModels_ZB_SW05[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-SW05", .vendor="Ewelink",
    .meta=nullptr, .exposes=kExposes_ZB_SW05, .exposes_count=sizeof(kExposes_ZB_SW05)/sizeof(kExposes_ZB_SW05[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZB_SW05, .from_zigbee_count=sizeof(kFz_ZB_SW05)/sizeof(kFz_ZB_SW05[0]),
    .to_zigbee=kTz_ZB_SW05, .to_zigbee_count=sizeof(kTz_ZB_SW05)/sizeof(kTz_ZB_SW05[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZB_SW05, .bindings_count=sizeof(kBindings_ZB_SW05)/sizeof(kBindings_ZB_SW05[0]),
    .endpoint_map=kEndpoints_ZB_SW05, .endpoint_map_count=sizeof(kEndpoints_ZB_SW05)/sizeof(kEndpoints_ZB_SW05[0]),
};

}  // namespace zhc::devices::ewelink
