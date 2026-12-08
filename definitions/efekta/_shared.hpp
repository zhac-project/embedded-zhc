// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Helpers for the EFEKTA definitions (W6-T5). The definitions themselves are written from z2m v26.139.0's
// modernExtend extends; their converters live in _attrs.hpp (shared by content). Booleans (m.binary) decode to
// Bool and take ON / OFF or a bool; keys are bare and an endpoint_map def suffixes the per-endpoint ones.
#include <cmath>
#include <cstdio>
#include <span>
#include <string_view>
#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/attr_store.hpp"

namespace zhc::devices::efekta {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::zcl_write_tz;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::kZclWriteFlagInvertBool;

// An FzConverter that only takes frames from `ep` (z2m endpointName on a single endpoint).
constexpr FzConverter on_endpoint(FzConverter c, std::uint8_t ep) {
    c.endpoint = ep;
    return c;
}

// z2m precisionRound(v, p) = Math.round(v * 10^p) / 10^p (half up).
inline double precision_round(double v, int p) {
    const double k = std::pow(10.0, p);
    return std::floor(v * k + 0.5) / k;
}

// z2m m.numeric with a scale that is not a whole number (pressure in psi = raw / 68.94757): the attribute as a
// number divided by `scale`, then rounded to `precision` decimals (-1: none), published as Float.
struct OddScaleRow {
    std::uint16_t attr_id;
    const char*   key;
    double        scale;
    std::int8_t   precision;
};
inline bool fz_odd_scale(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                         RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* r = static_cast<const OddScaleRow*>(self.user_config);
    char id[8];
    std::snprintf(id, sizeof(id), "%u", static_cast<unsigned>(r->attr_id));
    const Value* v = msg.payload.find(id);
    if (!v) return false;
    double f = 0.0;
    if (v->type == ValueType::Uint)       f = static_cast<double>(v->u);
    else if (v->type == ValueType::Int)   f = static_cast<double>(v->i);
    else if (v->type == ValueType::Float) f = v->f;
    else return false;
    f /= r->scale;
    if (r->precision >= 0) f = precision_round(f, r->precision);
    Value o{};
    o.type = ValueType::Float;
    o.f = static_cast<float>(f);
    return out.put(r->key, o);
}
constexpr FzConverter odd_scale_fz(const char* cluster, const OddScaleRow* row, std::uint8_t ep) {
    FzConverter c = zcl_attr_fz(cluster, nullptr);
    c.fn = { .zcl_fn = fz_odd_scale };
    c.user_config = row;
    c.endpoint = ep;
    return c;
}

// z2m m.numeric writing a single-float attribute with `precision`: the value is rounded to `precision` decimals
// before it goes out (precisionRound in convertSet), then written as tz_zcl_write_attr writes it.
struct PrecisionWrite {
    ZclWriteSpec spec;
    std::int8_t  precision;
};
inline bool tz_precision_write(std::string_view key, const Value& input, const TzConverter& self,
                               const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out_frame,
                               std::size_t& out_size) {
    out_size = 0;
    const auto* p = static_cast<const PrecisionWrite*>(self.user_config);
    double d = 0.0;
    if (input.type == ValueType::Float)     d = input.f;
    else if (input.type == ValueType::Int)  d = static_cast<double>(input.i);
    else if (input.type == ValueType::Uint) d = static_cast<double>(input.u);
    else return false;   // z2m assertNumber
    Value v{};
    v.type = ValueType::Float;
    v.f = static_cast<float>(precision_round(d, p->precision));
    TzConverter inner = self;
    inner.user_config = &p->spec;
    return ::zhc::generic::tz_zcl_write_attr(key, v, inner, def, ctx, out_frame, out_size);
}
constexpr TzConverter precision_write_tz(const char* cluster, std::uint16_t cluster_id, const PrecisionWrite* p) {
    TzConverter c = zcl_write_tz(cluster, cluster_id, &p->spec);
    c.fn = tz_precision_write;
    c.user_config = p;
    return c;
}

}  // namespace zhc::devices::efekta
