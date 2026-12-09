// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Blitzwolf BW-SS7_2gang — per-channel hand port (z2m v26.139.0 parity).
// Zigbee 3.0 smart light switch module 2 gang
// z2m-source: blitzwolf.ts #BW-SS7_2gang
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.onOff({endpointNames: ["l1", "l2"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::blitzwolf {
namespace {
static constexpr const auto& kFz_BW_SS7_2gang = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_BW_SS7_2gang = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_BW_SS7_2gang[] = { "TS0003" };
constexpr const char* kManus_BW_SS7_2gang[] = { "_TYZB01_digziiav" };

static constexpr const auto& kEndpoints_BW_SS7_2gang = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_BW_SS7_2gang[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_BW_SS7_2gang = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_BW_SS7_2gang = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
}  // namespace

extern const PreparedDefinition kDef_BW_SS7_2gang{
    .zigbee_models=kModels_BW_SS7_2gang, .zigbee_models_count=sizeof(kModels_BW_SS7_2gang)/sizeof(kModels_BW_SS7_2gang[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_BW_SS7_2gang, .manufacturer_names_count=sizeof(kManus_BW_SS7_2gang)/sizeof(kManus_BW_SS7_2gang[0]),
    .model="BW-SS7_2gang", .vendor="Blitzwolf",
    .meta=nullptr, .exposes=kExposes_BW_SS7_2gang, .exposes_count=sizeof(kExposes_BW_SS7_2gang)/sizeof(kExposes_BW_SS7_2gang[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_BW_SS7_2gang, .from_zigbee_count=sizeof(kFz_BW_SS7_2gang)/sizeof(kFz_BW_SS7_2gang[0]),
    .to_zigbee=kTz_BW_SS7_2gang, .to_zigbee_count=sizeof(kTz_BW_SS7_2gang)/sizeof(kTz_BW_SS7_2gang[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_BW_SS7_2gang, .bindings_count=sizeof(kBindings_BW_SS7_2gang)/sizeof(kBindings_BW_SS7_2gang[0]),
    .reports=kReports_BW_SS7_2gang, .reports_count=sizeof(kReports_BW_SS7_2gang)/sizeof(kReports_BW_SS7_2gang[0]),
    .endpoint_map=kEndpoints_BW_SS7_2gang, .endpoint_map_count=sizeof(kEndpoints_BW_SS7_2gang)/sizeof(kEndpoints_BW_SS7_2gang[0]),
};

}  // namespace zhc::devices::blitzwolf
