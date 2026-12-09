// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider U202SRY2KWZB — auto-generated.
// Ulti 240V 9.1 A 2 gangs relay switch impress switch module, amber LED
// z2m-source: schneider_electric.ts #U202SRY2KWZB
//   m.deviceEndpoints({endpoints: {l1: 10, l2: 11}}), m.onOff({endpointNames: ["l1", "l2"]})
//
// Per relay: state_lN, power_on_behavior_lN; genOnOff bound and onOff {0, 65000, 1} reported on
// 10 / 11 (the port bound endpoint 1, which the module does not have).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schneider {
namespace {
static constexpr const auto& kFz_U202SRY2KWZB = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_U202SRY2KWZB = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_U202SRY2KWZB[] = { "U202SRY2KWZB" };
static constexpr const auto& kEndpoints_U202SRY2KWZB = ::zhc::shared_tables::kTbl_EndpointLabel_fcbce6742801;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_U202SRY2KWZB[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_U202SRY2KWZB = ::zhc::shared_tables::kTbl_BindingSpec_afbb74973f8e;
static constexpr const auto& kReports_U202SRY2KWZB = ::zhc::shared_tables::kTbl_ReportingSpec_443f8e02e511;
}  // namespace

extern const PreparedDefinition kDef_U202SRY2KWZB{
    .zigbee_models=kModels_U202SRY2KWZB, .zigbee_models_count=sizeof(kModels_U202SRY2KWZB)/sizeof(kModels_U202SRY2KWZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="U202SRY2KWZB", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_U202SRY2KWZB, .exposes_count=sizeof(kExposes_U202SRY2KWZB)/sizeof(kExposes_U202SRY2KWZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_U202SRY2KWZB, .from_zigbee_count=sizeof(kFz_U202SRY2KWZB)/sizeof(kFz_U202SRY2KWZB[0]),
    .to_zigbee=kTz_U202SRY2KWZB, .to_zigbee_count=sizeof(kTz_U202SRY2KWZB)/sizeof(kTz_U202SRY2KWZB[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_U202SRY2KWZB, .bindings_count=sizeof(kBindings_U202SRY2KWZB)/sizeof(kBindings_U202SRY2KWZB[0]),
    .reports=kReports_U202SRY2KWZB, .reports_count=sizeof(kReports_U202SRY2KWZB)/sizeof(kReports_U202SRY2KWZB[0]),
    .endpoint_map=kEndpoints_U202SRY2KWZB, .endpoint_map_count=sizeof(kEndpoints_U202SRY2KWZB)/sizeof(kEndpoints_U202SRY2KWZB[0]),
};

}  // namespace zhc::devices::schneider
