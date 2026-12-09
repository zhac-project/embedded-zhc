// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: HzcElectric D086-ZG — per-channel hand port (z2m v26.139.0 parity).
// Zigbee dual dimmer
// z2m-source: hzc_electric.ts #D086-ZG
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.light({endpointNames: ["l1", "l2"], configureReporting: true})
//
// Per channel, as z2m names them: state_<label>, brightness_<label>,
// effect_<label> (genIdentify triggerEffect) and power_on_behavior_<label>.
// configureReporting: true — genOnOff / genLevelCtrl bound on every channel endpoint, onOff
// {0, 65000, 1} and currentLevel {5 s, 65000, 1} reported.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::hzc_electric {
namespace {
static constexpr const auto& kFz_D086_ZG = ::zhc::shared_tables::kTbl_FzPtr_548986587103;
static constexpr const auto& kTz_D086_ZG = ::zhc::shared_tables::kTbl_TzPtr_38eea61561e7;
constexpr const char* kModels_D086_ZG[] = { "DimmerSwitch-2Gang-ZB3.0" };

static constexpr const auto& kEndpoints_D086_ZG = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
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
constexpr Expose kExposes_D086_ZG[] = {
    CHANNEL("l1"), CHANNEL("l2"),
    SETTINGS("l1"), SETTINGS("l2"),
};
#undef CHANNEL
#undef SETTINGS
static constexpr const auto& kBindings_D086_ZG = ::zhc::shared_tables::kTbl_BindingSpec_2bb9f8ad74f0;
static constexpr const auto& kReports_D086_ZG = ::zhc::shared_tables::kTbl_ReportingSpec_8d99f6030099;
}  // namespace

extern const PreparedDefinition kDef_D086_ZG{
    .zigbee_models=kModels_D086_ZG, .zigbee_models_count=sizeof(kModels_D086_ZG)/sizeof(kModels_D086_ZG[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="D086-ZG", .vendor="HzcElectric",
    .meta=nullptr, .exposes=kExposes_D086_ZG, .exposes_count=sizeof(kExposes_D086_ZG)/sizeof(kExposes_D086_ZG[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D086_ZG, .from_zigbee_count=sizeof(kFz_D086_ZG)/sizeof(kFz_D086_ZG[0]),
    .to_zigbee=kTz_D086_ZG, .to_zigbee_count=sizeof(kTz_D086_ZG)/sizeof(kTz_D086_ZG[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D086_ZG, .bindings_count=sizeof(kBindings_D086_ZG)/sizeof(kBindings_D086_ZG[0]),
    .reports=kReports_D086_ZG, .reports_count=sizeof(kReports_D086_ZG)/sizeof(kReports_D086_ZG[0]),
    .endpoint_map=kEndpoints_D086_ZG, .endpoint_map_count=sizeof(kEndpoints_D086_ZG)/sizeof(kEndpoints_D086_ZG[0]),
};

}  // namespace zhc::devices::hzc_electric
