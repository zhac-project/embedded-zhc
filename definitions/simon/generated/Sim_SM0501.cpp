// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Simon SM0501 — per-channel hand port (z2m v26.139.0 parity).
// 3 gang smart dimming switch
// z2m-source: simon.ts #SM0501
//   m.deviceEndpoints({endpoints: {left: 1, center: 3, right: 4}}),
//   m.light({endpointNames: ["left", "center", "right"]})
//
// Per channel: state_<label>, brightness_<label>, effect_<label> and power_on_behavior_<label>.
// m.light without configureReporting reports nothing; the port's genOnOff / genLevelCtrl binds on
// endpoint 1 stay.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::simon {
namespace {
const FzConverter* const kFz_SM0501[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_SM0501[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_SM0501[] = { "SM0501" };

constexpr ::zhc::EndpointLabel kEndpoints_SM0501[] = { {"left", 1}, {"center", 3}, {"right", 4} };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 254, 1}, \
    {"effect_" l, ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light", \
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_SM0501[] = { CHANNEL("left"), CHANNEL("center"), CHANNEL("right") };
#undef CHANNEL
constexpr BindingSpec kBindings_SM0501[] = { {1, 0x0006}, {1, 0x0008} };
}  // namespace

extern const PreparedDefinition kDef_SM0501{
    .zigbee_models=kModels_SM0501, .zigbee_models_count=sizeof(kModels_SM0501)/sizeof(kModels_SM0501[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SM0501", .vendor="Simon",
    .meta=nullptr, .exposes=kExposes_SM0501, .exposes_count=sizeof(kExposes_SM0501)/sizeof(kExposes_SM0501[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SM0501, .from_zigbee_count=sizeof(kFz_SM0501)/sizeof(kFz_SM0501[0]),
    .to_zigbee=kTz_SM0501, .to_zigbee_count=sizeof(kTz_SM0501)/sizeof(kTz_SM0501[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SM0501, .bindings_count=sizeof(kBindings_SM0501)/sizeof(kBindings_SM0501[0]),
    .endpoint_map=kEndpoints_SM0501, .endpoint_map_count=sizeof(kEndpoints_SM0501)/sizeof(kEndpoints_SM0501[0]),
};

}  // namespace zhc::devices::simon
