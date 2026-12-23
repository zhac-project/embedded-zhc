// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: the Raw datapoint writers (see raw_write.hpp) and the breaker threshold encoders.
// z2m-source: lib/tuya.ts valueConverter.threshold_2 / threshold_3 / valueConverterBasic.thresholdBlocks (:1586-1614, :1923-2086);
// devices/tuya.ts spm01v25Thresholds / spm02Thresholds (:826-992), the data_report_duration templates (:19144, :19455, :19622),
// tzLocal.TS0601_rcbo_threshold (:1441-1495); lib/legacy.ts fromZigbee.hoch_din (:2793-2830).
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/dp_extra.hpp"

#include "zhc/runtime/dispatch.hpp"   // tz_take
#include "zhc/runtime/json_text.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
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
bool kept(RuntimeContext& ctx, const char* name, Value& v, char (&buf)[48]) {
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, name, buf, sizeof buf)) return false;
    buf[sizeof buf - 1] = '\0';
    v = Value{}; v.type = ValueType::StringRef; v.str = buf;
    return true;
}
bool sibling(RuntimeContext& ctx, const char* name, Value& v, char (&buf)[48]) {
    if (const Value* m = tz_take(ctx, name)) { v = *m; return true; }
    return kept(ctx, name, v, buf);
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
        if (!threshold_value(in, slot->one_byte, 1.0, value) || !sibling(ctx, def->enabled_key, other, buf) || !value_as_bool(binary_input(other), on))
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
        if (!value_for(ctx, key, in, d.enabled_key, v, buf) || !value_as_bool(binary_input(v), on)) return false;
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

// ── Nous alarm sets (threshold_4 .. threshold_8, see raw_write.hpp) ──────────────────────────────

// D4Z / D4Z-M `data_reporting_interval` (the Div2 record of threshold_8): DeviceRuntimeState::scratch[kAlarmIntervalSlot] = 1 once that record of a DP18 report was decoded since boot (not
// persisted: a restart clears it, as the temperature_unit slot). The key held the device's raw half-seconds before the halving, so what the hub kept before such a report may be an old
// number (10 = 5 s would go back out as 20 = 10 s); a kept interval is re-sent only after it, a value of the message or of the write itself always is. Byte 16 is no other converter's on
// these definitions (Nous D4Z / D4Z-M use no other scratch: see the owners list in _generic/_shared.cpp).
constexpr std::size_t kAlarmIntervalSlot = 16;
bool alarm_interval_decoded(RuntimeContext& ctx) {
    const DeviceRuntimeState* st = ctx.device_state();
    return st && st->scratch[kAlarmIntervalSlot] != 0;
}

constexpr const char* kBaudWords[]   = { "2400", "4800", "9600", "19200", "38400" };   // 1200 * 2^1 .. 2^5
constexpr const char* kFormatWords[] = { "N81", "E81", "O81", "N82" };                 // raw 81 .. 84
// The keys a write may name (a record of a table that is not here, device_locating, decodes and is re-sent, never written by its own key).
const char* const kKeysAlarm[] = {
    "leakage_current_alarm", "leakage_current_threshold", "device_temperature_alarm", "device_temperature_threshold",
    "over_current_alarm", "over_current_threshold", "over_voltage_alarm", "over_voltage_threshold", "under_voltage_alarm", "under_voltage_threshold",
    "unbalanced_load_alarm", "unbalanced_load_threshold", "phase_loss_alarm", "negative_active_power_alarm",
    "custom_data_reporting_interval", "data_reporting_interval", "lost_flow_alarm", "lost_flow_threshold",
    "rs485_baud_rate_enabled", "rs485_baud_rate", "rs485_address_enabled", "rs485_address", "rs485_data_format_enabled", "rs485_data_format",
    "high_power_alarm", "high_power_threshold" };

const TuyaAlarmTable* alarm_table(const TuyaDpMapEntry& e) { return static_cast<const TuyaAlarmTable*>(e.expand_cfg); }

bool alarm_listed(std::string_view key) {
    for (const char* k : kKeysAlarm)
        if (key == k) return true;
    return false;
}

bool alarm_has_key(const TuyaDpMapEntry& row, std::string_view key) {
    const TuyaAlarmTable* t = alarm_table(row);
    if (!t || !t->defs || !alarm_listed(key)) return false;
    for (std::uint8_t i = 0; i < t->count; ++i)
        if ((t->defs[i].enabled_key && key == t->defs[i].enabled_key) || (t->defs[i].value_key && key == t->defs[i].value_key)) return true;
    return false;
}

// The record value of a message / kept value (z2m `to`, then Buffer.writeUInt16BE: a fraction is cut, outside 0 .. 65535 throws).
bool alarm_raw_value(TuyaAlarmXform x, const Value& v, unsigned& out) {
    double n = 0;
    switch (x) {
        case TuyaAlarmXform::DataFormat:
            if (v.type != ValueType::StringRef || !v.str) return false;
            for (unsigned k = 0; k < 4; ++k)
                if (std::strcmp(v.str, kFormatWords[k]) == 0) { out = 81 + k; return true; }
            return false;
        case TuyaAlarmXform::BaudExp:
            if (!number_of(v, n)) return false;
            for (unsigned k = 0; k < 5; ++k)
                if (n == 1200.0 * static_cast<double>(2u << k)) { out = k + 1; return true; }
            return false;
        case TuyaAlarmXform::Div10:
        case TuyaAlarmXform::Div2: {
            if (!number_of(v, n)) return false;
            const double r = std::round(n * (x == TuyaAlarmXform::Div10 ? 10.0 : 2.0));   // a float32 0.1 step: rounded, z2m's product is cut
            if (!(r >= 0.0 && r <= 65535.0)) return false;
            out = static_cast<unsigned>(r);
            return true;
        }
        default:
            if (!number_of(v, n) || !(n >= 0.0 && n <= 65535.0)) return false;
            out = static_cast<unsigned>(n);
            return true;
    }
}

// A sibling key of the message WITHOUT consuming it: its value, and its index (the bit of tz_consumed). A record that goes out takes its message siblings; a record
// that is dropped leaves them alone, so the sender writes them on their own (a consumed key is reported as sent and lands in the shadow).
const Value* peek(const RuntimeContext& ctx, const char* name, int& at) {
    for (std::uint8_t i = 0; ctx.tz_message && i < ctx.tz_message_count && i < 32; ++i)
        if (ctx.tz_message[i].key && std::strcmp(ctx.tz_message[i].key, name) == 0) { at = i; return &ctx.tz_message[i].value; }
    return nullptr;
}

// One half of a record (its flag or its value) as this write sees it: the key written, a sibling of the message (a write key only: the id 9 record, device_locating, is no write
// key, a `device_locating` in the message is its own DP101 write), else the kept state. `user`: the user gave it (written or in the message), so a value that is no value refuses
// the write; a kept one that is no value is just unknown. `at`: the message index to consume once the record is emitted.
struct AlarmSrc { Value v{}; char buf[48]; int at = -1; bool user = false; };
bool alarm_src(RuntimeContext& ctx, std::string_view key, const Value& in, const char* name, AlarmSrc& s) {
    if (key == name) { s.v = in; s.user = true; return true; }
    if (alarm_listed(name))
        if (const Value* m = peek(ctx, name, s.at)) { s.v = *m; s.user = true; return true; }
    return kept(ctx, name, s.v, s.buf);
}

bool encode_alarm_set(const TuyaDpMapEntry& e, std::string_view key, const Value& in, RuntimeContext& ctx,
                      std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    const TuyaAlarmTable* tbl = alarm_table(e);
    if (!tbl || !tbl->defs || tbl->count == 0 || !alarm_has_key(e, key)) return false;
    std::uint16_t n = 0;
    std::uint32_t take = 0;   // the message keys whose record is in the frame
    bool wrote = false;
    for (std::uint8_t i = 0; i < tbl->count; ++i) {
        const TuyaAlarmDef& d = tbl->defs[i];
        if (!d.enabled_key) continue;
        const bool mine = key == d.enabled_key || (d.value_key && key == d.value_key);
        AlarmSrc f, s;
        bool on = false;
        unsigned value = 0;
        // z2m leaves a record out when its flag or its value is unknown (message and state both lack it); a kept value that is no value is unknown too. A value the user gave
        // (written, or a sibling of the message) that is no value makes z2m throw: the whole write is refused, nothing goes out and nothing is consumed.
        if (!alarm_src(ctx, key, in, d.enabled_key, f)) { if (mine) return false; continue; }
        if (!value_as_bool(binary_input(f.v), on)) { if (mine || f.user) return false; continue; }
        if (d.value_key) {
            if (!alarm_src(ctx, key, in, d.value_key, s)) { if (mine) return false; continue; }
            // A kept interval from before this boot's first DP18 report with the interval record is unknown (see kAlarmIntervalSlot): its record is left out, a write whose own record it is refused.
            if (d.xform == TuyaAlarmXform::Div2 && !s.user && !alarm_interval_decoded(ctx)) { if (mine) return false; continue; }
            if (!alarm_raw_value(d.xform, s.v, value)) { if (mine || s.user) return false; continue; }
        }
        if (static_cast<unsigned>(n) + 4u > cap) return false;
        payload[n]     = d.id;
        payload[n + 1] = on ? 1 : 0;
        payload[n + 2] = static_cast<std::uint8_t>(value >> 8);
        payload[n + 3] = static_cast<std::uint8_t>(value);
        n += 4;
        wrote |= mine;
        if (f.at >= 0) take |= std::uint32_t{1} << f.at;
        if (s.at >= 0) take |= std::uint32_t{1} << s.at;
    }
    if (!wrote) return false;
    ctx.tz_consumed |= take;
    len = n;
    return true;
}

// ── energy meter settings (SPM01V2.5, SPM02) ─────────────────────────

// The value of `name` for one frame: the key being written, else the same message (tz_take, consumed), else the kept state. `user` tells a value
// the user gave (written or in the message) from one the hub kept: only the first must lie in the expose range, the second is sent back as it is.
bool fetch(RuntimeContext& ctx, std::string_view written, const Value& in, const char* name, Value& v, char (&buf)[48], bool& user) {
    if (written == name) { v = in; user = true; return true; }
    if (const Value* m = tz_take(ctx, name)) { v = *m; user = true; return true; }
    user = false;
    return kept(ctx, name, v, buf);
}

// One record of a settings block: [id, on, value hi, value lo]. No `on_key`: the byte is 1 (the duration record); no `val_key`: the value is 0.
// `min` / `max`: the expose range of a written value (z2m tuya.ts:19382-19397, :19092-19099).
struct MeterRec { std::uint8_t id; const char* on_key; const char* val_key; std::uint16_t min, max; bool duration; };
// SPM01V2.5 spm01v25Thresholds.to (tuya.ts:856-906): ids 1, 3, 4, 7, 8, 9.
constexpr MeterRec kRecsV25[] = {
    {1, "over_current_alarm",   "over_current_threshold",   1,   63,   false},
    {3, "over_voltage_alarm",   "over_voltage_threshold",   220, 280,  false},
    {4, "under_voltage_alarm",  "under_voltage_threshold",  100, 220,  false},
    {7, "reverse_energy_alarm", nullptr,                    0,   0,    false},
    {8, nullptr,                "data_report_duration",     5,   3600, true},
    {9, "device_locating",      nullptr,                    0,   0,    false},
};
// SPM02 spm02Thresholds.to (tuya.ts:949-992): ids 1, 2, 3, 4, 5, 7, 9.
constexpr MeterRec kRecsSpm02[] = {
    {1, "over_current_alarm",    "over_current_threshold",    1,   63,  false},
    {2, "unbalanced_load_alarm", "unbalanced_load_threshold", 1,   100, false},
    {3, "over_voltage_alarm",    "over_voltage_threshold",    220, 280, false},
    {4, "under_voltage_alarm",   "under_voltage_threshold",   100, 220, false},
    {5, "phase_loss_alarm",      nullptr,                     0,   0,   false},
    {7, "reverse_energy_alarm",  nullptr,                     0,   0,   false},
    {9, "device_locating",       nullptr,                     0,   0,   false},
};

// z2m `Math.max(30, Math.max(5, Math.min(3600, Math.round(v))))`: JS rounds half up. A value that is no number is refused (z2m: `|| 10`).
bool duration_seconds(const Value& v, double min_s, double& out) {
    double n = 0;
    if (!number_of(v, n) || !std::isfinite(n)) return false;
    out = std::max(min_s, std::min(3600.0, std::floor(n + 0.5)));
    return true;
}

// A threshold of a settings block: a number of the record's 16 bits (writeUInt16BE cuts a fraction); one the user writes lies in the expose range.
bool meter_threshold(const Value& v, bool user, const MeterRec& r, unsigned& out) {
    double n = 0;
    if (!number_of(v, n) || !(n >= 0.0) || n > 65535.0) return false;
    if (user && !(n >= r.min && n <= r.max)) return false;
    out = static_cast<unsigned>(n);
    return true;
}

bool encode_meter(std::string_view key, const Value& in, RuntimeContext& ctx, std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len,
                  const MeterRec* recs, std::size_t n) {
    if (n * 4u > cap) return false;
    bool listed = false;
    for (std::size_t i = 0; i < n; ++i)
        listed |= (recs[i].on_key && key == recs[i].on_key) || (recs[i].val_key && key == recs[i].val_key);
    if (!listed) return false;
    char buf[48];
    for (std::size_t i = 0; i < n; ++i) {
        const MeterRec& r = recs[i];
        std::uint8_t* p = payload + 4u * i;
        p[0] = r.id; p[1] = 1; p[2] = 0; p[3] = 0;
        Value v{};
        bool user = false;
        if (r.on_key) {
            bool on = false;
            if (!fetch(ctx, key, in, r.on_key, v, buf, user) || !value_as_bool(binary_input(v), on)) return false;
            p[1] = on ? 1 : 0;
        }
        if (r.val_key) {
            unsigned val = 0;
            if (!fetch(ctx, key, in, r.val_key, v, buf, user)) return false;
            if (r.duration) {
                double d = 0;
                if (!duration_seconds(v, 5.0, d)) return false;
                val = static_cast<unsigned>(std::max(30.0, d));      // id 8 carries max(30, duration), the enable byte is 1
            } else if (!meter_threshold(v, user, r, val)) {
                return false;
            }
            p[2] = static_cast<std::uint8_t>(val >> 8);
            p[3] = static_cast<std::uint8_t>(val);
        }
    }
    len = static_cast<std::uint16_t>(4u * n);
    return true;
}
bool encode_meter_v25(const TuyaDpMapEntry&, std::string_view key, const Value& in, RuntimeContext& ctx, std::uint8_t* payload, std::uint16_t cap,
                      std::uint16_t& len) {
    return encode_meter(key, in, ctx, payload, cap, len, kRecsV25, std::size(kRecsV25));
}
bool encode_meter_spm02(const TuyaDpMapEntry&, std::string_view key, const Value& in, RuntimeContext& ctx, std::uint8_t* payload, std::uint16_t cap,
                        std::uint16_t& len) {
    return encode_meter(key, in, ctx, payload, cap, len, kRecsSpm02, std::size(kRecsSpm02));
}

// Does this row's own table name `key` (a flag-only or value-only record counts)?
bool meter_row_has_key(const TuyaDpMapEntry& row, std::string_view key) {
    const auto* tbl = static_cast<const TuyaThresholdTable*>(row.expand_cfg);
    if (!tbl || !tbl->defs) return false;
    for (std::uint8_t i = 0; i < tbl->count; ++i) {
        const TuyaThresholdDef& d = tbl->defs[i];
        if (!d.read_only && ((d.enabled_key && key == d.enabled_key) || (d.value_key && key == d.value_key))) return true;
    }
    return false;
}

// ── data_report_duration fixed templates (SPM01V2, SPM02V2.5, SDM01) ──
// z2m builds the whole DP18 block from fixed records and the duration (it reads no state): over current ON / 60 A, unbalanced OFF / 10 %,
// over voltage ON / 253 V, under voltage OFF / 180 V, phase loss ON, reverse energy ON, locate OFF (the factory values; the 24-byte SPM01V2 block
// has no unbalanced / phase loss record). The duration sits at `dur_off` as be16: min..3600 s, SDM01 x 2 (the meter reports twice per interval).
struct Template { const std::uint8_t* bytes; std::uint8_t len; std::uint8_t dur_off; double min_s; unsigned mult; };
constexpr std::uint8_t kBytesSpm01V2[24] = {1, 1, 0, 0x3C, 3, 1, 0, 0xFD, 4, 0, 0, 0xB4, 7, 1, 0, 0, 8, 1, 0, 0, 9, 0, 0, 0};
constexpr std::uint8_t kBytes32[32] = {1, 1, 0, 0x3C, 2, 0, 0, 0x0A, 3, 1, 0, 0xFD, 4, 0, 0, 0xB4, 5, 1, 0, 0, 7, 1, 0, 0, 8, 1, 0, 0, 9, 0, 0, 0};
constexpr Template kTmplSpm01V2  { kBytesSpm01V2, sizeof kBytesSpm01V2, 18, 30.0, 1 };
constexpr Template kTmplSpm02V25 { kBytes32,      sizeof kBytes32,      26, 30.0, 1 };
constexpr Template kTmplSdm01    { kBytes32,      sizeof kBytes32,      26, 5.0,  2 };

bool encode_template(std::string_view key, const Value& in, std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len, const Template& t) {
    double d = 0;
    if (key != "data_report_duration" || t.len > cap || !duration_seconds(in, t.min_s, d)) return false;
    const unsigned v = static_cast<unsigned>(d) * t.mult;
    std::memcpy(payload, t.bytes, t.len);
    payload[t.dur_off]     = static_cast<std::uint8_t>(v >> 8);
    payload[t.dur_off + 1] = static_cast<std::uint8_t>(v);
    len = t.len;
    return true;
}
bool encode_dur_spm01v2(const TuyaDpMapEntry&, std::string_view key, const Value& in, RuntimeContext&, std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    return encode_template(key, in, payload, cap, len, kTmplSpm01V2);
}
bool encode_dur_spm02v25(const TuyaDpMapEntry&, std::string_view key, const Value& in, RuntimeContext&, std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    return encode_template(key, in, payload, cap, len, kTmplSpm02V25);
}
bool encode_dur_sdm01(const TuyaDpMapEntry&, std::string_view key, const Value& in, RuntimeContext&, std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    return encode_template(key, in, payload, cap, len, kTmplSdm01);
}

// ── TS0601_rcbo packed settings ──────────────────────────────────────

enum class RK : std::uint8_t { Flag, U8, U16, U24, Temp, Word };
// One setting inside a datapoint: its key, how it is stored at byte `off`, the divisor of the published value (`scale`), the expose range of a
// written one, and whether the key is written at all (the self-test settings are state only: z2m re-sends them from the kept state).
struct RField { const char* key; RK kind; std::uint8_t off; std::uint16_t scale; std::int32_t min, max; bool write; };
struct RGroup { std::uint8_t dp; std::uint8_t size; const RField* f; std::uint8_t n; };

constexpr RField kRcbo110[] = {   // hochVoltageThreshold: be16 /10, trip, alarm, twice
    {"over_voltage_threshold",  RK::U16,  0, 10, 200, 300, true}, {"over_voltage_trip",  RK::Flag, 2, 1, 0, 0, true}, {"over_voltage_alarm",  RK::Flag, 3, 1, 0, 0, true},
    {"under_voltage_threshold", RK::U16,  4, 10, 50,  215, true}, {"under_voltage_trip", RK::Flag, 6, 1, 0, 0, true}, {"under_voltage_alarm", RK::Flag, 7, 1, 0, 0, true},
};
constexpr RField kRcbo111[] = {   // hochCurrentThreshold: be24 /1000, trip, alarm
    {"over_current_threshold", RK::U24, 0, 1000, 1, 100, true}, {"over_current_trip", RK::Flag, 3, 1, 0, 0, true}, {"over_current_alarm", RK::Flag, 4, 1, 0, 0, true},
};
constexpr RField kRcbo112[] = {   // hochTemperatureThreshold: a byte, a set high bit is negative, trip, alarm
    {"over_temperature_threshold", RK::Temp, 0, 1, 30, 100, true}, {"over_temperature_trip", RK::Flag, 1, 1, 0, 0, true}, {"over_temperature_alarm", RK::Flag, 2, 1, 0, 0, true},
};
constexpr RField kRcbo109[] = {   // hochLeakageParameters
    {"self_test_auto_days",           RK::U8,   0, 1, 0, 0, false}, {"self_test_auto_hours",       RK::U8,   1, 1, 0, 0, false},
    {"self_test_auto",                RK::Flag, 2, 1, 0, 0, false}, {"over_leakage_current_threshold", RK::U16, 3, 1, 10, 100, true},
    {"over_leakage_current_trip",     RK::Flag, 5, 1, 0, 0, true},  {"over_leakage_current_alarm",     RK::Flag, 6, 1, 0, 0, true},
    {"self_test",                     RK::Word, 7, 1, 0, 0, false},
};
constexpr RGroup kRcboGroups[] = {
    {109, 8, kRcbo109, std::size(kRcbo109)}, {110, 8, kRcbo110, std::size(kRcbo110)},
    {111, 5, kRcbo111, std::size(kRcbo111)}, {112, 3, kRcbo112, std::size(kRcbo112)},
};
const RGroup* rcbo_group(std::uint8_t dp) {
    for (const RGroup& g : kRcboGroups) if (g.dp == dp) return &g;
    return nullptr;
}
const RField* rcbo_field(const RGroup& g, std::string_view key) {
    for (std::uint8_t i = 0; i < g.n; ++i)
        if (g.f[i].write && key == g.f[i].key) return &g.f[i];
    return nullptr;
}
bool rcbo_row_has_key(const TuyaDpMapEntry& row, std::string_view key) {
    const RGroup* g = rcbo_group(row.dp_id);
    return g && rcbo_field(*g, key);
}

bool encode_rcbo(const TuyaDpMapEntry& e, std::string_view key, const Value& in, RuntimeContext& ctx, std::uint8_t* payload, std::uint16_t cap,
                 std::uint16_t& len) {
    const RGroup* g = rcbo_group(e.dp_id);
    if (!g || g->size > cap || !rcbo_field(*g, key)) return false;
    std::memset(payload, 0, g->size);   // byte 7 of DP109 (start a trip test) stays 0
    char buf[48];
    for (std::uint8_t i = 0; i < g->n; ++i) {
        const RField& f = g->f[i];
        if (f.kind == RK::Word) continue;
        Value v{};
        bool user = false;
        if (f.write ? !fetch(ctx, key, in, f.key, v, buf, user) : !kept(ctx, f.key, v, buf)) return false;
        std::uint8_t* p = payload + f.off;
        if (f.kind == RK::Flag) {
            bool on = false;
            if (!value_as_bool(binary_input(v), on)) return false;
            p[0] = on ? 1 : 0;
            continue;
        }
        double n = 0;
        if (!number_of(v, n) || !std::isfinite(n)) return false;
        if (user && f.write && !(n >= f.min && n <= f.max)) return false;
        // Math.round(v * scale) for a scaled setting, Buffer's cut of a fraction for a whole one (tuya.ts:1457-1493).
        const double x = f.scale > 1 ? std::floor(n * f.scale + 0.5) : std::trunc(n);
        switch (f.kind) {
            case RK::U8:
                if (!(x >= 0 && x <= 255)) return false;
                p[0] = static_cast<std::uint8_t>(x);
                break;
            case RK::U16:
                if (!(x >= 0 && x <= 65535)) return false;
                p[0] = static_cast<std::uint8_t>(static_cast<unsigned>(x) >> 8);
                p[1] = static_cast<std::uint8_t>(x);
                break;
            case RK::U24:
                if (!(x >= 0 && x <= 16777215)) return false;
                p[0] = static_cast<std::uint8_t>(static_cast<unsigned>(x) >> 16);
                p[1] = static_cast<std::uint8_t>(static_cast<unsigned>(x) >> 8);
                p[2] = static_cast<std::uint8_t>(x);
                break;
            case RK::Temp: {
                const double b = x < 0 ? -x + 128 : x;   // threshold < 0 ? Math.abs(threshold) + 128 : threshold
                if (!(b >= 0 && b <= 255)) return false;
                p[0] = static_cast<std::uint8_t>(b);
                break;
            }
            default: return false;
        }
    }
    len = g->size;
    return true;
}

const char* const kKeys2[] = { "overload_breaker", "overload_threshold", "leakage_breaker", "leakage_threshold",
                               "high_temperature_breaker", "high_temperature_threshold" };
const char* const kKeys3[] = { "over_current_breaker", "over_current_threshold", "over_voltage_breaker", "over_voltage_threshold",
                               "under_voltage_breaker", "under_voltage_threshold", "insufficient_balance_breaker",
                               "insufficient_balance_threshold" };
const char* const kKeysBlocks[] = { "over_current_breaker", "over_current_threshold", "over_voltage_breaker",
                                    "over_voltage_threshold", "under_voltage_breaker", "under_voltage_threshold" };
const char* const kKeysV25[] = { "over_current_alarm", "over_current_threshold", "over_voltage_alarm", "over_voltage_threshold",
                                 "under_voltage_alarm", "under_voltage_threshold", "reverse_energy_alarm", "data_report_duration", "device_locating" };
const char* const kKeysSpm02[] = { "over_current_alarm", "over_current_threshold", "unbalanced_load_alarm", "unbalanced_load_threshold",
                                   "over_voltage_alarm", "over_voltage_threshold", "under_voltage_alarm", "under_voltage_threshold",
                                   "phase_loss_alarm", "reverse_energy_alarm", "device_locating" };
const char* const kKeysDuration[] = { "data_report_duration" };
const char* const kKeysRcbo[] = {
    "over_voltage_threshold", "over_voltage_trip", "over_voltage_alarm", "under_voltage_threshold", "under_voltage_trip", "under_voltage_alarm",
    "over_current_threshold", "over_current_trip", "over_current_alarm", "over_temperature_threshold", "over_temperature_trip", "over_temperature_alarm",
    "over_leakage_current_threshold", "over_leakage_current_trip", "over_leakage_current_alarm" };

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

// Nous alarm sets: the records as z2m's parseThresholds publishes them, then the one post-processing step of the table (the baud rate and the data format
// are published as words of their enum expose).
bool tuya_dp_expand_alarm_set(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 4) return false;
    const TuyaAlarmTable* tbl = alarm_table(e);
    if (!tbl || !tbl->defs || tbl->count == 0) return false;
    const auto find = [tbl](std::uint8_t id) -> const TuyaAlarmDef* {
        for (std::uint8_t j = 0; j < tbl->count; ++j)
            if (tbl->defs[j].id == id) return &tbl->defs[j];
        return nullptr;
    };
    for (std::size_t i = 0; i + 4 <= raw.bytes.size(); i += 4) {   // a data format z2m's lookup lacks throws: the datapoint publishes nothing
        const TuyaAlarmDef* d = find(raw.bytes[i]);
        const unsigned v = (static_cast<unsigned>(raw.bytes[i + 2]) << 8) | raw.bytes[i + 3];
        if (d && d->value_key && d->xform == TuyaAlarmXform::DataFormat && v != 0 && (v < 81 || v > 84)) return false;
    }
    bool emitted = false;
    for (std::size_t i = 0; i + 4 <= raw.bytes.size(); i += 4) {
        const std::uint8_t* r = raw.bytes.data() + i;
        const TuyaAlarmDef* d = find(r[0]);
        if (!d) continue;
        if (d->enabled_key && r[1] <= 1) {
            Value flag{}; flag.type = ValueType::Bool; flag.b = r[1] == 1;
            out.put(d->enabled_key, flag);
        }
        emitted = true;
        if (!d->value_key) continue;
        const unsigned v = (static_cast<unsigned>(r[2]) << 8) | r[3];
        Value x{};
        x.type = ValueType::Int; x.i = v;
        switch (d->xform) {
            case TuyaAlarmXform::Div10: if (v) { x.type = ValueType::Float; x.f = static_cast<float>(v) / 10.0f; } break;
            case TuyaAlarmXform::Div2:  if (v) { x.type = ValueType::Float; x.f = static_cast<float>(v) / 2.0f; } break;
            case TuyaAlarmXform::BaudExp:
                if (v >= 1 && v <= 5) { x.type = ValueType::StringRef; x.str = kBaudWords[v - 1]; }
                else if (v > 5 && v <= 20) x.i = static_cast<std::int64_t>(1200) << v;
                else if (v > 20) continue;
                break;
            case TuyaAlarmXform::DataFormat: if (v) { x.type = ValueType::StringRef; x.str = kFormatWords[v - 81]; } break;
            default: break;
        }
        out.put(d->value_key, x);
        if (d->xform == TuyaAlarmXform::Div2)
            if (DeviceRuntimeState* st = ctx.device_state()) st->scratch[kAlarmIntervalSlot] = 1;
    }
    return emitted;
}

// The report of a settings block: spm01v25Thresholds / spm02Thresholds `from` (a flag is ON only for the byte 1, `{0: OFF, 1: ON}[b] ?? "OFF"`).
bool tuya_dp_expand_meter_block(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_records(e, raw, out, true);
}

// legacy fromZigbee.hoch_din (lib/legacy.ts:2793-2830) for DP109 / 110 / 111 / 112; a payload shorter than the record publishes nothing.
bool tuya_dp_expand_rcbo(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const RGroup* g = rcbo_group(e.dp_id);
    if (!g || raw.type != ValueType::BytesRef || raw.bytes.size() < g->size) return false;
    const std::uint8_t* b = raw.bytes.data();
    for (std::uint8_t i = 0; i < g->n; ++i) {
        const RField& f = g->f[i];
        const std::uint8_t* p = b + f.off;
        Value v{};
        switch (f.kind) {
            case RK::Flag: v.type = ValueType::Bool; v.b = p[0] != 0; break;
            case RK::U8:   v.type = ValueType::Int;  v.i = p[0]; break;
            case RK::Temp: v.type = ValueType::Int;  v.i = p[0] > 127 ? -(p[0] - 128) : p[0]; break;
            case RK::Word: v.type = ValueType::StringRef; v.str = p[0] ? "test" : "clear"; break;
            case RK::U16:
            case RK::U24: {
                const std::int64_t n = f.kind == RK::U16 ? (static_cast<std::int64_t>(p[0]) << 8) | p[1]
                                                         : (static_cast<std::int64_t>(p[0]) << 16) | (static_cast<std::int64_t>(p[1]) << 8) | p[2];
                if (f.scale > 1) { v.type = ValueType::Float; v.f = static_cast<float>(n) / static_cast<float>(f.scale); }
                else             { v.type = ValueType::Int;   v.i = n; }
                break;
            }
        }
        out.put(f.key, v);
    }
    return true;
}

// ── thermostat day schedules (raw_write.hpp, z2m lib/tuya.ts:2328-2387) ──
namespace {

// JavaScript's Number.parseInt(text, 10): leading white space, an optional sign, then the digits it can read (it stops at the first other character).
// False when it reads none (NaN).
bool js_parse_int(std::string_view t, double& out) {
    std::size_t i = 0;
    while (i < t.size() && std::strchr(" \t\n\v\f\r", t[i])) ++i;
    bool neg = false;
    if (i < t.size() && (t[i] == '+' || t[i] == '-')) neg = t[i++] == '-';
    if (i >= t.size() || t[i] < '0' || t[i] > '9') return false;
    double v = 0;
    for (; i < t.size() && t[i] >= '0' && t[i] <= '9'; ++i) v = v * 10 + (t[i] - '0');
    out = neg ? -v : v;
    return true;
}

// JavaScript's Number.parseFloat: leading white space, an optional sign, the longest decimal literal (digits, ".", digits, an exponent) at the front.
// "20.0°C" is 20, "hot" is NaN (false). "Infinity" is not read (it would be refused by every range anyway).
bool js_parse_float(std::string_view t, double& out) {
    std::size_t i = 0;
    while (i < t.size() && std::strchr(" \t\n\v\f\r", t[i])) ++i;
    const std::size_t start = i;
    if (i < t.size() && (t[i] == '+' || t[i] == '-')) ++i;
    const std::size_t digits_at = i;
    while (i < t.size() && t[i] >= '0' && t[i] <= '9') ++i;
    std::size_t int_digits = i - digits_at, frac_digits = 0;
    if (i < t.size() && t[i] == '.') {
        std::size_t j = i + 1;
        while (j < t.size() && t[j] >= '0' && t[j] <= '9') ++j;
        frac_digits = j - (i + 1);
        if (int_digits || frac_digits) i = j;   // "5." and ".5" are numbers, "." alone is not
    }
    if (!int_digits && !frac_digits) return false;
    if (i < t.size() && (t[i] == 'e' || t[i] == 'E')) {
        std::size_t j = i + 1;
        if (j < t.size() && (t[j] == '+' || t[j] == '-')) ++j;
        const std::size_t exp_at = j;
        while (j < t.size() && t[j] >= '0' && t[j] <= '9') ++j;
        if (j > exp_at) i = j;
    }
    char buf[48];
    if (i - start >= sizeof buf) return false;
    std::memcpy(buf, t.data() + start, i - start);
    buf[i - start] = '\0';
    out = std::strtod(buf, nullptr);
    return true;
}

// The value of `name` in the message being written, without taking it (it is no part of this frame, it only says how to read it).
bool peek(const RuntimeContext& ctx, const char* name, Value& v) {
    for (std::uint8_t i = 0; ctx.tz_message && i < ctx.tz_message_count && i < 32; ++i)
        if (ctx.tz_message[i].key && std::strcmp(ctx.tz_message[i].key, name) == 0) { v = ctx.tz_message[i].value; return true; }
    return false;
}

// HHST001's unit: 0 Celsius, 1 Fahrenheit, -1 unknown. Write: the message, else the kept state (`meta.message.temperature_scale ?? meta.state.temperature_scale`).
int schedule_unit_for_write(RuntimeContext& ctx) {
    Value v{};
    char buf[48];
    if (!peek(ctx, "temperature_scale", v) && !kept(ctx, "temperature_scale", v, buf)) return -1;
    if (v.type != ValueType::StringRef || !v.str) return -1;
    if (std::strcmp(v.str, "celsius") == 0) return 0;
    if (std::strcmp(v.str, "fahrenheit") == 0) return 1;
    return -1;
}

// z2m thermostatScheduleDayMultiDPWithTransitionCount(n, {scale, min, max}).to without the day byte: the text split at " " into exactly n transitions, each at "/"
// into exactly two parts, the time at ":" (parseInt hour and minute, parseFloat temperature), hour 0..24, minute 0..60, floor(t * scale) from lo * scale to hi * scale;
// 4 bytes per transition [h, m, floor >> 8, floor & 255] at `r`. False for what z2m refuses and for a number that is none (z2m lets NaN through as zero bytes).
bool day_transitions(std::string_view text, int n, double scale, double lo, double hi, std::uint8_t* r) {
    std::size_t at = 0;
    int count = 0;
    while (true) {
        const std::size_t sp = text.find(' ', at);
        const std::string_view part = text.substr(at, sp == std::string_view::npos ? std::string_view::npos : sp - at);
        if (count >= n) return false;                   // more than n transitions
        const std::size_t slash = part.find('/');
        if (slash == std::string_view::npos || part.find('/', slash + 1) != std::string_view::npos) return false;   // not exactly two parts
        const std::string_view time = part.substr(0, slash);
        const std::size_t colon = time.find(':');
        if (colon == std::string_view::npos) return false;      // no minute: parseInt(undefined) is NaN
        const std::size_t colon2 = time.find(':', colon + 1);
        double hour = 0, minute = 0, temp = 0;
        if (!js_parse_int(time.substr(0, colon), hour) ||
            !js_parse_int(time.substr(colon + 1, colon2 == std::string_view::npos ? std::string_view::npos : colon2 - colon - 1), minute) ||
            !js_parse_float(part.substr(slash + 1), temp))
            return false;
        const double fl = std::floor(temp * scale);
        if (hour < 0 || hour > 24 || minute < 0 || minute > 60 || fl < lo * scale || fl > hi * scale) return false;
        const unsigned t = static_cast<unsigned>(fl);
        std::uint8_t* q = r + 4 * count;
        q[0] = static_cast<std::uint8_t>(hour);
        q[1] = static_cast<std::uint8_t>(minute);
        q[2] = static_cast<std::uint8_t>((t & 0xFF00u) >> 8);
        q[3] = static_cast<std::uint8_t>(t & 0xFFu);
        ++count;
        if (sp == std::string_view::npos) break;
        at = sp + 1;
    }
    return count == n;                                  // fewer than n transitions
}

bool encode_schedule_day(const TuyaDpMapEntry& e, std::string_view, const Value& in, RuntimeContext& ctx,
                         std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    const auto* cfg = static_cast<const TuyaScheduleDayCfg*>(e.expand_cfg);
    const int n = e.divisor;
    if (!cfg || n < 1 || n > 8 || cap < 1u + 4u * static_cast<unsigned>(n)) return false;
    if (in.type != ValueType::StringRef || !in.str) return false;
    double scale = 10, lo = cfg->min_t, hi = cfg->max_t;
    if (cfg->by_unit) {
        const int unit = schedule_unit_for_write(ctx);
        if (unit < 0) return false;                     // "Select a temperature unit and wait for its report before editing a schedule"
        if (unit == 1) { scale = 1; lo = 32; hi = 104; }
    }
    if (!day_transitions(in.str, n, scale, lo, hi, payload + 1)) return false;
    payload[0] = cfg->day;
    len = static_cast<std::uint16_t>(1 + 4 * n);
    return true;
}

// One "HH:MM/T" transition of ZWT198 / X5H (z2m `split("/")`, `split(":", 2)`, parseInt, parseFloat): the bytes [h, m, t hi, t lo] with t = Math.round(t * 10).
// `max_t` is the highest temperature (`exclusive`: t < max_t, as ZWT198; else t <= max_t, as X5H). False for anything z2m refuses and for a number that is none.
bool parse_hm_t(std::string_view part, double max_t, bool exclusive, std::uint8_t* r) {
    const std::size_t slash = part.find('/');
    if (slash == std::string_view::npos || part.find('/', slash + 1) != std::string_view::npos) return false;
    const std::string_view time = part.substr(0, slash);
    const std::size_t colon = time.find(':');
    if (colon == std::string_view::npos) return false;
    const std::size_t colon2 = time.find(':', colon + 1);
    double hour = 0, minute = 0, temp = 0;
    if (!js_parse_int(time.substr(0, colon), hour) ||
        !js_parse_int(time.substr(colon + 1, colon2 == std::string_view::npos ? std::string_view::npos : colon2 - colon - 1), minute) ||
        !js_parse_float(part.substr(slash + 1), temp))
        return false;
    if (hour < 0 || hour >= 24 || minute < 0 || minute >= 60 || temp < 5 || (exclusive ? temp >= max_t : temp > max_t)) return false;
    const unsigned t = static_cast<unsigned>(std::floor(temp * 10 + 0.5));       // Math.round
    r[0] = static_cast<std::uint8_t>(hour);
    r[1] = static_cast<std::uint8_t>(minute);
    r[2] = static_cast<std::uint8_t>((t >> 8) & 0xFFu);
    r[3] = static_cast<std::uint8_t>(t & 0xFFu);
    return true;
}

// `text` split at runs of white space (`trim().split(/\s+/)`) into exactly `n` transitions, written at `payload + 4 * first`. `exclusive` as above.
bool parse_transitions_ws(std::string_view text, int n, double max_t, bool exclusive, std::uint8_t* payload, int first) {
    int count = 0;
    std::size_t i = 0;
    while (true) {
        while (i < text.size() && std::strchr(" \t\n\v\f\r", text[i])) ++i;
        if (i >= text.size()) break;
        const std::size_t start = i;
        while (i < text.size() && !std::strchr(" \t\n\v\f\r", text[i])) ++i;
        if (count >= n || !parse_hm_t(text.substr(start, i - start), max_t, exclusive, payload + 4 * (first + count))) return false;
        ++count;
    }
    return count == n;
}

bool encode_schedule_zwt198(const TuyaDpMapEntry& e, std::string_view key, const Value& in, RuntimeContext& ctx,
                            std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 32 || in.type != ValueType::StringRef || !in.str) return false;
    const bool holiday = e.divisor == 1;
    if (key != (holiday ? "schedule_holiday" : "schedule_weekday")) return false;
    char buf[160];
    const char* partner = holiday ? "schedule_weekday" : "schedule_holiday";
    Value other{};
    if (const Value* m = tz_take(ctx, partner)) other = *m;                     // the same message: both halves, one frame
    else if (ctx.state_text && ctx.state_text(ctx.device_index, partner, buf, sizeof buf)) { buf[sizeof buf - 1] = '\0'; other.type = ValueType::StringRef; other.str = buf; }
    else return false;
    if (other.type != ValueType::StringRef || !other.str) return false;
    const std::string_view weekday = holiday ? std::string_view(other.str) : std::string_view(in.str);
    const std::string_view hol = holiday ? std::string_view(in.str) : std::string_view(other.str);
    if (!parse_transitions_ws(weekday, 6, 35, true, payload, 0) || !parse_transitions_ws(hol, 2, 35, true, payload, 6)) return false;
    len = 32;
    return true;
}

bool encode_schedule_x5h(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                         std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 32 || in.type != ValueType::StringRef || !in.str) return false;
    // z2m splits at " " and reads periods[0..7]: fewer than eight throw; a ninth would be dropped silently, here it is refused.
    const std::string_view text(in.str);
    int count = 0;
    std::size_t at = 0;
    while (true) {
        const std::size_t sp = text.find(' ', at);
        if (count >= 8 || !parse_hm_t(text.substr(at, sp == std::string_view::npos ? std::string_view::npos : sp - at), 60, false, payload + 4 * count)) return false;
        ++count;
        if (sp == std::string_view::npos) break;
        at = sp + 1;
    }
    if (count != 8) return false;
    len = 32;
    return true;
}

const char* const kScheduleDays[7] = {"monday", "tuesday", "wednesday", "thursday", "friday", "saturday", "sunday"};
// scheduleAllDays(access, example): `Schedule for ${day}, example: "${example}"`, the example of n times "HH:MM/C" (z2m's text where its definitions have no
// better one).
#define T23_DESC(n_, ex_)                                                                                                              \
    { "Schedule for monday, example: \"" ex_ "\"", "Schedule for tuesday, example: \"" ex_ "\"", "Schedule for wednesday, example: \"" ex_ "\"", \
      "Schedule for thursday, example: \"" ex_ "\"", "Schedule for friday, example: \"" ex_ "\"", "Schedule for saturday, example: \"" ex_ "\"", \
      "Schedule for sunday, example: \"" ex_ "\"" }
const char* const kScheduleDesc4[7] = T23_DESC(4, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C");
const char* const kScheduleDesc6[7] = T23_DESC(6, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C");
const char* const kScheduleDesc8[7] = T23_DESC(8, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C");
#undef T23_DESC

// A schedule row always has a key of its own and is found by it, so this writer routes no key to a row that does not name it.
const char* const kKeysSchedule[] = { "schedule_monday", "schedule_tuesday", "schedule_wednesday", "schedule_thursday",
                                      "schedule_friday", "schedule_saturday", "schedule_sunday" };
bool schedule_row_has_key(const TuyaDpMapEntry& row, std::string_view key) { return row.out_key && key == row.out_key; }
const char* const kKeysZwt198[] = { "schedule_weekday", "schedule_holiday" };
const char* const kKeysX5h[]    = { "schedule" };

}  // namespace

bool tuya_dp_expand_schedule_day(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* cfg = static_cast<const TuyaScheduleDayCfg*>(e.expand_cfg);
    const int n = e.divisor;
    if (!cfg || n < 1 || n > 8 || raw.type != ValueType::BytesRef || raw.bytes.size() < 1u + 4u * static_cast<unsigned>(n)) return false;
    unsigned scale = 10;
    if (cfg->by_unit) {
        // z2m: DP46 of the same report, else the kept `temperature_scale`; anything but "fahrenheit" reads Celsius.
        // ponytail: DP46 must PRECEDE this datapoint in the same frame (the row sees only what the frame has published so far) or be known from an earlier
        // report (the kept state); z2m looks at the whole frame, so a frame that carries the schedule before DP46 is read with the kept unit (Celsius when
        // none). Upgrade: a second pass over the records in fz_tuya_datapoints. z2m's `{optimistic: false}` on these rows (tuya.ts:25107-25113) is not ported:
        // the hub's mirror of a written text is not switched off.
        const Value* u = out.find("temperature_scale");
        char buf[48];
        Value kv{};
        if (!u && kept(ctx, "temperature_scale", kv, buf)) u = &kv;
        if (u && u->type == ValueType::StringRef && u->str && std::strcmp(u->str, "fahrenheit") == 0) scale = 1;
    }
    char tmp[8 * 16 + 8];
    std::size_t off = 0;
    for (int i = 0; i < n; ++i) {
        const std::uint8_t* b = raw.bytes.data() + 1 + 4 * i;
        const unsigned t = (static_cast<unsigned>(b[2]) << 8) + b[3];
        const int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%02u:%02u/%u.%u", i ? " " : "", b[0], b[1], t / scale, scale == 10 ? t % 10 : 0u);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
    }
    const char* s = ctx.alloc_str(tmp, off);
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    out.put(e.out_key, v);
    return true;
}

// ZWT198_schedule `from`: eight transitions, `${HH}:${MM}/${(v2 * 256 + v3) / 10 .toFixed(1)}°C`; this row's half only.
bool tuya_dp_expand_schedule_zwt198(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 32) return false;
    const bool holiday = e.divisor == 1;
    const int first = holiday ? 6 : 0, n = holiday ? 2 : 6;
    char tmp[6 * 20];
    std::size_t off = 0;
    for (int i = 0; i < n; ++i) {
        const std::uint8_t* b = raw.bytes.data() + 4 * (first + i);
        const unsigned t = static_cast<unsigned>(b[2]) * 256u + b[3];
        const int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%02u:%02u/%u.%u\xC2\xB0" "C", i ? " " : "", b[0], b[1], t / 10, t % 10);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
    }
    const char* s = ctx.alloc_str(tmp, off);
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    out.put(e.out_key, v);
    return true;
}

// x5h_thermostat `from`: `${HH}:${MM}/${parseFloat((raw / 10).toFixed(1))}`, a JavaScript number (15, 20.5), joined by " ".
bool tuya_dp_expand_schedule_x5h(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 32) return false;
    char tmp[8 * 16];
    std::size_t off = 0;
    for (int i = 0; i < 8; ++i) {
        const std::uint8_t* b = raw.bytes.data() + 4 * i;
        const unsigned t = static_cast<unsigned>(b[2]) * 256u + b[3];
        int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%02u:%02u/%u", i ? " " : "", b[0], b[1], t / 10);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
        if (t % 10) {
            w = std::snprintf(tmp + off, sizeof tmp - off, ".%u", t % 10);
            if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
            off += static_cast<std::size_t>(w);
        }
    }
    const char* s = ctx.alloc_str(tmp, off);
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    out.put(e.out_key, v);
    return true;
}

// ── the other thermostat schedule formats (Task 24, raw_write.hpp) ──
namespace {

// JavaScript String.split(sep) on one character, one part at a time ("a b".split(" ") = ["a", "b"], "".split(" ") = [""], "a ".split(" ") = ["a", ""]).
struct Split {
    std::string_view rest;
    bool done = false;
    bool next(char sep, std::string_view& part) {
        if (done) return false;
        const std::size_t at = rest.find(sep);
        if (at == std::string_view::npos) { part = rest; done = true; }
        else { part = rest.substr(0, at); rest.remove_prefix(at + 1); }
        return true;
    }
};

// A time "H:M" as z2m reads it (`hm = time.split(":")`, parseInt(hm[0]), parseInt(hm[1])): false when the minute is missing or a part is no number.
bool parse_hm(std::string_view time, double& h, double& m) {
    const std::size_t c = time.find(':');
    if (c == std::string_view::npos) return false;
    const std::string_view rest = time.substr(c + 1);
    return js_parse_int(time.substr(0, c), h) && js_parse_int(rest.substr(0, rest.find(':')), m);
}

long floor_div(long a, long b) {
    long q = a / b;
    if (a % b != 0 && ((a < 0) != (b < 0))) --q;
    return q;
}

// What a JavaScript number prints as when it is k / 10: "20", "20.5", "-0.5".
int put_tenths(char* buf, std::size_t cap, long k) {
    const unsigned long a = static_cast<unsigned long>(k < 0 ? -k : k);
    const char* sign = k < 0 ? "-" : "";
    if (a % 10) return std::snprintf(buf, cap, "%s%lu.%lu", sign, a / 10, a % 10);
    return std::snprintf(buf, cap, "%s%lu", sign, a / 10);
}

// The text as a published value (the per-dispatch arena); false when the arena is full.
bool put_text(const TuyaDpMapEntry& e, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* s, std::size_t n) {
    const char* p = ctx.alloc_str(s, n);
    if (!p) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = p;
    out.put(e.out_key, v);
    return true;
}

bool is_ws(char c) { return std::strchr(" \t\n\v\f\r", c) != nullptr && c != '\0'; }
std::string_view trim(std::string_view s) {
    while (!s.empty() && is_ws(s.front())) s.remove_prefix(1);
    while (!s.empty() && is_ws(s.back())) s.remove_suffix(1);
    return s;
}

// Digits only, between min_w and max_w of them.
bool parse_digits(std::string_view s, unsigned& out, std::size_t min_w, std::size_t max_w) {
    if (s.size() < min_w || s.size() > max_w || s.empty()) return false;
    unsigned v = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
        v = v * 10 + static_cast<unsigned>(c - '0');
    }
    out = v;
    return true;
}

// Days since 1970-01-01 of a civil date and back (proleptic Gregorian, no time zone: the hub has no zone to apply).
long days_from_civil(long y, unsigned m, unsigned d) {
    y -= m <= 2;
    const long era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<long>(doe) - 719468;
}
void civil_from_days(long z, long& y, unsigned& m, unsigned& d) {
    z += 719468;
    const long era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    y = static_cast<long>(yoe) + era * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    d = doy - (153 * mp + 2) / 5 + 1;
    m = mp < 10 ? mp + 3 : mp - 9;
    y += m <= 2;
}
unsigned days_in_month(long y, unsigned m) {
    static const unsigned kDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    return m == 2 && leap ? 29 : kDays[m - 1];
}

// A date and time as the holiday texts write them. `fixed`: PO-BOCO's regex widths (4 / 2 / 2 / 2 / 2 digits); else any number of digits (Number()).
struct Stamp { unsigned y, mo, d, h, mi; };
bool parse_stamp(std::string_view s, bool fixed, Stamp& st) {
    s = trim(s);
    std::size_t sp = std::string_view::npos;
    for (std::size_t i = 0; i < s.size(); ++i)
        if (is_ws(s[i])) { sp = i; break; }
    if (sp == std::string_view::npos) return false;
    const std::string_view date = s.substr(0, sp), time = trim(s.substr(sp + 1));
    Split ds{date};
    std::string_view p[3];
    for (int i = 0; i < 3; ++i) if (!ds.next('/', p[i])) return false;
    std::string_view extra;
    if (ds.next('/', extra)) return false;
    Split ts{time};
    std::string_view q[2];
    for (int i = 0; i < 2; ++i) if (!ts.next(':', q[i])) return false;
    if (ts.next(':', extra)) return false;
    if (!parse_digits(p[0], st.y, fixed ? 4 : 1, fixed ? 4 : 9) || !parse_digits(p[1], st.mo, fixed ? 2 : 1, fixed ? 2 : 9) ||
        !parse_digits(p[2], st.d, fixed ? 2 : 1, fixed ? 2 : 9) || !parse_digits(q[0], st.h, fixed ? 2 : 1, fixed ? 2 : 9) ||
        !parse_digits(q[1], st.mi, fixed ? 2 : 1, fixed ? 2 : 9))
        return false;
    return st.mo >= 1 && st.mo <= 12 && st.d >= 1 && st.d <= days_in_month(st.y, st.mo) && st.h <= 23 && st.mi <= 59;
}

// ── TRV602Z ──────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
bool encode_schedule_trv602z(const TuyaDpMapEntry& e, std::string_view, const Value& in, RuntimeContext&,
                             std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    const int day = e.divisor;
    if (day < 1 || day > 7 || cap < 25 || in.type != ValueType::StringRef || !in.str) return false;
    Split transitions{in.str};
    std::string_view tr;
    int count = 0;
    while (transitions.next(' ', tr)) {
        if (count >= 6) return false;                       // "there should be 6 transitions"
        Split parts{tr};
        std::string_view time, temp, preset, more;
        if (!parts.next('/', time) || !parts.next('/', temp) || !parts.next('/', preset) || parts.next('/', more)) return false;   // exactly 3 parts
        double hour = 0, minute = 0, t = 0, p = 0;
        if (!parse_hm(time, hour, minute) || !js_parse_float(temp, t) || !js_parse_int(preset, p)) return false;
        const double tenths = std::floor(t * 10);
        // z2m: hour 0..24, minute 0..60, temperature 50..300 tenths, preset 2 or 3. Stricter: the temperature is ONE byte, 255 tenths at most (z2m sends 260 as 4).
        if (hour < 0 || hour > 24 || minute < 0 || minute > 60 || tenths < 50 || tenths > 255 || (p != 2 && p != 3)) return false;
        const unsigned m = static_cast<unsigned>(hour) * 60 + static_cast<unsigned>(minute);
        std::uint8_t* q = payload + 1 + 4 * count;
        q[0] = static_cast<std::uint8_t>(((m & 3840u) >> 8) + 192u);
        q[1] = static_cast<std::uint8_t>(m & 255u);
        q[2] = static_cast<std::uint8_t>(static_cast<unsigned>(p) * 16u);
        q[3] = static_cast<std::uint8_t>(tenths);
        ++count;
    }
    if (count != 6) return false;
    payload[0] = static_cast<std::uint8_t>(day);
    len = 25;
    return true;
}

// ── TRV603-WZ ────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
// One segment as lib/tuya.ts:2486 reads it: /^(\d{2}):(\d{2})\/(\d{1,2}(?:\.5|\.0)?)$/. thermC2 = 2 x the temperature (a whole number of half degrees).
bool trv603_segment(std::string_view t, unsigned& hour, unsigned& minute, unsigned& therm_c2) {
    if (t.size() < 7 || t[2] != ':' || t[5] != '/') return false;
    if (!parse_digits(t.substr(0, 2), hour, 2, 2) || !parse_digits(t.substr(3, 2), minute, 2, 2)) return false;
    std::string_view v = t.substr(6);
    unsigned whole = 0;
    std::size_t digits = 0;
    while (digits < v.size() && v[digits] >= '0' && v[digits] <= '9') ++digits;
    if (digits < 1 || digits > 2 || !parse_digits(v.substr(0, digits), whole, 1, 2)) return false;
    v.remove_prefix(digits);
    unsigned half = 0;
    if (!v.empty()) {
        if (v == ".5") half = 1;
        else if (v != ".0") return false;
    }
    therm_c2 = whole * 2 + half;
    return true;
}

bool encode_schedule_trv603wz(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                              std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 18 || in.type != ValueType::StringRef || !in.str) return false;
    const std::string_view text(in.str);
    int count = 0;
    std::size_t i = 0;
    while (true) {
        while (i < text.size() && is_ws(text[i])) ++i;
        if (i >= text.size()) break;
        const std::size_t start = i;
        while (i < text.size() && !is_ws(text[i])) ++i;
        unsigned hour = 0, minute = 0, c2 = 0;
        if (count >= 8 || !trv603_segment(text.substr(start, i - start), hour, minute, c2)) return false;
        // z2m: hour 0..23, minute 0..59. Stricter: a minute on the 10-minute grid (z2m's minute / 10 is cut by the byte), 5..35 degrees (the model's setpoint range).
        if (hour > 23 || minute > 59 || minute % 10 != 0 || c2 < 10 || c2 > 70) return false;
        payload[2 + 2 * count] = static_cast<std::uint8_t>(hour * 10 + minute / 10);
        payload[3 + 2 * count] = static_cast<std::uint8_t>(c2);
        ++count;
    }
    if (count != 8) return false;                       // stricter: the device takes 8 segments (z2m sends however many the text has)
    payload[0] = 7;
    payload[1] = 16;
    len = 18;
    return true;
}

// ── holiday_time of the TRV603-WZ: two big-endian unix times ─────────────────────────────────────────────────────────────────────────────────
bool encode_holiday_unix_ts(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                            std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 8 || in.type != ValueType::StringRef || !in.str) return false;
    Split halves{in.str};
    std::string_view a, b, more;
    if (!halves.next('|', a) || !halves.next('|', b) || halves.next('|', more)) return false;
    Stamp st[2];
    if (!parse_stamp(a, false, st[0]) || !parse_stamp(b, false, st[1])) return false;
    for (int i = 0; i < 2; ++i) {
        const long long unix = static_cast<long long>(days_from_civil(st[i].y, st[i].mo, st[i].d)) * 86400 + st[i].h * 3600 + st[i].mi * 60;
        if (unix < 0 || unix > 0xFFFFFFFFLL) return false;
        for (int k = 0; k < 4; ++k) payload[4 * i + k] = static_cast<std::uint8_t>((unix >> (24 - 8 * k)) & 0xFF);
    }
    len = 8;
    return true;
}

// ── holiday_time of the AR331Pro: [0][start LE32][end LE32] (the unix times are little-endian here, big-endian on the TRV603-WZ) ─────────────────────────────
bool encode_holiday_ar331pro(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                             std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 9 || in.type != ValueType::StringRef || !in.str) return false;
    Split halves{in.str};
    std::string_view a, b, more;
    if (!halves.next('|', a) || !halves.next('|', b) || halves.next('|', more)) return false;
    Stamp st[2];
    if (!parse_stamp(a, false, st[0]) || !parse_stamp(b, false, st[1])) return false;
    payload[0] = 0;
    for (int i = 0; i < 2; ++i) {
        if (st[i].y < 1970 || st[i].y > 2106) return false;      // the 32-bit time z2m wraps (and the year bound keeps days_from_civil in a 32-bit long)
        const long long unix = static_cast<long long>(days_from_civil(static_cast<long>(st[i].y), st[i].mo, st[i].d)) * 86400 + st[i].h * 3600 + st[i].mi * 60;
        if (unix < 0 || unix > 0xFFFFFFFFLL) return false;
        for (int k = 0; k < 4; ++k) payload[1 + 4 * i + k] = static_cast<std::uint8_t>((unix >> (8 * k)) & 0xFF);
    }
    len = 9;
    return true;
}

// ── TV02: the `schedule` composite and the holiday string ────────────────────────────────────────────────────────────────────────────────────
const char* const kWeekDays[7] = {"monday", "tuesday", "wednesday", "thursday", "friday", "saturday", "sunday"};

bool encode_schedule_tv02(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext& ctx,
                          std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 31 || in.type != ValueType::StringRef || !in.str) return false;
    JsonSpan obj{}, wd{}, sc{};
    if (!json_parse(in.str, kTextMax + 1, obj) || obj.kind() != '{' || !json_member(obj, "week_day", wd) || !json_member(obj, "schedule", sc)) return false;
    char day[16], text[200];
    if (!json_string(wd, day, sizeof day) || !json_string(sc, text, sizeof text)) return false;     // utils.assertString
    int di = -1;
    for (int i = 0; i < 7; ++i) if (std::strcmp(day, kWeekDays[i]) == 0) di = i;
    if (di < 0) return false;                                                                       // Invalid "week_day" property value
    const unsigned bit = 1u << di;                                                                  // monday 1, tuesday 2, wednesday 4 ... sunday 64
    // meta.state.working_day: unset is "separate"; a word z2m does not know throws.
    unsigned first = bit;
    {
        Value v{};
        char buf[48];
        const char* wk = "separate";
        if (kept(ctx, "working_day", v, buf)) wk = v.str;
        if (std::strcmp(wk, "mon_sun") == 0) first = 127;
        else if (std::strcmp(wk, "mon_fri+sat+sun") == 0) first = di < 5 ? 31 : bit;
        else if (std::strcmp(wk, "separate") != 0) return false;
    }
    Split periods{text};
    std::string_view period;
    int count = 0;
    double prev_hour = -1;
    while (periods.next(' ', period)) {
        if (count >= 10) return false;                  // "There cannot be more than 10 periods"
        Split tt{period};
        std::string_view time, temp;
        if (!tt.next('/', time) || !tt.next('/', temp)) return false;
        double h = 0, m = 0, t = 0;
        if (!parse_hm(time, h, m) || !js_parse_float(temp, t)) return false;
        // z2m: h 0..24, m 0..59 on the ten-minute grid, 5 <= t <= 30 in steps of 0.5. Stricter: nothing past 24:00 (z2m sends segment 145 for 24:10).
        if (h < 0 || h > 24 || m < 0 || m >= 60 || std::fmod(m, 10) != 0 || t < 5 || t > 30 || std::fmod(t, 0.5) != 0 || (h == 24 && m > 0)) return false;
        if (prev_hour > h) return false;                // "The hour of the next segment can't be less than the previous one"
        prev_hour = h;
        const unsigned segment = static_cast<unsigned>((h * 60 + m) / 10);
        const unsigned t10 = static_cast<unsigned>(t * 10);
        std::uint8_t* q = payload + 1 + 3 * count;
        q[0] = static_cast<std::uint8_t>(segment);
        q[1] = static_cast<std::uint8_t>(t10 >> 8);
        q[2] = static_cast<std::uint8_t>(t10 & 255);
        ++count;
    }
    if (count < 2) return false;                        // "There cannot be less than 2 periods"
    for (int i = count; i < 10; ++i) {                  // "technical" periods: 24:00, 18 degrees
        std::uint8_t* q = payload + 1 + 3 * i;
        q[0] = 144; q[1] = 0; q[2] = 180;
    }
    payload[0] = static_cast<std::uint8_t>(first);
    len = 31;
    return true;
}

// z2m thermostatHolidayStartStop.to: every digit of the text, in order, as the string. Stricter: exactly 24 digits, a date and time that exist (z2m sends what it finds).
bool encode_holiday_tv02(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                         std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 24 || in.type != ValueType::StringRef || !in.str) return false;
    char digits[25];
    std::size_t n = 0;
    for (const char* c = in.str; *c; ++c) {
        if (*c < '0' || *c > '9') continue;
        if (n >= 24) return false;
        digits[n++] = *c;
    }
    if (n != 24) return false;
    for (int i = 0; i < 2; ++i) {
        const char* p = digits + 12 * i;
        auto two = [&](int at) { return (p[at] - '0') * 10 + (p[at + 1] - '0'); };
        const int year = two(0) * 100 + two(2), mo = two(4), d = two(6), h = two(8), mi = two(10);
        if (mo < 1 || mo > 12 || d < 1 || d > static_cast<int>(days_in_month(year, static_cast<unsigned>(mo))) || h > 23 || mi > 59) return false;
    }
    std::memcpy(payload, digits, 24);
    len = 24;
    return true;
}

// ── legacy TS0601_thermostat: workdays_schedule / holidays_schedule ──────────────────────────────────────────────────────────────────────────
bool encode_schedule_legacy(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                            std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 18 || in.type != ValueType::StringRef || !in.str) return false;
    Split items{in.str};
    std::string_view item;
    int count = 0;
    while (items.next(' ', item)) {
        if (count >= 6) return false;                   // stricter: z2m reads the first six and drops the rest
        Split ht{item};
        std::string_view time, temp;
        if (!ht.next('/', time) || !ht.next('/', temp)) return false;
        double hour = 0, minute = 0, t = 0;
        if (!parse_hm(time, hour, minute) || !js_parse_int(temp, t)) return false;
        if (hour < 0 || hour >= 24 || minute < 0 || minute >= 60 || t < 5 || t >= 35) return false;
        payload[3 * count] = static_cast<std::uint8_t>(hour);
        payload[3 * count + 1] = static_cast<std::uint8_t>(minute);
        payload[3 * count + 2] = static_cast<std::uint8_t>(t);
        ++count;
    }
    if (count != 6) return false;                       // z2m: items[i] is undefined for the missing ones and throws
    len = 18;
    return true;
}

// ── HY607W-3A: mode_state (DP128) ──────────────────────────────────────────────────────────────────────────────────────────────────────────
// z2m `to`: a string found in {manual 0, auto 1, temp_override 3} sends the raw datapoint [n]; anything else is undefined and nothing is sent.
const char* const kKeysFirstByte[] = { "mode_state" };
bool encode_first_byte_lookup(const TuyaDpMapEntry& e, std::string_view, const Value& in, RuntimeContext&,
                              std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    const auto* c = static_cast<const TuyaFirstByteCfg*>(e.expand_cfg);
    if (!c || cap < 1 || in.type != ValueType::StringRef || !in.str) return false;
    for (std::uint8_t i = 0; i < c->n; ++i) {
        if (std::strcmp(in.str, c->tbl[i].label) == 0) {
            payload[0] = static_cast<std::uint8_t>(c->tbl[i].value);
            len = 1;
            return true;
        }
    }
    return false;
}

// ── legacy TS0601_thermostat: window_detection (DP104) ───────────────────────────────────────────────────────────────────────────────────────
// z2m tuya_thermostat_window_detection sends the one byte [value === "ON" ? 1 : 0]; the report is [on, temperature, minutes].
bool encode_window_detection_legacy(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                                    std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    bool on = false;
    if (cap < 1 || !value_as_bool(in, on)) return false;   // stricter: z2m sends OFF for any word that is not "ON"
    payload[0] = on ? 1 : 0;
    len = 1;
    return true;
}

// ── BAC-002-ALZB: schedule_text -> DP101 ─────────────────────────────────────────────────────────────────────────────────────────────────────
// One segment as the regex of tuya.ts:9496 reads it, whole: ([01][0-9]|2[0-3]):([0-5][0-9])/([0-3]?[0-9](\.[05])?). z2m's scan reads "40" as "4" and "20.7" as "20".
bool bac_segment(std::string_view t, std::uint8_t* r) {
    if (t.size() < 7 || t[2] != ':' || t[5] != '/') return false;
    unsigned h = 0, m = 0;
    if (!parse_digits(t.substr(0, 2), h, 2, 2) || !parse_digits(t.substr(3, 2), m, 2, 2) || h > 23 || m > 59) return false;
    std::string_view v = t.substr(6);
    unsigned whole = 0, half = 0;
    if (v.size() >= 2 && (v.substr(v.size() - 2) == ".5" || v.substr(v.size() - 2) == ".0")) {
        half = v.back() == '5';
        v.remove_suffix(2);
    }
    if (!parse_digits(v, whole, 1, 2) || (v.size() == 2 && v[0] > '3')) return false;
    r[0] = static_cast<std::uint8_t>(h);
    r[1] = static_cast<std::uint8_t>(m);
    r[2] = static_cast<std::uint8_t>(whole * 2 + half);
    return true;
}
bool encode_schedule_bac002(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                            std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 36 || in.type != ValueType::StringRef || !in.str) return false;
    const std::string_view text(in.str);
    int count = 0;
    std::size_t i = 0;
    while (true) {
        while (i < text.size() && is_ws(text[i])) ++i;
        if (i >= text.size()) break;
        const std::size_t start = i;
        while (i < text.size() && !is_ws(text[i])) ++i;
        if (count >= 12 || !bac_segment(text.substr(start, i - start), payload + 3 * count)) return false;
        ++count;
    }
    if (count != 12) return false;                      // z2m: matches.length !== 12 sends nothing
    len = 36;
    return true;
}

// ── PO-BOCO-ELEC ─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
const char* const kBocoModes[6] = {"comfort", "comfort_-1", "comfort_-2", "eco", "antifrost", "off"};   // device byte 0..5
int boco_mode(std::string_view s) {
    for (int i = 0; i < 6; ++i) if (s == kBocoModes[i]) return i;
    return -1;
}

bool encode_schedule_boco(const TuyaDpMapEntry& e, std::string_view, const Value& in, RuntimeContext&,
                          std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    const int day = e.divisor;
    if (day < 1 || day > 7 || cap < 20 || in.type != ValueType::StringRef || !in.str) return false;
    std::size_t n = 0;
    payload[n++] = static_cast<std::uint8_t>(80 + day);
    std::string_view rest(in.str);
    int modes = 0;
    bool want_mode = true;
    while (true) {
        const std::size_t at = rest.find(" / ");
        const std::string_view item = rest.substr(0, at);
        if (want_mode) {
            const int m = boco_mode(item);
            if (m < 0 || ++modes > 9) return false;     // stricter: modes and times alternate (z2m sends any order); "9 modes max" is z2m's own description
            payload[n++] = static_cast<std::uint8_t>(m);
        } else {
            // "H:MM" as parseInt reads it; z2m floors the minute to 5 and drops a time of 0. Stricter: a minute on the 5-minute grid, 00:05 .. 24:00.
            Split hm{item};
            std::string_view hs, ms, more;
            unsigned h = 0, mi = 0;
            if (!hm.next(':', hs) || !hm.next(':', ms) || hm.next(':', more) || !parse_digits(hs, h, 1, 2) || !parse_digits(ms, mi, 2, 2)) return false;
            if (h > 24 || mi > 59 || mi % 5 != 0) return false;
            const unsigned total = h * 12 + mi / 5;
            if (total == 0 || total > 288) return false;
            if (total > 255) payload[n - 1] |= 0x40;    // bit 8 of the time rides on the mode byte before it
            payload[n++] = static_cast<std::uint8_t>(total & 0xFF);
        }
        want_mode = !want_mode;
        if (at == std::string_view::npos) break;
        rest.remove_prefix(at + 3);
    }
    if (want_mode) return false;                        // the list ended on a time
    len = static_cast<std::uint16_t>(n);
    return true;
}

bool encode_holiday_boco(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                         std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 8 || in.type != ValueType::StringRef || !in.str) return false;
    Split parts{in.str};
    std::string_view a, b, m, more;
    if (!parts.next('|', a) || !parts.next('|', b) || !parts.next('|', m) || parts.next('|', more)) return false;
    if (a.empty() || b.empty() || m.empty() || a.back() != ' ' || b.front() != ' ' || b.back() != ' ' || m.front() != ' ') return false;   // " | " exactly
    Stamp s{}, en{};
    const int mode = boco_mode(m.substr(1));
    if (mode < 0 || !parse_stamp(a.substr(0, a.size() - 1), true, s) || !parse_stamp(b.substr(1, b.size() - 2), true, en)) return false;
    // z2m builds the end date with the START's minutes (its warning about the end minutes never fires) and counts hours; > 255 or negative throws.
    const long hours_start = days_from_civil(s.y, s.mo, s.d) * 24 + s.h;
    const long hours_end = days_from_civil(en.y, en.mo, en.d) * 24 + en.h;
    const long diff = hours_end - hours_start;
    if (diff < 0 || diff > 255) return false;
    if (s.y < 2000 || s.y > 2099) return false;        // stricter: the byte is the year since 2000 (z2m writes the last two digits of any year)
    payload[0] = static_cast<std::uint8_t>(s.y - 2000);
    payload[1] = static_cast<std::uint8_t>(s.mo);
    payload[2] = static_cast<std::uint8_t>(s.d);
    payload[3] = static_cast<std::uint8_t>(s.h);
    payload[4] = static_cast<std::uint8_t>(s.mi);
    payload[5] = static_cast<std::uint8_t>(mode);
    payload[6] = 0;
    payload[7] = static_cast<std::uint8_t>(diff);
    len = 8;
    return true;
}

// ── TS0601_smart_temperature_switch: a list of schedules <-> base64 ──────────────────────────────────────────────────────────────────────────
const char* const kSwitchDays[7] = {"sunday", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday"};   // mask bit 0 .. 6
int b64_val(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+' || c == '-') return 62;
    if (c == '/' || c == '_') return 63;
    return -1;
}
// Buffer.from(text, "base64") for a text that is one (z2m skips what is not base64; a text that is not one reads as no schedule here).
bool b64_decode(const std::uint8_t* s, std::size_t n, std::uint8_t* out, std::size_t cap, std::size_t& len) {
    while (n && s[n - 1] == '=') --n;
    if (n % 4 == 1) return false;
    std::size_t o = 0;
    unsigned acc = 0;
    int bits = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const int v = b64_val(static_cast<char>(s[i]));
        if (v < 0) return false;
        acc = (acc << 6) | static_cast<unsigned>(v);
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            if (o >= cap) return false;
            out[o++] = static_cast<std::uint8_t>((acc >> bits) & 0xFF);
        }
    }
    len = o;
    return true;
}
std::size_t b64_encode(const std::uint8_t* in, std::size_t n, std::uint8_t* out) {
    static const char kAbc[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::size_t o = 0;
    for (std::size_t i = 0; i < n; i += 3) {
        const unsigned v = (static_cast<unsigned>(in[i]) << 16) | (i + 1 < n ? static_cast<unsigned>(in[i + 1]) << 8 : 0u) | (i + 2 < n ? in[i + 2] : 0u);
        out[o++] = static_cast<std::uint8_t>(kAbc[(v >> 18) & 63]);
        out[o++] = static_cast<std::uint8_t>(kAbc[(v >> 12) & 63]);
        out[o++] = i + 1 < n ? static_cast<std::uint8_t>(kAbc[(v >> 6) & 63]) : '=';
        out[o++] = i + 2 < n ? static_cast<std::uint8_t>(kAbc[v & 63]) : '=';
    }
    return o;
}

bool json_flag(JsonSpan obj, const char* key, bool& out) {      // a member that must be a JSON boolean
    JsonSpan m{};
    return json_member(obj, key, m) && json_bool(m, out);
}
bool json_whole(JsonSpan obj, const char* key, double lo, double hi, double& out) {   // a member that must be a whole number lo..hi
    JsonSpan m{};
    return json_member(obj, key, m) && json_number(m, out) && out == std::floor(out) && out >= lo && out <= hi;
}

bool encode_schedules_list(const TuyaDpMapEntry&, std::string_view, const Value& in, RuntimeContext&,
                           std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    if (cap < 48 || in.type != ValueType::StringRef || !in.str) return false;
    JsonSpan list{};
    if (!json_parse(in.str, kTextMax + 1, list) || list.kind() != '[') return false;
    const std::size_t n = json_count(list);
    if (n > 3) return false;                            // the expose: `withLengthMax(3)`
    std::uint8_t rec[36] = {};
    for (std::size_t i = 0; i < n; ++i) {
        JsonSpan s{}, m{}, start{}, end{}, days{};
        if (!json_at(list, i, s) || s.kind() != '{') return false;
        bool enabled = false;
        char mode[16];
        double temp = 0, sh = 0, sm = 0, eh = 0, em = 0;
        if (!json_flag(s, "enabled", enabled) || !json_member(s, "work_mode", m) || !json_string(m, mode, sizeof mode)) return false;
        const bool cooling = std::strcmp(mode, "cooling") == 0;
        if (!cooling && std::strcmp(mode, "heating") != 0) return false;
        // the model's setpoint range, -4 .. 221 F (z2m checks nothing: a missing temperature is written as 0x0000, -3276.8 F)
        if (!json_member(s, "temperature_f", m) || !json_number(m, temp) || !(temp >= -4 && temp <= 221)) return false;
        if (!json_member(s, "start", start) || !json_whole(start, "hour", 0, 23, sh) || !json_whole(start, "minute", 0, 59, sm)) return false;
        if (!json_member(s, "end", end) || !json_whole(end, "hour", 0, 23, eh) || !json_whole(end, "minute", 0, 59, em)) return false;
        if (!json_member(s, "week_days", days) || days.kind() != '{') return false;
        unsigned mask = 0;
        for (int d = 0; d < 7; ++d) {
            JsonSpan dm{};
            if (!json_member(days, kSwitchDays[d], dm)) continue;       // z2m: a day that is not named is not set
            bool on = false;
            if (!json_bool(dm, on)) return false;
            if (on) mask |= 1u << d;
        }
        std::uint8_t* b = rec + 12 * i;
        const unsigned raw = static_cast<unsigned>(static_cast<long>(std::floor(temp * 10 + 0.5)) + 0x8000) & 0xFFFFu;
        const unsigned start_m = static_cast<unsigned>(sh * 60 + sm), end_m = static_cast<unsigned>(eh * 60 + em);
        b[1] = enabled ? 0x80 : 0;
        b[2] = cooling ? 0x02 : 0x00;
        b[3] = static_cast<std::uint8_t>(raw >> 8); b[4] = static_cast<std::uint8_t>(raw & 255);
        b[5] = static_cast<std::uint8_t>(start_m >> 8); b[6] = static_cast<std::uint8_t>(start_m & 255);
        b[7] = static_cast<std::uint8_t>(end_m >> 8); b[8] = static_cast<std::uint8_t>(end_m & 255);
        b[9] = static_cast<std::uint8_t>(mask);
        b[10] = 0x02;
        unsigned sum = 0;
        for (int k = 0; k < 10; ++k) sum += b[k];
        b[11] = static_cast<std::uint8_t>(sum & 0xFF);
    }
    len = static_cast<std::uint16_t>(b64_encode(rec, 12 * n, payload));
    return true;
}

// ── thermosphere: one slot per message ───────────────────────────────────────────────────────────────────────────────────────────────────────
bool encode_thermosphere(const TuyaDpMapEntry&, std::string_view key, const Value& in, RuntimeContext& ctx,
                         std::uint8_t* payload, std::uint16_t cap, std::uint16_t& len) {
    int day = -1;
    for (int i = 0; i < 7; ++i) {
        const char* k = kWeekDays[i];
        if (key.size() == 9 + std::strlen(k) && key.compare(0, 9, "schedule_") == 0 && key.compare(9, std::string_view::npos, k) == 0) day = i;
    }
    if (day < 0 || cap < 6 || ctx.tz_frame > 3 || in.type != ValueType::StringRef || !in.str) return false;
    // thermostatScheduleDayMultiDP.to: four transitions, 5..35 degrees (the whole text is checked on every frame, as z2m checks it before the first message).
    std::uint8_t r[16];
    if (!day_transitions(in.str, 4, 10, 5, 35, r)) return false;
    const unsigned slot = ctx.tz_frame;
    payload[0] = static_cast<std::uint8_t>(1u << day);
    payload[1] = static_cast<std::uint8_t>(slot);
    std::memcpy(payload + 2, r + 4 * slot, 4);
    len = 6;
    if (ctx.tz_frame == 0) ctx.tz_frames_after = 3;     // z2m sends the four slots one after the other
    return true;
}

const char* const kKeysHolidayUnixTs[]  = { "holiday_time" };
const char* const kKeysScheduleTv02[]   = { "schedule" };
const char* const kKeysHolidayStartStop[] = { "holiday_start_stop" };
const char* const kKeysLegacy[]         = { "workdays_schedule", "holidays_schedule" };
const char* const kKeysBac002[]         = { "schedule_text" };
const char* const kKeysWindowLegacy[]   = { "window_detection" };
const char* const kKeysSchedulesList[]  = { "schedules" };

}  // namespace

// z2m thermostatScheduleDayMultiDP_TRV602Z.from: transition i at 1 + 4i, ((b - 192) << 8) | next the minutes since midnight (a first byte below 192 gives the negative
// numbers JavaScript gives), floor(m / 60) and m % 60 padded to 2, the preset the third byte >> 4, the temperature the fourth byte / 10 with one decimal.
bool tuya_dp_expand_schedule_trv602z(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 25) return false;
    char tmp[6 * 28];
    std::size_t off = 0;
    for (int i = 0; i < 6; ++i) {
        const std::uint8_t* b = raw.bytes.data() + 1 + 4 * i;
        const long minutes = (static_cast<long>(b[0]) - 192) * 256 + b[1];
        const int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%02ld:%02ld/%u.%u/%u", i ? " " : "", floor_div(minutes, 60), minutes % 60, b[3] / 10u, b[3] % 10u, static_cast<unsigned>(b[2] >> 4));
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
    }
    return put_text(e, ctx, out, tmp, off);
}

// thermostatScheduleDayMultiDP_TRV603WZ.from: a frame under 4 bytes is the empty text; else count = byte 1, the pairs (time byte, thermostat byte) from byte 2:
// hour = time / 10, minute = (time % 10) * 10, temperature = byte / 2 with one decimal.
bool tuya_dp_expand_schedule_trv603wz(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef) return false;
    if (raw.bytes.size() < 4) return put_text(e, ctx, out, "", 0);
    const unsigned count = raw.bytes[1];
    char tmp[16 * 12 + 4];
    std::size_t off = 0;
    for (unsigned i = 0, k = 0; i < count; i += 2, ++k) {
        // Nothing is published for a pair the frame does not hold (z2m prints NaN) nor past 16 pairs (the text buffer; the device sends 8 segments = count 16,
        // z2m would print any count up to 255).
        if (3 + i >= raw.bytes.size() || k >= 16) return false;
        const unsigned t = raw.bytes[2 + i], c2 = raw.bytes[3 + i];
        const int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%02u:%02u/%u.%u", k ? " " : "", t / 10, (t % 10) * 10, c2 / 2, (c2 % 2) * 5);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
    }
    return put_text(e, ctx, out, tmp, off);
}

// thermostatHolidayStartStopUnixTS.from: 8 bytes, two big-endian int32 unix times in UTC, "YYYY/MM/DD HH:MM | YYYY/MM/DD HH:MM"; another length is the empty text.
bool tuya_dp_expand_holiday_unix_ts(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef) return false;
    if (raw.bytes.size() != 8) return put_text(e, ctx, out, "", 0);
    char tmp[80];
    std::size_t off = 0;
    for (int i = 0; i < 2; ++i) {
        const std::uint8_t* b = raw.bytes.data() + 4 * i;
        const std::int32_t secs = static_cast<std::int32_t>((static_cast<std::uint32_t>(b[0]) << 24) | (static_cast<std::uint32_t>(b[1]) << 16) |
                                                           (static_cast<std::uint32_t>(b[2]) << 8) | b[3]);
        const long days = floor_div(secs, 86400), rem = secs - days * 86400;
        long y = 0; unsigned mo = 0, d = 0;
        civil_from_days(days, y, mo, d);
        const int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%ld/%02u/%02u %02ld:%02ld", i ? " | " : "", y, mo, d, rem / 3600, (rem % 3600) / 60);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
    }
    return put_text(e, ctx, out, tmp, off);
}

// ar331ProHolidayTimeConverter.from (tuya.ts:681-694): [prefix][start LE32][end LE32], each unix time printed as UTC "YYYY/MM/DD HH:MM", the two joined by " | ";
// fewer than nine bytes is the empty text (z2m returns ""), the prefix and any byte past the ninth are not read.
bool tuya_dp_expand_holiday_ar331pro(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || !e.out_key) return false;
    if (raw.bytes.size() < 9) return put_text(e, ctx, out, "", 0);
    char tmp[80];
    std::size_t off = 0;
    for (int i = 0; i < 2; ++i) {
        const std::uint8_t* b = raw.bytes.data() + 1 + 4 * i;
        const std::uint32_t secs = static_cast<std::uint32_t>(b[0]) | (static_cast<std::uint32_t>(b[1]) << 8) | (static_cast<std::uint32_t>(b[2]) << 16) |
                                   (static_cast<std::uint32_t>(b[3]) << 24);
        const std::uint32_t days = secs / 86400u, rem = secs % 86400u;
        long y = 0; unsigned mo = 0, d = 0;
        civil_from_days(static_cast<long>(days), y, mo, d);
        const int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%ld/%02u/%02u %02u:%02u", i ? " | " : "", y, mo, d,
                                     static_cast<unsigned>(rem / 3600u), static_cast<unsigned>((rem % 3600u) / 60u));
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
    }
    return put_text(e, ctx, out, tmp, off);
}

// thermostatScheduleDaySingleDP.from: ten periods [minutes / 10][T hi][T lo] from byte 0; "HH:MM/T" with the temperature T / 10 as a JavaScript number; stops after the
// first period of hour 24, so a frame that ENDS at that period reads as z2m prints it. A period the frame does not hold (cut inside it, or the frame ends before any 24:00)
// publishes nothing (z2m prints NaN or a temperature of 0 for it).
bool tuya_dp_expand_schedule_single(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || !e.out_key) return false;
    char tmp[10 * 16];
    std::size_t off = 0;
    for (int i = 0; i < 10; ++i) {
        if (raw.bytes.size() < 3u * static_cast<unsigned>(i + 1)) return false;
        const std::uint8_t* b = raw.bytes.data() + 3 * i;
        const unsigned total = b[0] * 10u, hours = total / 60, minutes = total % 60;
        const unsigned t = (static_cast<unsigned>(b[1]) << 8) + b[2];
        int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%02u:%02u/", i ? " " : "", hours, minutes);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
        w = put_tenths(tmp + off, sizeof tmp - off, t);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
        if (hours == 24) break;
    }
    return put_text(e, ctx, out, tmp, off);
}

// thermostatHolidayStartStop.from: 24 digits "YYYYMMDDhhmmYYYYMMDDhhmm" -> "YYYY/MM/DD hh:mm | YYYY/MM/DD hh:mm". A string that is not 24 digits publishes nothing.
bool tuya_dp_expand_holiday_tv02(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() != 24) return false;
    const char* d = reinterpret_cast<const char*>(raw.bytes.data());
    for (int i = 0; i < 24; ++i) if (d[i] < '0' || d[i] > '9') return false;
    char tmp[40];
    const int w = std::snprintf(tmp, sizeof tmp, "%.4s/%.2s/%.2s %.2s:%.2s | %.4s/%.2s/%.2s %.2s:%.2s", d, d + 4, d + 6, d + 8, d + 10, d + 12, d + 16, d + 18, d + 20, d + 22);
    return w > 0 && put_text(e, ctx, out, tmp, static_cast<std::size_t>(w));
}

// tuya_thermostat fz, DP112 / 113: six [hour & 0x3f][minute][temperature] (bit 0x40 of the hour marks the slot running now), "HH:MM/T°C" joined by " ".
bool tuya_dp_expand_schedule_legacy(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 18) return false;
    char tmp[6 * 16];
    std::size_t off = 0;
    for (int i = 0; i < 6; ++i) {
        const std::uint8_t* b = raw.bytes.data() + 3 * i;
        const int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%02u:%02u/%u\xC2\xB0" "C", i ? " " : "", b[0] & 0x3fu, b[1] + 0u, b[2] + 0u);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
    }
    return put_text(e, ctx, out, tmp, off);
}

// tuya_thermostat fz, DP104: [on, temperature, minutes]; z2m publishes window_detection ON / OFF (`value[0]`) and window_detection_params {temperature, minutes}
// (an object no expose carries, not ported). A report with no byte publishes nothing.
bool tuya_dp_expand_window_detection_legacy(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.empty() || !e.out_key) return false;
    Value v{}; v.type = ValueType::Bool; v.b = raw.bytes[0] != 0;
    out.put(e.out_key, v);
    return true;
}

// BAC-002-ALZB DP101: twelve [hour][minute][2 x temperature], "HH:MM/T" with T = byte / 2 (20, 20.5), all twelve joined by " ". Published as `schedule_text`, the key
// the expose and the write use (z2m publishes `schedule` and keeps `schedule_text` in its state).
bool tuya_dp_expand_schedule_bac002(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 36) return false;
    char tmp[12 * 14];
    std::size_t off = 0;
    for (int i = 0; i < 12; ++i) {
        const std::uint8_t* b = raw.bytes.data() + 3 * i;
        int w = std::snprintf(tmp + off, sizeof tmp - off, "%s%02u:%02u/%u", i ? " " : "", b[0] + 0u, b[1] + 0u, b[2] / 2u);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
        if (b[2] % 2) {
            w = std::snprintf(tmp + off, sizeof tmp - off, ".5");
            if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
            off += static_cast<std::size_t>(w);
        }
    }
    return put_text(e, ctx, out, tmp, off);
}

// PO_BOCO_ELEC_schedule.from: [day byte] then mode bytes (bits 0..5, bit 0x40 = bit 8 of the time after it) and time bytes (5-minute steps); a mode byte that is none, or a
// time of 288 (24:00), ends the list. "comfort / 06:00 / eco / 12:00 / off".
bool tuya_dp_expand_schedule_boco(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef) return false;
    const auto& v = raw.bytes;
    char tmp[480];
    std::size_t off = 0;
    auto add = [&](const char* fmt, auto... args) {
        const int w = std::snprintf(tmp + off, sizeof tmp - off, fmt, args...);
        if (w <= 0 || static_cast<std::size_t>(w) >= sizeof tmp - off) return false;
        off += static_cast<std::size_t>(w);
        return true;
    };
    for (std::size_t index = 1; index < v.size(); index += 2) {
        const unsigned item = v[index];
        if ((item & 0x3fu) > 5) break;
        if (!add("%s%s", off ? " / " : "", kBocoModes[item & 0x3fu])) return false;
        if (index + 1 >= v.size()) break;
        const unsigned time = ((item & 0x40u) << 2) | v[index + 1];
        if (time >= 288) break;
        if (!add(" / %02u:%02u", time * 5 / 60, time * 5 % 60)) return false;
    }
    return put_text(e, ctx, out, tmp, off);
}

// PO_BOCO_ELEC_holiday.from: [year - 2000, month, day, hour, minute, mode, 0, hours]: "YYYY/MM/DD hh:mm | YYYY/MM/DD hh:mm | mode", the end the start plus `hours` with the
// START's minutes (z2m does the same). z2m reads the dates in the host's time zone; here the calendar has no zone.
bool tuya_dp_expand_holiday_boco(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 8) return false;
    const std::uint8_t* b = raw.bytes.data();
    if (b[5] > 5 || b[1] < 1 || b[1] > 12) return false;
    const long y = 2000 + b[0];
    const long hours = days_from_civil(y, b[1], 1) * 24 + (static_cast<long>(b[2]) - 1) * 24 + b[3] + b[7];
    const long end_days = floor_div(hours, 24);
    long ey = 0; unsigned em = 0, ed = 0;
    civil_from_days(end_days, ey, em, ed);
    char tmp[64];
    const int w = std::snprintf(tmp, sizeof tmp, "%ld/%02u/%02u %02u:%02u | %ld/%02u/%02u %02ld:%02u | %s", y, b[1] + 0u, b[2] + 0u, b[3] + 0u, b[4] + 0u, ey, em, ed,
                                hours - end_days * 24, b[4] + 0u, kBocoModes[b[5]]);
    return w > 0 && static_cast<std::size_t>(w) < sizeof tmp && put_text(e, ctx, out, tmp, static_cast<std::size_t>(w));
}

// thermostatSchedule.from: the string datapoint holds base64 of 12-byte records; each is a JSON object (see raw_write.hpp), the list is published as JSON text.
bool tuya_dp_expand_schedules_list(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef) return false;
    std::uint8_t rec[48];
    std::size_t n = 0;
    if (!b64_decode(raw.bytes.data(), raw.bytes.size(), rec, sizeof rec, n) || n % 12 != 0) return false;    // up to four records fit the text limit
    ZHC_PSRAM_BSS static char buf[kTextMax + 1];
    std::size_t o = 0;
    auto add = [&](const char* fmt, auto... args) {
        const int w = std::snprintf(buf + o, sizeof buf - o, fmt, args...);
        if (w < 0 || static_cast<std::size_t>(w) >= sizeof buf - o) return false;
        o += static_cast<std::size_t>(w);
        return true;
    };
    if (!add("%c[", kJsonTextMark)) return false;
    for (std::size_t i = 0; i < n / 12; ++i) {
        const std::uint8_t* b = rec + 12 * i;
        const long t10 = static_cast<long>((static_cast<unsigned>(b[3]) << 8) | b[4]) - 0x8000;
        char temp[16];
        put_tenths(temp, sizeof temp, t10);
        const unsigned s = (static_cast<unsigned>(b[5]) << 8) | b[6], en = (static_cast<unsigned>(b[7]) << 8) | b[8];
        if (!add("%s{\"enabled\":%s,\"work_mode\":\"%s\",\"temperature_f\":%s,\"start\":{\"hour\":%u,\"minute\":%u},\"end\":{\"hour\":%u,\"minute\":%u},\"week_days\":{", i ? "," : "",
                 (b[1] & 0x80) ? "true" : "false", b[2] == 0x02 ? "cooling" : "heating", temp, s / 60, s % 60, en / 60, en % 60))
            return false;
        for (int d = 0; d < 7; ++d)
            if (!add("%s\"%s\":%s", d ? "," : "", kSwitchDays[d], (b[9] >> d) & 1 ? "true" : "false")) return false;
        if (!add("%s", "}}")) return false;
    }
    if (!add("%s", "]")) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = buf;
    out.put(e.out_key, v);
    return true;
}

// thermosphereScheduleDatapoints DP16 `from`: [day bitmask][slot, hour, minute, T hi, T lo]...; every day of the bitmask is published with each slot (< 4) of the records
// merged into its kept text (four "HH:MM/T.T"; a slot the kept text lacks reads "00:00/16.0").
bool tuya_dp_expand_thermosphere(const TuyaDpMapEntry&, const Value& raw, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.empty()) return false;
    const auto& v = raw.bytes;
    static const char* const kKeys[7] = {"schedule_monday", "schedule_tuesday", "schedule_wednesday", "schedule_thursday", "schedule_friday", "schedule_saturday", "schedule_sunday"};
    bool emitted = false;
    for (int i = 0; i < 7; ++i) {
        if (!(v[0] & (1u << i))) continue;
        char slots[4][16];
        for (auto& s : slots) std::strcpy(s, "00:00/16.0");
        Value kv{};
        char kbuf[48];
        if (kept(ctx, kKeys[i], kv, kbuf)) {
            Split sp{kbuf};
            std::string_view part;
            for (int k = 0; k < 4 && sp.next(' ', part); ++k)
                if (!part.empty() && part.size() < sizeof slots[k]) { std::memcpy(slots[k], part.data(), part.size()); slots[k][part.size()] = '\0'; }
        }
        for (std::size_t o = 1; o + 4 < v.size() && v[o] < 4; o += 5) {
            const unsigned t = (static_cast<unsigned>(v[o + 3]) << 8) | v[o + 4];
            std::snprintf(slots[v[o]], sizeof slots[0], "%02u:%02u/%u.%u", v[o + 1] + 0u, v[o + 2] + 0u, t / 10, t % 10);
        }
        char tmp[4 * 16 + 4];
        const int w = std::snprintf(tmp, sizeof tmp, "%s %s %s %s", slots[0], slots[1], slots[2], slots[3]);
        const char* s = w > 0 ? ctx.alloc_str(tmp, static_cast<std::size_t>(w)) : nullptr;
        if (!s) return false;
        Value t{}; t.type = ValueType::StringRef; t.str = s;
        out.put(kKeys[i], t);
        emitted = true;
    }
    return emitted;
}


const char* tuya_schedule_description(const TuyaDpMapEntry& e) {
    if (e.type != TuyaDpType::Raw || e.enum_table) return nullptr;
    switch (e.enum_count) {                                  // the writer id the row carries
        case kTuyaRawWriterScheduleDay: {
            const char* const* table = e.divisor == 4 ? kScheduleDesc4 : e.divisor == 6 ? kScheduleDesc6 : e.divisor == 8 ? kScheduleDesc8 : nullptr;
            if (!table || !e.out_key || std::strncmp(e.out_key, "schedule_", 9) != 0) return nullptr;
            for (int i = 0; i < 7; ++i)
                if (std::strcmp(e.out_key + 9, kScheduleDays[i]) == 0) return table[i];
            return nullptr;
        }
        case kTuyaRawWriterScheduleZwt198: return e.divisor == 1 ? "Holidays (2 times `hh:mm/cc.c\xC2\xB0" "C)`" : "Workdays (6 times `hh:mm/cc.c\xC2\xB0" "C`)";
        case kTuyaRawWriterScheduleX5h:
            return "There are 8 periods in the schedule in total. 6 for workdays and 2 for holidays. It should be set in the following format for each of the periods: "
                   "`hours:minutes/temperature`. All periods should be set at once and delimited by the space symbol. "
                   "For example: `06:00/20.5 08:00/15 11:30/15 13:30/15 17:00/22 22:00/15 06:00/20 22:00/15`. "
                   "The thermostat doesn't report the schedule by itself even if you change it manually from device";
        default: return nullptr;
    }
}

// One entry per expander that writes. A Raw row whose expander is not listed refuses every write.
extern const TuyaRawWriter kTuyaRawWriters[] = {
    { &tuya_dp_expand_threshold_2,      &encode_threshold_2,      kKeys2,      std::size(kKeys2),      kTuyaRawWriterThreshold2,      &table_has_key },
    { &tuya_dp_expand_threshold_3,      &encode_threshold_3,      kKeys3,      std::size(kKeys3),      kTuyaRawWriterThreshold3,      &table_has_key },
    { &tuya_dp_expand_threshold_blocks, &encode_threshold_blocks, kKeysBlocks, std::size(kKeysBlocks), kTuyaRawWriterThresholdBlocks, &table_has_key },
    { &tuya_dp_expand_meter_block,      &encode_meter_v25,        kKeysV25,    std::size(kKeysV25),    kTuyaRawWriterMeterV25,        &meter_row_has_key },
    { &tuya_dp_expand_meter_block,      &encode_meter_spm02,      kKeysSpm02,  std::size(kKeysSpm02),  kTuyaRawWriterMeterSpm02,      &meter_row_has_key },
    { &tuya_dp_expand_ignore,           &encode_dur_spm01v2,      kKeysDuration, std::size(kKeysDuration), kTuyaRawWriterDurationSpm01V2,  nullptr },
    { &tuya_dp_expand_ignore,           &encode_dur_spm02v25,     kKeysDuration, std::size(kKeysDuration), kTuyaRawWriterDurationSpm02V25, nullptr },
    { &tuya_dp_expand_ignore,           &encode_dur_sdm01,        kKeysDuration, std::size(kKeysDuration), kTuyaRawWriterDurationSdm01,    nullptr },
    { &tuya_dp_expand_rcbo,             &encode_rcbo,             kKeysRcbo,   std::size(kKeysRcbo),   kTuyaRawWriterRcbo,            &rcbo_row_has_key },
    { &tuya_dp_expand_schedule_day,     &encode_schedule_day,     kKeysSchedule, std::size(kKeysSchedule), kTuyaRawWriterScheduleDay, &schedule_row_has_key },
    { &tuya_dp_expand_schedule_zwt198,  &encode_schedule_zwt198,  kKeysZwt198, std::size(kKeysZwt198), kTuyaRawWriterScheduleZwt198, &schedule_row_has_key },
    { &tuya_dp_expand_schedule_x5h,     &encode_schedule_x5h,     kKeysX5h,    std::size(kKeysX5h),    kTuyaRawWriterScheduleX5h,    &schedule_row_has_key },
    { &tuya_dp_expand_schedule_trv602z,  &encode_schedule_trv602z,  kKeysSchedule, std::size(kKeysSchedule), kTuyaRawWriterScheduleTrv602z,  &schedule_row_has_key },
    { &tuya_dp_expand_schedule_trv603wz, &encode_schedule_trv603wz, kKeysSchedule, std::size(kKeysSchedule), kTuyaRawWriterScheduleTrv603wz, &schedule_row_has_key },
    { &tuya_dp_expand_holiday_unix_ts,   &encode_holiday_unix_ts,   kKeysHolidayUnixTs, std::size(kKeysHolidayUnixTs), kTuyaRawWriterHolidayUnixTs, &schedule_row_has_key },
    { &tuya_dp_expand_holiday_ar331pro,  &encode_holiday_ar331pro,  kKeysHolidayUnixTs, std::size(kKeysHolidayUnixTs), kTuyaRawWriterHolidayAr331Pro, &schedule_row_has_key },
    { &tuya_dp_expand_schedule_single,   &encode_schedule_tv02,     kKeysScheduleTv02, std::size(kKeysScheduleTv02), kTuyaRawWriterScheduleTv02, &schedule_row_has_key },
    { &tuya_dp_expand_holiday_tv02,      &encode_holiday_tv02,      kKeysHolidayStartStop, std::size(kKeysHolidayStartStop), kTuyaRawWriterHolidayTv02, &schedule_row_has_key, 3 },
    { &tuya_dp_expand_schedule_legacy,   &encode_schedule_legacy,   kKeysLegacy,   std::size(kKeysLegacy),   kTuyaRawWriterScheduleLegacy, &schedule_row_has_key },
    { &tuya_dp_expand_schedule_bac002,   &encode_schedule_bac002,   kKeysBac002,   std::size(kKeysBac002),   kTuyaRawWriterScheduleBac002, &schedule_row_has_key },
    { &tuya_dp_expand_window_detection_legacy, &encode_window_detection_legacy, kKeysWindowLegacy, std::size(kKeysWindowLegacy), kTuyaRawWriterWindowDetectionLegacy, nullptr },
    { &tuya_dp_expand_schedule_boco,     &encode_schedule_boco,     kKeysSchedule, std::size(kKeysSchedule), kTuyaRawWriterScheduleBoco,   &schedule_row_has_key },
    { &tuya_dp_expand_holiday_boco,      &encode_holiday_boco,      kKeysHolidayStartStop, std::size(kKeysHolidayStartStop), kTuyaRawWriterHolidayBoco, &schedule_row_has_key },
    { &tuya_dp_expand_schedules_list,    &encode_schedules_list,    kKeysSchedulesList, std::size(kKeysSchedulesList), kTuyaRawWriterSchedulesList, &schedule_row_has_key, 3 },
    { &tuya_dp_expand_thermosphere,      &encode_thermosphere,      kKeysSchedule, std::size(kKeysSchedule), kTuyaRawWriterThermosphere, nullptr },   // no key of its own: the seven days are the keys
    { &tuya_dp_expand_first_byte_lookup, &encode_first_byte_lookup, kKeysFirstByte, std::size(kKeysFirstByte), kTuyaRawWriterFirstByteLookup, nullptr },   // the row has a key of its own (mode_state)
    { &tuya_dp_expand_alarm_set,         &encode_alarm_set,         kKeysAlarm,    std::size(kKeysAlarm),    kTuyaRawWriterAlarmSet,        &alarm_has_key },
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
