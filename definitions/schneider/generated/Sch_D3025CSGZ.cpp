// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider 3025CSGZ — auto-generated.
// Dual connected smart socket
// z2m-source: schneider_electric.ts #3025CSGZ
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}}), m.onOff({endpointNames: ["l1", "l2"]})
//
// Per socket: state_lN and power_on_behavior_lN; genOnOff bound and onOff {0, 65000, 1} reported.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schneider {
namespace {
static constexpr const auto& kFz_D3025CSGZ = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_D3025CSGZ = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_D3025CSGZ[] = { "CH/Socket/2" };
static constexpr const auto& kEndpoints_D3025CSGZ = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_D3025CSGZ[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_D3025CSGZ = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_D3025CSGZ = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
}  // namespace

extern const PreparedDefinition kDef_D3025CSGZ{
    .zigbee_models=kModels_D3025CSGZ, .zigbee_models_count=sizeof(kModels_D3025CSGZ)/sizeof(kModels_D3025CSGZ[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3025CSGZ", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_D3025CSGZ, .exposes_count=sizeof(kExposes_D3025CSGZ)/sizeof(kExposes_D3025CSGZ[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D3025CSGZ, .from_zigbee_count=sizeof(kFz_D3025CSGZ)/sizeof(kFz_D3025CSGZ[0]),
    .to_zigbee=kTz_D3025CSGZ, .to_zigbee_count=sizeof(kTz_D3025CSGZ)/sizeof(kTz_D3025CSGZ[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D3025CSGZ, .bindings_count=sizeof(kBindings_D3025CSGZ)/sizeof(kBindings_D3025CSGZ[0]),
    .reports=kReports_D3025CSGZ, .reports_count=sizeof(kReports_D3025CSGZ)/sizeof(kReports_D3025CSGZ[0]),
    .endpoint_map=kEndpoints_D3025CSGZ, .endpoint_map_count=sizeof(kEndpoints_D3025CSGZ)/sizeof(kEndpoints_D3025CSGZ[0]),
};

}  // namespace zhc::devices::schneider
