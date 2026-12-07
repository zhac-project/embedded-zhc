// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Orvibo R30W3Z — uses orvibo/_shared.
// In-wall switch 3 gang
// z2m-source: orvibo.ts #R30W3Z
//   clusterManuSpecificOrviboPowerOnBehavior(), orviboSwitchPowerOnBehavior()
//   m.deviceEndpoints({endpoints: {left: 1, center: 2, right: 3}})
//   m.onOff({configureReporting: false, powerOnBehavior: false, endpointNames: ["left", "center", "right"]})
//
// state_<side> per gang (the port exposed state_l1-l3, names z2m does not use). power_on_behavior
// is device-wide on manuSpecificOrvibo2 (0xFF00 attr 1: 1 off, 2 previous), bare as z2m publishes
// it, read from the read response. configureReporting false: z2m configures nothing; the port's
// genOnOff binds stay, its manuSpecificOrvibo2 bind (z2m binds none) is gone.
#include "definitions/_generic/_shared.hpp"
#include "definitions/orvibo/_shared.hpp"

namespace zhc::devices::orvibo {
namespace {
const FzConverter* const kFz_R30W3Z[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::orvibo::kFzOrviboPowerOnBehavior,
};
const TzConverter* const kTz_R30W3Z[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::orvibo::kTzOrviboPowerOnBehavior,
};
constexpr const char* kModels_R30W3Z[] = { "bbfed49c738948b989911f9f9f73d759" };

constexpr ::zhc::EndpointLabel kEndpoints_R30W3Z[] = { {"left", 1}, {"center", 2}, {"right", 3} };
constexpr const char* kSkip_R30W3Z[] = { "power_on_behavior" };
constexpr const char* kPob_R30W3Z[] = { "off", "previous" };
constexpr Expose kExposes_R30W3Z[] = {
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob_R30W3Z,
     sizeof(kPob_R30W3Z) / sizeof(kPob_R30W3Z[0]), ExposeCategory::Config},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_R30W3Z[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
}  // namespace

extern const PreparedDefinition kDef_R30W3Z{
    .zigbee_models=kModels_R30W3Z, .zigbee_models_count=sizeof(kModels_R30W3Z)/sizeof(kModels_R30W3Z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="R30W3Z", .vendor="Orvibo",
    .meta=nullptr, .exposes=kExposes_R30W3Z, .exposes_count=sizeof(kExposes_R30W3Z)/sizeof(kExposes_R30W3Z[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_R30W3Z, .from_zigbee_count=sizeof(kFz_R30W3Z)/sizeof(kFz_R30W3Z[0]),
    .to_zigbee=kTz_R30W3Z, .to_zigbee_count=sizeof(kTz_R30W3Z)/sizeof(kTz_R30W3Z[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_R30W3Z, .bindings_count=sizeof(kBindings_R30W3Z)/sizeof(kBindings_R30W3Z[0]),
    .endpoint_map=kEndpoints_R30W3Z, .endpoint_map_count=sizeof(kEndpoints_R30W3Z)/sizeof(kEndpoints_R30W3Z[0]),
    .endpoint_skip_keys=kSkip_R30W3Z, .endpoint_skip_keys_count=sizeof(kSkip_R30W3Z)/sizeof(kSkip_R30W3Z[0]),
};

}  // namespace zhc::devices::orvibo
