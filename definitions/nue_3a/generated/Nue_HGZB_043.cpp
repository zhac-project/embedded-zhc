// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a HGZB-043 — auto-generated.
// Smart light switch - 3 gang
// z2m-source: nue_3a.ts #HGZB-043
//   m.deviceEndpoints({endpoints: {top: 16, center: 17, bottom: 18}})
//   m.onOff({endpointNames: ["top", "center", "bottom"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
// The port bound genOnOff on endpoint 1, which this switch has not got.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::nue_3a {
namespace {
const FzConverter* const kFz_HGZB_043[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_HGZB_043[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_HGZB_043[] = { "FB56+ZSW1IKJ1.7", "FB56+ZSW1IKJ2.5", "FB56+ZSW1IKJ2.7" };

constexpr ::zhc::EndpointLabel kEndpoints_HGZB_043[] = { {"top", 16}, {"center", 17}, {"bottom", 18} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_HGZB_043[] = {
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_top", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_center", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_bottom", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_HGZB_043[] = { {16, 0x0006}, {17, 0x0006}, {18, 0x0006} };
constexpr ReportingSpec kReports_HGZB_043[] = {
    {16, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {17, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {18, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_HGZB_043{
    .zigbee_models=kModels_HGZB_043, .zigbee_models_count=sizeof(kModels_HGZB_043)/sizeof(kModels_HGZB_043[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HGZB-043", .vendor="Nue3a",
    .meta=nullptr, .exposes=kExposes_HGZB_043, .exposes_count=sizeof(kExposes_HGZB_043)/sizeof(kExposes_HGZB_043[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HGZB_043, .from_zigbee_count=sizeof(kFz_HGZB_043)/sizeof(kFz_HGZB_043[0]),
    .to_zigbee=kTz_HGZB_043, .to_zigbee_count=sizeof(kTz_HGZB_043)/sizeof(kTz_HGZB_043[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_HGZB_043, .bindings_count=sizeof(kBindings_HGZB_043)/sizeof(kBindings_HGZB_043[0]),
    .reports=kReports_HGZB_043, .reports_count=sizeof(kReports_HGZB_043)/sizeof(kReports_HGZB_043[0]),
    .endpoint_map=kEndpoints_HGZB_043, .endpoint_map_count=sizeof(kEndpoints_HGZB_043)/sizeof(kEndpoints_HGZB_043[0]),
    .default_endpoint=16,   // a bare key goes to z2m's first channel (no endpoint 1)
};

}  // namespace zhc::devices::nue_3a
