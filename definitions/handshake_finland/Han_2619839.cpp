// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Handshake Finland 2619839 — per-channel hand port (z2m v26.139.0 parity).
// 2 gang smart push dimmer
// z2m-source: handshake_finland.ts #2619839
//   deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   light({endpointNames: ["l1", "l2"], configureReporting: true}), meta.multiEndpoint
//
// Per channel, as z2m names them: state_<label>, brightness_<label>,
// effect_<label> (genIdentify triggerEffect) and power_on_behavior_<label>.
// configureReporting: true — genOnOff / genLevelCtrl bound on every channel endpoint, onOff
// {0, 65000, 1} and currentLevel {5 s, 65000, 1} reported.
// The port reported with a 3600 s maximum; z2m's MAX is 65000.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::handshake_finland {
namespace {
static constexpr const auto& kFz_2619839 = ::zhc::shared_tables::kTbl_FzPtr_548986587103;
static constexpr const auto& kTz_2619839 = ::zhc::shared_tables::kTbl_TzPtr_38eea61561e7;
constexpr const char* kModels_2619839[] = { "AGGE Zigbee 2 gang smart push dimmer" };

static constexpr const auto& kEndpoints_2619839 = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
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
constexpr Expose kExposes_2619839[] = {
    CHANNEL("l1"), CHANNEL("l2"),
    SETTINGS("l1"), SETTINGS("l2"),
};
#undef CHANNEL
#undef SETTINGS
static constexpr const auto& kBindings_2619839 = ::zhc::shared_tables::kTbl_BindingSpec_2bb9f8ad74f0;
static constexpr const auto& kReports_2619839 = ::zhc::shared_tables::kTbl_ReportingSpec_8d99f6030099;
}  // namespace

extern const PreparedDefinition kDef_2619839{
    .zigbee_models=kModels_2619839, .zigbee_models_count=sizeof(kModels_2619839)/sizeof(kModels_2619839[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="2619839", .vendor="Handshake Finland",
    .meta=nullptr, .exposes=kExposes_2619839, .exposes_count=sizeof(kExposes_2619839)/sizeof(kExposes_2619839[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_2619839, .from_zigbee_count=sizeof(kFz_2619839)/sizeof(kFz_2619839[0]),
    .to_zigbee=kTz_2619839, .to_zigbee_count=sizeof(kTz_2619839)/sizeof(kTz_2619839[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_2619839, .bindings_count=sizeof(kBindings_2619839)/sizeof(kBindings_2619839[0]),
    .reports=kReports_2619839, .reports_count=sizeof(kReports_2619839)/sizeof(kReports_2619839[0]),
    .endpoint_map=kEndpoints_2619839, .endpoint_map_count=sizeof(kEndpoints_2619839)/sizeof(kEndpoints_2619839[0]),
};

}  // namespace zhc::devices::handshake_finland
