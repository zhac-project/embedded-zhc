// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Dqsmart dqhome.re4 — per-channel hand port (z2m v26.139.0 parity).
// DQSmart Switch 4 Gang (DQHOME dqhome.re4).
// z2m-source: dqsmart.ts #dqhome.re4
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4}})
//   m.onOff({powerOnBehavior: false, endpointNames: ["l1", "l2", "l3", "l4"]})
//
// Each channel is its own key, as z2m names it: state_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::dqsmart {
namespace {
const FzConverter* const kFz_dqhome_re4[] = {
    &::zhc::generic::kFzOnOff,
};
const TzConverter* const kTz_dqhome_re4[] = {
    &::zhc::generic::kTzOnOff,
};
constexpr const char* kModels_dqhome_re4[] = { "dqhome.re4" };

constexpr ::zhc::EndpointLabel kEndpoints_dqhome_re4[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4} };
constexpr Expose kExposes_dqhome_re4[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_dqhome_re4[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006} };
constexpr ReportingSpec kReports_dqhome_re4[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_dqhome_re4{
    .zigbee_models=kModels_dqhome_re4, .zigbee_models_count=sizeof(kModels_dqhome_re4)/sizeof(kModels_dqhome_re4[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="dqhome.re4", .vendor="Dqsmart",
    .meta=nullptr, .exposes=kExposes_dqhome_re4, .exposes_count=sizeof(kExposes_dqhome_re4)/sizeof(kExposes_dqhome_re4[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_dqhome_re4, .from_zigbee_count=sizeof(kFz_dqhome_re4)/sizeof(kFz_dqhome_re4[0]),
    .to_zigbee=kTz_dqhome_re4, .to_zigbee_count=sizeof(kTz_dqhome_re4)/sizeof(kTz_dqhome_re4[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_dqhome_re4, .bindings_count=sizeof(kBindings_dqhome_re4)/sizeof(kBindings_dqhome_re4[0]),
    .reports=kReports_dqhome_re4, .reports_count=sizeof(kReports_dqhome_re4)/sizeof(kReports_dqhome_re4[0]),
    .endpoint_map=kEndpoints_dqhome_re4, .endpoint_map_count=sizeof(kEndpoints_dqhome_re4)/sizeof(kEndpoints_dqhome_re4[0]),
};

}  // namespace zhc::devices::dqsmart
