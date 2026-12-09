// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lellki JZ-ZB-002 — per-channel hand port (z2m v26.139.0 parity).
// 2 gang touch switch
// z2m-source: lellki.ts #JZ-ZB-002
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.onOff({endpointNames: ["l1", "l2"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lellki {
namespace {
static constexpr const auto& kFz_JZ_ZB_002 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_JZ_ZB_002 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_JZ_ZB_002[] = { "JZ-ZB-002" };

static constexpr const auto& kEndpoints_JZ_ZB_002 = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_JZ_ZB_002[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_JZ_ZB_002 = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_JZ_ZB_002 = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
}  // namespace

extern const PreparedDefinition kDef_JZ_ZB_002{
    .zigbee_models=kModels_JZ_ZB_002, .zigbee_models_count=sizeof(kModels_JZ_ZB_002)/sizeof(kModels_JZ_ZB_002[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="JZ-ZB-002", .vendor="Lellki",
    .meta=nullptr, .exposes=kExposes_JZ_ZB_002, .exposes_count=sizeof(kExposes_JZ_ZB_002)/sizeof(kExposes_JZ_ZB_002[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_JZ_ZB_002, .from_zigbee_count=sizeof(kFz_JZ_ZB_002)/sizeof(kFz_JZ_ZB_002[0]),
    .to_zigbee=kTz_JZ_ZB_002, .to_zigbee_count=sizeof(kTz_JZ_ZB_002)/sizeof(kTz_JZ_ZB_002[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_JZ_ZB_002, .bindings_count=sizeof(kBindings_JZ_ZB_002)/sizeof(kBindings_JZ_ZB_002[0]),
    .reports=kReports_JZ_ZB_002, .reports_count=sizeof(kReports_JZ_ZB_002)/sizeof(kReports_JZ_ZB_002[0]),
    .endpoint_map=kEndpoints_JZ_ZB_002, .endpoint_map_count=sizeof(kEndpoints_JZ_ZB_002)/sizeof(kEndpoints_JZ_ZB_002[0]),
};

}  // namespace zhc::devices::lellki
