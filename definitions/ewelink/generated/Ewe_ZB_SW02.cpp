// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ewelink ZB-SW02 — per-channel hand port (z2m v26.139.0 parity).
// Smart light switch/2 gang relay
// z2m-source: ewelink.ts #ZB-SW02
//   m.deviceEndpoints({endpoints: {left: 1, right: 2}})
//   m.onOff({configureReporting: false, endpointNames: ["left", "right"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// configureReporting: false — z2m configures nothing; the genOnOff bind is kept from the port.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ewelink {
namespace {
static constexpr const auto& kFz_ZB_SW02 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_ZB_SW02 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_ZB_SW02[] = { "ZB-SW02", "E220-KR2N0Z0-HA", "SWITCH-ZR03-2" };

static constexpr const auto& kEndpoints_ZB_SW02 = ::zhc::shared_tables::kTbl_EndpointLabel_280d541ee5c0;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_ZB_SW02[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_ZB_SW02 = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
}  // namespace

extern const PreparedDefinition kDef_ZB_SW02{
    .zigbee_models=kModels_ZB_SW02, .zigbee_models_count=sizeof(kModels_ZB_SW02)/sizeof(kModels_ZB_SW02[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-SW02", .vendor="Ewelink",
    .meta=nullptr, .exposes=kExposes_ZB_SW02, .exposes_count=sizeof(kExposes_ZB_SW02)/sizeof(kExposes_ZB_SW02[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZB_SW02, .from_zigbee_count=sizeof(kFz_ZB_SW02)/sizeof(kFz_ZB_SW02[0]),
    .to_zigbee=kTz_ZB_SW02, .to_zigbee_count=sizeof(kTz_ZB_SW02)/sizeof(kTz_ZB_SW02[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZB_SW02, .bindings_count=sizeof(kBindings_ZB_SW02)/sizeof(kBindings_ZB_SW02[0]),
    .endpoint_map=kEndpoints_ZB_SW02, .endpoint_map_count=sizeof(kEndpoints_ZB_SW02)/sizeof(kEndpoints_ZB_SW02[0]),
};

}  // namespace zhc::devices::ewelink
