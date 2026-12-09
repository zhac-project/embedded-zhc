// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "zhc/config.hpp"

namespace zhc {

// Per-device runtime state slot. Carries the common hand-rolled state
// converters need (button timing, counters). Arbitrary per-converter
// state uses `scratch` — interpret the bytes in a struct local to the
// converter.
//
// `tsn_*` back already_processed() (z2m's retransmit filter) and `level_mem`
// the light fade memory (_generic light writers), both per device so one
// device cannot disturb another and host fixtures see no stale state.
inline constexpr std::size_t kTsnSeen = 5;             // z2m keeps the last 5 transaction numbers
inline constexpr std::uint32_t kTsnWindowMs = 10000;   // each for 10 s after it is first seen

// One endpoint's light level memory: the brightness it had when it was faded off and kLevelMem* flags.
// level 0 and flags 0 = a free slot.
struct LevelMemory {
    std::uint8_t endpoint{0};
    std::uint8_t level{0};
    std::uint8_t flags{0};
};
inline constexpr std::size_t kLevelMemorySlots = 4;    // endpoints of one device that remember a level

struct DeviceRuntimeState {
    std::uint32_t counter{0};          // generic counter (test scaffold)
    std::uint32_t press_start_ms{0};
    std::uint32_t hold_start_ms{0};
    std::array<std::uint32_t, kTsnSeen> tsn_expiry_ms{};
    std::array<std::uint8_t, kTsnSeen>  tsn_value{};
    std::array<std::uint8_t, kTsnSeen>  tsn_endpoint{};
    std::uint8_t                        tsn_used{0};   // bit i = entry i holds a number
    std::array<LevelMemory, kLevelMemorySlots> level_mem{};
    std::array<std::uint8_t, 32> scratch{};
};

// z2m utils.hasAlreadyProcessedMessage: true when `endpoint` sent transaction number `tsn` less than 10 s ago (a
// re-send: drop it). A duplicate does not re-arm the 10 s; a new number is remembered, the oldest of five making
// room. ponytail: one ring of five per device where z2m keeps five per endpoint; a burst over more than five
// numbers in 10 s forgets the oldest early (re-sends follow their frame within about a second).
inline bool already_processed(DeviceRuntimeState& st, std::uint8_t endpoint, std::uint8_t tsn,
                              std::uint32_t now_ms) {
    auto live = [&](std::size_t i) {
        return ((st.tsn_used >> i) & 1u) && static_cast<std::int32_t>(st.tsn_expiry_ms[i] - now_ms) > 0;
    };
    for (std::size_t i = 0; i < kTsnSeen; ++i)
        if (live(i) && st.tsn_value[i] == tsn && st.tsn_endpoint[i] == endpoint) return true;
    std::size_t free = kTsnSeen, oldest = kTsnSeen;
    for (std::size_t i = 0; i < kTsnSeen; ++i) {
        if (!live(i)) {
            st.tsn_used = static_cast<std::uint8_t>(st.tsn_used & ~(1u << i));
            if (free == kTsnSeen) free = i;
        } else if (oldest == kTsnSeen ||
                   static_cast<std::int32_t>(st.tsn_expiry_ms[i] - st.tsn_expiry_ms[oldest]) < 0) {
            oldest = i;
        }
    }
    const std::size_t at = free != kTsnSeen ? free : oldest;
    st.tsn_value[at]     = tsn;
    st.tsn_endpoint[at]  = endpoint;
    st.tsn_expiry_ms[at] = now_ms + kTsnWindowMs;
    st.tsn_used          = static_cast<std::uint8_t>(st.tsn_used | (1u << at));
    return false;
}

// Fixed-capacity runtime store. Template so capacity is picked at
// link time by the platform, but dispatch consumes an erased view
// via StoreGetFn so the core stays untemplated.
template <std::size_t MaxDevices>
struct RuntimeStore {
    std::array<DeviceRuntimeState, MaxDevices> devices{};

    // Type-erased accessor — stored in RuntimeContext so dispatch code
    // doesn't have to know `MaxDevices`.
    static DeviceRuntimeState* get(void* self, std::uint16_t idx) {
        auto* s = static_cast<RuntimeStore<MaxDevices>*>(self);
        return idx < MaxDevices ? &s->devices[idx] : nullptr;
    }

    // Zero slot `idx`. The host calls it when it hands the slot to another
    // device (a device left, a new one joined into its index): `scratch` is
    // untagged, so a converter would otherwise read the previous device's
    // bytes as its own kept state. Out-of-range idx is a no-op.
    void reset(std::uint16_t idx) {
        if (idx < MaxDevices) devices[idx] = DeviceRuntimeState{};
    }
};

using StoreGetFn = DeviceRuntimeState* (*)(void* store, std::uint16_t idx);

}  // namespace zhc
