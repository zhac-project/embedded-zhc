// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: the Raw datapoint writers (see raw_write.hpp) and the breaker threshold encoders.
// z2m-source: lib/tuya.ts valueConverter.threshold_2 / threshold_3 / valueConverterBasic.thresholdBlocks (:1586-1614, :1923-2086);
// devices/tuya.ts spm01v25Thresholds / spm02Thresholds (:826-992), the data_report_duration templates (:19144, :19455, :19622),
// tzLocal.TS0601_rcbo_threshold (:1441-1495); lib/legacy.ts fromZigbee.hoch_din (:2793-2830).
#include "definitions/tuya/raw_write.hpp"

#include "zhc/runtime/dispatch.hpp"   // tz_take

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
            if (!fetch(ctx, key, in, r.on_key, v, buf, user) || !value_as_bool(v, on)) return false;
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
            if (!value_as_bool(v, on)) return false;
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
    // z2m: v.split(" ") must have exactly n parts; every part is "time/temperature".
    const std::string_view text(in.str);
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
        std::uint8_t* r = payload + 1 + 4 * count;
        r[0] = static_cast<std::uint8_t>(hour);
        r[1] = static_cast<std::uint8_t>(minute);
        r[2] = static_cast<std::uint8_t>((t & 0xFF00u) >> 8);
        r[3] = static_cast<std::uint8_t>(t & 0xFFu);
        ++count;
        if (sp == std::string_view::npos) break;
        at = sp + 1;
    }
    if (count != n) return false;                       // fewer than n transitions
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
