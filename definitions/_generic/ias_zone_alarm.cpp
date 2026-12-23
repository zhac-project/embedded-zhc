// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: generic vendor-neutral converter (z2m m.iasZoneAlarm).
// z2m-source: modernExtend.ts iasZoneAlarm.
#include "definitions/_generic/ias_zone_alarm.hpp"

namespace zhc::generic {

bool ias_zone_status(const DecodedMessage& msg, std::uint32_t& status) {
    if (msg.type == MessageType::Command) {
        // commandStatusChangeNotification: zoneStatus u16 first in the payload.
        if (msg.command_id != 0x00) return false;
        const std::size_t hdr = msg.manufacturer_specific ? 5 : 3;
        if (msg.raw_data.size() < hdr + 2) return false;
        status = static_cast<std::uint32_t>(msg.raw_data[hdr]) |
                 (static_cast<std::uint32_t>(msg.raw_data[hdr + 1]) << 8);
    } else {
        const Value* v = msg.payload.find("2");   // zoneStatus
        if (!v || v->type != ValueType::Uint) return false;
        status = static_cast<std::uint32_t>(v->u);
    }
    return true;
}

bool fz_ias_zone_alarm(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                       RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* cfg = static_cast<const IasZoneAlarmCfg*>(self.user_config);
    std::uint32_t status = 0;
    if (!cfg || !ias_zone_status(msg, status)) return false;
    struct Bit { std::uint16_t attr; std::uint8_t bit; const char* key; };
    static constexpr Bit kBits[] = {
        {kIasTamper, 2, "tamper"}, {kIasBatteryLow, 3, "battery_low"}, {0x0010, 4, "supervision_reports"},
        {0x0020, 5, "restore_reports"}, {0x0040, 6, "trouble"}, {0x0080, 7, "ac_status"}, {kIasTest, 8, "test"},
        {0x0200, 9, "battery_defect"},
    };
    Value v{}; v.type = ValueType::Bool;
    for (const Bit& b : kBits) {
        if (!(cfg->attrs & b.attr)) continue;
        v.b = (status & (1u << b.bit)) != 0;
        out.put(b.key, v);
    }
    if ((cfg->attrs & kIasAlarm1) && cfg->key1) {
        v.b = ((status & 0x1u) != 0) != cfg->invert;
        out.put(cfg->key1, v);
    }
    if ((cfg->attrs & kIasAlarm2) && cfg->key2) {
        v.b = ((status & 0x2u) != 0) != cfg->invert;
        out.put(cfg->key2, v);
    }
    return true;
}

}  // namespace zhc::generic
