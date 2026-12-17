// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// PJ-1203A (`_TZE204_81yrt3lo`, `_TZE284_81yrt3lo`; z2m tuya.ts:21749-21838, helpers :50-216 and :377-465): the per-channel assembler.
// The meter sends one datapoint per value, in bursts per channel (flow 102 / 104, voltage 112, current 113 / 114, power 101 / 105,
// power factor 110 / 121, frequency 111, power_ab 115). z2m caches sign, power, current and power factor of a channel and publishes
// them together when the set is complete, flushed by the power-factor datapoint:
//   {power_x, energy_flow_x ("consuming" | "producing"), current_x, power_factor_x}
// A power or current of 0 flushes at once as {power 0, current 0, power_factor 100, consuming} (the device stops sending the flow
// datapoint while no current flows). power_ab is recomputed after each flush from the last published SIGNED power of both channels
// (producing = negative); it is published once both channels have published. DP115 itself is ignored.
// The cache lives in DeviceRuntimeState::scratch (16 bytes per channel, lost on a restart like the SDM01 V2 flag).
// Not ported (hub cannot): the seven z2m options (defaults only), the `seq` gap detector (the frame's Tuya sequence number does
// not reach the datapoint rows), `timestamp_a` / `timestamp_b` (the hub has no wall clock in the library).
// z2m-source: tuya.ts #PJ-1203A

#include <cstdint>
#include <cstring>
#include <limits>

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"

namespace zhc::tuya {

enum class Pj1203aKind : std::uint8_t { Flow, Power, Current, PowerFactor };
struct Pj1203aCfg { std::uint8_t channel; Pj1203aKind kind; };   // channel 0 = a, 1 = b

inline constexpr Pj1203aCfg kPj1203aFlowA{ 0, Pj1203aKind::Flow }, kPj1203aFlowB{ 1, Pj1203aKind::Flow };
inline constexpr Pj1203aCfg kPj1203aPowerA{ 0, Pj1203aKind::Power }, kPj1203aPowerB{ 1, Pj1203aKind::Power };
inline constexpr Pj1203aCfg kPj1203aCurrentA{ 0, Pj1203aKind::Current }, kPj1203aCurrentB{ 1, Pj1203aKind::Current };
inline constexpr Pj1203aCfg kPj1203aPfA{ 0, Pj1203aKind::PowerFactor }, kPj1203aPfB{ 1, Pj1203aKind::PowerFactor };

namespace pj1203a_detail {
enum : std::uint8_t { kHasSign = 1, kIsProducing = 2, kHasPower = 4, kHasCurrent = 8, kHasPf = 16, kWasPublished = 32 };
struct Channel {
    std::uint8_t flags = 0;
    std::int32_t power = 0;      // raw tenths of a watt
    std::int32_t current = 0;    // raw milliamps
    std::int32_t pf = 0;
    std::int32_t published = 0;  // last published signed power, raw tenths
};
// scratch: [16 * channel] flags, +1 power, +5 current, +9 power factor (int16), +11 published power (z2m pub_power_x)
inline Channel load(const DeviceRuntimeState& st, int c) {
    const std::uint8_t* p = st.scratch.data() + 16 * c;
    Channel ch;
    ch.flags = p[0];
    std::memcpy(&ch.power, p + 1, 4);
    std::memcpy(&ch.current, p + 5, 4);
    std::int16_t pf; std::memcpy(&pf, p + 9, 2); ch.pf = pf;
    std::memcpy(&ch.published, p + 11, 4);
    return ch;
}
inline void store(DeviceRuntimeState& st, int c, const Channel& ch) {
    std::uint8_t* p = st.scratch.data() + 16 * c;
    p[0] = ch.flags;
    std::memcpy(p + 1, &ch.power, 4);
    std::memcpy(p + 5, &ch.current, 4);
    const std::int16_t pf = static_cast<std::int16_t>(ch.pf); std::memcpy(p + 9, &pf, 2);
    std::memcpy(p + 11, &ch.published, 4);
}
inline void put_f(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, double v) {
    Value x{}; x.type = ValueType::Float; x.f = static_cast<float>(v); out.put(key, x);
}
// z2m flush(): publishes only a complete set; the cache of the channel is cleared either way.
inline void flush(DeviceRuntimeState& st, int c, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr const char* kPowerKey[] = { "power_a", "power_b" };
    static constexpr const char* kFlowKey[] = { "energy_flow_a", "energy_flow_b" };
    static constexpr const char* kCurrentKey[] = { "current_a", "current_b" };
    static constexpr const char* kPfKey[] = { "power_factor_a", "power_factor_b" };
    Channel ch = load(st, c);
    const std::uint8_t full = kHasSign | kHasPower | kHasCurrent | kHasPf;
    if ((ch.flags & full) == full) {
        const bool producing = (ch.flags & kIsProducing) != 0;
        put_f(out, kPowerKey[c], ch.power / 10.0);
        Value fl{}; fl.type = ValueType::StringRef; fl.str = producing ? "producing" : "consuming"; out.put(kFlowKey[c], fl);
        put_f(out, kCurrentKey[c], ch.current / 1000.0);
        Value pf{}; pf.type = ValueType::Int; pf.i = ch.pf; out.put(kPfKey[c], pf);
        // z2m publishes the negated power for a producing channel. -INT32_MIN (2^31) does not fit the 4-byte slot (the cache holds int32), so that one
        // value saturates at INT32_MAX (0.1 W less in power_ab, a reading no meter sends); every other power negates exactly as before.
        ch.published = !producing                                                ? ch.power
                     : ch.power == std::numeric_limits<std::int32_t>::min()      ? std::numeric_limits<std::int32_t>::max()
                                                                                 : -ch.power;
        ch.flags = static_cast<std::uint8_t>(ch.flags | kWasPublished);
        const Channel other = load(st, 1 - c);
        if (other.flags & kWasPublished) {
            // z2m: Math.round(10 * pub_a + 10 * pub_b) / 10, the two tenths sums are integers here
            const std::int64_t sum = static_cast<std::int64_t>(ch.published) + other.published;
            put_f(out, "power_ab", static_cast<double>(sum) / 10.0);
        }
    }
    ch.flags = static_cast<std::uint8_t>(ch.flags & ~(kHasSign | kIsProducing | kHasPower | kHasCurrent | kHasPf));
    store(st, c, ch);
}
// z2m flushZero(): sign +1, power 0, current 0, power factor 100, then flush.
inline void flush_zero(DeviceRuntimeState& st, int c, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Channel ch = load(st, c);
    ch.flags = static_cast<std::uint8_t>((ch.flags & kWasPublished) | kHasSign | kHasPower | kHasCurrent | kHasPf);
    ch.power = 0; ch.current = 0; ch.pf = 100;
    store(st, c, ch);
    flush(st, c, out);
}
}  // namespace pj1203a_detail

inline bool tuya_dp_expand_pj1203a(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    using namespace pj1203a_detail;
    const auto* cfg = static_cast<const Pj1203aCfg*>(e.expand_cfg);
    if (!cfg || (raw.type != ValueType::Int && raw.type != ValueType::Uint)) return false;
    DeviceRuntimeState* st = ctx.device_state();
    if (!st) return true;   // nothing to cache in: the datapoint is claimed and publishes nothing
    const std::int32_t v = raw.type == ValueType::Int ? static_cast<std::int32_t>(raw.i) : static_cast<std::int32_t>(raw.u);
    const int c = cfg->channel;
    Channel ch = load(*st, c);
    switch (cfg->kind) {
        case Pj1203aKind::Flow:      // z2m energyFlowPJ1203A: 1 -> -1 (producing), anything else +1
            ch.flags = static_cast<std::uint8_t>((ch.flags & ~kIsProducing) | kHasSign | (v == 1 ? kIsProducing : 0));
            store(*st, c, ch);
            return true;
        case Pj1203aKind::Power:
            ch.power = v; ch.flags = static_cast<std::uint8_t>(ch.flags | kHasPower);
            store(*st, c, ch);
            if (v == 0) flush_zero(*st, c, out);
            return true;
        case Pj1203aKind::Current:
            ch.current = v; ch.flags = static_cast<std::uint8_t>(ch.flags | kHasCurrent);
            store(*st, c, ch);
            if (v == 0) flush_zero(*st, c, out);
            return true;
        case Pj1203aKind::PowerFactor:
            ch.pf = v; ch.flags = static_cast<std::uint8_t>(ch.flags | kHasPf);
            store(*st, c, ch);
            flush(*st, c, out);
            return true;
    }
    return false;
}

constexpr TuyaDpMapEntry pj1203a_row(std::uint8_t dp_id, TuyaDpType type, const Pj1203aCfg* cfg) {
    return { dp_id, nullptr, type, 1, nullptr, 0, 0, 0.0f, &tuya_dp_expand_pj1203a, cfg };
}

}  // namespace zhc::tuya
