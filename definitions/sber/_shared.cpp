// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared sber converters.
//
// z2m-source: zigbee-herdsman-converters/src/devices/sber.ts

#include "definitions/sber/_shared.hpp"

#include <cstdint>
#include <cstdio>

namespace zhc::devices::sber {

namespace {

// ZCL data-type bytes (foundation 2.6.2.2).

}  // namespace

// ── TZ specs / converters ─────────────────────────────────────────

namespace {
}  // namespace

namespace {
bool tz_sber_cover_state(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                         RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    // Endpoint not known (0): the words only, a relay is written with a Bool or a number.
    if (ctx.tz_endpoint ? ctx.tz_endpoint != 3 : in.type != ValueType::StringRef) return false;
    return ::zhc::generic::kTzCoverState.fn(key, in, self, def, ctx, out, n);
}
}  // namespace

extern const TzConverter kTzSberCoverState{
    .key = "state", .cluster = "closuresWindowCovering", .cluster_id = 0x0102, .command_id = 0x00,
    .fn = tz_sber_cover_state, .user_config = nullptr};

}  // namespace zhc::devices::sber
