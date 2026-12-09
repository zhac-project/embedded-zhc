// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m `meta: {tuyaSendCommand: "sendData"}`: every datapoint write (bool / value / enum) goes out as command 0x04
// sendData instead of dataRequest 0x00 (tuya.ts sendDataPoint). The frame is the shared datapoint writer's with the
// command byte replaced (frame [fc tsn cmd …], no manufacturer code).
//   send_data_tz(&map) — the wildcard datapoint writer over `map` with that command.
// Header-only, so its users do not rebuild every includer of tuya/_shared.hpp.
// z2m-source: lib/tuya.ts sendDataPoint (tuyaSendCommand)

#include "definitions/tuya/_shared.hpp"

namespace zhc::tuya {

inline bool tz_tuya_send_data(std::string_view key, const Value& input, const TzConverter& self,
                              const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out,
                              std::size_t& out_size) {
    if (!tz_tuya_datapoints(key, input, self, def, ctx, out, out_size) || out_size < 3) return false;
    out[2] = 0x04;
    return true;
}

constexpr TzConverter send_data_tz(const TuyaDatapointMap* map) {
    return TzConverter{ .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x04,
                        .fn = &tz_tuya_send_data, .user_config = map };
}

}  // namespace zhc::tuya
