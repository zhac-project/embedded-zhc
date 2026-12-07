// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Gewiss GWA1522 — per-channel hand port (z2m v26.139.0 parity).
// Switch actuator 2 channels with input
// z2m-source: gewiss.ts #GWA1522
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.onOff({endpointNames: ["l1", "l2"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::gewiss {
namespace {
const FzConverter* const kFz_GWA1522[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_GWA1522[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_GWA1522[] = { "GWA1522_Actuator_2_CH" };

constexpr ::zhc::EndpointLabel kEndpoints_GWA1522[] = { {"l1", 1}, {"l2", 2} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_GWA1522[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_GWA1522[] = { {1, 0x0006}, {2, 0x0006} };
constexpr ReportingSpec kReports_GWA1522[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_GWA1522{
    .zigbee_models=kModels_GWA1522, .zigbee_models_count=sizeof(kModels_GWA1522)/sizeof(kModels_GWA1522[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GWA1522", .vendor="Gewiss",
    .meta=nullptr, .exposes=kExposes_GWA1522, .exposes_count=sizeof(kExposes_GWA1522)/sizeof(kExposes_GWA1522[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_GWA1522, .from_zigbee_count=sizeof(kFz_GWA1522)/sizeof(kFz_GWA1522[0]),
    .to_zigbee=kTz_GWA1522, .to_zigbee_count=sizeof(kTz_GWA1522)/sizeof(kTz_GWA1522[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_GWA1522, .bindings_count=sizeof(kBindings_GWA1522)/sizeof(kBindings_GWA1522[0]),
    .reports=kReports_GWA1522, .reports_count=sizeof(kReports_GWA1522)/sizeof(kReports_GWA1522[0]),
    .endpoint_map=kEndpoints_GWA1522, .endpoint_map_count=sizeof(kEndpoints_GWA1522)/sizeof(kEndpoints_GWA1522[0]),
};

}  // namespace zhc::devices::gewiss
