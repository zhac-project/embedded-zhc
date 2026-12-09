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
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lupus {
namespace {
static constexpr const auto& kFz_D12127 = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
static constexpr const auto& kTz_D12127 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_D12127[] = { "PRS3CH2_00.00.05.10TC", "PRS3CH2_00.00.05.11TC", "PRS3CH2_00.00.05.12TC" };

static constexpr const auto& kEndpoints_D12127 = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
static constexpr const auto& kExposes_D12127 = ::zhc::shared_tables::kTbl_Expose_697c9807d5c6;
static constexpr const auto& kBindings_D12127 = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_D12127 = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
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
