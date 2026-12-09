// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Orvibo RL804QZB.
// Multi-functional 3 gang relay
// z2m-source: orvibo.ts #RL804QZB
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3}})
//   m.onOff({endpointNames: ["l1", "l2", "l3"], configureReporting: false})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// configureReporting false: z2m configures nothing; no bind (W6-T3 removed the port's).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::orvibo {
namespace {
static constexpr const auto& kFz_RL804QZB = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_RL804QZB = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_RL804QZB[] = { "82c167c95ed746cdbd21d6817f72c593", "8762413da99140cbb809195ff40f8c51" };

static constexpr const auto& kEndpoints_RL804QZB = ::zhc::shared_tables::kTbl_EndpointLabel_987a836e801f;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_RL804QZB[] = {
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
}  // namespace

extern const PreparedDefinition kDef_RL804QZB{
    .zigbee_models=kModels_RL804QZB, .zigbee_models_count=sizeof(kModels_RL804QZB)/sizeof(kModels_RL804QZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="RL804QZB", .vendor="Orvibo",
    .meta=nullptr, .exposes=kExposes_RL804QZB, .exposes_count=sizeof(kExposes_RL804QZB)/sizeof(kExposes_RL804QZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_RL804QZB, .from_zigbee_count=sizeof(kFz_RL804QZB)/sizeof(kFz_RL804QZB[0]),
    .to_zigbee=kTz_RL804QZB, .to_zigbee_count=sizeof(kTz_RL804QZB)/sizeof(kTz_RL804QZB[0]),
    .configure=nullptr, .on_event=nullptr,
        .endpoint_map=kEndpoints_RL804QZB, .endpoint_map_count=sizeof(kEndpoints_RL804QZB)/sizeof(kEndpoints_RL804QZB[0]),
};

}  // namespace zhc::devices::orvibo
