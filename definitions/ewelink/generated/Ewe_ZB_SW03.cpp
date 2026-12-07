// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ewelink ZB-SW03 — per-channel hand port (z2m v26.139.0 parity).
// Smart light switch - 3 gang
// z2m-source: ewelink.ts #ZB-SW03
//   m.deviceEndpoints({endpoints: {left: 1, center: 2, right: 3}})
//   m.onOff({configureReporting: false, endpointNames: ["left", "center", "right"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// configureReporting: false — z2m configures nothing; the genOnOff bind is kept from the port.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::ewelink {
namespace {
const FzConverter* const kFz_ZB_SW03[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_ZB_SW03[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_ZB_SW03[] = { "ZB-SW03" };

constexpr ::zhc::EndpointLabel kEndpoints_ZB_SW03[] = { {"left", 1}, {"center", 2}, {"right", 3} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_ZB_SW03[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_center", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_ZB_SW03[] = { {1, 0x0006} };
}  // namespace

extern const PreparedDefinition kDef_ZB_SW03{
    .zigbee_models=kModels_ZB_SW03, .zigbee_models_count=sizeof(kModels_ZB_SW03)/sizeof(kModels_ZB_SW03[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-SW03", .vendor="Ewelink",
    .meta=nullptr, .exposes=kExposes_ZB_SW03, .exposes_count=sizeof(kExposes_ZB_SW03)/sizeof(kExposes_ZB_SW03[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZB_SW03, .from_zigbee_count=sizeof(kFz_ZB_SW03)/sizeof(kFz_ZB_SW03[0]),
    .to_zigbee=kTz_ZB_SW03, .to_zigbee_count=sizeof(kTz_ZB_SW03)/sizeof(kTz_ZB_SW03[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZB_SW03, .bindings_count=sizeof(kBindings_ZB_SW03)/sizeof(kBindings_ZB_SW03[0]),
    .endpoint_map=kEndpoints_ZB_SW03, .endpoint_map_count=sizeof(kEndpoints_ZB_SW03)/sizeof(kEndpoints_ZB_SW03[0]),
};

}  // namespace zhc::devices::ewelink
