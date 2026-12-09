// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// MakeGood Tuya GPOs (W6-T7b5), defined in _backlight.cpp. z2m-source: makegood.ts
//   DP 20 energy: the device reports the increment (Wh) since its last report; the running total (kWh) is kept in
//     the device's runtime slot (seeded from the kept `energy` once) — z2m energyConverter keeps it in its state.
//   DP 107 backlight_color: raw blob [mode][per socket: on_brightness u8, on_hue u16 BE, on_saturation u16 BE,
//     off_brightness u8, off_hue u16 BE, off_saturation u16 BE] ↔ the object {mode, socket1..N {…}} (C10); a write
//     is merged over the kept object and the defaults, clamped and rounded as z2m's backlightColorConverter.
#pragma once

#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::makegood {

bool expand_energy(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool expand_backlight(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
inline constexpr std::uint8_t kSockets1 = 1, kSockets2 = 2, kSockets3 = 3;
// expand_cfg / user_config: a pointer to the socket count (kSockets1..3).
constexpr ::zhc::tuya::TuyaDpMapEntry energy_dp() {
    return {20, "energy", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &expand_energy, nullptr};
}
constexpr ::zhc::tuya::TuyaDpMapEntry backlight_dp(const std::uint8_t* sockets) {
    return {107, "backlight_color", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_backlight, sockets};
}
extern const TzConverter kTzBacklight1;
extern const TzConverter kTzBacklight2;
extern const TzConverter kTzBacklight3;

}  // namespace zhc::devices::makegood
