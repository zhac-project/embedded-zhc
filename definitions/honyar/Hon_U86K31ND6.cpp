// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Honyar U86K31ND6 — per-channel hand port (z2m v26.139.0 parity).
// 3 gang switch
// z2m-source: honyar.ts #U86K31ND6
//   m.deviceEndpoints({endpoints: {left: 1, center: 2, right: 3}})
//   m.onOff({endpointNames: ["left", "center", "right"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::honyar {
namespace {
const FzConverter* const kFz_U86K31ND6[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_U86K31ND6[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_U86K31ND6[] = { "00500c35" };

constexpr ::zhc::EndpointLabel kEndpoints_U86K31ND6[] = { {"left", 1}, {"center", 2}, {"right", 3} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_U86K31ND6[] = {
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
constexpr BindingSpec kBindings_U86K31ND6[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr ReportingSpec kReports_U86K31ND6[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_U86K31ND6{
    .zigbee_models=kModels_U86K31ND6, .zigbee_models_count=sizeof(kModels_U86K31ND6)/sizeof(kModels_U86K31ND6[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="U86K31ND6", .vendor="Honyar",
    .meta=nullptr, .exposes=kExposes_U86K31ND6, .exposes_count=sizeof(kExposes_U86K31ND6)/sizeof(kExposes_U86K31ND6[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_U86K31ND6, .from_zigbee_count=sizeof(kFz_U86K31ND6)/sizeof(kFz_U86K31ND6[0]),
    .to_zigbee=kTz_U86K31ND6, .to_zigbee_count=sizeof(kTz_U86K31ND6)/sizeof(kTz_U86K31ND6[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_U86K31ND6, .bindings_count=sizeof(kBindings_U86K31ND6)/sizeof(kBindings_U86K31ND6[0]),
    .reports=kReports_U86K31ND6, .reports_count=sizeof(kReports_U86K31ND6)/sizeof(kReports_U86K31ND6[0]),
    .endpoint_map=kEndpoints_U86K31ND6, .endpoint_map_count=sizeof(kEndpoints_U86K31ND6)/sizeof(kEndpoints_U86K31ND6[0]),
};

}  // namespace zhc::devices::honyar
