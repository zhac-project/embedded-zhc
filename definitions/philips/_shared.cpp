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
// 0x0406 binding is already declared in kBindingsPhilipsMotionSensor.
// W6-T4b: philips.tz.hue_motion_sensitivity (0x0406 attr 0x0030 UINT8, mfg
// 0x100B, {low 0, medium 1, high 2, very_high 3, max 4}),
// hue_motion_led_indication (genBasic 0x0033 BOOLEAN, mfg 0x100B) and
// tz.occupancy_timeout (0x0406 pirOToUDelay 0x0010 UINT16, s) with the
// matching fz decoders.
namespace {
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclAttrMap;
constexpr ZclWriteLookup kHueSensitivity[] = {{"low", 0}, {"medium", 1}, {"high", 2}, {"very_high", 3}, {"max", 4}};
constexpr ZclWriteSpec kHueSensitivitySpec{"motion_sensitivity", 0x0030, 0x20, 0x100B, kHueSensitivity, std::size(kHueSensitivity)};
constexpr ZclWriteSpec kHueLedSpec{"led_indication", 0x0033, 0x10, 0x100B};
constexpr ZclWriteSpec kHueTimeoutSpec{"occupancy_timeout", 0x0010, 0x21, 0x0000};
constexpr ::zhc::TzConverter kTzHueSensitivity = ::zhc::generic::zcl_write_tz("msOccupancySensing", 0x0406, &kHueSensitivitySpec);
constexpr ::zhc::TzConverter kTzHueLed = ::zhc::generic::zcl_write_tz("genBasic", 0x0000, &kHueLedSpec);
constexpr ::zhc::TzConverter kTzHueTimeout = ::zhc::generic::zcl_write_tz("msOccupancySensing", 0x0406, &kHueTimeoutSpec);
constexpr ZclAttrRow kHueOccMfgRows[] = {{0x0030, "motion_sensitivity", 1, kHueSensitivity, static_cast<std::uint8_t>(std::size(kHueSensitivity)), 0}};
constexpr ZclAttrMap kHueOccMfg{kHueOccMfgRows, 1, 0x100B};
constexpr ZclAttrRow kHueOccRows[] = {{0x0010, "occupancy_timeout", 1, nullptr, 0, 0}};
constexpr ZclAttrMap kHueOcc{kHueOccRows, 1, 0x0000};
constexpr ZclAttrRow kHueLedRows[] = {{0x0033, "led_indication", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool}};
constexpr ZclAttrMap kHueLed{kHueLedRows, 1, 0x100B};
constexpr ::zhc::FzConverter kFzHueOccMfg = ::zhc::generic::zcl_attr_fz("msOccupancySensing", &kHueOccMfg);
constexpr ::zhc::FzConverter kFzHueOcc = ::zhc::generic::zcl_attr_fz("msOccupancySensing", &kHueOcc);
constexpr ::zhc::FzConverter kFzHueLed = ::zhc::generic::zcl_attr_fz("genBasic", &kHueLed);
constexpr const char* kHueSensitivity3[] = {"low", "medium", "high"};
constexpr const char* kHueSensitivity5[] = {"low", "medium", "high", "very_high", "max"};
}  // namespace

const ::zhc::FzConverter* const kFzPhilipsMotionSensor[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIlluminance,
    &kFzHueOccMfg,
    &kFzHueOcc,
    &kFzHueLed,
};
static_assert(kFzPhilipsMotionSensorCount == std::size(kFzPhilipsMotionSensor));

const ::zhc::TzConverter* const kTzPhilipsMotionSensor[] = {&kTzHueSensitivity, &kTzHueLed, &kTzHueTimeout};
static_assert(kTzPhilipsMotionSensorCount == std::size(kTzPhilipsMotionSensor));

#define ZHC_HUE_MOTION_EXPOSES(SENS)                                                                                    \
    { "battery",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "%",   nullptr, nullptr, 0 },                  \
    { "temperature", ::zhc::ExposeType::Numeric, ::zhc::Access::State, "°C",  nullptr, nullptr, 0 },                  \
    { "illuminance", ::zhc::ExposeType::Numeric, ::zhc::Access::State, "lx",  nullptr, nullptr, 0 },                  \
    { "occupancy",   ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },                \
    { "motion_sensitivity", ::zhc::ExposeType::Enum, ::zhc::Access::StateSet, nullptr,                                \
      "Select motion sensitivity to use", SENS, std::size(SENS), ::zhc::ExposeCategory::Config },                     \
    { "led_indication", ::zhc::ExposeType::Binary, ::zhc::Access::StateSet, nullptr,                                  \
      "Blink green LED on motion detection", nullptr, 0, ::zhc::ExposeCategory::Config },                             \
    { "occupancy_timeout", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "s",                                  \
      "Time in seconds after which occupancy is cleared after detecting it", nullptr, 0,                              \
      ::zhc::ExposeCategory::Config, 0, 65535 }
const ::zhc::Expose kExposesPhilipsMotionSensor[] = {ZHC_HUE_MOTION_EXPOSES(kHueSensitivity3)};
const ::zhc::Expose kExposesPhilipsMotionSensor5[] = {ZHC_HUE_MOTION_EXPOSES(kHueSensitivity5)};
#undef ZHC_HUE_MOTION_EXPOSES
static_assert(kExposesPhilipsMotionSensorCount == std::size(kExposesPhilipsMotionSensor));
static_assert(kExposesPhilipsMotionSensor5Count == std::size(kExposesPhilipsMotionSensor5));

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
