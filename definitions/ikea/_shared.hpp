// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "definitions/_generic/_shared.hpp"
namespace zhc::devices::ikea {
extern const ::zhc::FzConverter* const kFzIkeaLight[];
inline constexpr std::uint8_t          kFzIkeaLightCount = 7;
extern const ::zhc::TzConverter* const kTzIkeaLight[];
inline constexpr std::uint8_t          kTzIkeaLightCount = 7;
extern const ::zhc::Expose             kExposesIkeaLight[];
inline constexpr std::uint8_t          kExposesIkeaLightCount = 8;
extern const ::zhc::BindingSpec        kBindingsIkeaLight[];
inline constexpr std::uint8_t          kBindingsIkeaLightCount = 3;
// `ikeaLight()` white bulbs / drivers: no colour temperature.
extern const ::zhc::FzConverter* const kFzIkeaWhiteLight[];
inline constexpr std::uint8_t          kFzIkeaWhiteLightCount = 4;
extern const ::zhc::TzConverter* const kTzIkeaWhiteLight[];
inline constexpr std::uint8_t          kTzIkeaWhiteLightCount = 4;
extern const ::zhc::Expose             kExposesIkeaWhiteLight[];
inline constexpr std::uint8_t          kExposesIkeaWhiteLightCount = 5;
extern const ::zhc::BindingSpec        kBindingsIkeaWhiteLight[];
inline constexpr std::uint8_t          kBindingsIkeaWhiteLightCount = 2;

// `ikeaLight({color: true})` variants — adds kFzColor + kTzColor +
// color_x/color_y/hue/saturation exposes. Bindings reuse the OnOff +
// LevelCtrl + ColorCtrl set declared above.
extern const ::zhc::FzConverter* const kFzIkeaColorLight[];
inline constexpr std::uint8_t          kFzIkeaColorLightCount = 8;
extern const ::zhc::TzConverter* const kTzIkeaColorLight[];
inline constexpr std::uint8_t          kTzIkeaColorLightCount = 8;
extern const ::zhc::Expose             kExposesIkeaColorLight[];
inline constexpr std::uint8_t          kExposesIkeaColorLightCount = 12;

// ── Default `configureReporting` sets for IKEA bulbs ────────────────
//
// Mirrors z2m's `m.light()` + colour modernExtend defaults. Without
// these, the device emits no spontaneous reports until something
// physically toggles it — the SPA States tab sits empty. Run by the
// declarative reports walker in `runtime/dispatch.cpp::run_configure`.
extern const ::zhc::ReportingSpec      kReportsIkeaLight[];
inline constexpr std::uint8_t          kReportsIkeaLightCount = 4;
extern const ::zhc::ReportingSpec      kReportsIkeaColorLight[];
inline constexpr std::uint8_t          kReportsIkeaColorLightCount = 6;
extern const ::zhc::ReportingSpec      kReportsIkeaWhiteLight[];
inline constexpr std::uint8_t          kReportsIkeaWhiteLightCount = 2;

// ── IKEA remote command decoders (W6-T7a) ───────────────────────────
// z2m-source: ikea.ts ikeaDotsClick (tradfriButton 0xFC80 commandAction1/2/3/4/6 → <button>_initial_press /
// long_press / short_release / long_release / double_press, button = the endpoint's name; raw 0xFC7F frames of
// fw 1.0.012: data[5] button, data[6] 1 initial / 2 double / 3 long press), ikeaMediaCommands (genLevelCtrl
// moveWithOnOff → volume_up / _down, move → volume_up_hold / _down_hold, step → track_next / _previous),
// ikeaBilresaDouble (genScenes tradfriArrowSingle 0x07: value 257 → off_double, else on_double).
// The *Dots variants prefix "dots_" (z2m dotsPrefix: E2123).
extern const ::zhc::FzConverter kFzIkeaDotsButton;
extern const ::zhc::FzConverter kFzIkeaDotsButtonPrefixed;
extern const ::zhc::FzConverter kFzIkeaDotsRaw;
extern const ::zhc::FzConverter kFzIkeaDotsRawPrefixed;
extern const ::zhc::FzConverter kFzIkeaMediaVolume;
extern const ::zhc::FzConverter kFzIkeaMediaVolumeHold;
extern const ::zhc::FzConverter kFzIkeaMediaTrack;
extern const ::zhc::FzConverter kFzIkeaBilresaDouble;
// PARASOLL fw 20230406 has its contact in a raw 0xFF55 frame (ikea.ts ikeaParasollRawConverter).
extern const ::zhc::FzConverter kFzIkeaParasollRaw;
}
