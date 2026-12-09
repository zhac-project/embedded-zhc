// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a MG-AUWS01 — auto-generated.
// Smart Double GPO
// z2m-source: nue_3a.ts #MG-AUWS01
//   m.deviceEndpoints({endpoints: {left: 11, right: 12}})
//   m.onOff({endpointNames: ["left", "right"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
// The port bound genOnOff on endpoint 1, which this switch has not got.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nue_3a {
namespace {
static constexpr const auto& kFz_MG_AUWS01 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_MG_AUWS01 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_MG_AUWS01[] = { "FNB56-SKT1DHG1.4" };

constexpr ::zhc::EndpointLabel kEndpoints_MG_AUWS01[] = { {"left", 11}, {"right", 12} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_MG_AUWS01[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_MG_AUWS01 = ::zhc::shared_tables::kTbl_BindingSpec_04349b8d0489;
constexpr ReportingSpec kReports_MG_AUWS01[] = {
    {11, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {12, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_MG_AUWS01{
    .zigbee_models=kModels_MG_AUWS01, .zigbee_models_count=sizeof(kModels_MG_AUWS01)/sizeof(kModels_MG_AUWS01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MG-AUWS01", .vendor="Nue3a",
    .meta=nullptr, .exposes=kExposes_MG_AUWS01, .exposes_count=sizeof(kExposes_MG_AUWS01)/sizeof(kExposes_MG_AUWS01[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MG_AUWS01, .from_zigbee_count=sizeof(kFz_MG_AUWS01)/sizeof(kFz_MG_AUWS01[0]),
    .to_zigbee=kTz_MG_AUWS01, .to_zigbee_count=sizeof(kTz_MG_AUWS01)/sizeof(kTz_MG_AUWS01[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_MG_AUWS01, .bindings_count=sizeof(kBindings_MG_AUWS01)/sizeof(kBindings_MG_AUWS01[0]),
    .reports=kReports_MG_AUWS01, .reports_count=sizeof(kReports_MG_AUWS01)/sizeof(kReports_MG_AUWS01[0]),
    .endpoint_map=kEndpoints_MG_AUWS01, .endpoint_map_count=sizeof(kEndpoints_MG_AUWS01)/sizeof(kEndpoints_MG_AUWS01[0]),
    .default_endpoint=11,   // a bare key goes to z2m's first channel (no endpoint 1)
};

}  // namespace zhc::devices::nue_3a
