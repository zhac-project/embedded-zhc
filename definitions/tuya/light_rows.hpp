// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// The expose rows z2m's tuyaLight() puts on a tunable-white or single-colour Tuya light (lib/tuya.ts tuyaLight,
// lib/modernExtend.ts light()): on/off, brightness 0..254, effect with the six identify effects (no colorloop
// without colour) and do_not_disturb. A light adds its own color_temp row (the range differs per model).
// Their own header, not tuya/_shared.hpp: 1669 files include that one.
// z2m-source: lib/tuya.ts tuyaExposes.doNotDisturb (:875), lib/exposes.ts effect() (:1084), Light.withBrightness().

#include "definitions/_generic/_shared.hpp"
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

}  // namespace zhc::tuya
