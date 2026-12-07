// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a LXN59-2S7LX1.0 — auto-generated.
// Smart light relay - 2 gang
// z2m-source: nue_3a.ts #LXN59-2S7LX1.0
//   m.deviceEndpoints({endpoints: {left: 1, right: 2}})
//   m.onOff({endpointNames: ["left", "right"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::nue_3a {
namespace {
const FzConverter* const kFz_LXN59_2S7LX1_0[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_LXN59_2S7LX1_0[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_LXN59_2S7LX1_0[] = { "LXN59-2S7LX1.0" };

constexpr ::zhc::EndpointLabel kEndpoints_LXN59_2S7LX1_0[] = { {"left", 1}, {"right", 2} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_LXN59_2S7LX1_0[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_LXN59_2S7LX1_0[] = { {1, 0x0006}, {2, 0x0006} };
constexpr ReportingSpec kReports_LXN59_2S7LX1_0[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr WhiteLabel kWhiteLabels_LXN59_2S7LX1_0[] = { {"Zemismart", "ZW-EU-02"} };
}  // namespace

extern const PreparedDefinition kDef_LXN59_2S7LX1_0{
    .zigbee_models=kModels_LXN59_2S7LX1_0, .zigbee_models_count=sizeof(kModels_LXN59_2S7LX1_0)/sizeof(kModels_LXN59_2S7LX1_0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="LXN59-2S7LX1.0", .vendor="Nue3a",
    .meta=nullptr, .exposes=kExposes_LXN59_2S7LX1_0, .exposes_count=sizeof(kExposes_LXN59_2S7LX1_0)/sizeof(kExposes_LXN59_2S7LX1_0[0]),
    .white_labels=kWhiteLabels_LXN59_2S7LX1_0, .white_labels_count=sizeof(kWhiteLabels_LXN59_2S7LX1_0)/sizeof(kWhiteLabels_LXN59_2S7LX1_0[0]),
    .from_zigbee=kFz_LXN59_2S7LX1_0, .from_zigbee_count=sizeof(kFz_LXN59_2S7LX1_0)/sizeof(kFz_LXN59_2S7LX1_0[0]),
    .to_zigbee=kTz_LXN59_2S7LX1_0, .to_zigbee_count=sizeof(kTz_LXN59_2S7LX1_0)/sizeof(kTz_LXN59_2S7LX1_0[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_LXN59_2S7LX1_0, .bindings_count=sizeof(kBindings_LXN59_2S7LX1_0)/sizeof(kBindings_LXN59_2S7LX1_0[0]),
    .reports=kReports_LXN59_2S7LX1_0, .reports_count=sizeof(kReports_LXN59_2S7LX1_0)/sizeof(kReports_LXN59_2S7LX1_0[0]),
    .endpoint_map=kEndpoints_LXN59_2S7LX1_0, .endpoint_map_count=sizeof(kEndpoints_LXN59_2S7LX1_0)/sizeof(kEndpoints_LXN59_2S7LX1_0[0]),
};

}  // namespace zhc::devices::nue_3a
