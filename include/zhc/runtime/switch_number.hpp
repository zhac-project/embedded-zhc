// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// A written number as the on / off it stands for, for the hand-written writers of a binary key.
//
// The hub's Home Assistant bridge advertises a settable binary key as a switch with payload_on "1" / payload_off "0"
// (zhac-components ha_bridge/ha_discovery.cpp), and a plain decimal reaches the library as an Int / Uint. z2m's own
// converters (onOff, lookup, getFromLookup) throw for a number because their MQTT payload is a word, so a writer that
// follows z2m for the words takes exactly 0 and 1 on top (the hub's HA contract) and nothing else: 7, 2, -1 and 0.5
// stay refused.
//
// Int / Uint 0 or 1, or a Float of exactly 0.0 / 1.0: true and `on` set. Anything else (another number, NaN, a Bool,
// a string): false, `on` untouched.

#include "zhc/types.hpp"

namespace zhc {

inline bool switch_number(const Value& in, bool& on) {
    switch (in.type) {
        case ValueType::Uint:  if (in.u > 1) return false; on = in.u == 1; return true;
        case ValueType::Int:   if (in.i != 0 && in.i != 1) return false; on = in.i == 1; return true;
        case ValueType::Float: if (in.f != 0.0f && in.f != 1.0f) return false; on = in.f == 1.0f; return true;
        default:               return false;
    }
}

}  // namespace zhc
