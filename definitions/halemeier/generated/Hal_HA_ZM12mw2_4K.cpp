// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Halemeier HA-ZM12mw2-4K — per-channel hand port (z2m v26.139.0 parity).
// 4-channel WS LED driver
// z2m-source: halemeier.ts #HA-ZM12mw2-4K
//   m.light({colorTemp: {range: [160, 450]}, endpointNames: ["l1", "l2", "l3", "l4"]})
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4}})
//
// Per channel, as z2m names them: state_<label>, brightness_<label>, color_temp_<label>, color_temp_startup_<label>,
// effect_<label> (genIdentify triggerEffect) and power_on_behavior_<label>.
// m.light without configureReporting configures nothing; the port's binds are kept.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::halemeier {
namespace {
const FzConverter* const kFz_HA_ZM12mw2_4K[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_HA_ZM12mw2_4K[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_HA_ZM12mw2_4K[] = { "HA-ZM12mw2-4K" };

constexpr ::zhc::EndpointLabel kEndpoints_HA_ZM12mw2_4K[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 254, 1}, \
    {"color_temp_" l, ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, \
     ExposeCategory::State, 160, 450, 1}, \
    {"color_temp_startup_" l, ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, \
     ExposeCategory::State, 160, 450, 1}
#define SETTINGS(l) \
    {"effect_" l, ExposeType::Enum, Access::Set, nullptr, nullptr, kEffects, \
     sizeof(kEffects) / sizeof(kEffects[0])}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_HA_ZM12mw2_4K[] = {
    CHANNEL("l1"), CHANNEL("l2"), CHANNEL("l3"), CHANNEL("l4"),
    SETTINGS("l1"), SETTINGS("l2"), SETTINGS("l3"), SETTINGS("l4"),
};
#undef CHANNEL
#undef SETTINGS
constexpr BindingSpec kBindings_HA_ZM12mw2_4K[] = { {1, 0x0006}, {1, 0x0008} };
}  // namespace

extern const PreparedDefinition kDef_HA_ZM12mw2_4K{
    .zigbee_models=kModels_HA_ZM12mw2_4K, .zigbee_models_count=sizeof(kModels_HA_ZM12mw2_4K)/sizeof(kModels_HA_ZM12mw2_4K[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HA-ZM12mw2-4K", .vendor="Halemeier",
    .meta=nullptr, .exposes=kExposes_HA_ZM12mw2_4K, .exposes_count=sizeof(kExposes_HA_ZM12mw2_4K)/sizeof(kExposes_HA_ZM12mw2_4K[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HA_ZM12mw2_4K, .from_zigbee_count=sizeof(kFz_HA_ZM12mw2_4K)/sizeof(kFz_HA_ZM12mw2_4K[0]),
    .to_zigbee=kTz_HA_ZM12mw2_4K, .to_zigbee_count=sizeof(kTz_HA_ZM12mw2_4K)/sizeof(kTz_HA_ZM12mw2_4K[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_HA_ZM12mw2_4K, .bindings_count=sizeof(kBindings_HA_ZM12mw2_4K)/sizeof(kBindings_HA_ZM12mw2_4K[0]),
    .endpoint_map=kEndpoints_HA_ZM12mw2_4K, .endpoint_map_count=sizeof(kEndpoints_HA_ZM12mw2_4K)/sizeof(kEndpoints_HA_ZM12mw2_4K[0]),
};

}  // namespace zhc::devices::halemeier
