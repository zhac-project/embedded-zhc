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
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::dqsmart {
namespace {
static constexpr const auto& kFz_dqhome_re4 = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
static constexpr const auto& kTz_dqhome_re4 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_dqhome_re4[] = { "dqhome.re4" };

static constexpr const auto& kEndpoints_dqhome_re4 = ::zhc::shared_tables::kTbl_EndpointLabel_9a8d3146e983;
static constexpr const auto& kExposes_dqhome_re4 = ::zhc::shared_tables::kTbl_Expose_a6fde0811e74;
static constexpr const auto& kBindings_dqhome_re4 = ::zhc::shared_tables::kTbl_BindingSpec_226d2c4285c2;
static constexpr const auto& kReports_dqhome_re4 = ::zhc::shared_tables::kTbl_ReportingSpec_5af558b0d551;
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
