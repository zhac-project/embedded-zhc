// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m m.iasZoneAlarm({zoneType, zoneAttributes}) as one data-driven decoder.
//
// It reads zoneStatus from ssIasZone commandStatusChangeNotification (cmd 0x00)
// and from attribute reports / read responses of zoneStatus (attr 0x0002), as
// z2m's converter does, and publishes only the keys the zoneAttributes name:
//   alarm_1 / alarm_2 -> `key1` / `key2` (bit 0 / bit 1, inverted for zoneType
//                        "contact"; both named `<zoneType>_alarm_1/_2` when a
//                        definition lists both, else both the zoneType name)
//   tamper bit 2, battery_low bit 3, supervision_reports bit 4,
//   restore_reports bit 5, trouble bit 6, ac_status bit 7, test bit 8,
//   battery_defect bit 9.
// The generic library's kFzIas*Alarm decoders always add tamper + battery_low
// and read the command only; this one follows the definition's attribute list.
//
// z2m-source: modernExtend.ts iasZoneAlarm.

#include <cstdint>

#include "zhc/runtime/definition.hpp"
#include "zhc/types.hpp"

namespace zhc::generic {

// zoneAttributes bits (IasZoneAlarmCfg::attrs).
inline constexpr std::uint16_t kIasAlarm1      = 0x0001;
inline constexpr std::uint16_t kIasAlarm2      = 0x0002;
inline constexpr std::uint16_t kIasTamper      = 0x0004;
inline constexpr std::uint16_t kIasBatteryLow  = 0x0008;
inline constexpr std::uint16_t kIasTest        = 0x0100;

struct IasZoneAlarmCfg {
    const char*   key1;     // alarm_1 name (zoneType, or <zoneType>_alarm_1)
    const char*   key2;     // alarm_2 name
    std::uint16_t attrs;    // kIas* bits the definition's zoneAttributes list
    bool          invert;   // zoneType "contact" (xor invertAlarm)
};

// The zone status of either message form, for a decoder with rules of its own. False when the frame carries none.
bool ias_zone_status(const DecodedMessage& msg, std::uint32_t& status);

bool fz_ias_zone_alarm(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                       RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

constexpr FzConverter ias_zone_alarm_fz(const IasZoneAlarmCfg* cfg) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "ssIasZone",
        .type_mask         = type_bit(MessageType::Command) | type_bit(MessageType::AttributeReport) |
                             type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fz_ias_zone_alarm },
        .user_config       = cfg,
    };
}

// m.iasZoneAlarm({zoneStatusReporting: true}): {attribute: "zoneStatus", min: "MIN", max: "MAX", change: 0}. A state can
// stick without it when it changes back and forth quickly (z2m ikea.ts). Use with a bind of 0x0500 on that endpoint.
template <std::uint8_t Endpoint>
inline constexpr ReportingSpec kIasZoneStatusReport[1] = {{Endpoint, 0x0500, 0x0002, 0x19, 0, 65000, 0, 0}};

}  // namespace zhc::generic
