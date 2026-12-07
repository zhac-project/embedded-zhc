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

namespace zhc::devices::lonsonho {
namespace {
const FzConverter* const kFz_QS_Zigbee_D02_TRIAC_2C_L[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_QS_Zigbee_D02_TRIAC_2C_L[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_QS_Zigbee_D02_TRIAC_2C_L[] = { "TS110F" };
constexpr const char* kManus_QS_Zigbee_D02_TRIAC_2C_L[] = { "_TZ3000_92chsky7" };

constexpr ::zhc::EndpointLabel kEndpoints_QS_Zigbee_D02_TRIAC_2C_L[] = { {"l1", 1}, {"l2", 2} };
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
constexpr BindingSpec kBindings_QS_Zigbee_D02_TRIAC_2C_L[] = { {1, 0x0006}, {1, 0x0008}, {2, 0x0006}, {2, 0x0008} };
constexpr ReportingSpec kReports_QS_Zigbee_D02_TRIAC_2C_L[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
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
