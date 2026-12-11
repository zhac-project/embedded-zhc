// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// The part of z2m's tuya.fz.TS011F_electrical_measurement (lib/tuya.ts:4091-4137) the hub can do: while the device's kept `state` is OFF, every
// haElectricalMeasurement frame also publishes `power` 0 (lib/tuya.ts:4131-4134; the frame needs no reading of its own, and current and voltage stay as
// reported). List it AFTER the electrical decoder: the later converter's `power` replaces the decoder's.
// Only the definitions whose z2m definition passes `electricalMeasurementsFzConverter: tuya.fz.TS011F_electrical_measurement` use it: TS011F_plug_1
// (tuya.ts:13582) and TS011F_with_threshold (:18565). TS0121_plug and TS011F_plug_3 have the plain fz.electrical_measurement and must not.
// Not here (the hub has no deferred publish): z2m holds a 0 power / current / voltage for 2 x minimumReportInterval + 1 s, then publishes it (a held
// current 0 also publishes power 0); this publishes the 0 at once.

#include <cstring>

#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::tuya {

// The shadow's text of a Bool is "1" / "0" (zhc_state_text), a word is the word; nothing kept or no hook = state unknown = no rule.
inline bool fz_ts011f_power_off(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    char b[48];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, "state", b, sizeof b)) return false;
    b[sizeof b - 1] = '\0';
    if (std::strcmp(b, "0") != 0 && std::strcmp(b, "OFF") != 0 && std::strcmp(b, "off") != 0 && std::strcmp(b, "false") != 0) return false;
    Value zero{};
    zero.type = ValueType::Uint;
    zero.u = 0;
    return out.put("power", zero);
}

inline constexpr FzConverter kFzTs011fPowerOff{
    .family=FrameFamily::Zcl, .cluster="haElectricalMeasurement",
    .type_mask=type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id=WILDCARD_CMD_ID, .attr_id=WILDCARD_ATTR_ID, .endpoint=WILDCARD_ENDPOINT,
    .frame_flags_mask=0, .frame_flags_value=0, .direction=Direction::ServerToClient,
    .fn={.zcl_fn=&fz_ts011f_power_off}, .user_config=nullptr };

}  // namespace zhc::tuya
