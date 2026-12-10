// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// The expose rows z2m's tuyaLight() puts on a tunable-white or single-colour Tuya light (lib/tuya.ts tuyaLight,
// lib/modernExtend.ts light()): on/off, brightness 0..254, effect with the six identify effects (no colorloop
// without colour) and do_not_disturb. A light adds its own color_temp row (the range differs per model).
// Task 3: the colour lights (FUT038Z, TS0503B, TS0505B_1) add the effect row with colorloop / stop_colorloop,
// color_power_on_behavior, color_x / color_y / color_mode and the converter lists of tuyaLight({color: true}).
// Their own header, not tuya/_shared.hpp: 1669 files include that one.
// z2m-source: lib/tuya.ts tuyaExposes.doNotDisturb (:875), tuyaExposes.colorPowerOnBehavior (:882), tuyaLight (:5034),
// lib/exposes.ts effect() (:1084), Light.withBrightness(), lib/modernExtend.ts light() effect + colorloop (:1397).

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/tuya/_shared.hpp"
#include "zhc/types.hpp"

namespace zhc::tuya {

inline constexpr Expose kExposeLightState{
    "state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0};
inline constexpr Expose kExposeLightBrightness{
    "brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0,
    ExposeCategory::State, 0, 254, 0};
inline constexpr Expose kExposeLightEffect{
    "effect", ExposeType::Enum, Access::Set, nullptr,
    "Triggers an effect on the light (e.g. make light blink for a few seconds)", ::zhc::generic::kIdentifyEffectValues,
    sizeof(::zhc::generic::kIdentifyEffectValues) / sizeof(::zhc::generic::kIdentifyEffectValues[0])};
inline constexpr Expose kExposeDoNotDisturb{
    "do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr,
    "Controls state after power outage: false = on, true = restore previous state. Power-cycle twice to ignore this "
    "setting and force on",
    nullptr, 0, ExposeCategory::Config};

// ── colour (tuyaLight({color: true}), xy, applyRedFix) ──────────────────────────────────────────────────────────
inline constexpr const char* kLightEffectColorValues[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop"};
inline constexpr Expose kExposeLightEffectColor{
    "effect", ExposeType::Enum, Access::Set, nullptr,
    "Triggers an effect on the light (e.g. make light blink for a few seconds)", kLightEffectColorValues,
    sizeof(kLightEffectColorValues) / sizeof(kLightEffectColorValues[0])};
inline constexpr const char* kColorPowerOnValues[] = {"initial", "previous", "customized"};
inline constexpr Expose kExposeColorPowerOnBehavior{
    "color_power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Power on behavior state",
    kColorPowerOnValues, sizeof(kColorPowerOnValues) / sizeof(kColorPowerOnValues[0]), ExposeCategory::Config};
// color_temp with z2m's bounds (mired), for the lights with colorTemp: {range: [153, 500]}.
inline constexpr Expose kExposeLightColorTemp153_500{
    "color_temp", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature of this light", nullptr, 0,
    ExposeCategory::State, 153, 500, 0};
inline constexpr Expose kExposeLightColorX{"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0};
inline constexpr Expose kExposeLightColorY{"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0};
// Which of hs / xy / color_temp the light shows (kFzColor); z2m has no expose for it, the hub lists what it publishes.
inline constexpr Expose kExposeLightColorMode{
    "color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes,
    sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])};

// fromZigbee: m.light (on/off, brightness, colour temperature, colour) + tuyaFz.brightness (genLevelCtrl 0xF000).
inline constexpr const FzConverter* kFzTuyaLightColor[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor, &::zhc::tuya::kFzTuyaBrightness};
inline constexpr const FzConverter* kFzTuyaLightColorNoCt[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::generic::kFzColor, &::zhc::tuya::kFzTuyaBrightness};
// toZigbee: m.light + tz.effect (identify effects, colorloop) + tuya do_not_disturb + color_power_on_behavior.
inline constexpr const TzConverter* kTzTuyaLightColor[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorRedFix, &::zhc::generic::kTzEffect, &::zhc::generic::kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior};
inline constexpr const TzConverter* kTzTuyaLightColorNoCt[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzEffectColorLoop, &::zhc::tuya::kTzTuyaDoNotDisturb,
    &::zhc::tuya::kTzTuyaColorPowerOnBehavior};

}  // namespace zhc::tuya
