// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lupus 12127 — per-channel hand port (z2m v26.139.0 parity).
// 2 channel relay
// z2m-source: lupus.ts #12127
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.onOff({endpointNames: ["l1", "l2"], powerOnBehavior: false, ota: true})
//
// Each channel is its own key, as z2m names it: state_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
// ota is the hub's own OTA path.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::lupus {
namespace {
const FzConverter* const kFz_D12127[] = {
    &::zhc::generic::kFzOnOff,
};
const TzConverter* const kTz_D12127[] = {
    &::zhc::generic::kTzOnOff,
};
constexpr const char* kModels_D12127[] = { "PRS3CH2_00.00.05.10TC", "PRS3CH2_00.00.05.11TC", "PRS3CH2_00.00.05.12TC" };

constexpr ::zhc::EndpointLabel kEndpoints_D12127[] = { {"l1", 1}, {"l2", 2} };
constexpr Expose kExposes_D12127[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_D12127[] = { {1, 0x0006}, {2, 0x0006} };
constexpr ReportingSpec kReports_D12127[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_D12127{
    .zigbee_models=kModels_D12127, .zigbee_models_count=sizeof(kModels_D12127)/sizeof(kModels_D12127[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="12127", .vendor="Lupus",
    .meta=nullptr, .exposes=kExposes_D12127, .exposes_count=sizeof(kExposes_D12127)/sizeof(kExposes_D12127[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D12127, .from_zigbee_count=sizeof(kFz_D12127)/sizeof(kFz_D12127[0]),
    .to_zigbee=kTz_D12127, .to_zigbee_count=sizeof(kTz_D12127)/sizeof(kTz_D12127[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D12127, .bindings_count=sizeof(kBindings_D12127)/sizeof(kBindings_D12127[0]),
    .reports=kReports_D12127, .reports_count=sizeof(kReports_D12127)/sizeof(kReports_D12127[0]),
    .endpoint_map=kEndpoints_D12127, .endpoint_map_count=sizeof(kEndpoints_D12127)/sizeof(kEndpoints_D12127[0]),
};

}  // namespace zhc::devices::lupus
