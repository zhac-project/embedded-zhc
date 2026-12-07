// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara HLQDQ01LM smart LED controller (lumi.light.cbacn1).
// z2m-source: lumi.ts #HLQDQ01LM.
// m.light(): on/off, brightness, the identify effects (genIdentify triggerEffect) and
// power_on_behavior (genOnOff startUpOnOff 0x4003). No Lumi converters in z2m (no
// lumi_basic, no lumi_specific), so no battery / voltage / temperature.
#include <iterator>

#include "definitions/_generic/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kEffects[] = { "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect" };
constexpr const char* kPobOpts[] = { "off", "on", "toggle", "previous" };
constexpr const char* kModels[] = { "lumi.light.cbacn1" };
}

constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr,
     "Triggers an effect on the light (e.g. make light blink for a few seconds)", kEffects, std::size(kEffects)},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss", kPobOpts, std::size(kPobOpts),
     ExposeCategory::Config},
};

extern const PreparedDefinition kDefHLQDQ01LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="HLQDQ01LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
};
}
