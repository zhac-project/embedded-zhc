// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Feibit TZSW22FW-L4 — per-channel hand port (z2m v26.139.0 parity).
// Smart light switch - 2 gang
// z2m-source: feibit.ts #TZSW22FW-L4
//   m.deviceEndpoints({endpoints: {top: 16, bottom: 17}})
//   m.onOff({endpointNames: ["top", "bottom"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
// The port bound genOnOff on endpoint 1, which this switch has not got.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::feibit {
namespace {
static constexpr const auto& kFz_TZSW22FW_L4 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_TZSW22FW_L4 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_TZSW22FW_L4[] = { "FZB56+ZSW2FYM1.1" };

static constexpr const auto& kEndpoints_TZSW22FW_L4 = ::zhc::shared_tables::kTbl_EndpointLabel_1fe90a51179f;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_TZSW22FW_L4[] = {
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_top", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_bottom", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_TZSW22FW_L4 = ::zhc::shared_tables::kTbl_BindingSpec_af9fa48385fe;
static constexpr const auto& kReports_TZSW22FW_L4 = ::zhc::shared_tables::kTbl_ReportingSpec_e1a959c8d698;
}  // namespace

extern const PreparedDefinition kDef_TZSW22FW_L4{
    .zigbee_models=kModels_TZSW22FW_L4, .zigbee_models_count=sizeof(kModels_TZSW22FW_L4)/sizeof(kModels_TZSW22FW_L4[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TZSW22FW-L4", .vendor="Feibit",
    .meta=nullptr, .exposes=kExposes_TZSW22FW_L4, .exposes_count=sizeof(kExposes_TZSW22FW_L4)/sizeof(kExposes_TZSW22FW_L4[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TZSW22FW_L4, .from_zigbee_count=sizeof(kFz_TZSW22FW_L4)/sizeof(kFz_TZSW22FW_L4[0]),
    .to_zigbee=kTz_TZSW22FW_L4, .to_zigbee_count=sizeof(kTz_TZSW22FW_L4)/sizeof(kTz_TZSW22FW_L4[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_TZSW22FW_L4, .bindings_count=sizeof(kBindings_TZSW22FW_L4)/sizeof(kBindings_TZSW22FW_L4[0]),
    .reports=kReports_TZSW22FW_L4, .reports_count=sizeof(kReports_TZSW22FW_L4)/sizeof(kReports_TZSW22FW_L4[0]),
    .endpoint_map=kEndpoints_TZSW22FW_L4, .endpoint_map_count=sizeof(kEndpoints_TZSW22FW_L4)/sizeof(kEndpoints_TZSW22FW_L4[0]),
};

}  // namespace zhc::devices::feibit
