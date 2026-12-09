// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lonsonho QS-Zigbee-D02-TRIAC-2C-L — per-channel hand port (z2m v26.139.0 parity).
// 2 gang smart dimmer switch module without neutral
// z2m-source: lonsonho.ts #QS-Zigbee-D02-TRIAC-2C-L
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.light({endpointNames: ["l1", "l2"], configureReporting: true})
//
// Per channel, as z2m names them: state_<label>, brightness_<label>,
// effect_<label> (genIdentify triggerEffect) and power_on_behavior_<label>.
// configureReporting: true — genOnOff / genLevelCtrl bound on every channel endpoint, onOff
// {0, 65000, 1} and currentLevel {5 s, 65000, 1} reported.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lonsonho {
namespace {
static constexpr const auto& kFz_QS_Zigbee_D02_TRIAC_2C_L = ::zhc::shared_tables::kTbl_FzPtr_548986587103;
static constexpr const auto& kTz_QS_Zigbee_D02_TRIAC_2C_L = ::zhc::shared_tables::kTbl_TzPtr_38eea61561e7;
constexpr const char* kModels_QS_Zigbee_D02_TRIAC_2C_L[] = { "TS110F" };
constexpr const char* kManus_QS_Zigbee_D02_TRIAC_2C_L[] = { "_TZ3000_92chsky7" };

static constexpr const auto& kEndpoints_QS_Zigbee_D02_TRIAC_2C_L = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 254, 1}
#define SETTINGS(l) \
    {"effect_" l, ExposeType::Enum, Access::Set, nullptr, nullptr, kEffects, \
     sizeof(kEffects) / sizeof(kEffects[0])}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_QS_Zigbee_D02_TRIAC_2C_L[] = {
    CHANNEL("l1"), CHANNEL("l2"),
    SETTINGS("l1"), SETTINGS("l2"),
};
#undef CHANNEL
#undef SETTINGS
static constexpr const auto& kBindings_QS_Zigbee_D02_TRIAC_2C_L = ::zhc::shared_tables::kTbl_BindingSpec_2bb9f8ad74f0;
static constexpr const auto& kReports_QS_Zigbee_D02_TRIAC_2C_L = ::zhc::shared_tables::kTbl_ReportingSpec_8d99f6030099;
}  // namespace

extern const PreparedDefinition kDef_QS_Zigbee_D02_TRIAC_2C_L{
    .zigbee_models=kModels_QS_Zigbee_D02_TRIAC_2C_L, .zigbee_models_count=sizeof(kModels_QS_Zigbee_D02_TRIAC_2C_L)/sizeof(kModels_QS_Zigbee_D02_TRIAC_2C_L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_QS_Zigbee_D02_TRIAC_2C_L, .manufacturer_names_count=sizeof(kManus_QS_Zigbee_D02_TRIAC_2C_L)/sizeof(kManus_QS_Zigbee_D02_TRIAC_2C_L[0]),
    .model="QS-Zigbee-D02-TRIAC-2C-L", .vendor="Lonsonho",
    .meta=nullptr, .exposes=kExposes_QS_Zigbee_D02_TRIAC_2C_L, .exposes_count=sizeof(kExposes_QS_Zigbee_D02_TRIAC_2C_L)/sizeof(kExposes_QS_Zigbee_D02_TRIAC_2C_L[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QS_Zigbee_D02_TRIAC_2C_L, .from_zigbee_count=sizeof(kFz_QS_Zigbee_D02_TRIAC_2C_L)/sizeof(kFz_QS_Zigbee_D02_TRIAC_2C_L[0]),
    .to_zigbee=kTz_QS_Zigbee_D02_TRIAC_2C_L, .to_zigbee_count=sizeof(kTz_QS_Zigbee_D02_TRIAC_2C_L)/sizeof(kTz_QS_Zigbee_D02_TRIAC_2C_L[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_QS_Zigbee_D02_TRIAC_2C_L, .bindings_count=sizeof(kBindings_QS_Zigbee_D02_TRIAC_2C_L)/sizeof(kBindings_QS_Zigbee_D02_TRIAC_2C_L[0]),
    .reports=kReports_QS_Zigbee_D02_TRIAC_2C_L, .reports_count=sizeof(kReports_QS_Zigbee_D02_TRIAC_2C_L)/sizeof(kReports_QS_Zigbee_D02_TRIAC_2C_L[0]),
    .endpoint_map=kEndpoints_QS_Zigbee_D02_TRIAC_2C_L, .endpoint_map_count=sizeof(kEndpoints_QS_Zigbee_D02_TRIAC_2C_L)/sizeof(kEndpoints_QS_Zigbee_D02_TRIAC_2C_L[0]),
};

}  // namespace zhc::devices::lonsonho
