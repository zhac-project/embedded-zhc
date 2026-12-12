// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m `tuya.valueConverter.plus1` (lib/tuya.ts): read raw + 1, write value - 1 (MIR-HE200-TY `tumble_switch`, tuya.ts:16598-16690: the expose is
// an ON / OFF enum, the converter publishes and takes the numbers 1, 2 ...). Decode here; the writer is the `tuya_dp_expand_plus1` branch of
// tz_tuya_datapoints (_shared.cpp). Header-only so that no widely included header changes.
// z2m-source: lib/tuya.ts valueConverter.plus1

#include "definitions/tuya/_shared.hpp"

namespace zhc::tuya {

inline bool tuya_dp_expand_plus1(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!e.out_key || (raw.type != ValueType::Int && raw.type != ValueType::Uint)) return false;
    Value v{}; v.type = ValueType::Int;
    v.i = (raw.type == ValueType::Int ? static_cast<std::int64_t>(raw.i) : static_cast<std::int64_t>(raw.u)) + 1;
    out.put(e.out_key, v);
    return true;
}

}  // namespace zhc::tuya
