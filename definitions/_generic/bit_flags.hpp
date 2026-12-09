// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// One bitmap attribute split into Bool keys, as z2m's per-bit converters do (`key: !!(bitmap & mask)`), e.g. Sber
// emergencyShutoffState / sdevicesSensorError / sdevicesEventStatus (W6-T7b2). Every row whose attribute the frame
// carries publishes; a non-zero manufacturer_code gates the frame on that code (as ZclAttrMap).
// z2m-source: sber.ts sdevices.fz.emergency_shutoff_state / _v2 / sensor_error / event_status
#include <cstdint>
#include <cstdio>

#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::generic {

struct BitFlagRow {
    std::uint16_t attr_id;
    std::uint32_t mask;
    const char*   key;
};
struct BitFlagMap {
    const BitFlagRow* rows;
    std::uint8_t      count;
    std::uint16_t     manufacturer_code = 0;
};

inline bool fz_bit_flags(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* map = static_cast<const BitFlagMap*>(self.user_config);
    if (!map || !map->rows) return false;
    if (map->manufacturer_code != 0 && (!msg.manufacturer_specific || msg.manufacturer_code != map->manufacturer_code))
        return false;
    bool any = false;
    for (std::uint8_t i = 0; i < map->count; ++i) {
        const BitFlagRow& r = map->rows[i];
        char id[8];
        std::snprintf(id, sizeof(id), "%u", static_cast<unsigned>(r.attr_id));
        const Value* v = msg.payload.find(id);
        if (!v || v->type != ValueType::Uint) continue;
        Value b{}; b.type = ValueType::Bool; b.b = (v->u & r.mask) != 0;
        any |= out.put(r.key, b);
    }
    return any;
}

constexpr FzConverter bit_flags_fz(const char* cluster, const BitFlagMap* map) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = cluster,
        .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
        .fn = { .zcl_fn = fz_bit_flags }, .user_config = map };
}

}  // namespace zhc::generic
