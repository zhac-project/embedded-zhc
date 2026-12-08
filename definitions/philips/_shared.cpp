// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Shared bundles for Philips Hue ports.  The four light tiers cover
// ~98 % of Hue device coverage; sensors and the dimmer switch use the
// bespoke arrays below.  Every light tier is philips.m.light with Hue
// effects (effect / effect_speed / effect_color over manuSpecificPhilips2,
// hue_effects.hpp); the gradient tier adds the gradient keys.
// z2m-source: lib/philips.ts light()
#include "definitions/philips/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/philips/hue_effects.hpp"

namespace zhc::devices::philips {

// ── Plain light  (philips.m.light()) ────────────────────────────────
const ::zhc::FzConverter* const kFzPhilipsLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzPhilips2State,
};
static_assert(kFzPhilipsLightCount == std::size(kFzPhilipsLight));

const ::zhc::TzConverter* const kTzPhilipsLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
};
static_assert(kTzPhilipsLightCount == std::size(kTzPhilipsLight));

const ::zhc::Expose kExposesPhilipsLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
    kExposeHueEffectWhite,
    kExposeEffectSpeed,
    kExposeEffectColor,
};
static_assert(kExposesPhilipsLightCount == std::size(kExposesPhilipsLight));

const ::zhc::BindingSpec kBindingsPhilipsLight[] = {
    { 1, 0x0006 }, { 1, 0x0008 },
};
static_assert(kBindingsPhilipsLightCount == std::size(kBindingsPhilipsLight));

// ── White-ambiance light  (philips.m.light({colorTemp})) ────────────
const ::zhc::FzConverter* const kFzPhilipsCTLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &kFzPhilips2State,
};
static_assert(kFzPhilipsCTLightCount == std::size(kFzPhilipsCTLight));

const ::zhc::TzConverter* const kTzPhilipsCTLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
};
static_assert(kTzPhilipsCTLightCount == std::size(kTzPhilipsCTLight));

const ::zhc::Expose kExposesPhilipsCTLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposePowerOnBehavior,
    kExposeHueEffectWhite,
    kExposeEffectSpeed,
    kExposeEffectColor,
};
static_assert(kExposesPhilipsCTLightCount == std::size(kExposesPhilipsCTLight));

const ::zhc::BindingSpec kBindingsPhilipsCTLight[] = {
    { 1, 0x0006 }, { 1, 0x0008 }, { 1, 0x0300 },
};
static_assert(kBindingsPhilipsCTLightCount == std::size(kBindingsPhilipsCTLight));

// ── White-ambiance light without Hue effects ────────────────────────
// philips.m.light({colorTemp, hueEffect: false}) / m.light({colorTemp}): z2m's e.effect() (the identify
// effects, genIdentify triggerEffect) instead of the Hue ones.
const ::zhc::FzConverter* const kFzPhilipsCTLightPlain[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
static_assert(kFzPhilipsCTLightPlainCount == std::size(kFzPhilipsCTLightPlain));

const ::zhc::TzConverter* const kTzPhilipsCTLightPlain[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzEffect,
};
static_assert(kTzPhilipsCTLightPlainCount == std::size(kTzPhilipsCTLightPlain));

const ::zhc::Expose kExposesPhilipsCTLightPlain[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposePowerOnBehavior,
    kExposeIdentifyEffect,
};
static_assert(kExposesPhilipsCTLightPlainCount == std::size(kExposesPhilipsCTLightPlain));

// ── Colour-only light  (legacy LLC0xx — Hue Living Colors) ──────────
const ::zhc::FzConverter* const kFzPhilipsColorLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzPhilips2State,
};
static_assert(kFzPhilipsColorLightCount == std::size(kFzPhilipsColorLight));

const ::zhc::TzConverter* const kTzPhilipsColorLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
};
static_assert(kTzPhilipsColorLightCount == std::size(kTzPhilipsColorLight));

const ::zhc::Expose kExposesPhilipsColorLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposePowerOnBehavior,
    kExposeHueEffectColor,
    kExposeEffectSpeed,
    kExposeEffectColor,
};
static_assert(kExposesPhilipsColorLightCount == std::size(kExposesPhilipsColorLight));

// ── Full-spectrum colour + CT  (philips.m.light({colorTemp, color})) ─
const ::zhc::FzConverter* const kFzPhilipsColorCTLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &kFzPhilips2State,
};
static_assert(kFzPhilipsColorCTLightCount == std::size(kFzPhilipsColorCTLight));

const ::zhc::TzConverter* const kTzPhilipsColorCTLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
};
static_assert(kTzPhilipsColorCTLightCount == std::size(kTzPhilipsColorCTLight));

const ::zhc::Expose kExposesPhilipsColorCTLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposePowerOnBehavior,
    kExposeHueEffectColor,
    kExposeEffectSpeed,
    kExposeEffectColor,
};
static_assert(kExposesPhilipsColorCTLightCount == std::size(kExposesPhilipsColorCTLight));

// ── Gradient colour + CT  (philips.m.light({colorTemp, color, gradient: true})) ─
// The ColorCT tier plus gradient_scene / gradient / gradient_style / gradient_scale / gradient_offset.
const ::zhc::TzConverter* const kTzPhilipsGradientLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &kTzHueEffect,
    &::zhc::generic::kTzEffect,
    &kTzEffectSpeed,
    &kTzEffectColor,
    &kTzGradientScene,
    &kTzGradient,
    &kTzGradientStyle,
    &kTzGradientScale,
    &kTzGradientOffset,
};
static_assert(kTzPhilipsGradientLightCount == std::size(kTzPhilipsGradientLight));

const ::zhc::Expose kExposesPhilipsGradientLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposePowerOnBehavior,
    kExposeGradientScene,
    kExposeGradient,
    kExposeHueEffectColor,
    kExposeEffectSpeed,
    kExposeEffectColor,
    kExposeGradientStyle,
    kExposeGradientScale,
    kExposeGradientOffset,
};
static_assert(kExposesPhilipsGradientLightCount == std::size(kExposesPhilipsGradientLight));

// ── Hue motion sensor (SML00x) ──────────────────────────────────────
// z2m wires `fz.battery, fz.occupancy, fz.temperature` plus `m.illuminance()`.
// `kFzOccupancy` (generic msOccupancySensing 0x0406 decoder, attr 0x0000 bit
// 0) closes z2m's `fz.occupancy` for the `occupancy` expose below — the
// 0x0406 binding is already declared in kBindingsPhilipsMotionSensor.  The
// remaining z2m channels (motion_sensitivity / led_indication /
// occupancy_timeout via philips.tz.hue_motion_*) are Hue-specific
// manuSpecific writes with no generic converter and stay unported (tracked in
// docs/PHILIPS_PARITY.md "runtime gaps").
const ::zhc::FzConverter* const kFzPhilipsMotionSensor[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIlluminance,
};
static_assert(kFzPhilipsMotionSensorCount == std::size(kFzPhilipsMotionSensor));

const ::zhc::Expose kExposesPhilipsMotionSensor[] = {
    { "battery",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "%",   nullptr, nullptr, 0 },
    { "temperature", ::zhc::ExposeType::Numeric, ::zhc::Access::State, "°C",  nullptr, nullptr, 0 },
    { "illuminance", ::zhc::ExposeType::Numeric, ::zhc::Access::State, "lx",  nullptr, nullptr, 0 },
    { "occupancy",   ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
};
static_assert(kExposesPhilipsMotionSensorCount == std::size(kExposesPhilipsMotionSensor));

const ::zhc::BindingSpec kBindingsPhilipsMotionSensor[] = {
    { 2, 0x0001 }, // genPowerCfg
    { 2, 0x0400 }, // msIlluminanceMeasurement
    { 2, 0x0402 }, // msTemperatureMeasurement
    { 2, 0x0406 }, // msOccupancySensing
};
static_assert(kBindingsPhilipsMotionSensorCount == std::size(kBindingsPhilipsMotionSensor));

// ── Hue dimmer switch  (RWL020 / RWL021 / RWL022) ───────────────────
const ::zhc::FzConverter* const kFzPhilipsDimmerSwitch[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzHueDimmerNotification,
    &::zhc::generic::kFzCommandRecall,
};
static_assert(kFzPhilipsDimmerSwitchCount == std::size(kFzPhilipsDimmerSwitch));

const ::zhc::Expose kExposesPhilipsDimmerSwitch[] = {
    { "battery", ::zhc::ExposeType::Numeric, ::zhc::Access::State, "%", nullptr, nullptr, 0 },
    { "action",  ::zhc::ExposeType::Enum,    ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
};
static_assert(kExposesPhilipsDimmerSwitchCount == std::size(kExposesPhilipsDimmerSwitch));

}  // namespace zhc::devices::philips
