// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Shared converter / expose / binding bundles for Philips Hue.  Mirrors
// the same shape used by `definitions/ikea/_shared.{hpp,cpp}`.  The
// vast majority of Hue ports fall into one of four light tiers; sensor
// devices use bespoke arrays declared at the bottom.
#pragma once
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::philips {

// Every light tier carries the Hue effects (effect / effect_speed / effect_color, hue_effects.hpp).
// ── philips.m.light()  — OnOff + LevelCtrl, no colour ───────────────
extern const ::zhc::FzConverter* const kFzPhilipsLight[];
inline constexpr std::uint8_t          kFzPhilipsLightCount = 4;
extern const ::zhc::TzConverter* const kTzPhilipsLight[];
inline constexpr std::uint8_t          kTzPhilipsLightCount = 7;
extern const ::zhc::Expose             kExposesPhilipsLight[];
inline constexpr std::uint8_t          kExposesPhilipsLightCount = 6;
extern const ::zhc::BindingSpec        kBindingsPhilipsLight[];
inline constexpr std::uint8_t          kBindingsPhilipsLightCount = 2;

// ── philips.m.light({colorTemp: …})  — adds CT cluster 0x0300 ───────
extern const ::zhc::FzConverter* const kFzPhilipsCTLight[];
inline constexpr std::uint8_t          kFzPhilipsCTLightCount = 6;
extern const ::zhc::TzConverter* const kTzPhilipsCTLight[];
inline constexpr std::uint8_t          kTzPhilipsCTLightCount = 9;
extern const ::zhc::Expose             kExposesPhilipsCTLight[];
inline constexpr std::uint8_t          kExposesPhilipsCTLightCount = 8;
extern const ::zhc::BindingSpec        kBindingsPhilipsCTLight[];
inline constexpr std::uint8_t          kBindingsPhilipsCTLightCount = 3;
// The same without Hue effects (philips.m.light({hueEffect: false}), m.light): e.effect() only.
extern const ::zhc::FzConverter* const kFzPhilipsCTLightPlain[];
inline constexpr std::uint8_t          kFzPhilipsCTLightPlainCount = 5;
extern const ::zhc::TzConverter* const kTzPhilipsCTLightPlain[];
inline constexpr std::uint8_t          kTzPhilipsCTLightPlainCount = 6;
extern const ::zhc::Expose             kExposesPhilipsCTLightPlain[];
inline constexpr std::uint8_t          kExposesPhilipsCTLightPlainCount = 6;

// ── philips.m.light({color: …}) — colour-only (no CT) ───────────────
extern const ::zhc::FzConverter* const kFzPhilipsColorLight[];
inline constexpr std::uint8_t          kFzPhilipsColorLightCount = 5;
extern const ::zhc::TzConverter* const kTzPhilipsColorLight[];
inline constexpr std::uint8_t          kTzPhilipsColorLightCount = 8;
extern const ::zhc::Expose             kExposesPhilipsColorLight[];
inline constexpr std::uint8_t          kExposesPhilipsColorLightCount = 10;

// ── philips.m.light({colorTemp:…, color:…})  — full Hue colour bulb ─
extern const ::zhc::FzConverter* const kFzPhilipsColorCTLight[];
inline constexpr std::uint8_t          kFzPhilipsColorCTLightCount = 7;
extern const ::zhc::TzConverter* const kTzPhilipsColorCTLight[];
inline constexpr std::uint8_t          kTzPhilipsColorCTLightCount = 10;
extern const ::zhc::Expose             kExposesPhilipsColorCTLight[];
inline constexpr std::uint8_t          kExposesPhilipsColorCTLightCount = 12;

// ── philips.m.light({colorTemp, color, gradient: true}) — gradient lights ─
// From / bindings as the colour + CT tier (kFzPhilipsColorCTLight, kBindingsPhilipsCTLight).
extern const ::zhc::TzConverter* const kTzPhilipsGradientLight[];
inline constexpr std::uint8_t          kTzPhilipsGradientLightCount = 15;
extern const ::zhc::Expose             kExposesPhilipsGradientLight[];
inline constexpr std::uint8_t          kExposesPhilipsGradientLightCount = 17;

// ── Hue motion sensor (SML00x) — occupancy + temperature + lux ──────
//
// z2m wires `fz.battery, fz.occupancy, fz.temperature` plus
// `m.illuminance()`, and philips.tz/fz hue_motion_sensitivity /
// hue_motion_led_indication / occupancy_timeout (W6-T4b): msOccupancySensing
// 0x0030 (mfg 0x100B) sensitivity, genBasic 0x0033 (mfg 0x100B) LED, 0x0406
// 0x0010 pirOToUDelay.  SML001/002 expose sensitivity {low, medium, high};
// SML003/004 (kExposesPhilipsMotionSensor5) add very_high and max.
extern const ::zhc::FzConverter* const kFzPhilipsMotionSensor[];
inline constexpr std::uint8_t          kFzPhilipsMotionSensorCount = 7;
extern const ::zhc::TzConverter* const kTzPhilipsMotionSensor[];
inline constexpr std::uint8_t          kTzPhilipsMotionSensorCount = 3;
extern const ::zhc::Expose             kExposesPhilipsMotionSensor[];
inline constexpr std::uint8_t          kExposesPhilipsMotionSensorCount = 7;
extern const ::zhc::Expose             kExposesPhilipsMotionSensor5[];
inline constexpr std::uint8_t          kExposesPhilipsMotionSensor5Count = 7;
extern const ::zhc::BindingSpec        kBindingsPhilipsMotionSensor[];
inline constexpr std::uint8_t          kBindingsPhilipsMotionSensorCount = 4;

// ── Hue dimmer switch (RWL020/021/022) — manuSpecificPhilips 0xFC00 ─
extern const ::zhc::FzConverter* const kFzPhilipsDimmerSwitch[];
inline constexpr std::uint8_t          kFzPhilipsDimmerSwitchCount = 3;
extern const ::zhc::Expose             kExposesPhilipsDimmerSwitch[];
inline constexpr std::uint8_t          kExposesPhilipsDimmerSwitchCount = 2;

}  // namespace zhc::devices::philips
