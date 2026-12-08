// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Shared Ecosmart light plumbing. Ecosmart's z2m surface in `ecosmart.ts`
// is exclusively `m.light(...)` — there is no Ecosmart-specific fz/tz that
// the generic ZCL pair `kFz{OnOff,Brightness,ColorTemperature,Color}` /
// `kTz{OnOff,Brightness,ColorTemp,Color}` can't already cover.
//
// We flatten the colour feature combinations seen in z2m to two shared
// bundles so each generated/Eco_*.cpp can stay a one-liner. (The plain
// m.light() bulbs D1523 / D1531 / D1532 / D1533 live in Eco_D15xx.cpp.)
//
//   Tier         | feature set                        | bindings
//   -------------+------------------------------------+----------
//   CTLight      | + color_temp (mired)               | + 0x0300
//   ColorCTLight | color_temp + color (xy + hs)       | + 0x0300
//
// Ecosmart has no `color: true`-only bulb in z2m (the only RGB SKU,
// D1821, sets `colorTemp: {range: undefined}, color: true`, so it
// belongs in the ColorCTLight tier). Picking the wrong bundle is
// harmless on-device — the extra fz/tz simply never fire — but the
// exposes list shows up in the SPA, so use the closest match.

#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::ecosmart {

// ── White-ambiance / CCT (m.light({colorTemp: ...})) ────────────────
extern const ::zhc::FzConverter* const kFzEcosmartCTLight[];
inline constexpr std::uint8_t          kFzEcosmartCTLightCount = 5;

extern const ::zhc::TzConverter* const kTzEcosmartCTLight[];
inline constexpr std::uint8_t          kTzEcosmartCTLightCount = 5;

extern const ::zhc::Expose             kExposesEcosmartCTLight[];
inline constexpr std::uint8_t          kExposesEcosmartCTLightCount = 5;

extern const ::zhc::BindingSpec        kBindingsEcosmartCTLight[];
inline constexpr std::uint8_t          kBindingsEcosmartCTLightCount = 3;

// ── Full RGBW (m.light({colorTemp, color: true})) ───────────────────
extern const ::zhc::FzConverter* const kFzEcosmartColorCTLight[];
inline constexpr std::uint8_t          kFzEcosmartColorCTLightCount = 6;

extern const ::zhc::TzConverter* const kTzEcosmartColorCTLight[];
inline constexpr std::uint8_t          kTzEcosmartColorCTLightCount = 6;

extern const ::zhc::Expose             kExposesEcosmartColorCTLight[];
inline constexpr std::uint8_t          kExposesEcosmartColorCTLightCount = 9;

extern const ::zhc::BindingSpec        kBindingsEcosmartColorCTLight[];
inline constexpr std::uint8_t          kBindingsEcosmartColorCTLightCount = 3;

}  // namespace zhc::devices::ecosmart
