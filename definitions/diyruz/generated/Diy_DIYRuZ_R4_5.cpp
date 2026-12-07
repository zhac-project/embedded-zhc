// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Diyruz DIYRuZ_R4_5 — per-channel hand port (z2m v26.139.0 parity).
// DiY 4 Relays + 4 switches + 1 buzzer
// z2m-source: diyruz.ts #DIYRuZ_R4_5
//   m.deviceEndpoints({endpoints: {bottom_left: 1, bottom_right: 2, top_left: 3, top_right: 4, center: 5}})
//   m.onOff({endpointNames: ["bottom_left", "bottom_right", "top_left", "top_right", "center"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
// Labels with an '_' decode per channel, but the hub's send path routes on the text after the
// last '_', so state_top_left and friends cannot be written until it matches whole labels.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::diyruz {
namespace {
const FzConverter* const kFz_DIYRuZ_R4_5[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_DIYRuZ_R4_5[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_DIYRuZ_R4_5[] = { "DIYRuZ_R4_5" };

constexpr ::zhc::EndpointLabel kEndpoints_DIYRuZ_R4_5[] = { {"bottom_left", 1}, {"bottom_right", 2}, {"top_left", 3}, {"top_right", 4}, {"center", 5} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_DIYRuZ_R4_5[] = {
    {"state_bottom_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_top_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_top_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_bottom_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_bottom_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_top_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_top_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_center", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_DIYRuZ_R4_5[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006} };
constexpr ReportingSpec kReports_DIYRuZ_R4_5[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {5, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_DIYRuZ_R4_5{
    .zigbee_models=kModels_DIYRuZ_R4_5, .zigbee_models_count=sizeof(kModels_DIYRuZ_R4_5)/sizeof(kModels_DIYRuZ_R4_5[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DIYRuZ_R4_5", .vendor="Diyruz",
    .meta=nullptr, .exposes=kExposes_DIYRuZ_R4_5, .exposes_count=sizeof(kExposes_DIYRuZ_R4_5)/sizeof(kExposes_DIYRuZ_R4_5[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_DIYRuZ_R4_5, .from_zigbee_count=sizeof(kFz_DIYRuZ_R4_5)/sizeof(kFz_DIYRuZ_R4_5[0]),
    .to_zigbee=kTz_DIYRuZ_R4_5, .to_zigbee_count=sizeof(kTz_DIYRuZ_R4_5)/sizeof(kTz_DIYRuZ_R4_5[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_DIYRuZ_R4_5, .bindings_count=sizeof(kBindings_DIYRuZ_R4_5)/sizeof(kBindings_DIYRuZ_R4_5[0]),
    .reports=kReports_DIYRuZ_R4_5, .reports_count=sizeof(kReports_DIYRuZ_R4_5)/sizeof(kReports_DIYRuZ_R4_5[0]),
    .endpoint_map=kEndpoints_DIYRuZ_R4_5, .endpoint_map_count=sizeof(kEndpoints_DIYRuZ_R4_5)/sizeof(kEndpoints_DIYRuZ_R4_5[0]),
};

}  // namespace zhc::devices::diyruz
