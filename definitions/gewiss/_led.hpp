// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Gewiss gewissLed custom cluster (0xFD79, code 0x1994): ledStandby 0x0001 / ledMovimento 0x0003 (UINT8) as z2m's
// m.numeric led_standby_brightness / led_moving_brightness — percent with scale 255 / 100: a report publishes
// raw / 2.55 (no rounding, as z2m), a write sends Math.round(% × 2.55) with the code; above 255 on the wire refused.
// Decoders take a report with or without the code (herdsman resolves the custom cluster by id). W6-T7b3.
// z2m-source: gewiss.ts #GWA1201 / #GWA1231 / #GWA1221
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::gewiss {

inline constexpr std::uint16_t kGewissCode = 0x1994;
inline constexpr ::zhc::generic::OddScaleRow kLedStandbyRow{0x0001, "led_standby_brightness", 255.0 / 100.0, -1};
inline constexpr ::zhc::generic::OddScaleRow kLedMovingRow{0x0003, "led_moving_brightness", 255.0 / 100.0, -1};
inline constexpr FzConverter kFzLedStandby = ::zhc::generic::odd_scale_fz("gewissLed", &kLedStandbyRow, WILDCARD_ENDPOINT);
inline constexpr FzConverter kFzLedMoving = ::zhc::generic::odd_scale_fz("gewissLed", &kLedMovingRow, WILDCARD_ENDPOINT);
inline constexpr ::zhc::generic::OddScaleWrite kLedStandbyWrite{
    {"led_standby_brightness", 0x0001, 0x20, kGewissCode, nullptr, 0}, 255.0 / 100.0};
inline constexpr ::zhc::generic::OddScaleWrite kLedMovingWrite{
    {"led_moving_brightness", 0x0003, 0x20, kGewissCode, nullptr, 0}, 255.0 / 100.0};
inline constexpr TzConverter kTzLedStandby = ::zhc::generic::odd_scale_write_tz("gewissLed", 0xFD79, &kLedStandbyWrite);
inline constexpr TzConverter kTzLedMoving = ::zhc::generic::odd_scale_write_tz("gewissLed", 0xFD79, &kLedMovingWrite);
inline constexpr std::uint8_t kReadLedStandby[] = { 0x01, 0x00 };
inline constexpr std::uint8_t kReadLedBoth[] = { 0x01, 0x00, 0x03, 0x00 };

}  // namespace zhc::devices::gewiss
