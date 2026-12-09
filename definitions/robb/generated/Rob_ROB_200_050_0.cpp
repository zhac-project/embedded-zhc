// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Robb ROB_200-050-0 — auto-generated.
// 4 port switch with 2 usb ports (no metering)
// z2m-source: robb.ts #ROB_200-050-0
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4, l5: 5}}),
//   m.onOff({endpointNames: ["l1", "l2", "l3", "l4", "l5"]})
//
// Each port is its own key, as z2m names it: state_lN and power_on_behavior_lN. Configure: genOnOff
// bound and onOff {0, 65000, 1} reported on every port endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::robb {
namespace {
static constexpr const auto& kFz_ROB_200_050_0 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_ROB_200_050_0 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_ROB_200_050_0[] = { "ROB_200-050-0" };
static constexpr const auto& kEndpoints_ROB_200_050_0 = ::zhc::shared_tables::kTbl_EndpointLabel_56ea6603e5af;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_ROB_200_050_0[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l5", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_ROB_200_050_0 = ::zhc::shared_tables::kTbl_BindingSpec_a6e5571256c0;
static constexpr const auto& kReports_ROB_200_050_0 = ::zhc::shared_tables::kTbl_ReportingSpec_101c846ff06a;
constexpr WhiteLabel kWhiteLabels_ROB_200_050_0[] = { {"Sunricher", "SR-ZG9023A(EU)"} };
}  // namespace

extern const PreparedDefinition kDef_ROB_200_050_0{
    .zigbee_models=kModels_ROB_200_050_0, .zigbee_models_count=sizeof(kModels_ROB_200_050_0)/sizeof(kModels_ROB_200_050_0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ROB_200-050-0", .vendor="Robb",
    .meta=nullptr, .exposes=kExposes_ROB_200_050_0, .exposes_count=sizeof(kExposes_ROB_200_050_0)/sizeof(kExposes_ROB_200_050_0[0]),
    .white_labels=kWhiteLabels_ROB_200_050_0, .white_labels_count=sizeof(kWhiteLabels_ROB_200_050_0)/sizeof(kWhiteLabels_ROB_200_050_0[0]),
    .from_zigbee=kFz_ROB_200_050_0, .from_zigbee_count=sizeof(kFz_ROB_200_050_0)/sizeof(kFz_ROB_200_050_0[0]),
    .to_zigbee=kTz_ROB_200_050_0, .to_zigbee_count=sizeof(kTz_ROB_200_050_0)/sizeof(kTz_ROB_200_050_0[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ROB_200_050_0, .bindings_count=sizeof(kBindings_ROB_200_050_0)/sizeof(kBindings_ROB_200_050_0[0]),
    .reports=kReports_ROB_200_050_0, .reports_count=sizeof(kReports_ROB_200_050_0)/sizeof(kReports_ROB_200_050_0[0]),
    .endpoint_map=kEndpoints_ROB_200_050_0, .endpoint_map_count=sizeof(kEndpoints_ROB_200_050_0)/sizeof(kEndpoints_ROB_200_050_0[0]),
};

}  // namespace zhc::devices::robb
