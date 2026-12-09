// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider MEG5126-0300 — auto-generated.
// Merten MEG5165 PlusLink relais insert with Merten Wiser System M push button (2fold)
// z2m-source: schneider_electric.ts #MEG5126-0300
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}}), m.onOff({endpointNames: ["l1", "l2"], powerOnBehavior: false})
//
// Per relay: state_lN; genOnOff bound and onOff {0, 65000, 1} reported. z2m also maps the one-relay
// 2GANG/SWITCH/1 here and configures only the endpoints a device has: the endpoint-2 rows are optional,
// so a one-relay insert still gets relay 1 configured.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schneider {
namespace {
static constexpr const auto& kFz_MEG5126_0300 = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
static constexpr const auto& kTz_MEG5126_0300 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_MEG5126_0300[] = { "2GANG/SWITCH/2", "2GANG/SWITCH/1" };
static constexpr const auto& kEndpoints_MEG5126_0300 = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
static constexpr const auto& kExposes_MEG5126_0300 = ::zhc::shared_tables::kTbl_Expose_697c9807d5c6;
static constexpr const auto& kBindings_MEG5126_0300 = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
constexpr ReportingSpec kReports_MEG5126_0300[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0, ::zhc::kReportFlagOptional},
};
}  // namespace

extern const PreparedDefinition kDef_MEG5126_0300{
    .zigbee_models=kModels_MEG5126_0300, .zigbee_models_count=sizeof(kModels_MEG5126_0300)/sizeof(kModels_MEG5126_0300[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MEG5126-0300", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_MEG5126_0300, .exposes_count=sizeof(kExposes_MEG5126_0300)/sizeof(kExposes_MEG5126_0300[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MEG5126_0300, .from_zigbee_count=sizeof(kFz_MEG5126_0300)/sizeof(kFz_MEG5126_0300[0]),
    .to_zigbee=kTz_MEG5126_0300, .to_zigbee_count=sizeof(kTz_MEG5126_0300)/sizeof(kTz_MEG5126_0300[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_MEG5126_0300, .bindings_count=sizeof(kBindings_MEG5126_0300)/sizeof(kBindings_MEG5126_0300[0]),
    .bindings_optional_count=1,   // {2, 0x0006}
    .reports=kReports_MEG5126_0300, .reports_count=sizeof(kReports_MEG5126_0300)/sizeof(kReports_MEG5126_0300[0]),
    .endpoint_map=kEndpoints_MEG5126_0300, .endpoint_map_count=sizeof(kEndpoints_MEG5126_0300)/sizeof(kEndpoints_MEG5126_0300[0]),
};

}  // namespace zhc::devices::schneider
