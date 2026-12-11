// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared Tuya datapoint shapes (scale0_254to0_1000, text).
// z2m-source: lib/tuya.ts valueConverter.scale0_254to0_1000 / valueConverter.raw / valueConverter.static, getDataValue.
#include "definitions/tuya/dp_extra.hpp"

#include "zhc/runtime/dispatch.hpp"   // RuntimeContext::alloc_str

#include <cmath>

namespace zhc::tuya {

bool tuya_dp_expand_round_scaled(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || e.divisor_f == 0.0f || !e.out_key) return false;
    Value v{}; v.type = ValueType::Int;
    // Math.round: halves round up (towards +inf).
    v.i = static_cast<std::int64_t>(std::floor(static_cast<double>(raw.i) / static_cast<double>(e.divisor_f) + 0.5));
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_cover_position(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    out.put(e.out_key, raw);
    Value st{}; st.type = ValueType::StringRef; st.str = raw.i == 0 ? "CLOSE" : "OPEN";
    out.put("state", st);
    return true;
}

bool tuya_dp_expand_text(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || !e.out_key) return false;
    const char* s = ctx.alloc_str(reinterpret_cast<const char*>(raw.bytes.data()), raw.bytes.size());
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_value_is(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.enum_table || !e.out_key) return false;
    Value v{}; v.type = ValueType::Bool; v.b = raw.i == static_cast<std::int64_t>(e.enum_table[0].value);
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_static_label(const TuyaDpMapEntry& e, const Value&, RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!e.expand_cfg || !e.out_key) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = static_cast<const char*>(e.expand_cfg);
    out.put(e.out_key, v);
    return true;
}

}  // namespace zhc::tuya
