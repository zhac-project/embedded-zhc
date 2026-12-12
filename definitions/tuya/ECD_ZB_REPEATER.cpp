// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: ECODO ECD-ZB-REPEATER — repeater with indicator LED.
// z2m-source: tuya.ts #ECD-ZB-REPEATER
//   tuyaLight(): m.light (on / off, brightness, effect) + tuya brightness (0xF000) + do_not_disturb; no reporting. light.ts
//   configure reads colorCapabilities and colorTempPhysicalMin / Max on an endpoint with lightingColorCtrl (kConfigReadLightColor).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::tuya::kFzTuyaBrightness,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzBrightnessMove,
    &::zhc::tuya::kTzTuyaDoNotDisturb,
};
constexpr const char* kEnum0[] = { "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect" };
constexpr const char* kModels[] = { "TS0501B" };
constexpr const char* kManus[] = {
    "_TZ3210_cmnwaylf",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, "Controls state after power outage: false = on, true = restore previous state. Power-cycle twice to ignore this setting and force on", nullptr, 0, ExposeCategory::Config},
};
}  // namespace

extern const PreparedDefinition kDef_ECD_ZB_REPEATER{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ECD-ZB-REPEATER", .vendor="ECODO",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=::zhc::generic::kConfigReadLightColor, .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
