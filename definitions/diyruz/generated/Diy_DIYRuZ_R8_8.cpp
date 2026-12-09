// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Diyruz DIYRuZ_R8_8 — per-channel hand port (z2m v26.139.0 parity).
// DiY 8 Relays + 8 switches
// z2m-source: diyruz.ts #DIYRuZ_R8_8
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4, l5: 5, l6: 6, l7: 7, l8: 8}})
//   m.onOff({endpointNames: ["l1", "l2", "l3", "l4", "l5", "l6", "l7", "l8"]})
//   ptvo.fzLocal.ptvo_multistate_action (genMultistateInput), z2m exposes no action
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint.
#include "definitions/_generic/_shared.hpp"
#include "definitions/custom_devices_diy/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::diyruz {
namespace {
const FzConverter* const kFz_DIYRuZ_R8_8[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::custom_devices_diy::kFzPtvoMultistateAction,
};
static constexpr const auto& kTz_DIYRuZ_R8_8 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_DIYRuZ_R8_8[] = { "DIYRuZ_R8_8" };

static constexpr const auto& kEndpoints_DIYRuZ_R8_8 = ::zhc::shared_tables::kTbl_EndpointLabel_501635032d3e;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_DIYRuZ_R8_8[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l7", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l8", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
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
    {"power_on_behavior_l6", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l7", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l8", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_DIYRuZ_R8_8 = ::zhc::shared_tables::kTbl_BindingSpec_2bafd4f6a6c2;
static constexpr const auto& kReports_DIYRuZ_R8_8 = ::zhc::shared_tables::kTbl_ReportingSpec_db31d64b1a7a;
}  // namespace

extern const PreparedDefinition kDef_DIYRuZ_R8_8{
    .zigbee_models=kModels_DIYRuZ_R8_8, .zigbee_models_count=sizeof(kModels_DIYRuZ_R8_8)/sizeof(kModels_DIYRuZ_R8_8[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DIYRuZ_R8_8", .vendor="Diyruz",
    .meta=nullptr, .exposes=kExposes_DIYRuZ_R8_8, .exposes_count=sizeof(kExposes_DIYRuZ_R8_8)/sizeof(kExposes_DIYRuZ_R8_8[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_DIYRuZ_R8_8, .from_zigbee_count=sizeof(kFz_DIYRuZ_R8_8)/sizeof(kFz_DIYRuZ_R8_8[0]),
    .to_zigbee=kTz_DIYRuZ_R8_8, .to_zigbee_count=sizeof(kTz_DIYRuZ_R8_8)/sizeof(kTz_DIYRuZ_R8_8[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_DIYRuZ_R8_8, .bindings_count=sizeof(kBindings_DIYRuZ_R8_8)/sizeof(kBindings_DIYRuZ_R8_8[0]),
    .reports=kReports_DIYRuZ_R8_8, .reports_count=sizeof(kReports_DIYRuZ_R8_8)/sizeof(kReports_DIYRuZ_R8_8[0]),
    .endpoint_map=kEndpoints_DIYRuZ_R8_8, .endpoint_map_count=sizeof(kEndpoints_DIYRuZ_R8_8)/sizeof(kEndpoints_DIYRuZ_R8_8[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::diyruz
