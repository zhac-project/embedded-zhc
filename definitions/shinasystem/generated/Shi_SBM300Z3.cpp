// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Shinasystem SBM300Z3 — per-channel hand port (z2m v26.139.0 parity).
// SiHAS IOT smart switch 3 gang
// z2m-source: shinasystem.ts #SBM300Z3
//   m.deviceEndpoints({endpoints: {top: 1, center: 2, bottom: 3}})
//   m.onOff({endpointNames: ["top", "center", "bottom"], powerOnBehavior: false})
//
// state_top / state_center / state_bottom. Configure: m.onOff binds genOnOff and reports onOff
// {0, 65000, 1} on every channel (the port bound endpoint 1 only).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::shinasystem {
namespace {
static constexpr const auto& kFz_SBM300Z3 = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
static constexpr const auto& kTz_SBM300Z3 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_SBM300Z3[] = { "SBM300Z3" };

static constexpr const auto& kEndpoints_SBM300Z3 = ::zhc::shared_tables::kTbl_EndpointLabel_518fa8b323cb;
static constexpr const auto& kExposes_SBM300Z3 = ::zhc::shared_tables::kTbl_Expose_97ab0c27e467;
static constexpr const auto& kBindings_SBM300Z3 = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
static constexpr const auto& kReports_SBM300Z3 = ::zhc::shared_tables::kTbl_ReportingSpec_924463528152;
}  // namespace

extern const PreparedDefinition kDef_SBM300Z3{
    .zigbee_models=kModels_SBM300Z3, .zigbee_models_count=sizeof(kModels_SBM300Z3)/sizeof(kModels_SBM300Z3[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SBM300Z3", .vendor="Shinasystem",
    .meta=nullptr, .exposes=kExposes_SBM300Z3, .exposes_count=sizeof(kExposes_SBM300Z3)/sizeof(kExposes_SBM300Z3[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SBM300Z3, .from_zigbee_count=sizeof(kFz_SBM300Z3)/sizeof(kFz_SBM300Z3[0]),
    .to_zigbee=kTz_SBM300Z3, .to_zigbee_count=sizeof(kTz_SBM300Z3)/sizeof(kTz_SBM300Z3[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SBM300Z3, .bindings_count=sizeof(kBindings_SBM300Z3)/sizeof(kBindings_SBM300Z3[0]),
    .reports=kReports_SBM300Z3, .reports_count=sizeof(kReports_SBM300Z3)/sizeof(kReports_SBM300Z3[0]),
    .endpoint_map=kEndpoints_SBM300Z3, .endpoint_map_count=sizeof(kEndpoints_SBM300Z3)/sizeof(kEndpoints_SBM300Z3[0]),
};

}  // namespace zhc::devices::shinasystem
