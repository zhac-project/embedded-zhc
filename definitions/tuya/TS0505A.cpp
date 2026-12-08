// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0505A RGB+CCT light controller (z2m TS0505A, zigbeeModel TS0505A; Lidl / Livarno strips).
// tuyaLight({colorTemp: {range: undefined}, color: true}): light with color_temp (z2m's default range
// [150, 500]) and xy colour, tuya.fz.brightness (genLevelCtrl 0xF000), effect, do_not_disturb and
// color_power_on_behavior; meta applyRedFix (tuyaLight's default) → kTzColorRedFix. color_mode as z2m's
// fz.color_colortemp publishes it (no z2m expose; the hub shows it). Configure as z2m (configureReporting
// false): no binds, no reporting; light.ts configure reads colorCapabilities and colorTempPhysicalMin / Max.
// W3-T3 (L1 review M6): before, no colour writer and no colour-temperature range.
// Not ported: power source "when unknown".
// z2m-source: tuya.ts #TS0505A
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"   // kTzColorRedFix
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature, &::zhc::generic::kFzColor, &::zhc::tuya::kFzTuyaBrightness };
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp, &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };
constexpr const char* kModels[] = { "TS0505A" };
constexpr const char* kEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };
constexpr const char* kColorPowerOn[] = { "initial", "previous", "customized" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 1},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 150, 500, 1},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes,
     sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light", kEffects,
     sizeof(kEffects) / sizeof(kEffects[0])},
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"color_power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Power on behavior state", kColorPowerOn,
     sizeof(kColorPowerOn) / sizeof(kColorPowerOn[0]), ExposeCategory::Config},
};
constexpr WhiteLabel kWhiteLabels_TS0505A[] = {
    {"Lidl","HG06106B"},
    {"Lidl","HG06106A"},
    {"Lidl","HG06106C"},
    {"Lidl","14148906L"},
    {"Lidl","14149505L/14149506L_1"},
    {"Mycket","MS-SP-LE27WRGB"},
    {"Lidl","HG06104A"},
};
}  // namespace

extern const PreparedDefinition kDefTS0505A{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0505A",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0505A, .white_labels_count=sizeof(kWhiteLabels_TS0505A)/sizeof(kWhiteLabels_TS0505A[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=::zhc::generic::kConfigReadLightColor,
    .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
};
}
