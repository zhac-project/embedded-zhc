// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: the Raw datapoint writers (see raw_write.hpp) and the breaker threshold encoders.
// z2m-source: lib/tuya.ts valueConverter.threshold_2 / threshold_3 / valueConverterBasic.thresholdBlocks (:1586-1614, :1923-2086).
#include "definitions/tuya/raw_write.hpp"

#include "zhc/runtime/dispatch.hpp"   // tz_take

#include <cstdlib>
#include <cstring>

namespace zhc::tuya {

namespace {

// z2m utils.toNumber: a number, or a text that is wholly one (decimal, no hex / inf / nan). False for anything else.
bool number_of(const Value& v, double& out) {
    switch (v.type) {
        case ValueType::Uint:  out = static_cast<double>(v.u); return true;
        case ValueType::Int:   out = static_cast<double>(v.i); return true;
        case ValueType::Float: out = static_cast<double>(v.f); return v.f == v.f;
        case ValueType::StringRef: {
            if (!v.str || !*v.str) return false;
            for (const char* c = v.str; *c; ++c)
                if (!std::strchr("0123456789+-.eE", *c)) return false;
            char* end = nullptr;
            out = std::strtod(v.str, &end);
            return end && *end == '\0';
        }
        default: return false;
    }
}

// The value z2m reads from `meta.message[name]` or, failing that, `meta.state[name]`: the sibling key of the message
// first (tz_take, which consumes it: its value goes in this frame), else the kept state as text in `buf`.
bool sibling(RuntimeContext& ctx, const char* name, Value& v, char (&buf)[48]) {
    if (const Value* m = tz_take(ctx, name)) { v = *m; return true; }
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, name, buf, sizeof buf)) return false;
    buf[sizeof buf - 1] = '\0';
    v = Value{}; v.type = ValueType::StringRef; v.str = buf;
    return true;
}

// The value of `name` for one frame: the key being written is `in`, any other comes from sibling().
bool value_for(RuntimeContext& ctx, std::string_view written, const Value& in, const char* name, Value& v, char (&buf)[48]) {
    if (written == name) { v = in; return true; }
    return sibling(ctx, name, v, buf);
}

// A record's value as the bytes of the frame: a whole number from `min` up to what the field holds (a Buffer write cuts a fraction;
// a value z2m would wrap or throw on is refused here, the write never carries a threshold the user did not ask for). One byte:
// below 256 (255.9 is cut to 255, as Buffer.from does). 16 bit: up to 65535 (writeUInt16BE throws above it, 65535.5 included).
bool threshold_value(const Value& v, bool one_byte, double min, unsigned& out) {
    double n = 0;
    if (!number_of(v, n) || !(n >= min) || (one_byte ? n >= 256.0 : n > 65535.0)) return false;
    out = static_cast<unsigned>(n);
    return true;
}

// Does this row's own table name `key` (and allow writing it)?
bool table_has_key(const TuyaDpMapEntry& row, std::string_view key) {
    const auto* tbl = static_cast<const TuyaThresholdTable*>(row.expand_cfg);
    if (!tbl || !tbl->defs) return false;
    for (std::uint8_t i = 0; i < tbl->count; ++i) {
        const TuyaThresholdDef& d = tbl->defs[i];
        if (d.read_only || !d.enabled_key || !d.value_key) continue;
        if (key == d.enabled_key || key == d.value_key) return true;
    }
    return false;
}

// The records of a threshold payload as z2m's `from` publishes them (4-byte records, an id the table lacks is skipped). The flag:
// `one_only` = z2m thresholdBlocks (`byte === 1 ? ON : OFF`); otherwise threshold_2 / threshold_3 (`{0: OFF, 1: ON}[byte]`, any other
// byte publishes no breaker).
bool decode_records(const TuyaDpMapEntry& e, const Value& raw, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, bool one_only) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 4) return false;
    const auto* tbl = static_cast<const TuyaThresholdTable*>(e.expand_cfg);
    if (!tbl || !tbl->defs || tbl->count == 0) return false;
    bool emitted = false;
    for (std::size_t i = 0; i + 4 <= raw.bytes.size(); i += 4) {
        const std::uint8_t* r = raw.bytes.data() + i;
        const TuyaThresholdDef* def = nullptr;
        for (std::uint8_t j = 0; j < tbl->count && !def; ++j)
            if (tbl->defs[j].id == r[0]) def = &tbl->defs[j];
        if (!def) continue;                     // an id z2m's lookup lacks: skipped
        if (def->enabled_key && (one_only || r[1] <= 1)) {
            Value flag{}; flag.type = ValueType::Bool; flag.b = r[1] == 1;
            out.put(def->enabled_key, flag);
        }
        emitted = true;
        if (def->value_key) {
            Value v{}; v.type = ValueType::Int; v.i = (static_cast<std::int64_t>(r[2]) << 8) | r[3];
            out.put(def->value_key, v);
        }
    }
    return emitted;
}

// ── threshold_2 / threshold_3 ────────────────────────────────────────

// Where a record sits in the frame (lib/tuya.ts:1923-2086: Buffer.alloc(offset + 4) with the record at `offset`) and
// whether its value is one byte (Buffer.from([id, on, 0, value])) or 16 bit (writeUInt16BE).
struct Slot { std::uint8_t id; std::uint8_t offset; bool one_byte; };
constexpr Slot kSlots2[] = { {3, 0, true}, {4, 4, false}, {5, 8, false} };
constexpr Slot kSlots3[] = { {1, 0, true}, {3, 4, false}, {4, 8, false}, {8, 12, false} };

bool encode_record(const TuyaDpMapEntry& e, std::string_view key, const Value& in, RuntimeContext& ctx,
                   std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len, const Slot* slots, std::size_t n_slots) {
    const auto* tbl = static_cast<const TuyaThresholdTable*>(e.expand_cfg);
    if (!tbl || !tbl->defs) return false;
    const TuyaThresholdDef* def = nullptr;
    bool is_breaker = false;
    for (std::uint8_t i = 0; i < tbl->count && !def; ++i) {
        const TuyaThresholdDef& d = tbl->defs[i];
        if (d.read_only || !d.enabled_key || !d.value_key) continue;
        if (key == d.enabled_key) { def = &d; is_breaker = true; }
        else if (key == d.value_key) def = &d;
    }
    if (!def) return false;
    const Slot* slot = nullptr;
    for (std::size_t i = 0; i < n_slots; ++i)
        if (slots[i].id == def->id) slot = &slots[i];
    if (!slot || slot->offset + 4u > cap) return false;

    // The other half of the pair, from the message or the kept state; unknown = z2m throws, nothing is sent. A threshold below 1 is
    // never sent: z2m takes the written threshold only when it is truthy (`if (meta.message.x_threshold)`), 0 sends nothing.
    char buf[48];
    Value other{};
    bool on = false;
    unsigned value = 0;
    if (is_breaker) {
        if (!value_as_bool(in, on) || !sibling(ctx, def->value_key, other, buf) || !threshold_value(other, slot->one_byte, 1.0, value))
            return false;
    } else {
        if (!threshold_value(in, slot->one_byte, 1.0, value) || !sibling(ctx, def->enabled_key, other, buf) || !value_as_bool(other, on))
            return false;
    }
    std::memset(payload, 0, slot->offset + 4u);
    std::uint8_t* r = payload + slot->offset;
    r[0] = slot->id;
    r[1] = on ? 1 : 0;
    r[2] = slot->one_byte ? 0 : static_cast<std::uint8_t>(value >> 8);
    r[3] = static_cast<std::uint8_t>(value);
    len = static_cast<std::uint16_t>(slot->offset + 4u);
    return true;
}

bool encode_threshold_2(const TuyaDpMapEntry& e, std::string_view key, const Value& in, RuntimeContext& ctx,
                        std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    return encode_record(e, key, in, ctx, payload, cap, len, kSlots2, std::size(kSlots2));
}
bool encode_threshold_3(const TuyaDpMapEntry& e, std::string_view key, const Value& in, RuntimeContext& ctx,
                        std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    return encode_record(e, key, in, ctx, payload, cap, len, kSlots3, std::size(kSlots3));
}

// ── thresholdBlocks ──────────────────────────────────────────────────

// lib/tuya.ts:1599-1612: every alarm of the table in order, [code, breaker, value >> 8, value & 0xff], the values
// of {...meta.state, ...meta.message}.
bool encode_threshold_blocks(const TuyaDpMapEntry& e, std::string_view key, const Value& in, RuntimeContext& ctx,
                             std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    const auto* tbl = static_cast<const TuyaThresholdTable*>(e.expand_cfg);
    if (!tbl || !tbl->defs || tbl->count == 0 || tbl->count * 4u > cap) return false;
    bool listed = false;
    for (std::uint8_t i = 0; i < tbl->count; ++i) {
        const TuyaThresholdDef& d = tbl->defs[i];
        if (!d.enabled_key || !d.value_key) return false;
        listed |= !d.read_only && (key == d.enabled_key || key == d.value_key);
    }
    if (!listed) return false;
    char buf[48];
    for (std::uint8_t i = 0; i < tbl->count; ++i) {
        const TuyaThresholdDef& d = tbl->defs[i];
        Value v{};
        bool on = false;
        unsigned value = 0;
        if (!value_for(ctx, key, in, d.enabled_key, v, buf) || !value_as_bool(v, on)) return false;
        if (!value_for(ctx, key, in, d.value_key, v, buf) || !threshold_value(v, false, 0.0, value)) return false;
        std::uint8_t* r = payload + 4u * i;
        r[0] = d.id;
        r[1] = on ? 1 : 0;
        r[2] = static_cast<std::uint8_t>(value >> 8);
        r[3] = static_cast<std::uint8_t>(value);
    }
    len = static_cast<std::uint16_t>(tbl->count * 4u);
    return true;
}

const char* const kKeys2[] = { "overload_breaker", "overload_threshold", "leakage_breaker", "leakage_threshold",
                               "high_temperature_breaker", "high_temperature_threshold" };
const char* const kKeys3[] = { "over_current_breaker", "over_current_threshold", "over_voltage_breaker", "over_voltage_threshold",
                               "under_voltage_breaker", "under_voltage_threshold", "insufficient_balance_breaker",
                               "insufficient_balance_threshold" };
const char* const kKeysBlocks[] = { "over_current_breaker", "over_current_threshold", "over_voltage_breaker",
                                    "over_voltage_threshold", "under_voltage_breaker", "under_voltage_threshold" };

}  // namespace

bool tuya_dp_expand_threshold_2(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_records(e, raw, out, false);
}
bool tuya_dp_expand_threshold_3(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_records(e, raw, out, false);
}
bool tuya_dp_expand_threshold_blocks(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&,
                                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_records(e, raw, out, true);
}

// One entry per expander that writes. A Raw row whose expander is not listed refuses every write.
extern const TuyaRawWriter kTuyaRawWriters[] = {
    { &tuya_dp_expand_threshold_2,      &encode_threshold_2,      kKeys2,      std::size(kKeys2),      kTuyaRawWriterThreshold2,      &table_has_key },
    { &tuya_dp_expand_threshold_3,      &encode_threshold_3,      kKeys3,      std::size(kKeys3),      kTuyaRawWriterThreshold3,      &table_has_key },
    { &tuya_dp_expand_threshold_blocks, &encode_threshold_blocks, kKeysBlocks, std::size(kKeysBlocks), kTuyaRawWriterThresholdBlocks, &table_has_key },
};
extern const std::size_t kTuyaRawWritersCount = std::size(kTuyaRawWriters);

const TuyaRawWriter* tuya_raw_writer(const TuyaDpMapEntry& row) {
    if (row.type != TuyaDpType::Raw) return nullptr;
    if (row.enum_count != 0) {                  // the row names its writer by id (an enum row's count is no id)
        if (row.enum_table) return nullptr;
        for (std::size_t i = 0; i < kTuyaRawWritersCount; ++i)
            if (kTuyaRawWriters[i].id == row.enum_count) return &kTuyaRawWriters[i];
        return nullptr;                         // an id nobody has: refused, not looked up by expander
    }
    if (!row.expand) return nullptr;
    for (std::size_t i = 0; i < kTuyaRawWritersCount; ++i)
        if (kTuyaRawWriters[i].id == 0 && kTuyaRawWriters[i].expand == row.expand) return &kTuyaRawWriters[i];
    return nullptr;
}

const TuyaDpMapEntry* tuya_raw_row_for_key(const TuyaDatapointMap& map, std::string_view key) {
    for (std::uint8_t i = 0; i < map.count; ++i) {
        const TuyaDpMapEntry& row = map.entries[i];
        const TuyaRawWriter* w = tuya_raw_writer(row);
        if (!w) continue;
        for (std::uint8_t k = 0; k < w->n_keys; ++k)
            if (key == w->keys[k] && (!w->row_has_key || w->row_has_key(row, key))) return &row;
    }
    return nullptr;
}

}  // namespace zhc::tuya
