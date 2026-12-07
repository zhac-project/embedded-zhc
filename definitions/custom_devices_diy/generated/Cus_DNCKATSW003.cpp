// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: CustomDevicesDiy DNCKATSW003 — per-channel hand port (z2m v26.139.0 parity).
// DNCKAT triple key wired wall light switch
// z2m-source: custom_devices_diy.ts #DNCKATSW003
//   m.deviceEndpoints({endpoints: {left: 1, center: 2, right: 3}})
//   m.onOff({endpointNames: ["left", "center", "right"]})
//   fzLocal.DNCKAT_S00X_buttons: every onOff report is also a button event
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/custom_devices_diy/_shared.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {
const FzConverter* const kFz_DNCKATSW003[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::custom_devices_diy::kFzDnckatButtons,
};
const TzConverter* const kTz_DNCKATSW003[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_DNCKATSW003[] = { "DNCKAT_S003" };

constexpr ::zhc::EndpointLabel kEndpoints_DNCKATSW003[] = { {"left", 1}, {"center", 2}, {"right", 3} };
constexpr const char* kActions_DNCKATSW003[] = { "release_left", "hold_left", "release_right", "hold_right", "release_center", "hold_center" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_DNCKATSW003[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_center", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_DNCKATSW003,
     sizeof(kActions_DNCKATSW003) / sizeof(kActions_DNCKATSW003[0])},
};
constexpr BindingSpec kBindings_DNCKATSW003[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr ReportingSpec kReports_DNCKATSW003[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_DNCKATSW003{
    .zigbee_models=kModels_DNCKATSW003, .zigbee_models_count=sizeof(kModels_DNCKATSW003)/sizeof(kModels_DNCKATSW003[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DNCKATSW003", .vendor="CustomDevicesDiy",
    .meta=nullptr, .exposes=kExposes_DNCKATSW003, .exposes_count=sizeof(kExposes_DNCKATSW003)/sizeof(kExposes_DNCKATSW003[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_DNCKATSW003, .from_zigbee_count=sizeof(kFz_DNCKATSW003)/sizeof(kFz_DNCKATSW003[0]),
    .to_zigbee=kTz_DNCKATSW003, .to_zigbee_count=sizeof(kTz_DNCKATSW003)/sizeof(kTz_DNCKATSW003[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_DNCKATSW003, .bindings_count=sizeof(kBindings_DNCKATSW003)/sizeof(kBindings_DNCKATSW003[0]),
    .reports=kReports_DNCKATSW003, .reports_count=sizeof(kReports_DNCKATSW003)/sizeof(kReports_DNCKATSW003[0]),
    .endpoint_map=kEndpoints_DNCKATSW003, .endpoint_map_count=sizeof(kEndpoints_DNCKATSW003)/sizeof(kEndpoints_DNCKATSW003[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::custom_devices_diy
