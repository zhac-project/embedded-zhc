// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Feibit SLS301ZB_3 — per-channel hand port (z2m v26.139.0 parity).
// Smart light switch - 3 gang
// z2m-source: feibit.ts #SLS301ZB_3
//   m.deviceEndpoints({endpoints: {left: 16, center: 17, right: 18}})
//   m.onOff({endpointNames: ["left", "center", "right"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
// The port bound genOnOff on endpoint 1, which this switch has not got.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::feibit {
namespace {
const FzConverter* const kFz_SLS301ZB_3[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_SLS301ZB_3[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_SLS301ZB_3[] = { "FB56+ZSW1IKJ2.2", "FB56+ZSW1IKJ1.1" };

constexpr ::zhc::EndpointLabel kEndpoints_SLS301ZB_3[] = { {"left", 16}, {"center", 17}, {"right", 18} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_SLS301ZB_3[] = {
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
constexpr BindingSpec kBindings_SLS301ZB_3[] = { {16, 0x0006}, {17, 0x0006}, {18, 0x0006} };
constexpr ReportingSpec kReports_SLS301ZB_3[] = {
    {16, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {17, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {18, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_SLS301ZB_3{
    .zigbee_models=kModels_SLS301ZB_3, .zigbee_models_count=sizeof(kModels_SLS301ZB_3)/sizeof(kModels_SLS301ZB_3[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SLS301ZB_3", .vendor="Feibit",
    .meta=nullptr, .exposes=kExposes_SLS301ZB_3, .exposes_count=sizeof(kExposes_SLS301ZB_3)/sizeof(kExposes_SLS301ZB_3[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SLS301ZB_3, .from_zigbee_count=sizeof(kFz_SLS301ZB_3)/sizeof(kFz_SLS301ZB_3[0]),
    .to_zigbee=kTz_SLS301ZB_3, .to_zigbee_count=sizeof(kTz_SLS301ZB_3)/sizeof(kTz_SLS301ZB_3[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SLS301ZB_3, .bindings_count=sizeof(kBindings_SLS301ZB_3)/sizeof(kBindings_SLS301ZB_3[0]),
    .reports=kReports_SLS301ZB_3, .reports_count=sizeof(kReports_SLS301ZB_3)/sizeof(kReports_SLS301ZB_3[0]),
    .endpoint_map=kEndpoints_SLS301ZB_3, .endpoint_map_count=sizeof(kEndpoints_SLS301ZB_3)/sizeof(kEndpoints_SLS301ZB_3[0]),
};

}  // namespace zhc::devices::feibit
