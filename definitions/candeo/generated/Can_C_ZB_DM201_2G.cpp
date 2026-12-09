// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Candeo C-ZB-DM201-2G — per-channel hand port (z2m v26.139.0 parity).
// Zigbee 2 gang dimmer module
// z2m-source: candeo.ts #C-ZB-DM201-2G
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.light({endpointNames: ["l1", "l2"], configureReporting: true,
//            levelReportingConfig: {min: 1, max: 3600, change: 1},
//            levelConfig: {features: ["on_level", "current_level_startup"]},
//            powerOnBehavior: true, effect: false})
//
// Each gang has state_lN, brightness_lN, power_on_behavior_lN and its level_config
// features as flat keys (on_level_lN, current_level_startup_lN; the composite flattened
// as ZHAC does). Configure: bind genOnOff + genLevelCtrl, report onOff {0, 65000, 1} and
// currentLevel {1, 3600, 1} on both endpoints.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"


namespace zhc::devices::candeo {
namespace {
const FzConverter* const kFz_C_ZB_DM201_2G[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzLevelConfig,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_C_ZB_DM201_2G[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_C_ZB_DM201_2G[] = { "C-ZB-DM201-2G" };

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;
#define DM201_GANG(n) \
    {"state_l" #n, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_l" #n, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 254, 1}, \
    {"on_level_l" #n, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::Config, 1, 254, 1}, \
    {"current_level_startup_l" #n, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::Config, 1, 254, 1}
constexpr Expose kExposes_C_ZB_DM201_2G[] = {
    DM201_GANG(1),
    DM201_GANG(2),
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
#undef DM201_GANG

static constexpr const auto& kBindings_C_ZB_DM201_2G = ::zhc::shared_tables::kTbl_BindingSpec_2bb9f8ad74f0;
constexpr ReportingSpec kReports_C_ZB_DM201_2G[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 1, 3600, 1, 0},
    {2, 0x0008, 0x0000, 0x20, 1, 3600, 1, 0},
};

static constexpr const auto& kEndpoints_C_ZB_DM201_2G = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;

}  // namespace

extern const PreparedDefinition kDef_C_ZB_DM201_2G{
    .zigbee_models=kModels_C_ZB_DM201_2G, .zigbee_models_count=sizeof(kModels_C_ZB_DM201_2G)/sizeof(kModels_C_ZB_DM201_2G[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-DM201-2G", .vendor="Candeo",
    .meta=nullptr, .exposes=kExposes_C_ZB_DM201_2G, .exposes_count=sizeof(kExposes_C_ZB_DM201_2G)/sizeof(kExposes_C_ZB_DM201_2G[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_DM201_2G, .from_zigbee_count=sizeof(kFz_C_ZB_DM201_2G)/sizeof(kFz_C_ZB_DM201_2G[0]),
    .to_zigbee=kTz_C_ZB_DM201_2G, .to_zigbee_count=sizeof(kTz_C_ZB_DM201_2G)/sizeof(kTz_C_ZB_DM201_2G[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_C_ZB_DM201_2G, .bindings_count=sizeof(kBindings_C_ZB_DM201_2G)/sizeof(kBindings_C_ZB_DM201_2G[0]),
    .reports=kReports_C_ZB_DM201_2G, .reports_count=sizeof(kReports_C_ZB_DM201_2G)/sizeof(kReports_C_ZB_DM201_2G[0]),
    .endpoint_map       = kEndpoints_C_ZB_DM201_2G,
    .endpoint_map_count = sizeof(kEndpoints_C_ZB_DM201_2G)/sizeof(kEndpoints_C_ZB_DM201_2G[0]),
};

}  // namespace zhc::devices::candeo
