// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider U202DST600ZB — auto-generated.
// EZinstall3 2 gang 2x300W dimmer module
// z2m-source: schneider_electric.ts #U202DST600ZB
//   m.deviceEndpoints({endpoints: {l1: 10, l2: 11}}), m.light({endpointNames: ["l1", "l2"], configureReporting: true})
//
// Per channel: state_lN, brightness_lN, effect_lN, power_on_behavior_lN. Configure: genOnOff +
// genLevelCtrl bound on 10 / 11, onOff {0, 65000, 1} and currentLevel {5 s, 65000, 1} reported (the
// port bound endpoint 1, which the module does not have).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schneider {
namespace {
static constexpr const auto& kFz_U202DST600ZB = ::zhc::shared_tables::kTbl_FzPtr_548986587103;
static constexpr const auto& kTz_U202DST600ZB = ::zhc::shared_tables::kTbl_TzPtr_38eea61561e7;
constexpr const char* kModels_U202DST600ZB[] = { "U202DST600ZB" };
static constexpr const auto& kEndpoints_U202DST600ZB = ::zhc::shared_tables::kTbl_EndpointLabel_fcbce6742801;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
constexpr Expose kExposes_U202DST600ZB[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::State, 0, 254, 1},
    {"effect_l1", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"effect_l2", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_U202DST600ZB = ::zhc::shared_tables::kTbl_BindingSpec_e7614dec8af0;
static constexpr const auto& kReports_U202DST600ZB = ::zhc::shared_tables::kTbl_ReportingSpec_e0cc03def407;
}  // namespace

extern const PreparedDefinition kDef_U202DST600ZB{
    .zigbee_models=kModels_U202DST600ZB, .zigbee_models_count=sizeof(kModels_U202DST600ZB)/sizeof(kModels_U202DST600ZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="U202DST600ZB", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_U202DST600ZB, .exposes_count=sizeof(kExposes_U202DST600ZB)/sizeof(kExposes_U202DST600ZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_U202DST600ZB, .from_zigbee_count=sizeof(kFz_U202DST600ZB)/sizeof(kFz_U202DST600ZB[0]),
    .to_zigbee=kTz_U202DST600ZB, .to_zigbee_count=sizeof(kTz_U202DST600ZB)/sizeof(kTz_U202DST600ZB[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_U202DST600ZB, .bindings_count=sizeof(kBindings_U202DST600ZB)/sizeof(kBindings_U202DST600ZB[0]),
    .reports=kReports_U202DST600ZB, .reports_count=sizeof(kReports_U202DST600ZB)/sizeof(kReports_U202DST600ZB[0]),
    .endpoint_map=kEndpoints_U202DST600ZB, .endpoint_map_count=sizeof(kEndpoints_U202DST600ZB)/sizeof(kEndpoints_U202DST600ZB[0]),
};

}  // namespace zhc::devices::schneider
