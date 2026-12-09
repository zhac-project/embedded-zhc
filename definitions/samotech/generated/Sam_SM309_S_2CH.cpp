// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Samotech SM309-S-2CH — auto-generated.
// Zigbee 2 channel in wall dimmer
// z2m-source: samotech.ts #SM309-S-2CH
//   m.deviceEndpoints({endpoints: {1: 1, 2: 2}}), m.light({endpointNames: ["1", "2"]}), meta {multiEndpoint}
//
// Per channel: state_N, brightness_N, effect_N and power_on_behavior_N. m.light without
// configureReporting reports nothing; no bind (W6-T3 removed the port's genOnOff / genLevelCtrl binds).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::samotech {
namespace {
static constexpr const auto& kFz_SM309_S_2CH = ::zhc::shared_tables::kTbl_FzPtr_548986587103;
static constexpr const auto& kTz_SM309_S_2CH = ::zhc::shared_tables::kTbl_TzPtr_38eea61561e7;
constexpr const char* kModels_SM309_S_2CH[] = { "SM309-S-2CH" };
static constexpr const auto& kEndpoints_SM309_S_2CH = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
constexpr Expose kExposes_SM309_S_2CH[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"effect_1", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"effect_2", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"power_on_behavior_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
}  // namespace

extern const PreparedDefinition kDef_SM309_S_2CH{
    .zigbee_models=kModels_SM309_S_2CH, .zigbee_models_count=sizeof(kModels_SM309_S_2CH)/sizeof(kModels_SM309_S_2CH[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SM309-S-2CH", .vendor="Samotech",
    .meta=nullptr, .exposes=kExposes_SM309_S_2CH, .exposes_count=sizeof(kExposes_SM309_S_2CH)/sizeof(kExposes_SM309_S_2CH[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SM309_S_2CH, .from_zigbee_count=sizeof(kFz_SM309_S_2CH)/sizeof(kFz_SM309_S_2CH[0]),
    .to_zigbee=kTz_SM309_S_2CH, .to_zigbee_count=sizeof(kTz_SM309_S_2CH)/sizeof(kTz_SM309_S_2CH[0]),
    .configure=nullptr, .on_event=nullptr,
        .endpoint_map=kEndpoints_SM309_S_2CH, .endpoint_map_count=sizeof(kEndpoints_SM309_S_2CH)/sizeof(kEndpoints_SM309_S_2CH[0]),
};

}  // namespace zhc::devices::samotech
