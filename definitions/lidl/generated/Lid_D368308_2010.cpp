// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Lidl 368308_2010 — Silvercrest radiator valve with thermostat (TS0601 _TZE200_chyvmhay / _uiyqstza).
// W6-T6a2: legacy.fromZigbee.zs_thermostat / legacy.toZigbee.zs_thermostat_* (z2m v26.139.0), exposes from the z2m
// run on this model plus the composites (monday … sunday, away_setting) z2m sets them through. tuyaBase
// ({forceTimeUpdates, bindBasicOnConfigure, timeStart "1970"}).
// Not as z2m:
//   * values z2m publishes as toFixed(1) strings ("20.5") are numbers here;
//   * system_mode heat / preset manual send the last setpoint the valve reported between 0.5 and 29.5 (z2m's
//     globalStore, kept here in the device's runtime scratch); after a hub restart, before any such report, the
//     shadow's current_heating_setpoint when it is in that range, else 21.5 °C (z2m: 43 until a report);
//   * a mode + setpoint pair goes out in one setData frame (z2m: two frames, same datapoints);
//   * every datapoint of a frame is decoded (z2m: the first only);
//   * the 0.5 / 0.1 expose steps (int bounds).
// z2m-source: lidl.ts #368308_2010.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lidl {
namespace {
// DeviceRuntimeState::scratch byte: the last real setpoint (dp16 1..59) the valve reported (z2m globalStore).
constexpr std::size_t kSetpointSlot = 1;

constexpr const char* kDayKeys[7][25] = {
    {"monday_temp_1", "monday_temp_2", "monday_temp_3", "monday_temp_4", "monday_temp_5", "monday_temp_6", "monday_temp_7", "monday_temp_8", "monday_temp_9", "monday_hour_1", "monday_hour_2", "monday_hour_3", "monday_hour_4", "monday_hour_5", "monday_hour_6", "monday_hour_7", "monday_hour_8", "monday_minute_1", "monday_minute_2", "monday_minute_3", "monday_minute_4", "monday_minute_5", "monday_minute_6", "monday_minute_7", "monday_minute_8"},
    {"tuesday_temp_1", "tuesday_temp_2", "tuesday_temp_3", "tuesday_temp_4", "tuesday_temp_5", "tuesday_temp_6", "tuesday_temp_7", "tuesday_temp_8", "tuesday_temp_9", "tuesday_hour_1", "tuesday_hour_2", "tuesday_hour_3", "tuesday_hour_4", "tuesday_hour_5", "tuesday_hour_6", "tuesday_hour_7", "tuesday_hour_8", "tuesday_minute_1", "tuesday_minute_2", "tuesday_minute_3", "tuesday_minute_4", "tuesday_minute_5", "tuesday_minute_6", "tuesday_minute_7", "tuesday_minute_8"},
    {"wednesday_temp_1", "wednesday_temp_2", "wednesday_temp_3", "wednesday_temp_4", "wednesday_temp_5", "wednesday_temp_6", "wednesday_temp_7", "wednesday_temp_8", "wednesday_temp_9", "wednesday_hour_1", "wednesday_hour_2", "wednesday_hour_3", "wednesday_hour_4", "wednesday_hour_5", "wednesday_hour_6", "wednesday_hour_7", "wednesday_hour_8", "wednesday_minute_1", "wednesday_minute_2", "wednesday_minute_3", "wednesday_minute_4", "wednesday_minute_5", "wednesday_minute_6", "wednesday_minute_7", "wednesday_minute_8"},
    {"thursday_temp_1", "thursday_temp_2", "thursday_temp_3", "thursday_temp_4", "thursday_temp_5", "thursday_temp_6", "thursday_temp_7", "thursday_temp_8", "thursday_temp_9", "thursday_hour_1", "thursday_hour_2", "thursday_hour_3", "thursday_hour_4", "thursday_hour_5", "thursday_hour_6", "thursday_hour_7", "thursday_hour_8", "thursday_minute_1", "thursday_minute_2", "thursday_minute_3", "thursday_minute_4", "thursday_minute_5", "thursday_minute_6", "thursday_minute_7", "thursday_minute_8"},
    {"friday_temp_1", "friday_temp_2", "friday_temp_3", "friday_temp_4", "friday_temp_5", "friday_temp_6", "friday_temp_7", "friday_temp_8", "friday_temp_9", "friday_hour_1", "friday_hour_2", "friday_hour_3", "friday_hour_4", "friday_hour_5", "friday_hour_6", "friday_hour_7", "friday_hour_8", "friday_minute_1", "friday_minute_2", "friday_minute_3", "friday_minute_4", "friday_minute_5", "friday_minute_6", "friday_minute_7", "friday_minute_8"},
    {"saturday_temp_1", "saturday_temp_2", "saturday_temp_3", "saturday_temp_4", "saturday_temp_5", "saturday_temp_6", "saturday_temp_7", "saturday_temp_8", "saturday_temp_9", "saturday_hour_1", "saturday_hour_2", "saturday_hour_3", "saturday_hour_4", "saturday_hour_5", "saturday_hour_6", "saturday_hour_7", "saturday_hour_8", "saturday_minute_1", "saturday_minute_2", "saturday_minute_3", "saturday_minute_4", "saturday_minute_5", "saturday_minute_6", "saturday_minute_7", "saturday_minute_8"},
    {"sunday_temp_1", "sunday_temp_2", "sunday_temp_3", "sunday_temp_4", "sunday_temp_5", "sunday_temp_6", "sunday_temp_7", "sunday_temp_8", "sunday_temp_9", "sunday_hour_1", "sunday_hour_2", "sunday_hour_3", "sunday_hour_4", "sunday_hour_5", "sunday_hour_6", "sunday_hour_7", "sunday_hour_8", "sunday_minute_1", "sunday_minute_2", "sunday_minute_3", "sunday_minute_4", "sunday_minute_5", "sunday_minute_6", "sunday_minute_7", "sunday_minute_8"},
};
using ::zhc::tuya::TuyaDatapointMap;
using ::zhc::tuya::TuyaDpMapEntry;
using Payload = FixedPayload<ZHC_FIXED_PAYLOAD_CAP>;

constexpr const char* kHours[] = {"00", "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", "11", "12",
                                  "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24"};
constexpr const char* kMinutes[] = {"00", "15", "30", "45"};
constexpr const char* kAwayKeys[] = {"away_preset_year", "away_preset_month", "away_preset_day", "away_preset_hour",
                                     "away_preset_minute", "away_preset_temperature", "away_preset_days"};

bool as_num(const Value& v, double& d) {
    if (v.type == ValueType::Int) d = static_cast<double>(v.i);
    else if (v.type == ValueType::Uint) d = static_cast<double>(v.u);
    else if (v.type == ValueType::Bool) d = v.b ? 1 : 0;
    else if (v.type == ValueType::Float) d = v.f;
    else return false;
    return true;
}
void put_f(Payload& out, const char* k, double d) { Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(d); out.put(k, v); }
void put_u(Payload& out, const char* k, std::uint64_t u) { Value v{}; v.type = ValueType::Uint; v.u = u; out.put(k, v); }
void put_s(Payload& out, const char* k, const char* s) { Value v{}; v.type = ValueType::StringRef; v.str = s; out.put(k, v); }
void put_b(Payload& out, const char* k, bool b) { Value v{}; v.type = ValueType::Bool; v.b = b; out.put(k, v); }
// toFixed(1) of a value in halves / tenths: exact here, published as a number.
double tenth(double d) { return std::round(d * 10) / 10; }

// legacy.fromZigbee.zs_thermostat, per datapoint.
bool zs_fz(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx, Payload& out) {
    double v = 0;
    if (e.type == ::zhc::TuyaDpType::Raw) {
        if (raw.type != ValueType::BytesRef) return false;
        const auto b = raw.bytes;
        if (e.dp_id == 103) {   // zsAwaySetting
            if (b.size() < 8) return false;
            put_u(out, "away_preset_year", b[0]);
            put_u(out, "away_preset_month", b[1]);
            put_u(out, "away_preset_day", b[2]);
            put_u(out, "away_preset_hour", b[3]);
            put_u(out, "away_preset_minute", b[4]);
            put_f(out, "away_preset_temperature", b[5] / 2.0);
            put_u(out, "away_preset_days", (static_cast<unsigned>(b[6]) << 8) + b[7]);
            return true;
        }
        // zsSchedule<Day>: the day is the payload's first byte (1 monday … 7 sunday).
        if (b.size() < 18 || b[0] < 1 || b[0] > 7) return false;
        const auto& k = kDayKeys[b[0] - 1];
        for (int i = 1; i <= 9; ++i) {
            put_f(out, k[i - 1], b[(i - 1) * 2 + 1] / 2.0);
            if (i == 9) break;
            const unsigned t = b[(i - 1) * 2 + 2];
            if (t / 4 < sizeof kHours / sizeof kHours[0]) put_s(out, k[9 + i - 1], kHours[t / 4]);
            put_s(out, k[17 + i - 1], kMinutes[t % 4]);
        }
        return true;
    }
    if (!as_num(raw, v)) return false;
    switch (e.dp_id) {
        case 40: put_b(out, "child_lock", v != 0); return true;
        case 16:
            if (v == 0) put_s(out, "system_mode", "off");
            if (v == 60) { put_s(out, "system_mode", "heat"); put_s(out, "preset", "boost"); }
            if (v > 0 && v < 60)   // globalStore current_heating_setpoint: never off (0) or boost (60)
                if (DeviceRuntimeState* st = ctx.device_state()) st->scratch[kSetpointSlot] = static_cast<std::uint8_t>(v);
            put_f(out, "current_heating_setpoint", tenth(v / 2)); return true;
        case 105: put_f(out, "current_heating_setpoint_auto", tenth(v / 2)); return true;
        case 116: put_f(out, "detectwindow_temperature", tenth(v / 2)); return true;
        case 117: put_f(out, "detectwindow_timeminute", v); return true;
        case 24: put_f(out, "local_temperature", tenth(v / 10)); return true;
        case 35: put_f(out, "voltage", std::floor(v * 10 + 0.5)); return true;
        case 104: {   // value > 55 ? (value - 2^32) / 10 : value / 10, on the unsigned datapoint
            const double u = v < 0 ? v + 4294967296.0 : v;
            put_f(out, "local_temperature_calibration", tenth(u > 55 ? (u - 4294967296.0) / 10 : u / 10)); return true;
        }
        case 106: put_b(out, "binary_one", v != 0); return true;
        case 107: put_b(out, "binary_two", v != 0); return true;
        case 101: put_f(out, "comfort_temperature", tenth(v / 2)); return true;
        case 102: put_f(out, "eco_temperature", tenth(v / 2)); return true;
        case 2:
            if (v == 1) { put_s(out, "system_mode", "heat"); put_b(out, "away_mode", false); put_s(out, "preset", "manual"); }
            else if (v == 2) { put_s(out, "system_mode", "auto"); put_b(out, "away_mode", true); put_s(out, "preset", "holiday"); }
            else if (v == 0) { put_s(out, "system_mode", "auto"); put_b(out, "away_mode", false); put_s(out, "preset", "schedule"); }
            return true;
        default: return false;
    }
}

using ::zhc::TuyaDpType;
constexpr TuyaDpMapEntry kEntries[] = {
    {2, "preset", TuyaDpType::Enum, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {16, "current_heating_setpoint", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {24, "local_temperature", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {35, "voltage", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {40, "child_lock", TuyaDpType::Bool, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {101, "comfort_temperature", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {102, "eco_temperature", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {103, "away_setting", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {104, "local_temperature_calibration", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {105, "current_heating_setpoint_auto", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {106, "binary_one", TuyaDpType::Bool, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {107, "binary_two", TuyaDpType::Bool, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {109, "monday", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {110, "tuesday", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {111, "wednesday", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {112, "thursday", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {113, "friday", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {114, "saturday", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {115, "sunday", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {116, "detectwindow_temperature", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &zs_fz},
    {117, "detectwindow_timeminute", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &zs_fz},
};
constexpr TuyaDatapointMap kMap{kEntries, sizeof(kEntries) / sizeof(kEntries[0])};
constexpr FzConverter kFzDp{.family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya",
                            .type_mask = type_bit(MessageType::Command), .command_id = WILDCARD_CMD_ID,
                            .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
                            .frame_flags_value = 0, .direction = Direction::ServerToClient,
                            .fn = {.tuya_fn = &::zhc::tuya::fz_tuya_datapoints}, .user_config = &kMap};

// ── writers (legacy.toZigbee.zs_thermostat_*) ──────────────────────────
// One setData frame: header, then datapoint records.
struct Frame {
    std::span<std::uint8_t> out;
    std::size_t n = 0;
    bool ok = true;
    explicit Frame(std::span<std::uint8_t> o) : out(o) {
        const std::uint8_t h[] = {0x01, 0x00, 0x00, 0x00, 0x01};   // fc, tsn (patched), setData, seq
        put(h, sizeof h);
    }
    void put(const std::uint8_t* p, std::size_t len) {
        if (!ok || n + len > out.size()) { ok = false; return; }
        std::memcpy(out.data() + n, p, len);
        n += len;
    }
    void dp(std::uint8_t id, std::uint8_t type, const std::uint8_t* p, std::size_t len) {
        const std::uint8_t h[] = {id, type, static_cast<std::uint8_t>(len >> 8), static_cast<std::uint8_t>(len)};
        put(h, sizeof h);
        put(p, len);
    }
    void value(std::uint8_t id, std::int64_t v) {   // 4 bytes big-endian (two's complement)
        const auto u = static_cast<std::uint32_t>(v);
        const std::uint8_t b[] = {static_cast<std::uint8_t>(u >> 24), static_cast<std::uint8_t>(u >> 16),
                                  static_cast<std::uint8_t>(u >> 8), static_cast<std::uint8_t>(u)};
        dp(id, 0x02, b, 4);
    }
    void boolean(std::uint8_t id, bool b) { const std::uint8_t v = b ? 1 : 0; dp(id, 0x01, &v, 1); }
    void enumeration(std::uint8_t id, std::uint8_t v) { dp(id, 0x04, &v, 1); }
};
bool number_of(const Value& in, double& d) {
    if (in.type == ValueType::StringRef && in.str) {   // JS coerces "06" * 4
        char* end = nullptr;
        d = std::strtod(in.str, &end);
        return end && end != in.str && *end == '\0';
    }
    return as_num(in, d) && std::isfinite(d);
}
bool word(const Value& in, const char* w) {
    return in.type == ValueType::StringRef && in.str && std::strcmp(in.str, w) == 0;
}
// Math.round(v * 2), clamped to 1..59 (setpoint, auto setpoint, window temperature).
std::int64_t half_clamped(double v) {
    double t = std::floor(v * 2 + 0.5);
    if (t <= 0) t = 1;
    if (t >= 60) t = 59;
    return static_cast<std::int64_t>(t);
}
// globalStore current_heating_setpoint: the last dp16 in 1..59 the valve reported (scratch); before one (hub restart)
// the shadow's setpoint when it is in that range; else 43 (21.5 °C) as z2m.
std::int64_t kept_setpoint(RuntimeContext& ctx) {
    if (const DeviceRuntimeState* st = ctx.device_state(); st && st->scratch[kSetpointSlot]) return st->scratch[kSetpointSlot];
    char b[48];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, "current_heating_setpoint", b, sizeof b)) return 43;
    b[sizeof b - 1] = '\0';
    const double t = std::floor(std::strtod(b, nullptr) * 2 + 0.5);
    return t > 0 && t < 60 ? static_cast<std::int64_t>(t) : 43;
}
// A composite member: the set object's, else the kept state's (meta.state[attrName]); false when neither.
bool member(const ::zhc::JsonSpan* set, const char* key, RuntimeContext& ctx, double& d) {
    ::zhc::JsonSpan m{};
    if (set && ::zhc::json_member(*set, key, m)) {
        char s[32];
        if (::zhc::json_number(m, d)) return true;
        if (::zhc::json_string(m, s, sizeof s)) { Value v{}; v.type = ValueType::StringRef; v.str = s; return number_of(v, d); }
        d = NAN;
        return true;
    }
    char b[48];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, b, sizeof b)) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = b;
    if (!number_of(v, d)) d = NAN;
    return true;
}
bool day_of(std::string_view key, int& day, int& field) {   // "monday" → day, field -1; "monday_temp_3" → field
    for (int i = 0; i < 7; ++i) {
        const std::string_view name(kDayKeys[i][0], std::strlen(kDayKeys[i][0]) - std::strlen("_temp_1"));
        if (key == name) { day = i; field = -1; return true; }
        for (int f = 0; f < 25; ++f) if (key == kDayKeys[i][f]) { day = i; field = f; return true; }
    }
    return false;
}

bool zs_tz(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
           std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    Frame f(out);
    double d = 0;
    int day = 0, field = 0;
    if (key == "child_lock") {
        f.boolean(40, word(in, "LOCK") || (in.type == ValueType::Bool && in.b));
    } else if (key == "binary_one" || key == "binary_two") {
        f.boolean(key == "binary_one" ? 106 : 107, word(in, "ON") || (in.type == ValueType::Bool && in.b));
    } else if (key == "current_heating_setpoint" || key == "current_heating_setpoint_auto" || key == "detectwindow_temperature") {
        if (!number_of(in, d)) return false;
        f.value(key == "current_heating_setpoint" ? 16 : key == "current_heating_setpoint_auto" ? 105 : 116, half_clamped(d));
    } else if (key == "comfort_temperature" || key == "eco_temperature") {
        if (!number_of(in, d)) return false;
        f.value(key == "comfort_temperature" ? 101 : 102, static_cast<std::int64_t>(std::floor(d * 2 + 0.5)));
    } else if (key == "detectwindow_timeminute") {
        if (!number_of(in, d)) return false;
        f.value(117, std::llround(d));
    } else if (key == "local_temperature_calibration") {   // v * 10, a negative + 2^32
        if (!number_of(in, d)) return false;
        f.value(104, std::llround(d * 10));
    } else if (key == "preset" || key == "system_mode") {
        const bool preset = key == "preset";
        if (preset && word(in, "boost")) { f.enumeration(2, 1); f.value(16, 60); }
        else if (word(in, preset ? "schedule" : "auto")) f.enumeration(2, 0);
        else if (preset && word(in, "holiday")) f.enumeration(2, 2);
        else if (word(in, preset ? "manual" : "heat")) { f.enumeration(2, 1); f.value(16, kept_setpoint(ctx)); }
        else if (!preset && word(in, "off")) { f.enumeration(2, 1); f.value(16, 0); }
        else return false;
    } else if (key == "away_setting" || key.substr(0, 12) == "away_preset_") {
        ::zhc::JsonSpan set{};
        if (key == "away_setting") {
            if (in.type != ValueType::StringRef || !in.str || !::zhc::json_parse(in.str, ::zhc::kTextMax + 1, set) || set.kind() != '{')
                return false;
        }
        std::uint8_t r[8];
        for (int i = 0; i < 7; ++i) {
            double v = 0;
            if (key == kAwayKeys[i]) { if (!number_of(in, v)) return false; }
            else if (!member(key == "away_setting" ? &set : nullptr, kAwayKeys[i], ctx, v)) v = 0;
            switch (i) {
                case 0: if (v < 17 || v > 99) v = 17; break;
                case 1: if (v < 1 || v > 12) v = 1; break;
                case 2: if (v < 1) v = 1; break;   // z2m's month length is NaN: no upper clamp
                case 3: if (v < 0 || v > 23) v = 0; break;
                case 4: if (v < 0 || v > 59) v = 0; break;
                case 5: if (v < 0.5 || v > 29.5) v = 17; v *= 2; break;
                default: if (v < 1 || v > 9999) v = 1; break;
            }
            const auto w = std::isnan(v) ? 0 : static_cast<std::int64_t>(std::floor(v + 0.5));   // NaN: Buffer 0
            if (i == 6) { r[6] = static_cast<std::uint8_t>((w & 0xFF00) >> 8); r[7] = static_cast<std::uint8_t>(w & 0xFF); }
            else r[i] = static_cast<std::uint8_t>(w);
        }
        f.dp(103, 0x00, r, sizeof r);
    } else if (day_of(key, day, field)) {
        ::zhc::JsonSpan set{};
        if (field < 0 && (in.type != ValueType::StringRef || !in.str || !::zhc::json_parse(in.str, ::zhc::kTextMax + 1, set) ||
                          set.kind() != '{'))
            return false;
        const auto& k = kDayKeys[day];
        std::uint8_t r[18];   // day + 9 temperatures + 8 times (zs_thermostat_local_schedule)
        r[0] = static_cast<std::uint8_t>(day + 1);
        std::size_t n = 1;
        for (int i = 1; i <= 9; ++i) {
            double t = 17, h = 0, m = 0;
            auto get = [&](int fi, double& v, double dflt) {
                if (field == fi) { if (!number_of(in, v)) v = NAN; }
                else if (!member(field < 0 ? &set : nullptr, k[fi], ctx, v)) v = dflt;
            };
            get(i - 1, t, 17);
            if (t < 0.5 || t > 29.5) t = 17;   // NaN passes (z2m: Buffer 0)
            r[n++] = std::isnan(t) ? 0 : static_cast<std::uint8_t>(std::floor(t * 2 + 0.5));
            if (i == 9) break;
            get(9 + i - 1, h, 0);
            get(17 + i - 1, m, 0);
            double rt = h * 4 + m / 15;
            if (rt < 1) rt = 1; else if (rt > 96) rt = 96;   // NaN stays NaN (z2m: Buffer 0)
            r[n++] = std::isnan(rt) ? 0 : static_cast<std::uint8_t>(std::floor(rt + 0.5));
        }
        f.dp(static_cast<std::uint8_t>(109 + day), 0x00, r, n);
    } else {
        return false;
    }
    if (!f.ok) return false;
    out_size = f.n;
    return true;
}
constexpr TzConverter kTzZs{.key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
                            .fn = &zs_tz, .user_config = nullptr};

const FzConverter* const kFz[] = { &::zhc::tuya::kFzTuyaMcuSyncTime, &kFzDp };
const TzConverter* const kTz[] = { &kTzZs };

constexpr const char* kV_system_mode[] = { "off", "heat", "auto" };
constexpr const char* kV_preset[] = { "schedule", "manual", "holiday", "boost" };
constexpr const char* kV_monday_hour_1[] = { "00", "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24" };
constexpr const char* kV_monday_minute_1[] = { "00", "15", "30", "45" };
constexpr Expose kExp[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0, ExposeCategory::State},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Comfort temperature", nullptr, 0, ExposeCategory::State, 0, 30, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Eco temperature", nullptr, 0, ExposeCategory::State, 0, 35, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Voltage of the battery in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"current_heating_setpoint_auto", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint automatic", nullptr, 0, ExposeCategory::State},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kV_preset, sizeof(kV_preset) / sizeof(kV_preset[0]), ExposeCategory::State},
    {"detectwindow_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Open window detection temperature", nullptr, 0, ExposeCategory::State, -10, 35, 0},
    {"detectwindow_timeminute", ExposeType::Numeric, Access::StateSet, "min", "Open window time in minute", nullptr, 0, ExposeCategory::State, 0, 1000, 0},
    {"binary_one", ExposeType::Binary, Access::StateSet, nullptr, "Unknown binary one", nullptr, 0, ExposeCategory::State},
    {"binary_two", ExposeType::Binary, Access::StateSet, nullptr, "Unknown binary two", nullptr, 0, ExposeCategory::State},
    {"away_mode", ExposeType::Binary, Access::State, nullptr, "Away mode", nullptr, 0, ExposeCategory::State},
    {"away_preset_days", ExposeType::Numeric, Access::StateSet, nullptr, "Away preset days", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"away_preset_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Away preset temperature", nullptr, 0, ExposeCategory::Config, -10, 35, 0},
    {"away_preset_year", ExposeType::Numeric, Access::StateSet, "year", "Start away year 20xx", nullptr, 0, ExposeCategory::State},
    {"away_preset_month", ExposeType::Numeric, Access::StateSet, "month", "Start away month", nullptr, 0, ExposeCategory::State},
    {"away_preset_day", ExposeType::Numeric, Access::StateSet, "day", "Start away day", nullptr, 0, ExposeCategory::State},
    {"away_preset_hour", ExposeType::Numeric, Access::StateSet, "hour", "Start away hours", nullptr, 0, ExposeCategory::State},
    {"away_preset_minute", ExposeType::Numeric, Access::StateSet, "min", "Start away minutes", nullptr, 0, ExposeCategory::State},
    {"monday_temp_1", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 1", nullptr, 0, ExposeCategory::State},
    {"monday_hour_1", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 1", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"monday_minute_1", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 1", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"monday_temp_2", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 2", nullptr, 0, ExposeCategory::State},
    {"monday_hour_2", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 2", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"monday_minute_2", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 2", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"monday_temp_3", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 3", nullptr, 0, ExposeCategory::State},
    {"monday_hour_3", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 3", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"monday_minute_3", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 3", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"monday_temp_4", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 4", nullptr, 0, ExposeCategory::State},
    {"monday_hour_4", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 4", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"monday_minute_4", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 4", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"monday_temp_5", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 5", nullptr, 0, ExposeCategory::State},
    {"monday_hour_5", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 5", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"monday_minute_5", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 5", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"monday_temp_6", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 6", nullptr, 0, ExposeCategory::State},
    {"monday_hour_6", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 6", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"monday_minute_6", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 6", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"monday_temp_7", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 7", nullptr, 0, ExposeCategory::State},
    {"monday_hour_7", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 7", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"monday_minute_7", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 7", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"monday_temp_8", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 8", nullptr, 0, ExposeCategory::State},
    {"monday_hour_8", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 8", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"monday_minute_8", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 8", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"monday_temp_9", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 9", nullptr, 0, ExposeCategory::State},
    {"monday_hour_9", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 9", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"monday_minute_9", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 9", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"tuesday_temp_1", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 1", nullptr, 0, ExposeCategory::State},
    {"tuesday_hour_1", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 1", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"tuesday_minute_1", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 1", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"tuesday_temp_2", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 2", nullptr, 0, ExposeCategory::State},
    {"tuesday_hour_2", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 2", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"tuesday_minute_2", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 2", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"tuesday_temp_3", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 3", nullptr, 0, ExposeCategory::State},
    {"tuesday_hour_3", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 3", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"tuesday_minute_3", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 3", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"tuesday_temp_4", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 4", nullptr, 0, ExposeCategory::State},
    {"tuesday_hour_4", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 4", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"tuesday_minute_4", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 4", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"tuesday_temp_5", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 5", nullptr, 0, ExposeCategory::State},
    {"tuesday_hour_5", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 5", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"tuesday_minute_5", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 5", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"tuesday_temp_6", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 6", nullptr, 0, ExposeCategory::State},
    {"tuesday_hour_6", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 6", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"tuesday_minute_6", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 6", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"tuesday_temp_7", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 7", nullptr, 0, ExposeCategory::State},
    {"tuesday_hour_7", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 7", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"tuesday_minute_7", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 7", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"tuesday_temp_8", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 8", nullptr, 0, ExposeCategory::State},
    {"tuesday_hour_8", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 8", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"tuesday_minute_8", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 8", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"tuesday_temp_9", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 9", nullptr, 0, ExposeCategory::State},
    {"tuesday_hour_9", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 9", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"tuesday_minute_9", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 9", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"wednesday_temp_1", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 1", nullptr, 0, ExposeCategory::State},
    {"wednesday_hour_1", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 1", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"wednesday_minute_1", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 1", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"wednesday_temp_2", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 2", nullptr, 0, ExposeCategory::State},
    {"wednesday_hour_2", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 2", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"wednesday_minute_2", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 2", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"wednesday_temp_3", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 3", nullptr, 0, ExposeCategory::State},
    {"wednesday_hour_3", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 3", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"wednesday_minute_3", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 3", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"wednesday_temp_4", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 4", nullptr, 0, ExposeCategory::State},
    {"wednesday_hour_4", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 4", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"wednesday_minute_4", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 4", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"wednesday_temp_5", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 5", nullptr, 0, ExposeCategory::State},
    {"wednesday_hour_5", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 5", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"wednesday_minute_5", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 5", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"wednesday_temp_6", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 6", nullptr, 0, ExposeCategory::State},
    {"wednesday_hour_6", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 6", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"wednesday_minute_6", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 6", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"wednesday_temp_7", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 7", nullptr, 0, ExposeCategory::State},
    {"wednesday_hour_7", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 7", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"wednesday_minute_7", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 7", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"wednesday_temp_8", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 8", nullptr, 0, ExposeCategory::State},
    {"wednesday_hour_8", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 8", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"wednesday_minute_8", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 8", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"wednesday_temp_9", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 9", nullptr, 0, ExposeCategory::State},
    {"wednesday_hour_9", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 9", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"wednesday_minute_9", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 9", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"thursday_temp_1", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 1", nullptr, 0, ExposeCategory::State},
    {"thursday_hour_1", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 1", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"thursday_minute_1", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 1", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"thursday_temp_2", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 2", nullptr, 0, ExposeCategory::State},
    {"thursday_hour_2", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 2", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"thursday_minute_2", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 2", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"thursday_temp_3", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 3", nullptr, 0, ExposeCategory::State},
    {"thursday_hour_3", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 3", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"thursday_minute_3", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 3", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"thursday_temp_4", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 4", nullptr, 0, ExposeCategory::State},
    {"thursday_hour_4", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 4", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"thursday_minute_4", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 4", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"thursday_temp_5", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 5", nullptr, 0, ExposeCategory::State},
    {"thursday_hour_5", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 5", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"thursday_minute_5", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 5", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"thursday_temp_6", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 6", nullptr, 0, ExposeCategory::State},
    {"thursday_hour_6", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 6", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"thursday_minute_6", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 6", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"thursday_temp_7", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 7", nullptr, 0, ExposeCategory::State},
    {"thursday_hour_7", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 7", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"thursday_minute_7", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 7", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"thursday_temp_8", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 8", nullptr, 0, ExposeCategory::State},
    {"thursday_hour_8", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 8", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"thursday_minute_8", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 8", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"thursday_temp_9", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 9", nullptr, 0, ExposeCategory::State},
    {"thursday_hour_9", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 9", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"thursday_minute_9", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 9", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"friday_temp_1", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 1", nullptr, 0, ExposeCategory::State},
    {"friday_hour_1", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 1", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"friday_minute_1", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 1", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"friday_temp_2", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 2", nullptr, 0, ExposeCategory::State},
    {"friday_hour_2", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 2", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"friday_minute_2", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 2", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"friday_temp_3", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 3", nullptr, 0, ExposeCategory::State},
    {"friday_hour_3", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 3", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"friday_minute_3", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 3", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"friday_temp_4", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 4", nullptr, 0, ExposeCategory::State},
    {"friday_hour_4", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 4", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"friday_minute_4", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 4", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"friday_temp_5", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 5", nullptr, 0, ExposeCategory::State},
    {"friday_hour_5", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 5", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"friday_minute_5", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 5", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"friday_temp_6", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 6", nullptr, 0, ExposeCategory::State},
    {"friday_hour_6", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 6", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"friday_minute_6", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 6", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"friday_temp_7", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 7", nullptr, 0, ExposeCategory::State},
    {"friday_hour_7", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 7", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"friday_minute_7", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 7", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"friday_temp_8", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 8", nullptr, 0, ExposeCategory::State},
    {"friday_hour_8", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 8", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"friday_minute_8", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 8", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"friday_temp_9", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 9", nullptr, 0, ExposeCategory::State},
    {"friday_hour_9", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 9", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"friday_minute_9", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 9", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"saturday_temp_1", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 1", nullptr, 0, ExposeCategory::State},
    {"saturday_hour_1", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 1", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"saturday_minute_1", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 1", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"saturday_temp_2", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 2", nullptr, 0, ExposeCategory::State},
    {"saturday_hour_2", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 2", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"saturday_minute_2", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 2", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"saturday_temp_3", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 3", nullptr, 0, ExposeCategory::State},
    {"saturday_hour_3", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 3", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"saturday_minute_3", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 3", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"saturday_temp_4", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 4", nullptr, 0, ExposeCategory::State},
    {"saturday_hour_4", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 4", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"saturday_minute_4", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 4", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"saturday_temp_5", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 5", nullptr, 0, ExposeCategory::State},
    {"saturday_hour_5", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 5", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"saturday_minute_5", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 5", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"saturday_temp_6", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 6", nullptr, 0, ExposeCategory::State},
    {"saturday_hour_6", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 6", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"saturday_minute_6", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 6", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"saturday_temp_7", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 7", nullptr, 0, ExposeCategory::State},
    {"saturday_hour_7", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 7", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"saturday_minute_7", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 7", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"saturday_temp_8", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 8", nullptr, 0, ExposeCategory::State},
    {"saturday_hour_8", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 8", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"saturday_minute_8", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 8", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"saturday_temp_9", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 9", nullptr, 0, ExposeCategory::State},
    {"saturday_hour_9", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 9", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"saturday_minute_9", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 9", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"sunday_temp_1", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 1", nullptr, 0, ExposeCategory::State},
    {"sunday_hour_1", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 1", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"sunday_minute_1", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 1", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"sunday_temp_2", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 2", nullptr, 0, ExposeCategory::State},
    {"sunday_hour_2", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 2", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"sunday_minute_2", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 2", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"sunday_temp_3", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 3", nullptr, 0, ExposeCategory::State},
    {"sunday_hour_3", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 3", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"sunday_minute_3", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 3", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"sunday_temp_4", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 4", nullptr, 0, ExposeCategory::State},
    {"sunday_hour_4", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 4", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"sunday_minute_4", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 4", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"sunday_temp_5", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 5", nullptr, 0, ExposeCategory::State},
    {"sunday_hour_5", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 5", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"sunday_minute_5", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 5", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"sunday_temp_6", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 6", nullptr, 0, ExposeCategory::State},
    {"sunday_hour_6", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 6", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"sunday_minute_6", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 6", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"sunday_temp_7", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 7", nullptr, 0, ExposeCategory::State},
    {"sunday_hour_7", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 7", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"sunday_minute_7", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 7", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"sunday_temp_8", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 8", nullptr, 0, ExposeCategory::State},
    {"sunday_hour_8", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 8", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"sunday_minute_8", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 8", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"sunday_temp_9", ExposeType::Numeric, Access::StateSet, "°C", "Temperature 9", nullptr, 0, ExposeCategory::State},
    {"sunday_hour_9", ExposeType::Enum, Access::StateSet, nullptr, "Hour TO for temp 9", kV_monday_hour_1, sizeof(kV_monday_hour_1) / sizeof(kV_monday_hour_1[0]), ExposeCategory::State},
    {"sunday_minute_9", ExposeType::Enum, Access::StateSet, nullptr, "Minute TO for temp 9", kV_monday_minute_1, sizeof(kV_monday_minute_1) / sizeof(kV_monday_minute_1[0]), ExposeCategory::State},
    {"away_setting", ExposeType::String, Access::StateSet, nullptr, "Away preset (object: away_preset_year … away_preset_days)", nullptr, 0, ExposeCategory::State},
    {"monday", ExposeType::String, Access::StateSet, nullptr, "Schedule monday (object: monday_temp_1 … monday_minute_8)", nullptr, 0, ExposeCategory::State},
    {"tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule tuesday (object: tuesday_temp_1 … tuesday_minute_8)", nullptr, 0, ExposeCategory::State},
    {"wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule wednesday (object: wednesday_temp_1 … wednesday_minute_8)", nullptr, 0, ExposeCategory::State},
    {"thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule thursday (object: thursday_temp_1 … thursday_minute_8)", nullptr, 0, ExposeCategory::State},
    {"friday", ExposeType::String, Access::StateSet, nullptr, "Schedule friday (object: friday_temp_1 … friday_minute_8)", nullptr, 0, ExposeCategory::State},
    {"saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule saturday (object: saturday_temp_1 … saturday_minute_8)", nullptr, 0, ExposeCategory::State},
    {"sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule sunday (object: sunday_temp_1 … sunday_minute_8)", nullptr, 0, ExposeCategory::State},
};

constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus[] = { "_TZE200_chyvmhay", "_TZE200_uiyqstza" };
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_47f6a834d481;

}  // namespace

extern const PreparedDefinition kDef_D368308_2010{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="368308_2010", .vendor="Lidl",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .tuya_time_start=1,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::lidl
