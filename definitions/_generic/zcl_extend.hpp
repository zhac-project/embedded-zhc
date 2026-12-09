// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Helpers for definitions written from z2m modernExtend extends (m.numeric / m.binary / m.enumLookup), W6-T5:
// an endpoint-bound decoder (z2m endpointNames), a decoder for a scale that is not a whole number, and a float32
// write rounded to z2m's precision first, and an integer write refused outside its wire type. Used by the vendors'
// generated _attrs.hpp.
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <span>
#include <string_view>
#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/attr_store.hpp"

namespace zhc::generic {

// With kZclAttrFlagBool: only raw 1 is true, anything else false — z2m m.binary publishes valueOff for every value
// that is not valueOn (water_leak_buzzer / metering_only_mode / tvoc_alert_enable raw 2 -> OFF; T7b3 fix round 1).
inline constexpr std::uint8_t kZclAttrFlagBoolExact = 0x04;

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
// A float32 Value as the decimal number it was typed as (45.55f -> 45.55, not 45.5499992…), so that rounding to
// `precision` decimals matches z2m's precisionRound on the JS double (W6-T7b2 fix round 1, m-2).
inline double float_as_decimal(float f) {
    char buf[32];
    for (int digits = 6; digits <= 9; ++digits) {
        std::snprintf(buf, sizeof buf, "%.*g", digits, static_cast<double>(f));
        if (std::strtof(buf, nullptr) == f) return std::strtod(buf, nullptr);
    }
    return static_cast<double>(f);
}
inline bool tz_precision_write(std::string_view key, const Value& input, const TzConverter& self,
                               const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out_frame,
                               std::size_t& out_size) {
    out_size = 0;
    const auto* p = static_cast<const PrecisionWrite*>(self.user_config);
    double d = 0.0;
    if (input.type == ValueType::Float)     d = float_as_decimal(input.f);
    else if (input.type == ValueType::Int)  d = static_cast<double>(input.i);
    else if (input.type == ValueType::Uint) d = static_cast<double>(input.u);
    else return false;   // z2m assertNumber
    Value v{};
    v.type = ValueType::Float;
    v.f = static_cast<float>(precision_round(d, p->precision));
    TzConverter inner = self;
    inner.user_config = &p->spec;
    return tz_zcl_write_attr(key, v, inner, def, ctx, out_frame, out_size);
}
constexpr TzConverter precision_write_tz(const char* cluster, std::uint16_t cluster_id, const PrecisionWrite* p) {
    TzConverter c = zcl_write_tz(cluster, cluster_id, &p->spec);
    c.fn = tz_precision_write;
    c.user_config = p;
    return c;
}

// z2m m.numeric on an integer attribute whose expose range is wider than the wire type (EFEKTA_PST_V1
// reading_interval: INT8, 10..300): herdsman's writeInt8 / writeUInt8 … throws outside the type, so the write is
// refused here instead of wrapping (200 -> 0xC8 = -56). The number is rounded as tz_zcl_write_attr rounds it.
inline bool tz_type_range_write(std::string_view key, const Value& input, const TzConverter& self,
                                const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out_frame,
                                std::size_t& out_size) {
    out_size = 0;
    const auto* s = static_cast<const ZclWriteSpec*>(self.user_config);
    // An enumLookup key takes its words only: z2m's getFromLookup matches a number against the label keys and
    // throws (W6-T7c2, T7c review m-6: switch_type 1 / thermostat_preset 5 were written as raw values).
    // Binary keys keep taking 1 / 0 (rule DSL booleans); only an Enum expose of this name (or of this name with an
    // endpoint suffix, `switch_type_1_button_1`) refuses numbers.
    const bool number = input.type == ValueType::Float || input.type == ValueType::Int || input.type == ValueType::Uint;
    if (s->lookup && number)
        for (std::uint8_t i = 0; def.exposes && i < def.exposes_count; ++i) {
            const Expose& e = def.exposes[i];
            if (e.type != ExposeType::Enum || !e.name) continue;
            const std::string_view n = e.name;
            if (n == key || (n.size() > key.size() && n.substr(0, key.size()) == key && n[key.size()] == '_')) return false;
        }
    double d = 0.0;
    if (input.type == ValueType::Float)     d = input.f;
    else if (input.type == ValueType::Int)  d = static_cast<double>(input.i);
    else if (input.type == ValueType::Uint) d = static_cast<double>(input.u);
    else return tz_zcl_write_attr(key, input, self, def, ctx, out_frame, out_size);
    d = std::round(d * s->multiplier);
    const std::uint8_t t = s->attr_type;
    double lo = 0.0, hi = 0.0;
    if (t >= 0x20 && t <= 0x23)      hi = std::ldexp(1.0, 8 * (t - 0x1F)) - 1;                     // uint8..32
    else if (t >= 0x28 && t <= 0x2B) { hi = std::ldexp(1.0, 8 * (t - 0x27) - 1) - 1; lo = -hi - 1; }   // int8..32
    else if (t == 0x30)              hi = 255;
    else if (t == 0x31)              hi = 65535;
    else return tz_zcl_write_attr(key, input, self, def, ctx, out_frame, out_size);
    if (!(d >= lo && d <= hi)) return false;
    // The attribute's own min / max in herdsman's cluster (e.g. tempSetpointHoldDuration 0..1440), when the spec sets one.
    if (s->max_value > s->min_value && (d < s->min_value || d > s->max_value)) return false;
    return tz_zcl_write_attr(key, input, self, def, ctx, out_frame, out_size);
}
constexpr TzConverter type_range_write_tz(const char* cluster, std::uint16_t cluster_id, const ZclWriteSpec* spec) {
    TzConverter c = zcl_write_tz(cluster, cluster_id, spec);
    c.fn = tz_type_range_write;
    return c;
}

// z2m m.numeric with a scale that is not a whole number, written (W6-T7b3, Gewiss LED brightness % → 0..255 =
// scale 255 / 100): Math.round(value * scale) (half up), then the wire integer; refused outside the wire type
// (herdsman's writeUInt8 … throws) and for anything that is not a number (assertNumber). Signed integer attributes
// too (T7b3 fix round 1: 3RTHS0324Z calibrations, scale 100, -0.125 -> -12 as z2m).
struct OddScaleWrite {
    ZclWriteSpec spec;
    double       scale;
};
inline bool tz_odd_scale_write(std::string_view key, const Value& input, const TzConverter& self,
                               const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out_frame,
                               std::size_t& out_size) {
    out_size = 0;
    const auto* p = static_cast<const OddScaleWrite*>(self.user_config);
    double d = 0.0;
    if (input.type == ValueType::Float)     d = float_as_decimal(input.f);
    else if (input.type == ValueType::Int)  d = static_cast<double>(input.i);
    else if (input.type == ValueType::Uint) d = static_cast<double>(input.u);
    else return false;
    d = std::floor(d * p->scale + 0.5);   // Math.round: halves towards +inf (-12.5 -> -12)
    const std::uint8_t t = p->spec.attr_type;
    double lo = 0.0, hi = 0.0;
    if (t >= 0x20 && t <= 0x23)      hi = std::ldexp(1.0, 8 * (t - 0x1F)) - 1;
    else if (t >= 0x28 && t <= 0x2B) { hi = std::ldexp(1.0, 8 * (t - 0x27) - 1) - 1; lo = -hi - 1; }   // T7b3 fix round 1
    else return false;   // integer attributes only
    if (!(d >= lo && d <= hi)) return false;
    Value v{};
    if (d < 0) { v.type = ValueType::Int; v.i = static_cast<std::int64_t>(d); }
    else       { v.type = ValueType::Uint; v.u = static_cast<std::uint64_t>(d); }
    TzConverter inner = self;
    inner.user_config = &p->spec;
    return tz_zcl_write_attr(key, v, inner, def, ctx, out_frame, out_size);
}
constexpr TzConverter odd_scale_write_tz(const char* cluster, std::uint16_t cluster_id, const OddScaleWrite* p) {
    TzConverter c = zcl_write_tz(cluster, cluster_id, &p->spec);
    c.fn = tz_odd_scale_write;
    c.user_config = p;
    return c;
}

// z2m m.binary write (W6-T7b3): spec.lookup = {valueOn word, raw}, {valueOff word, raw}. Takes the words and every
// form the hub stores for a Bool — true / false, 1 / 0, "1" / "0", "true" / "false", "on" / "off" (any case) — and
// writes the raw value z2m sends for it (ir_remote: ON = 0). Anything else is refused.
inline bool tz_binary_write(std::string_view key, const Value& input, const TzConverter& self,
                            const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out_frame,
                            std::size_t& out_size) {
    out_size = 0;
    const auto* s = static_cast<const ZclWriteSpec*>(self.user_config);
    if (!s || !s->lookup || s->lookup_count != 2) return false;
    int on = -1;
    if (input.type == ValueType::Bool) on = input.b ? 1 : 0;
    else if (input.type == ValueType::Uint && input.u <= 1) on = static_cast<int>(input.u);
    else if (input.type == ValueType::Int && (input.i == 0 || input.i == 1)) on = static_cast<int>(input.i);
    else if (input.type == ValueType::StringRef && input.str) {
        const std::string_view w = input.str;
        auto is = [&](std::string_view a) {
            if (a.size() != w.size()) return false;
            for (std::size_t i = 0; i < a.size(); ++i)
                if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(w[i])))
                    return false;
            return true;
        };
        if (is(s->lookup[0].label) || is("on") || is("true") || is("1")) on = 1;
        else if (is(s->lookup[1].label) || is("off") || is("false") || is("0")) on = 0;
    }
    if (on < 0) return false;
    ZclWriteSpec raw = *s;
    raw.lookup = nullptr;
    raw.lookup_count = 0;
    raw.flags = static_cast<std::uint8_t>(raw.flags & ~kZclWriteFlagInvertBool);
    Value v{};
    v.type = ValueType::Uint;
    v.u = on ? s->lookup[0].value : s->lookup[1].value;
    TzConverter inner = self;
    inner.user_config = &raw;
    return tz_zcl_write_attr(key, v, inner, def, ctx, out_frame, out_size);
}
constexpr TzConverter binary_write_tz(const char* cluster, std::uint16_t cluster_id, const ZclWriteSpec* spec) {
    TzConverter c = zcl_write_tz(cluster, cluster_id, spec);
    c.fn = tz_binary_write;
    return c;
}

}  // namespace zhc::generic
