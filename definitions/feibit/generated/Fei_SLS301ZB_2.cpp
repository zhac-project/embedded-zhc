// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Feibit SLS301ZB_2 — per-channel hand port (z2m v26.139.0 parity).
// Smart light switch - 2 gang
// z2m-source: feibit.ts #SLS301ZB_2
//   m.deviceEndpoints({endpoints: {left: 16, right: 17}})
//   m.onOff({endpointNames: ["left", "right"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
// The port bound genOnOff on endpoint 1, which this switch has not got.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::feibit {
namespace {
static constexpr const auto& kFz_SLS301ZB_2 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_SLS301ZB_2 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_SLS301ZB_2[] = { "FB56+ZSW1HKJ2.2", "FB56+ZSW1HKJ1.1" };

static constexpr const auto& kEndpoints_SLS301ZB_2 = ::zhc::shared_tables::kTbl_EndpointLabel_9a2ba83f77a6;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_SLS301ZB_2[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_SLS301ZB_2 = ::zhc::shared_tables::kTbl_BindingSpec_af9fa48385fe;
static constexpr const auto& kReports_SLS301ZB_2 = ::zhc::shared_tables::kTbl_ReportingSpec_e1a959c8d698;
}  // namespace

extern const PreparedDefinition kDef_SLS301ZB_2{
    .zigbee_models=kModels_SLS301ZB_2, .zigbee_models_count=sizeof(kModels_SLS301ZB_2)/sizeof(kModels_SLS301ZB_2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SLS301ZB_2", .vendor="Feibit",
    .meta=nullptr, .exposes=kExposes_SLS301ZB_2, .exposes_count=sizeof(kExposes_SLS301ZB_2)/sizeof(kExposes_SLS301ZB_2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SLS301ZB_2, .from_zigbee_count=sizeof(kFz_SLS301ZB_2)/sizeof(kFz_SLS301ZB_2[0]),
    .to_zigbee=kTz_SLS301ZB_2, .to_zigbee_count=sizeof(kTz_SLS301ZB_2)/sizeof(kTz_SLS301ZB_2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SLS301ZB_2, .bindings_count=sizeof(kBindings_SLS301ZB_2)/sizeof(kBindings_SLS301ZB_2[0]),
    .reports=kReports_SLS301ZB_2, .reports_count=sizeof(kReports_SLS301ZB_2)/sizeof(kReports_SLS301ZB_2[0]),
    .endpoint_map=kEndpoints_SLS301ZB_2, .endpoint_map_count=sizeof(kEndpoints_SLS301ZB_2)/sizeof(kEndpoints_SLS301ZB_2[0]),
};

}  // namespace zhc::devices::feibit
