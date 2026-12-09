// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// MakeGood Tuya GPOs (W6-T7b5), defined in _backlight.cpp. z2m-source: makegood.ts
//   DP 20 energy: the device reports the increment (Wh) since its last report; the running total (kWh) is kept in
//     the device's runtime slot (seeded from the kept `energy` once) — z2m energyConverter keeps it in its state.
//   DP 107 backlight_color: raw blob [mode][per socket: on_brightness u8, on_hue u16 BE, on_saturation u16 BE,
//     off_brightness u8, off_hue u16 BE, off_saturation u16 BE] ↔ the object {mode, socket1..N {…}} (C10); a write
//     is merged over the kept object and the defaults, clamped and rounded as z2m's backlightColorConverter.
//   Datapoints through fz_datapoints: z2m's retransmit filter (W6-T7c3, T7b5 review I1).
#pragma once

#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::makegood {

bool expand_energy(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool expand_backlight(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// tuya.fz.datapoints with z2m's retransmit filter (a resent frame, same TSN, is dropped): the DP 20 increments are
// counted once.
bool fz_datapoints(std::span<const TuyaDpRecord> dps, const DecodedMessage& msg, const FzConverter& self,
                   const PreparedDefinition& def, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
constexpr FzConverter datapoints_fz(const ::zhc::tuya::TuyaDatapointMap* map) {
    return FzConverter{.family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya",
                       .type_mask = type_bit(MessageType::Command), .command_id = WILDCARD_CMD_ID,
                       .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
                       .frame_flags_value = 0, .direction = Direction::ServerToClient,
                       .fn = {.tuya_fn = &fz_datapoints}, .user_config = map};
}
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
