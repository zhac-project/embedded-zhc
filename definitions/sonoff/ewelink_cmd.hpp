// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SONOFF eWeLink 0xFC11 command frames, the shared builder for the single-frame commands z2m sends on
// customClusterEwelink (sonoff.ts): cluster-specific commands with LIST_UINT8 / UINT8 parameters (written raw), and
// the protocolData (0x01) record [0x01, sub-command, length, sequence 0x80, data..., XOR of the bytes before it]
// that inchingControlSet builds.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>

namespace zhc::sonoff {

inline constexpr std::uint16_t kCoolkitManufacturerCode = 0x1286;   // SHENZHEN_COOLKIT_TECHNOLOGY_CO_LTD

// [fc, (manufacturer lo, hi,) tsn 0, cmd, body]. fc: cluster-specific, client to server; bit 4 (disable default
// response) unless the command asks for one, bit 2 with a manufacturer code.
inline bool ewelink_cmd_frame(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t cmd, const std::uint8_t* body,
                              std::size_t len, bool default_response, std::uint16_t manu = 0) {
    const std::size_t head = manu ? 5 : 3;
    if (out.size() < head + len) return false;
    std::size_t p = 0;
    out[p++] = static_cast<std::uint8_t>(0x01 | (manu ? 0x04 : 0x00) | (default_response ? 0x00 : 0x10));
    if (manu) { out[p++] = static_cast<std::uint8_t>(manu & 0xFF); out[p++] = static_cast<std::uint8_t>(manu >> 8); }
    out[p++] = 0x00;
    out[p++] = cmd;
    if (len) std::memcpy(out.data() + p, body, len);
    n = p + len;
    return true;
}

// protocolData (command 0x01, Coolkit code) carrying one record: `data` follows the
// sequence byte; the record length counts the sequence byte and the data (z2m: Length 0x07 for inching).
// z2m passes no disableDefaultResponse and protocolData has no response of its own, so herdsman asks for a
// default response (endpoint.ts command(): disableDefaultResponse defaults to false when the command has no
// response): frame control 0x05.
inline bool ewelink_protocol_frame(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t sub,
                                   const std::uint8_t* data, std::size_t len) {
    std::uint8_t rec[32];
    if (len + 5 > sizeof(rec)) return false;
    rec[0] = 0x01;
    rec[1] = sub;
    rec[2] = static_cast<std::uint8_t>(len + 1);
    rec[3] = 0x80;
    std::memcpy(rec + 4, data, len);
    std::uint8_t x = 0;
    for (std::size_t i = 0; i < len + 4; ++i) x ^= rec[i];
    rec[len + 4] = x;
    return ewelink_cmd_frame(out, n, 0x01, rec, len + 5, true, kCoolkitManufacturerCode);
}

}  // namespace zhc::sonoff
