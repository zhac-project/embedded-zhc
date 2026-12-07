// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: LedTrading 9134 — per-channel hand port (z2m v26.139.0 parity).
// Powerstrip with 4 sockets and USB
// z2m-source: led_trading.ts #9134
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4, l5: 5}})
//   m.onOff({endpointNames: ["l1", "l2", "l3", "l4", "l5"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::led_trading {
namespace {
const FzConverter* const kFz_D9134[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_D9134[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_D9134[] = { "HK-LN-SOCKET-A", "HK-LN-SOCKET-EU-5" };

constexpr ::zhc::EndpointLabel kEndpoints_D9134[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"l5", 5} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_D9134[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l5", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_D9134[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006} };
constexpr ReportingSpec kReports_D9134[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {5, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_D9134{
    .zigbee_models=kModels_D9134, .zigbee_models_count=sizeof(kModels_D9134)/sizeof(kModels_D9134[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="9134", .vendor="LedTrading",
    .meta=nullptr, .exposes=kExposes_D9134, .exposes_count=sizeof(kExposes_D9134)/sizeof(kExposes_D9134[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D9134, .from_zigbee_count=sizeof(kFz_D9134)/sizeof(kFz_D9134[0]),
    .to_zigbee=kTz_D9134, .to_zigbee_count=sizeof(kTz_D9134)/sizeof(kTz_D9134[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D9134, .bindings_count=sizeof(kBindings_D9134)/sizeof(kBindings_D9134[0]),
    .reports=kReports_D9134, .reports_count=sizeof(kReports_D9134)/sizeof(kReports_D9134[0]),
    .endpoint_map=kEndpoints_D9134, .endpoint_map_count=sizeof(kEndpoints_D9134)/sizeof(kEndpoints_D9134[0]),
};

}  // namespace zhc::devices::led_trading
