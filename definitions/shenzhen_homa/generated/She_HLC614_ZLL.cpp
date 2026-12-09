// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: ShenzhenHoma HLC614-ZLL — auto-generated.
// 3 channel relay module
// z2m-source: shenzhen_homa.ts #HLC614-ZLL
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3}}), m.onOff({endpointNames: ["l1", "l2", "l3"]})
//
// Per relay: state_lN, power_on_behavior_lN; genOnOff bound and onOff {0, 65000, 1} reported.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::shenzhen_homa {
namespace {
static constexpr const auto& kFz_HLC614_ZLL = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_HLC614_ZLL = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_HLC614_ZLL[] = { "HOMA1005" };
static constexpr const auto& kEndpoints_HLC614_ZLL = ::zhc::shared_tables::kTbl_EndpointLabel_987a836e801f;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_HLC614_ZLL[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_HLC614_ZLL = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
static constexpr const auto& kReports_HLC614_ZLL = ::zhc::shared_tables::kTbl_ReportingSpec_924463528152;
}  // namespace

extern const PreparedDefinition kDef_HLC614_ZLL{
    .zigbee_models=kModels_HLC614_ZLL, .zigbee_models_count=sizeof(kModels_HLC614_ZLL)/sizeof(kModels_HLC614_ZLL[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HLC614-ZLL", .vendor="ShenzhenHoma",
    .meta=nullptr, .exposes=kExposes_HLC614_ZLL, .exposes_count=sizeof(kExposes_HLC614_ZLL)/sizeof(kExposes_HLC614_ZLL[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HLC614_ZLL, .from_zigbee_count=sizeof(kFz_HLC614_ZLL)/sizeof(kFz_HLC614_ZLL[0]),
    .to_zigbee=kTz_HLC614_ZLL, .to_zigbee_count=sizeof(kTz_HLC614_ZLL)/sizeof(kTz_HLC614_ZLL[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_HLC614_ZLL, .bindings_count=sizeof(kBindings_HLC614_ZLL)/sizeof(kBindings_HLC614_ZLL[0]),
    .reports=kReports_HLC614_ZLL, .reports_count=sizeof(kReports_HLC614_ZLL)/sizeof(kReports_HLC614_ZLL[0]),
    .endpoint_map=kEndpoints_HLC614_ZLL, .endpoint_map_count=sizeof(kEndpoints_HLC614_ZLL)/sizeof(kEndpoints_HLC614_ZLL[0]),
};

}  // namespace zhc::devices::shenzhen_homa
