// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// A writer for the Tuya keys z2m reads by WORD, in front of tz_tuya_datapoints.
//
// z2m's `valueConverter.onOff`, `lookup` and `reset` go through utils.getFromLookup, which throws for a number. The generic Tuya writer reads
// a number as a boolean (any non-zero is on) and as the raw enum index (cut to 8 bits), so `alarm: 0` sounded a siren (enum index 0), `preset: 6`
// turned a radiator off and `energy_balance_reset: false` zeroed an energy balance, none of which any word said (final review I-2 / I-3).
//
// Per key (the definition lists them; any other key goes straight to tz_tuya_datapoints):
//   binary  a Bool, a word (the row's own) and a number that is exactly 0 / 1 (Int, Uint, Float 0.0 / 1.0: the HA bridge sends a switch as "1" / "0",
//           ha_discovery.cpp) go on; every other number is refused;
//   !binary an enum row (or a reset word): a StringRef only, no Bool and no number.
//
// Use it as the catch-all converter's fn: `.fn = &tz_tuya_word_keys<kWordKeys, N>`, `.user_config` the definition's datapoint map as before.
//
// z2m-source: lib/tuya.ts valueConverter.onOff (:1624), valueConverterBasic.lookup (:1521), valueConverter.reset (:3057); lib/utils.ts getFromLookup (:715).

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/switch_number.hpp"

namespace zhc::tuya {

struct TuyaWordKey {
    const char* key;
    bool        binary;
};

template <const TuyaWordKey* Keys, std::size_t N>
bool tz_tuya_word_keys(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                       std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    Value w = in;
    for (std::size_t i = 0; i < N; ++i) {
        if (key != Keys[i].key || in.type == ValueType::StringRef) continue;
        if (!Keys[i].binary) return false;
        bool on = false;
        if (in.type == ValueType::Bool) break;
        if (!switch_number(in, on)) return false;
        w = Value{};
        w.type = ValueType::Bool;
        w.b = on;
    }
    return tz_tuya_datapoints(key, w, self, def, ctx, out, n);
}

}  // namespace zhc::tuya
