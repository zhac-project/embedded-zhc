// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Orvibo R20W2Z.
// In wall switch - 2 gang
// z2m-source: orvibo.ts #R20W2Z
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.onOff({endpointNames: ["l1", "l2"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::orvibo {
namespace {
static constexpr const auto& kFz_R20W2Z = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_R20W2Z = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_R20W2Z[] = { "9ea4d5d8778d4f7089ac06a3969e784b", "83b9b27d5ffb4830bf35be5b1023623e", "2810c2403b9c4a5db62cc62d1030d95e" };

static constexpr const auto& kEndpoints_R20W2Z = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_R20W2Z[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_R20W2Z = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_R20W2Z = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
}  // namespace

extern const PreparedDefinition kDef_R20W2Z{
    .zigbee_models=kModels_R20W2Z, .zigbee_models_count=sizeof(kModels_R20W2Z)/sizeof(kModels_R20W2Z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="R20W2Z", .vendor="Orvibo",
    .meta=nullptr, .exposes=kExposes_R20W2Z, .exposes_count=sizeof(kExposes_R20W2Z)/sizeof(kExposes_R20W2Z[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_R20W2Z, .from_zigbee_count=sizeof(kFz_R20W2Z)/sizeof(kFz_R20W2Z[0]),
    .to_zigbee=kTz_R20W2Z, .to_zigbee_count=sizeof(kTz_R20W2Z)/sizeof(kTz_R20W2Z[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_R20W2Z, .bindings_count=sizeof(kBindings_R20W2Z)/sizeof(kBindings_R20W2Z[0]),
    .reports=kReports_R20W2Z, .reports_count=sizeof(kReports_R20W2Z)/sizeof(kReports_R20W2Z[0]),
    .endpoint_map=kEndpoints_R20W2Z, .endpoint_map_count=sizeof(kEndpoints_R20W2Z)/sizeof(kEndpoints_R20W2Z[0]),
};

}  // namespace zhc::devices::orvibo
