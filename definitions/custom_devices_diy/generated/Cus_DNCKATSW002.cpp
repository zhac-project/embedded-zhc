// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: CustomDevicesDiy DNCKATSW002 — per-channel hand port (z2m v26.139.0 parity).
// DNCKAT double key wired wall light switch
// z2m-source: custom_devices_diy.ts #DNCKATSW002
//   m.deviceEndpoints({endpoints: {left: 1, right: 2}})
//   m.onOff({endpointNames: ["left", "right"]})
//   fzLocal.DNCKAT_S00X_buttons: every onOff report is also a button event
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/custom_devices_diy/_shared.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {
const FzConverter* const kFz_DNCKATSW002[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::custom_devices_diy::kFzDnckatButtons,
};
const TzConverter* const kTz_DNCKATSW002[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_DNCKATSW002[] = { "DNCKAT_S002" };

constexpr ::zhc::EndpointLabel kEndpoints_DNCKATSW002[] = { {"left", 1}, {"right", 2} };
constexpr const char* kActions_DNCKATSW002[] = { "release_left", "hold_left", "release_right", "hold_right" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_DNCKATSW002[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_DNCKATSW002,
     sizeof(kActions_DNCKATSW002) / sizeof(kActions_DNCKATSW002[0])},
};
constexpr BindingSpec kBindings_DNCKATSW002[] = { {1, 0x0006}, {2, 0x0006} };
constexpr ReportingSpec kReports_DNCKATSW002[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_DNCKATSW002{
    .zigbee_models=kModels_DNCKATSW002, .zigbee_models_count=sizeof(kModels_DNCKATSW002)/sizeof(kModels_DNCKATSW002[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DNCKATSW002", .vendor="CustomDevicesDiy",
    .meta=nullptr, .exposes=kExposes_DNCKATSW002, .exposes_count=sizeof(kExposes_DNCKATSW002)/sizeof(kExposes_DNCKATSW002[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_DNCKATSW002, .from_zigbee_count=sizeof(kFz_DNCKATSW002)/sizeof(kFz_DNCKATSW002[0]),
    .to_zigbee=kTz_DNCKATSW002, .to_zigbee_count=sizeof(kTz_DNCKATSW002)/sizeof(kTz_DNCKATSW002[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_DNCKATSW002, .bindings_count=sizeof(kBindings_DNCKATSW002)/sizeof(kBindings_DNCKATSW002[0]),
    .reports=kReports_DNCKATSW002, .reports_count=sizeof(kReports_DNCKATSW002)/sizeof(kReports_DNCKATSW002[0]),
    .endpoint_map=kEndpoints_DNCKATSW002, .endpoint_map_count=sizeof(kEndpoints_DNCKATSW002)/sizeof(kEndpoints_DNCKATSW002[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::custom_devices_diy
