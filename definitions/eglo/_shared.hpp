// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Shared light bundles for the EGLO connect bulb family. EGLO is an AwoX
// rebadge; z2m models every bulb with `m.light(...)` in one of two
// feature combinations:
//   * tunable white   — m.light({colorTemp})
//   * full RGBW        — m.light({colorTemp, color:{modes:["xy","hs"]}})
// The generator lowered all of them onto on/off + brightness only,
// dropping the colorTemp (and, for RGBW, the colour) channels. These
// bundles restore the missing fz/tz converters + exposes. Modelled on
// awox/_shared.
#pragma once

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"   // the expose macro below

namespace zhc::devices::eglo {

// ── Tunable white (m.light({colorTemp})) ────────────────────────────
extern const ::zhc::FzConverter* const kFzEgloCTLight[];
inline constexpr std::uint8_t kFzEgloCTLightCount = 5;
extern const ::zhc::TzConverter* const kTzEgloCTLight[];
inline constexpr std::uint8_t kTzEgloCTLightCount = 5;
extern const ::zhc::Expose kExposesEgloCTLight[];
inline constexpr std::uint8_t kExposesEgloCTLightCount = 5;
extern const ::zhc::BindingSpec kBindingsEgloCTLight[];
inline constexpr std::uint8_t kBindingsEgloCTLightCount = 3;

// ── Full RGBW (m.light({colorTemp, color})) ─────────────────────────
// W6-T6b: the bundle's lists as macros, so a definition can extend them (z2m m.commandsOnOff() …)
// without a second copy.
#define ZHC_EGLO_COLOR_CT_LIGHT_FZ \
    &::zhc::generic::kFzOnOff, \
    &::zhc::generic::kFzBrightness, \
    &::zhc::generic::kFzColorTemperature, \
    &::zhc::generic::kFzColor, \
    &::zhc::generic::kFzPowerOnBehavior1, \
    &::zhc::generic::kFzColorTempStartup
#define ZHC_EGLO_COLOR_CT_LIGHT_EXPOSES \
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, \
      nullptr, nullptr, nullptr, 0 }, \
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, \
      nullptr, nullptr, nullptr, 0 }, \
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, \
      "mired", nullptr, nullptr, 0 }, \
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, \
      nullptr, nullptr, nullptr, 0 }, \
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, \
      nullptr, nullptr, nullptr, 0 }, \
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, \
      nullptr, nullptr, nullptr, 0 }, \
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, \
      nullptr, nullptr, nullptr, 0 }, \
    ::zhc::generic::kExposeColorTempStartup, \
    ::zhc::generic::kExposePowerOnBehavior

extern const ::zhc::FzConverter* const kFzEgloColorCTLight[];
inline constexpr std::uint8_t kFzEgloColorCTLightCount = 6;
extern const ::zhc::TzConverter* const kTzEgloColorCTLight[];
inline constexpr std::uint8_t kTzEgloColorCTLightCount = 6;
extern const ::zhc::Expose kExposesEgloColorCTLight[];
inline constexpr std::uint8_t kExposesEgloColorCTLightCount = 9;
extern const ::zhc::BindingSpec kBindingsEgloColorCTLight[];
inline constexpr std::uint8_t kBindingsEgloColorCTLightCount = 3;

}  // namespace zhc::devices::eglo
