// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: DawonDns PM-S340R-ZB — per-channel hand port (z2m v26.139.0 parity).
// IOT smart switch 3 gang without neutral wire
// z2m-source: dawon_dns.ts #PM-S340R-ZB
//   m.deviceEndpoints({endpoints: {top: 1, center: 2, bottom: 3}})
//   m.onOff({powerOnBehavior: false, endpointNames: ["top", "center", "bottom"]})
//
// Each channel is its own key, as z2m names it: state_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::dawon_dns {
namespace {
const FzConverter* const kFz_PM_S340R_ZB[] = {
    &::zhc::generic::kFzOnOff,
};
const TzConverter* const kTz_PM_S340R_ZB[] = {
    &::zhc::generic::kTzOnOff,
};
constexpr const char* kModels_PM_S340R_ZB[] = { "PM-S340R-ZB" };

constexpr ::zhc::EndpointLabel kEndpoints_PM_S340R_ZB[] = { {"top", 1}, {"center", 2}, {"bottom", 3} };
constexpr Expose kExposes_PM_S340R_ZB[] = {
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_PM_S340R_ZB[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr ReportingSpec kReports_PM_S340R_ZB[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_PM_S340R_ZB{
    .zigbee_models=kModels_PM_S340R_ZB, .zigbee_models_count=sizeof(kModels_PM_S340R_ZB)/sizeof(kModels_PM_S340R_ZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="PM-S340R-ZB", .vendor="DawonDns",
    .meta=nullptr, .exposes=kExposes_PM_S340R_ZB, .exposes_count=sizeof(kExposes_PM_S340R_ZB)/sizeof(kExposes_PM_S340R_ZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_PM_S340R_ZB, .from_zigbee_count=sizeof(kFz_PM_S340R_ZB)/sizeof(kFz_PM_S340R_ZB[0]),
    .to_zigbee=kTz_PM_S340R_ZB, .to_zigbee_count=sizeof(kTz_PM_S340R_ZB)/sizeof(kTz_PM_S340R_ZB[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_PM_S340R_ZB, .bindings_count=sizeof(kBindings_PM_S340R_ZB)/sizeof(kBindings_PM_S340R_ZB[0]),
    .reports=kReports_PM_S340R_ZB, .reports_count=sizeof(kReports_PM_S340R_ZB)/sizeof(kReports_PM_S340R_ZB[0]),
    .endpoint_map=kEndpoints_PM_S340R_ZB, .endpoint_map_count=sizeof(kEndpoints_PM_S340R_ZB)/sizeof(kEndpoints_PM_S340R_ZB[0]),
};

}  // namespace zhc::devices::dawon_dns
