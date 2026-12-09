// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ewelink ZB-SW04 — per-channel hand port (z2m v26.139.0 parity).
// Smart light switch - 4 gang
// z2m-source: ewelink.ts #ZB-SW04
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4}})
//   m.onOff({configureReporting: false, endpointNames: ["l1", "l2", "l3", "l4"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// configureReporting: false — z2m configures nothing; the genOnOff bind is kept from the port.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ewelink {
namespace {
static constexpr const auto& kFz_ZB_SW04 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_ZB_SW04 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_ZB_SW04[] = { "ZB-SW04" };

static constexpr const auto& kEndpoints_ZB_SW04 = ::zhc::shared_tables::kTbl_EndpointLabel_9a8d3146e983;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_ZB_SW04[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_ZB_SW04 = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
}  // namespace

extern const PreparedDefinition kDef_ZB_SW04{
    .zigbee_models=kModels_ZB_SW04, .zigbee_models_count=sizeof(kModels_ZB_SW04)/sizeof(kModels_ZB_SW04[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-SW04", .vendor="Ewelink",
    .meta=nullptr, .exposes=kExposes_ZB_SW04, .exposes_count=sizeof(kExposes_ZB_SW04)/sizeof(kExposes_ZB_SW04[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZB_SW04, .from_zigbee_count=sizeof(kFz_ZB_SW04)/sizeof(kFz_ZB_SW04[0]),
    .to_zigbee=kTz_ZB_SW04, .to_zigbee_count=sizeof(kTz_ZB_SW04)/sizeof(kTz_ZB_SW04[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZB_SW04, .bindings_count=sizeof(kBindings_ZB_SW04)/sizeof(kBindings_ZB_SW04[0]),
    .endpoint_map=kEndpoints_ZB_SW04, .endpoint_map_count=sizeof(kEndpoints_ZB_SW04)/sizeof(kEndpoints_ZB_SW04[0]),
};

}  // namespace zhc::devices::ewelink
