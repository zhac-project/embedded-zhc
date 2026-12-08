// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#include "definitions/ikea/_shared.hpp"
#include "definitions/_generic/light.hpp"
namespace zhc::devices::ikea {
const ::zhc::FzConverter* const kFzIkeaLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzLevelConfig,
    &::zhc::generic::kFzColorOptions,
};
static_assert(kFzIkeaLightCount == std::size(kFzIkeaLight));
const ::zhc::TzConverter* const kTzIkeaLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::generic::kTzColorOptionsExecuteIfOff,
};
static_assert(kTzIkeaLightCount == std::size(kTzIkeaLight));
const ::zhc::Expose kExposesIkeaLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposeExecuteIfOff,
    ::zhc::generic::kExposeCurrentLevelStartup,
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorOptionsExecuteIfOff,
};
static_assert(kExposesIkeaLightCount == std::size(kExposesIkeaLight));

// ── White bulbs and drivers (`ikeaLight()` without colorTemp) ───────
// z2m exposes no colour temperature on them: state, brightness and the
// light settings only (levelConfig execute_if_off + current_level_startup).
const ::zhc::FzConverter* const kFzIkeaWhiteLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzLevelConfig,
};
static_assert(kFzIkeaWhiteLightCount == std::size(kFzIkeaWhiteLight));
const ::zhc::TzConverter* const kTzIkeaWhiteLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};
static_assert(kTzIkeaWhiteLightCount == std::size(kTzIkeaWhiteLight));
const ::zhc::Expose kExposesIkeaWhiteLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeExecuteIfOff,
    ::zhc::generic::kExposeCurrentLevelStartup,
    ::zhc::generic::kExposePowerOnBehavior,
};
static_assert(kExposesIkeaWhiteLightCount == std::size(kExposesIkeaWhiteLight));
const ::zhc::BindingSpec kBindingsIkeaLight[] = {
    { 1, 0x0006 }, { 1, 0x0008 }, { 1, 0x0300 },
};
static_assert(kBindingsIkeaLightCount == std::size(kBindingsIkeaLight));
// White bulbs / drivers: no lightingColorCtrl (z2m's white ikeaLight sets up nothing on it; W3-T2).
const ::zhc::BindingSpec kBindingsIkeaWhiteLight[] = {
    { 1, 0x0006 }, { 1, 0x0008 },
};
static_assert(kBindingsIkeaWhiteLightCount == std::size(kBindingsIkeaWhiteLight));

// ── Color/CT bulbs (`ikeaLight({color: true})`) ─────────────────────
//
// Adds the generic ColorControl decoder (`kFzColor` — hue / saturation
// / xy / mode / enhanced_hue) and the wildcard color setter
// (`kTzColor` claims `color_x` / `color_y` / `hue` / `saturation`).
// Bindings reuse `kBindingsIkeaLight` since IKEA color bulbs already
// bind 0x0300 there — only the converter arrays + exposes change.
const ::zhc::FzConverter* const kFzIkeaColorLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzLevelConfig,
    &::zhc::generic::kFzColorOptions,
};
static_assert(kFzIkeaColorLightCount == std::size(kFzIkeaColorLight));
const ::zhc::TzConverter* const kTzIkeaColorLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::generic::kTzColorOptionsExecuteIfOff,
};
static_assert(kTzIkeaColorLightCount == std::size(kTzIkeaColorLight));
const ::zhc::Expose kExposesIkeaColorLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposeExecuteIfOff,
    ::zhc::generic::kExposeCurrentLevelStartup,
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorOptionsExecuteIfOff,
};
static_assert(kExposesIkeaColorLightCount == std::size(kExposesIkeaColorLight));

// ── kReportsIkeaLight — tunable-white IKEA bulbs ────────────────────
//
// Mirrors z2m's `m.light()` defaults. Field order:
//   { endpoint, cluster_id, attr_id, attr_type, min_s, max_s, change, mfg }
// attr_type byte: 0x10=bool, 0x20=u8, 0x21=u16, 0x30=enum8.
const ::zhc::ReportingSpec kReportsIkeaLight[] = {
    // genOnOff       onOff             bool   0..3600s
    { 1, 0x0006, 0x0000, 0x10, 0,    3600, 1, 0 },
    // genLevelCtrl   currentLevel      u8     5..3600s
    { 1, 0x0008, 0x0000, 0x20, 5,    3600, 1, 0 },
    // genColorCtrl   colorTemperature  u16    5..3600s, rc=1 mired
    { 1, 0x0300, 0x0007, 0x21, 5,    3600, 1, 0 },
    // genColorCtrl   colorMode         enum8  0..3600s
    { 1, 0x0300, 0x0008, 0x30, 0,    3600, 1, 0 },
};
static_assert(kReportsIkeaLightCount == std::size(kReportsIkeaLight));

// ── kReportsIkeaWhiteLight — white bulbs / drivers: on/off and level only (no colour temperature) ──
const ::zhc::ReportingSpec kReportsIkeaWhiteLight[] = {
    { 1, 0x0006, 0x0000, 0x10, 0,    3600, 1, 0 },
    { 1, 0x0008, 0x0000, 0x20, 5,    3600, 1, 0 },
};
static_assert(kReportsIkeaWhiteLightCount == std::size(kReportsIkeaWhiteLight));

// ── kReportsIkeaColorLight — full-colour IKEA bulbs ────────────────
//
// Adds currentX/currentY for full-colour bulbs (z2m's
// `m.colorCtrl({color: true})` adds these to the configureReporting set).
const ::zhc::ReportingSpec kReportsIkeaColorLight[] = {
    { 1, 0x0006, 0x0000, 0x10, 0,    3600, 1, 0 },
    { 1, 0x0008, 0x0000, 0x20, 5,    3600, 1, 0 },
    { 1, 0x0300, 0x0007, 0x21, 5,    3600, 1, 0 },
    { 1, 0x0300, 0x0008, 0x30, 0,    3600, 1, 0 },
    // genColorCtrl   currentX          u16    5..3600s
    { 1, 0x0300, 0x0003, 0x21, 5,    3600, 1, 0 },
    // genColorCtrl   currentY          u16    5..3600s
    { 1, 0x0300, 0x0004, 0x21, 5,    3600, 1, 0 },
};
static_assert(kReportsIkeaColorLightCount == std::size(kReportsIkeaColorLight));
}
