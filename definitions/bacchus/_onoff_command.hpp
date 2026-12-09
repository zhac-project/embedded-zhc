// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m bacchus.ts binaryWithOnOffCommand: a named switch (pump_1, beeper, sensor, …) is set with the genOnOff
// on / off / toggle command on its own endpoint (the hub routes `<name>_<endpoint>` there), then onOff is read back.
// The word is taken case-insensitively as z2m lower-cases it; a Bool (the hub's Binary write) is on / off. The state
// itself decodes from genOnOff onOff with an attribute row per endpoint (W6-T7b).
// z2m-source: bacchus.ts binaryWithOnOffCommand
#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::bacchus {

inline bool tz_onoff_command(std::string_view key, const Value& input, const TzConverter& self, const PreparedDefinition&,
                             RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (!self.key || key != self.key) return false;
    int cmd = -1;
    if (input.type == ValueType::Bool) {
        cmd = input.b ? 1 : 0;
    } else if (input.type == ValueType::StringRef && input.str) {
        char w[8] = {};
        std::size_t n = 0;
        for (; input.str[n] && n + 1 < sizeof(w); ++n)
            w[n] = static_cast<char>(input.str[n] >= 'A' && input.str[n] <= 'Z' ? input.str[n] + 32 : input.str[n]);
        if (input.str[n]) return false;   // longer than any word
        const std::string_view s(w, n);
        cmd = s == "off" ? 0 : s == "on" ? 1 : s == "toggle" ? 2 : -1;
    }
    if (cmd < 0 || out.size() < 3) return false;
    out[0] = 0x01;   // cluster-specific, client -> server
    out[1] = 0x00;   // TSN — the adapter patches it
    out[2] = static_cast<std::uint8_t>(cmd);
    out_size = 3;
    TzReadBack& rb = ctx.read_back;   // z2m reads onOff right after the command
    if (rb.count < 2) { rb.cluster[rb.count] = 0x0006; rb.attr[rb.count] = 0x0000; ++rb.count; }
    return true;
}

constexpr TzConverter onoff_command_tz(const char* key) {
    return TzConverter{
        .key         = key,
        .cluster     = "genOnOff",
        .cluster_id  = 0x0006,
        .command_id  = 0x00,   // per request (off / on / toggle)
        .fn          = tz_onoff_command,
        .user_config = nullptr,
    };
}

}  // namespace zhc::devices::bacchus
