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
