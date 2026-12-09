// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// The host's wall clock for converters that stamp z2m's `new Date()` (W6-T7c3): RuntimeContext::wall_clock gives
// herdsman's genTime attributes (UTC and local seconds since 2000); false while the hub's clock is not set, and the
// converter then leaves its time out.
// z2m-source: lib/utils.ts toLocalISOString.

#include <cstddef>
#include <cstdint>
#include <cstdio>

#include "zhc/runtime/dispatch.hpp"

namespace zhc::generic {

inline constexpr std::int64_t kUnixAt2000 = 946684800;

// UTC seconds since 1970 now.
inline bool unix_now(const RuntimeContext& ctx, std::int64_t& out) {
    TimeAttrs t{};
    if (!ctx.wall_clock || !ctx.wall_clock(t)) return false;
    out = std::int64_t(t.time) + kUnixAt2000;
    return true;
}

// The local time now as toLocalISOString prints it: YYYY-MM-DDTHH:MM:SS±HH:MM (the offset = local − UTC).
inline bool local_iso_now(const RuntimeContext& ctx, char* buf, std::size_t cap) {
    TimeAttrs t{};
    if (!ctx.wall_clock || !ctx.wall_clock(t)) return false;
    const std::int64_t local = std::int64_t(t.local_time) + kUnixAt2000;
    const std::int64_t off = std::int64_t(t.local_time) - std::int64_t(t.time);
    std::int64_t z = (local >= 0 ? local : local - 86399) / 86400;   // days since 1970 (H. Hinnant)
    const std::int64_t sec = local - z * 86400;
    z += 719468;
    const std::int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    const auto doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    const unsigned d = doy - (153 * mp + 2) / 5 + 1;
    const unsigned m = mp < 10 ? mp + 3 : mp - 9;
    const long long y = static_cast<long long>(yoe) + era * 400 + (m <= 2);
    const long long om = (off >= 0 ? off : -off) / 60;
    const int w = std::snprintf(buf, cap, "%04lld-%02u-%02uT%02u:%02u:%02u%c%02lld:%02lld", y, m, d,
                                unsigned(sec / 3600), unsigned(sec / 60 % 60), unsigned(sec % 60), off >= 0 ? '+' : '-',
                                om / 60, om % 60);
    return w > 0 && static_cast<std::size_t>(w) < cap;
}

}  // namespace zhc::generic
