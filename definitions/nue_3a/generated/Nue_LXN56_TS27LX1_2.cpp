// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a LXN56-TS27LX1.2 — auto-generated.
// Smart double GPO
// z2m-source: nue_3a.ts #LXN56-TS27LX1.2
//   m.deviceEndpoints({endpoints: {left: 1, right: 2}})
//   m.onOff({endpointNames: ["left", "right"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nue_3a {
namespace {
static constexpr const auto& kFz_LXN56_TS27LX1_2 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_LXN56_TS27LX1_2 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_LXN56_TS27LX1_2[] = { "LXN56-TS27LX1.2" };

static constexpr const auto& kEndpoints_LXN56_TS27LX1_2 = ::zhc::shared_tables::kTbl_EndpointLabel_280d541ee5c0;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_LXN56_TS27LX1_2[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_LXN56_TS27LX1_2 = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_LXN56_TS27LX1_2 = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
}  // namespace

extern const PreparedDefinition kDef_LXN56_TS27LX1_2{
    .zigbee_models=kModels_LXN56_TS27LX1_2, .zigbee_models_count=sizeof(kModels_LXN56_TS27LX1_2)/sizeof(kModels_LXN56_TS27LX1_2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="LXN56-TS27LX1.2", .vendor="Nue3a",
    .meta=nullptr, .exposes=kExposes_LXN56_TS27LX1_2, .exposes_count=sizeof(kExposes_LXN56_TS27LX1_2)/sizeof(kExposes_LXN56_TS27LX1_2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_LXN56_TS27LX1_2, .from_zigbee_count=sizeof(kFz_LXN56_TS27LX1_2)/sizeof(kFz_LXN56_TS27LX1_2[0]),
    .to_zigbee=kTz_LXN56_TS27LX1_2, .to_zigbee_count=sizeof(kTz_LXN56_TS27LX1_2)/sizeof(kTz_LXN56_TS27LX1_2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_LXN56_TS27LX1_2, .bindings_count=sizeof(kBindings_LXN56_TS27LX1_2)/sizeof(kBindings_LXN56_TS27LX1_2[0]),
    .reports=kReports_LXN56_TS27LX1_2, .reports_count=sizeof(kReports_LXN56_TS27LX1_2)/sizeof(kReports_LXN56_TS27LX1_2[0]),
    .endpoint_map=kEndpoints_LXN56_TS27LX1_2, .endpoint_map_count=sizeof(kEndpoints_LXN56_TS27LX1_2)/sizeof(kEndpoints_LXN56_TS27LX1_2[0]),
};

}  // namespace zhc::devices::nue_3a
