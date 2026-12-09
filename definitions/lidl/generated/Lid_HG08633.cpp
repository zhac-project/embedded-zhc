// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lidl HG08633 — Livarno gardenspot RGB (W6-T7c2; was a state / battery / voltage stub).
// z2m: tuyaLight({colorTemp: {range: [153, 500]}, color: {modes: ["hs", "xy"]}})
// tuyaLight = m.light without power_on_behavior / color_temp_startup, + tuya.fz.brightness (genLevelCtrl 0xF000),
// do_not_disturb, color_power_on_behavior; applyRedFix (kTzColorRedFix), no enhanced hue. color_mode as z2m's
// fz.color_colortemp publishes it. Configure as z2m's dump: no binds; light.ts reads colorCapabilities /
// colorTempPhysicalMin / Max. Not ported: the colorCapabilities cache write (z2m host bookkeeping).
// z2m-source: lidl.ts #HG08633
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::lidl {
namespace {
using namespace ::zhc::generic;
constexpr const char* kModels[] = { "TS0505B" };
constexpr const char* kManus[] = { "_TZ3000_lxw3zcdk" };
constexpr const char* kEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };
constexpr const char* kColorPowerOn[] = { "initial", "previous", "customized" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 1},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 500, 1},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kColorModes, sizeof(kColorModes) / sizeof(kColorModes[0])},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light", kEffects,
     sizeof(kEffects) / sizeof(kEffects[0])},
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"color_power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Power on behavior state", kColorPowerOn,
     sizeof(kColorPowerOn) / sizeof(kColorPowerOn[0]), ExposeCategory::Config},
};
const FzConverter* const kFz[] = {
    &kFzOnOff, &kFzBrightness, &kFzColorTemperature, &kFzColor, &::zhc::tuya::kFzTuyaBrightness };
const TzConverter* const kTz[] = {
    &kTzOnOff, &kTzBrightness, &kTzColorTemp, &kTzColorRedFix, &kTzEffect, &kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };
}  // namespace

extern const PreparedDefinition kDef_HG08633{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="HG08633", .vendor="Lidl",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigReadLightColor, .config_steps_count=kConfigReadLightColorCount,
};

}  // namespace zhc::devices::lidl
