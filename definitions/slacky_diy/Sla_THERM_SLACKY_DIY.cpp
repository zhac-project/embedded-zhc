// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Slacky-DIY THERM_SLACKY_DIY_R01..R0D — Tuya floor-heating thermostats with custom firmware (W6-T7b5).
// z2m-source: slacky_diy.ts #THERM_SLACKY_DIY_R01 … #THERM_SLACKY_DIY_R0D
//
// One converter set for all thirteen, as z2m (localFromZigbeeThermostat / localToZigbeeThermostat); what differs per
// model is the exposes, the configure and four decode variants (z2m branches on model.model):
//   hvacThermostat (0x0201): z2m fz.thermostat (kFzThermostatZ2m) + fzLocal.thermostat_custom_fw — sensor 0xF000
//     (Inner / All / Outer; R0B Inner / Outer), minSetpointDeadBand 0x0019 → deadzone_temperature (raw) or, on
//     R06 / R09 / R0B / R0D, hysteresis_temperature (raw / 10), frost_protect 0xF001 / heat_protect 0xF002 /
//     eco_mode_heat_temperature 0xF004 / eco_mode_cool_temperature 0xF00B (/ 100), eco_mode 0xF003,
//     frost_protect_on_off 0xF005, sound 0xF008, led_indicator 0xF010 (1 = On), relay_type 0xF00A (1 = NO),
//     mode_child_lock 0xF00D (1 = all), 0xF009 brightness_level (R0B screen_sleep_mode), 0xF00F screen_sleep_time
//     (R0D only), schedule_mode 0xF007, external_temperature_calibration 0xF00C (/ 10);
//     weekly schedule commands → weekly_schedule (object) and schedule_<day> (text).
//   hvacUserInterfaceCfg keypadLockout → child_lock (0 UNLOCK, else LOCK; namron); hvacFanCtrl fanMode → fan_mode,
//   0xF000 → fan_control; msRelativeHumidity → humidity, 0xF005 → humidity_offset (/ 100); genLevelCtrl currentLevel
//   on endpoint 1 / 2 → brightness_day / brightness_night (endpoint names day / night).
// Writes as z2m's tzLocal: Math.round(value) × 100 (frost / heat protect, eco temperatures, humidity_offset, INT16),
// Math.round(value) (deadzone, INT8), value × 10 (hysteresis, INT8, a fraction cut as herdsman's writeInt8),
// Math.round(value) × 10 (external calibration, INT8), On / Off words (and the Bool forms), lookups as getFromLookup
// (the word, its lower or upper case); brightness_day / _night = moveToLevel on endpoint 1 / 2. Every write outside
// its wire type is refused (herdsman throws). Binary keys publish Bool (true = z2m's value_on).
// Not ported: setpoint_raise_lower and manuf_name (z2m converters without an expose), OTA. Fractional expose bounds
// (W6-H, Expose::value_decimals): R06 calibration ±9.9 step 0.1, hysteresis 0.5..10 step 0.5, setpoint step 0.5; the
// other models' 0.5 steps (setpoints, R0B / R0D hysteresis and limits) are still whole-number bounds.
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "definitions/slacky_diy/_therm.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "zhc/runtime/json_text.hpp"

namespace zhc::devices::slacky_diy {
namespace {
namespace g = ::zhc::generic;
using g::ZclAttrMap;
using g::ZclAttrRow;
using g::ZclWriteLookup;
using g::ZclWriteSpec;

// ── Decoders ────────────────────────────────────────────────────────
constexpr ZclWriteLookup kSensor3[] = {{"Inner (IN)", 0}, {"All (AL)", 1}, {"Outer (OU)", 2}};
constexpr ZclWriteLookup kSensor2[] = {{"Inner (IN)", 0}, {"Outer (OU)", 1}};
constexpr ZclWriteLookup kLevel[] = {{"Off", 0}, {"Low", 1}, {"Medium", 2}, {"High", 3}};
constexpr ZclWriteLookup kSleepMode[] = {{"Off", 0}, {"Dim", 1}, {"On", 2}};
constexpr ZclWriteLookup kSleepTime[] = {{"10s", 0}, {"20s", 1}, {"30s", 2}, {"40s", 3}, {"50s", 4}, {"60s", 5}};
constexpr ZclWriteLookup kScheduleModeIn[] = {{"Off", 0}, {"5+2", 1}, {"6+1", 2}, {"7", 3}};
constexpr std::uint8_t kBool = g::kZclAttrFlagBool;
constexpr std::uint8_t kExact = g::kZclAttrFlagBool | g::kZclAttrFlagBoolExact;          // raw 1 → value_on
constexpr std::uint8_t kNotOne = kExact | g::kZclAttrFlagInvert;                        // raw 1 → value_off
#define N(a) a, static_cast<std::uint8_t>(sizeof(a) / sizeof(a[0]))
#define THERM_ROWS(SENSOR, DEADBAND, LEVEL)                                                                     \
    {0xF000, "sensor", 1, N(SENSOR)}, DEADBAND, {0xF001, "frost_protect", 100}, {0xF002, "heat_protect", 100},   \
    {0xF003, "eco_mode", 1, nullptr, 0, kExact}, {0xF00B, "eco_mode_cool_temperature", 100},                     \
    {0xF004, "eco_mode_heat_temperature", 100}, {0xF005, "frost_protect_on_off", 1, nullptr, 0, kExact}, LEVEL,  \
    {0xF010, "led_indicator", 1, nullptr, 0, kExact}, {0xF008, "sound", 1, nullptr, 0, kExact},                  \
    {0xF00A, "relay_type", 1, nullptr, 0, kNotOne}, {0xF00D, "mode_child_lock", 1, nullptr, 0, kNotOne},         \
    {0xF007, "schedule_mode", 1, N(kScheduleModeIn)}, {0xF00C, "external_temperature_calibration", 10}
constexpr ZclAttrRow kDeadzone{0x0019, "deadzone_temperature"};
constexpr ZclAttrRow kHysteresis{0x0019, "hysteresis_temperature", 10};
constexpr ZclAttrRow kBrightnessLevel{0xF009, "brightness_level", 1, N(kLevel)};
constexpr ZclAttrRow kRowsBase[] = {THERM_ROWS(kSensor3, kDeadzone, kBrightnessLevel)};
constexpr ZclAttrRow kRowsHyst[] = {THERM_ROWS(kSensor3, kHysteresis, kBrightnessLevel)};
constexpr ZclAttrRow kRowsR0B[] = {THERM_ROWS(kSensor2, kHysteresis, (ZclAttrRow{0xF009, "screen_sleep_mode", 1, N(kSleepMode)}))};
constexpr ZclAttrRow kRowsR0D[] = {THERM_ROWS(kSensor3, kHysteresis, kBrightnessLevel),
                                   {0xF00F, "screen_sleep_time", 1, N(kSleepTime)}};
#undef THERM_ROWS
constexpr ZclAttrMap kMapBase{N(kRowsBase)};
constexpr ZclAttrMap kMapHyst{N(kRowsHyst)};
constexpr ZclAttrMap kMapR0B{N(kRowsR0B)};
constexpr ZclAttrMap kMapR0D{N(kRowsR0D)};
constexpr FzConverter kFzCustomBase = g::zcl_attr_fz("hvacThermostat", &kMapBase);
constexpr FzConverter kFzCustomHyst = g::zcl_attr_fz("hvacThermostat", &kMapHyst);
constexpr FzConverter kFzCustomR0B = g::zcl_attr_fz("hvacThermostat", &kMapR0B);
constexpr FzConverter kFzCustomR0D = g::zcl_attr_fz("hvacThermostat", &kMapR0D);

constexpr ZclAttrRow kUiRows[] = {{0x0001, "child_lock", 1, nullptr, 0, kBool}};   // 0 UNLOCK, else LOCK
constexpr ZclAttrMap kUiMap{N(kUiRows)};
constexpr FzConverter kFzChildLock = g::zcl_attr_fz("hvacUserInterfaceCfg", &kUiMap);
constexpr ZclWriteLookup kFanModes[] = {{"off", 0}, {"low", 1}, {"medium", 2}, {"high", 3}, {"on", 4}, {"auto", 5},
                                        {"smart", 6}};
constexpr ZclAttrRow kFanRows[] = {{0x0000, "fan_mode", 1, N(kFanModes)}, {0xF000, "fan_control", 1, nullptr, 0, kExact}};
constexpr ZclAttrMap kFanMap{N(kFanRows)};
constexpr FzConverter kFzFan = g::zcl_attr_fz("hvacFanCtrl", &kFanMap);
constexpr ZclAttrRow kHumidityRows[] = {{0xF005, "humidity_offset", 100}};
constexpr ZclAttrMap kHumidityMap{N(kHumidityRows)};
constexpr FzConverter kFzHumidityOffset = g::zcl_attr_fz("msRelativeHumidity", &kHumidityMap);
constexpr ZclAttrRow kDayRows[] = {{0x0000, "brightness_day"}};
constexpr ZclAttrRow kNightRows[] = {{0x0000, "brightness_night"}};
constexpr ZclAttrMap kDayMap{N(kDayRows)};
constexpr ZclAttrMap kNightMap{N(kNightRows)};
constexpr FzConverter kFzBrightnessDay = g::on_endpoint(g::zcl_attr_fz("genLevelCtrl", &kDayMap), 1);
constexpr FzConverter kFzBrightnessNight = g::on_endpoint(g::zcl_attr_fz("genLevelCtrl", &kNightMap), 2);

// ── Weekly schedule ─────────────────────────────────────────────────
constexpr const char* kDays[] = {"sunday", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday",
                                 "away_or_vacation"};   // constants.thermostatDayOfWeek

struct Transition { std::uint16_t time; bool has_heat, has_cool; std::int16_t heat, cool; };
// herdsman LIST_THERMO_TRANSITIONS read: numoftrans entries of time u16 (+ heat i16 when mode bit 0, + cool i16 when
// mode bit 1). False when the frame is short or numoftrans is over herdsman's max 10 (it throws: nothing published);
// numoftrans 0xFF is the UINT8 non-value (NaN): no transitions.
bool read_schedule(std::span<const std::uint8_t> b, std::uint8_t& days, std::uint8_t& mode, Transition* t,
                   std::size_t cap, std::size_t& n) {
    if (b.size() < 3) return false;
    n = b[0] == 0xFF ? 0 : b[0]; days = b[1]; mode = b[2];
    if (n > cap) return false;
    std::size_t at = 3;
    for (std::size_t i = 0; i < n; ++i) {
        const std::size_t need = 2 + ((mode & 1) ? 2 : 0) + ((mode & 2) ? 2 : 0);
        if (at + need > b.size()) return false;
        t[i] = Transition{static_cast<std::uint16_t>(b[at] | b[at + 1] << 8), (mode & 1) != 0, (mode & 2) != 0, 0, 0};
        at += 2;
        if (mode & 1) { t[i].heat = static_cast<std::int16_t>(b[at] | b[at + 1] << 8); at += 2; }
        if (mode & 2) { t[i].cool = static_cast<std::int16_t>(b[at] | b[at + 1] << 8); at += 2; }
    }
    return true;
}
// JS String(raw / 100): an integer over 100 printed shortest (21.5, 20, 0.07, -5.25).
int put_centi(char* p, std::size_t cap, std::int32_t raw) {
    char b[16];
    std::snprintf(b, sizeof b, "%.2f", raw / 100.0);
    char* e = b + std::strlen(b);
    while (e[-1] == '0') --e;
    if (e[-1] == '.') --e;
    *e = '\0';
    if (!std::strcmp(b, "-0")) std::strcpy(b, "0");
    return std::snprintf(p, cap, "%s", b);
}
constexpr std::size_t kMaxTransitions = 10;   // herdsman numoftrans max
// Appends with a bound; false once the buffer is full.
struct Text {
    char* b; std::size_t cap; std::size_t n = 0; bool ok = true;
    void put(int w) { if (w < 0 || n + static_cast<std::size_t>(w) >= cap) ok = false; else n += static_cast<std::size_t>(w); }
    char* at() { return b + n; }
    std::size_t room() const { return cap - n; }
};

// fz.thermostat_weekly_schedule.
bool fz_weekly_schedule(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.command_id != 0x00) return false;
    Transition t[kMaxTransitions];
    std::uint8_t days = 0, mode = 0;
    std::size_t n = 0;
    if (!read_schedule(msg.raw_body, days, mode, t, kMaxTransitions, n)) return false;
    static char buf[kTextMax + 1];   // .bss
    Text s{buf, sizeof buf};
    s.put(std::snprintf(s.at(), s.room(), "%c{\"days\":[", kJsonTextMark));
    bool first = true;
    for (int d = 0; d < 8 && s.ok; ++d)
        if (days & (1u << d)) { s.put(std::snprintf(s.at(), s.room(), "%s\"%s\"", first ? "" : ",", kDays[d])); first = false; }
    if (s.ok) s.put(std::snprintf(s.at(), s.room(), "],\"transitions\":["));
    for (std::size_t i = 0; i < n && s.ok; ++i) {
        s.put(std::snprintf(s.at(), s.room(), "%s{\"time\":%u", i ? "," : "", static_cast<unsigned>(t[i].time)));
        if (s.ok && t[i].has_heat) { s.put(std::snprintf(s.at(), s.room(), ",\"heating_setpoint\":")); if (s.ok) s.put(put_centi(s.at(), s.room(), t[i].heat)); }
        if (s.ok && t[i].has_cool) { s.put(std::snprintf(s.at(), s.room(), ",\"cooling_setpoint\":")); if (s.ok) s.put(put_centi(s.at(), s.room(), t[i].cool)); }
        if (s.ok) s.put(std::snprintf(s.at(), s.room(), "}"));
    }
    if (s.ok) s.put(std::snprintf(s.at(), s.room(), "]}"));
    if (!s.ok) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = buf;
    return out.put("weekly_schedule", v);
}
// fzLocal.thermostat_schedule: "HH:MM/<heat / 100>°C …" (heat absent: JS prints NaN) for days bits 0..6.
bool fz_schedule_text(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.command_id != self.command_id) return false;
    Transition t[kMaxTransitions];
    std::uint8_t days = 0, mode = 0;
    std::size_t n = 0;
    if (!read_schedule(msg.raw_body, days, mode, t, kMaxTransitions, n)) return false;
    static char buf[kTextMax + 1];   // .bss
    Text s{buf, sizeof buf};
    buf[0] = '\0';
    for (std::size_t i = 0; i < n && s.ok; ++i) {
        s.put(std::snprintf(s.at(), s.room(), "%s%02u:%02u/", i ? " " : "", static_cast<unsigned>(t[i].time / 60),
                            static_cast<unsigned>(t[i].time % 60)));
        if (s.ok) s.put(t[i].has_heat ? put_centi(s.at(), s.room(), t[i].heat) : std::snprintf(s.at(), s.room(), "NaN"));
        if (s.ok) s.put(std::snprintf(s.at(), s.room(), "°C"));
    }
    if (!s.ok) return false;
    static constexpr const char* kKeys[] = {"schedule_sunday", "schedule_monday", "schedule_tuesday",
                                            "schedule_wednesday", "schedule_thursday", "schedule_friday",
                                            "schedule_saturday"};
    bool any = false;
    Value v{}; v.type = ValueType::StringRef; v.str = buf;
    for (int d = 0; d < 7; ++d)
        if (days & (1u << d)) any |= out.put(kKeys[d], v);
    return any;
}

// Number.parseInt(text, 10): leading blanks, a sign, then at least one digit (the rest ignored); false for NaN.
bool parse_int_text(const char* p, double& out) {
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') ++p;
    const bool neg = *p == '-';
    if (*p == '-' || *p == '+') ++p;
    if (*p < '0' || *p > '9') return false;
    double v = 0;
    for (; *p >= '0' && *p <= '9'; ++p) v = v * 10 + (*p - '0');
    out = neg ? -v : v;
    return true;
}
// Number.parseInt(String(x), 10) of a JSON value: a number truncated, a text's leading integer.
bool js_parse_int(JsonSpan f, double& out) {
    if (json_number(f, out)) { if (!std::isfinite(out) || std::fabs(out) >= 1e21) return false; out = std::trunc(out); return true; }
    char b[32];
    return json_string(f, b, sizeof b) && parse_int_text(b, out);
}
// `a ?? b ?? c`: the first member present and not null.
bool first_member(JsonSpan o, std::initializer_list<const char*> keys, JsonSpan& out) {
    for (const char* k : keys)
        if (json_member(o, k, out) && !json_is_null(out)) return true;
    return false;
}
// A setpoint: typeof number → Math.round(v * 100), INT16. Anything else z2m would hand to herdsman raw: refused.
bool setpoint_of(JsonSpan f, std::int16_t& out) {
    double d;
    if (!json_number(f, d) || !std::isfinite(d)) return false;
    d = std::floor(d * 100 + 0.5);
    if (!(d >= -32768 && d <= 32767)) return false;
    out = static_cast<std::int16_t>(d);
    return true;
}
// transitionTime: minutes (UINT16, a fraction cut), "HH:MM" or {hour, minute}.
bool time_of(JsonSpan f, std::uint16_t& out) {
    double d = 0;
    if (f.kind() == '"') {
        char b[32];
        if (!json_string(f, b, sizeof b)) return false;
        char* colon = std::strchr(b, ':');
        if (!colon || std::strchr(colon + 1, ':')) return false;   // split(":").length === 2
        b[colon - b] = '\0';
        double h, m;
        if (!parse_int_text(b, h) || !parse_int_text(colon + 1, m)) return false;
        d = h * 60 + m;
    } else if (f.kind() == '{') {
        JsonSpan h{}, m{};
        double hv, mv;
        if (!json_member(f, "hour", h) || json_is_null(h) || !json_member(f, "minute", m) || json_is_null(m) ||
            !js_parse_int(h, hv) || !js_parse_int(m, mv))
            return false;
        d = hv * 60 + mv;
    } else if (!json_number(f, d) || !std::isfinite(d)) {
        return false;
    }
    if (!(d >= 0 && d <= 65535)) return false;
    out = static_cast<std::uint16_t>(std::trunc(d));
    return true;
}
int day_bit(const char* s) {
    char low[24];
    std::size_t i = 0;
    for (; s[i] && i + 1 < sizeof low; ++i) low[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(s[i])));
    if (s[i]) return -1;
    low[i] = '\0';
    for (int d = 0; d < 8; ++d)
        if (!std::strcmp(low, kDays[d])) return d;
    return -1;
}
// tz.thermostat_weekly_schedule → setWeeklySchedule {numoftrans, dayofweek, mode, transitions} (default response).
// Refused (z2m would send a wrong frame or none): not an object, transitions not a list or > 10 (herdsman numoftrans
// max), a transition that is not an object / lacks a time / has a setpoint that is no number, setpoints missing on
// some transitions, an unknown day, a day list that is neither a list nor a text.
bool tz_weekly_schedule(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                        std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    JsonSpan o{}, tr{};
    if (v.type != ValueType::StringRef || !v.str || !json_parse(v.str, kTextMax + 1, o) || o.kind() != '{' ||
        !json_member(o, "transitions", tr) || tr.kind() != '[')
        return false;
    const std::size_t count = json_count(tr);
    if (count > 10) return false;
    Transition t[10] = {};
    std::uint8_t mode = 0;
    for (std::size_t i = 0; i < count; ++i) {
        JsonSpan e{}, f{};
        if (!json_at(tr, i, e) || e.kind() != '{') return false;
        if (first_member(e, {"heatSetpoint", "heat_setpoint"}, f)) {
            if (!setpoint_of(f, t[i].heat)) return false;
            t[i].has_heat = true;
            mode |= 1;
        }
        if (first_member(e, {"coolSetpoint", "cool_setpoint"}, f)) {
            if (!setpoint_of(f, t[i].cool)) return false;
            t[i].has_cool = true;
            mode |= 2;
        }
        if (!first_member(e, {"transitionTime", "transition_time", "time"}, f) || !time_of(f, t[i].time)) return false;
    }
    for (std::size_t i = 0; i < count; ++i)
        if (((mode & 1) && !t[i].has_heat) || ((mode & 2) && !t[i].has_cool)) return false;
    std::uint8_t days = 0;
    JsonSpan d{};
    if (json_member(o, "dayofweek", d) && !json_is_null(d)) {
        char b[24];
        if (d.kind() == '"') {
            const int bit = json_string(d, b, sizeof b) ? day_bit(b) : -1;
            if (bit < 0) return false;
            days = static_cast<std::uint8_t>(1u << bit);
        } else if (d.kind() == '[') {
            JsonSpan e{}, f{};
            for (std::size_t i = 0; json_at(d, i, e); ++i) {
                if (e.kind() == '{') { if (!json_member(e, "day", f) || json_is_null(f)) return false; e = f; }
                const int bit = json_string(e, b, sizeof b) ? day_bit(b) : -1;
                if (bit < 0) return false;
                days = static_cast<std::uint8_t>(days | 1u << bit);
            }
        } else {
            return false;
        }
    }
    const std::size_t per = 2 + ((mode & 1) ? 2 : 0) + ((mode & 2) ? 2 : 0);
    const std::size_t len = 6 + count * per;
    if (out.size() < len) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = 0x01;   // TSN patched by the sender
    out[3] = static_cast<std::uint8_t>(count); out[4] = days; out[5] = mode;
    std::size_t at = 6;
    for (std::size_t i = 0; i < count; ++i) {
        out[at++] = static_cast<std::uint8_t>(t[i].time); out[at++] = static_cast<std::uint8_t>(t[i].time >> 8);
        if (mode & 1) { out[at++] = static_cast<std::uint8_t>(t[i].heat); out[at++] = static_cast<std::uint8_t>(static_cast<std::uint16_t>(t[i].heat) >> 8); }
        if (mode & 2) { out[at++] = static_cast<std::uint8_t>(t[i].cool); out[at++] = static_cast<std::uint8_t>(static_cast<std::uint16_t>(t[i].cool) >> 8); }
    }
    n = at;
    return true;
}

// ── Writers ─────────────────────────────────────────────────────────
// A number written as tzLocal does: kRoundScale = Math.round(value) × scale, kScaleCut = value × scale (the
// fraction cut by herdsman's writeInt8 after its range check). assertNumber: numbers only.
enum class Rounding : std::uint8_t { RoundScale, ScaleCut };
struct NumWrite { ZclWriteSpec spec; double scale; Rounding rounding; };
bool tz_num_write(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* p = static_cast<const NumWrite*>(self.user_config);
    double d;
    if (in.type == ValueType::Float) d = g::float_as_decimal(in.f);
    else if (in.type == ValueType::Int) d = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint) d = static_cast<double>(in.u);
    else return false;
    if (!std::isfinite(d)) return false;
    d = p->rounding == Rounding::RoundScale ? std::floor(d + 0.5) * p->scale : d * p->scale;
    const double hi = p->spec.attr_type == 0x28 ? 127 : 32767;   // INT8 / INT16
    if (!(d >= -hi - 1 && d <= hi)) return false;
    Value v{};
    v.type = ValueType::Int;
    v.i = static_cast<std::int64_t>(std::trunc(d));
    TzConverter inner = self;
    inner.user_config = &p->spec;
    return g::tz_zcl_write_attr(key, v, inner, def, ctx, out, n);
}
constexpr TzConverter num_tz(const char* cluster, std::uint16_t cluster_id, const NumWrite* p) {
    TzConverter c = g::zcl_write_tz(cluster, cluster_id, &p->spec);
    c.fn = tz_num_write;
    c.user_config = p;
    return c;
}
// utils.getFromLookup: the text as given, in lower case or in upper case; a number names a label spelled as it.
bool tz_lookup_write(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                     RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* s = static_cast<const ZclWriteSpec*>(self.user_config);
    char b[32];
    if (in.type == ValueType::StringRef && in.str) {
        if (::strnlen(in.str, sizeof b) >= sizeof b) return false;
        std::strcpy(b, in.str);
    } else if (in.type == ValueType::Uint) {
        std::snprintf(b, sizeof b, "%llu", static_cast<unsigned long long>(in.u));
    } else if (in.type == ValueType::Int) {
        std::snprintf(b, sizeof b, "%lld", static_cast<long long>(in.i));
    } else {
        return false;
    }
    char low[32], up[32];
    for (std::size_t i = 0;; ++i) {
        low[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(b[i])));
        up[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(b[i])));
        if (!b[i]) break;
    }
    for (const char* k : {static_cast<const char*>(b), static_cast<const char*>(low), static_cast<const char*>(up)})
        for (std::uint8_t i = 0; i < s->lookup_count; ++i)
            if (!std::strcmp(k, s->lookup[i].label)) {
                Value v{};
                v.type = ValueType::Uint;
                v.u = s->lookup[i].value;
                ZclWriteSpec raw = *s;
                raw.lookup = nullptr;
                raw.lookup_count = 0;
                raw.flags = static_cast<std::uint16_t>(raw.flags & ~(g::kZclWriteModeMask | g::kZclWriteOnSecond));
                TzConverter inner = self;
                inner.user_config = &raw;
                return g::tz_zcl_write_attr(key, v, inner, def, ctx, out, n);
            }
    return false;
}
constexpr TzConverter lookup_tz(const char* cluster, std::uint16_t cluster_id, const ZclWriteSpec* s) {
    TzConverter c = g::zcl_write_tz(cluster, cluster_id, s);
    c.fn = tz_lookup_write;
    return c;
}
// tzLocal.display_brightness: moveToLevel {level, transtime 0, optionsMask 0, optionsOverride 0} on the key's endpoint
// (default response asked). herdsman writeUInt8: 0..255, a fraction cut.
bool tz_display_brightness(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                           RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double d;
    if (in.type == ValueType::Float) d = in.f;
    else if (in.type == ValueType::Int) d = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint) d = static_cast<double>(in.u);
    else return false;
    if (!(d >= 0 && d <= 255) || out.size() < 8) return false;
    const std::uint8_t f[] = {0x01, 0x00, 0x00, static_cast<std::uint8_t>(d), 0x00, 0x00, 0x00, 0x00};
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
constexpr TzConverter brightness_tz(const char* key, std::uint8_t ep) {
    return TzConverter{.key = key, .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x00,
                       .fn = tz_display_brightness, .user_config = nullptr, .endpoint = ep};
}

constexpr ZclWriteLookup kLock[] = {{"LOCK", 1}, {"UNLOCK", 0}};
constexpr ZclWriteLookup kOnOff[] = {{"On", 1}, {"Off", 0}};
constexpr ZclWriteLookup kRelay[] = {{"NC", 0}, {"NO", 1}};          // value_on NC; z2m Number(value === "NO")
constexpr ZclWriteLookup kKeyLock[] = {{"partial", 0}, {"all", 1}};  // value_on partial; Number(value === "all")
constexpr ZclWriteLookup kReset[] = {{"Default", 1}};
constexpr ZclWriteLookup kScheduleModeOut[] = {{"off", 0}, {"5+2", 1}, {"6+1", 2}, {"7", 3}};
constexpr ZclWriteSpec kChildLockSpec{"child_lock", 0x0001, 0x30, 0, N(kLock)};
constexpr ZclWriteSpec kEcoModeSpec{"eco_mode", 0xF003, 0x30, 0, N(kOnOff)};
constexpr ZclWriteSpec kFrostOnOffSpec{"frost_protect_on_off", 0xF005, 0x10, 0, N(kOnOff)};
constexpr ZclWriteSpec kSoundSpec{"sound", 0xF008, 0x10, 0, N(kOnOff)};
constexpr ZclWriteSpec kLedSpec{"led_indicator", 0xF010, 0x10, 0, N(kOnOff)};
constexpr ZclWriteSpec kRelaySpec{"relay_type", 0xF00A, 0x10, 0, N(kRelay)};
constexpr ZclWriteSpec kKeyLockSpec{"mode_child_lock", 0xF00D, 0x10, 0, N(kKeyLock)};
constexpr ZclWriteSpec kFanControlSpec{"fan_control", 0xF000, 0x10, 0, N(kOnOff)};
constexpr ZclWriteSpec kSensor3Spec{"sensor", 0xF000, 0x30, 0, N(kSensor3)};
constexpr ZclWriteSpec kSensor2Spec{"sensor", 0xF000, 0x30, 0, N(kSensor2)};
constexpr ZclWriteSpec kLevelSpec{"brightness_level", 0xF009, 0x30, 0, N(kLevel)};
constexpr ZclWriteSpec kSleepModeSpec{"screen_sleep_mode", 0xF009, 0x30, 0, N(kSleepMode)};
constexpr ZclWriteSpec kSleepTimeSpec{"screen_sleep_time", 0xF00F, 0x30, 0, N(kSleepTime)};
constexpr ZclWriteSpec kScheduleModeSpec{"schedule_mode", 0xF007, 0x30, 0, N(kScheduleModeOut)};
constexpr ZclWriteSpec kResetSpec{"settings_reset", 0xF006, 0x10, 0, N(kReset)};
constexpr ZclWriteSpec kFanModeSpec{"fan_mode", 0x0000, 0x30, 0, N(kFanModes)};
constexpr NumWrite kWDeadzone{{"deadzone_temperature", 0x0019, 0x28, 0, nullptr, 0}, 1, Rounding::RoundScale};
constexpr NumWrite kWHysteresis{{"hysteresis_temperature", 0x0019, 0x28, 0, nullptr, 0}, 10, Rounding::ScaleCut};
constexpr NumWrite kFrost{{"frost_protect", 0xF001, 0x29, 0, nullptr, 0}, 100, Rounding::RoundScale};
constexpr NumWrite kHeat{{"heat_protect", 0xF002, 0x29, 0, nullptr, 0}, 100, Rounding::RoundScale};
constexpr NumWrite kEcoCool{{"eco_mode_cool_temperature", 0xF00B, 0x29, 0, nullptr, 0}, 100, Rounding::RoundScale};
constexpr NumWrite kEcoHeat{{"eco_mode_heat_temperature", 0xF004, 0x29, 0, nullptr, 0}, 100, Rounding::RoundScale};
constexpr NumWrite kExtCal{{"external_temperature_calibration", 0xF00C, 0x28, 0, nullptr, 0}, 10, Rounding::RoundScale};
constexpr NumWrite kHumidityOffset{{"humidity_offset", 0xF005, 0x29, 0, nullptr, 0}, 100, Rounding::RoundScale};
#undef N

constexpr TzConverter kTzChildLock = g::binary_write_tz("hvacUserInterfaceCfg", 0x0204, &kChildLockSpec);
constexpr TzConverter kTzBinary[] = {
    g::binary_write_tz("hvacThermostat", 0x0201, &kEcoModeSpec),
    g::binary_write_tz("hvacThermostat", 0x0201, &kFrostOnOffSpec),
    g::binary_write_tz("hvacThermostat", 0x0201, &kSoundSpec),
    g::binary_write_tz("hvacThermostat", 0x0201, &kLedSpec),
    g::binary_write_tz("hvacThermostat", 0x0201, &kRelaySpec),
    g::binary_write_tz("hvacThermostat", 0x0201, &kKeyLockSpec),
    g::binary_write_tz("hvacFanCtrl", 0x0202, &kFanControlSpec),
};
constexpr TzConverter kTzLookup[] = {
    lookup_tz("hvacThermostat", 0x0201, &kLevelSpec),
    lookup_tz("hvacThermostat", 0x0201, &kSleepModeSpec),
    lookup_tz("hvacThermostat", 0x0201, &kSleepTimeSpec),
    lookup_tz("hvacThermostat", 0x0201, &kScheduleModeSpec),
    lookup_tz("hvacThermostat", 0x0201, &kResetSpec),
    lookup_tz("hvacFanCtrl", 0x0202, &kFanModeSpec),
};
constexpr TzConverter kTzSensor3 = lookup_tz("hvacThermostat", 0x0201, &kSensor3Spec);
constexpr TzConverter kTzSensor2 = lookup_tz("hvacThermostat", 0x0201, &kSensor2Spec);
constexpr TzConverter kTzNum[] = {
    num_tz("hvacThermostat", 0x0201, &kWDeadzone), num_tz("hvacThermostat", 0x0201, &kWHysteresis),
    num_tz("hvacThermostat", 0x0201, &kFrost),     num_tz("hvacThermostat", 0x0201, &kHeat),
    num_tz("hvacThermostat", 0x0201, &kEcoCool),   num_tz("hvacThermostat", 0x0201, &kEcoHeat),
    num_tz("hvacThermostat", 0x0201, &kExtCal),    num_tz("msRelativeHumidity", 0x0405, &kHumidityOffset),
};
constexpr TzConverter kTzBrightness[] = {brightness_tz("brightness_day", 1), brightness_tz("brightness_night", 2)};

}  // namespace

extern const FzConverter kFzSlackyWeeklySchedule{
    .family = FrameFamily::Zcl, .cluster = "hvacThermostat", .type_mask = type_bit(MessageType::Command),
    .command_id = 0x00, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ServerToClient, .fn = {.zcl_fn = fz_weekly_schedule},
    .user_config = nullptr};
extern const FzConverter kFzSlackyScheduleText{
    .family = FrameFamily::Zcl, .cluster = "hvacThermostat", .type_mask = type_bit(MessageType::Command),
    .command_id = 0x00, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ServerToClient, .fn = {.zcl_fn = fz_schedule_text},
    .user_config = nullptr};
extern const FzConverter kFzSlackyScheduleTextC2S{
    .family = FrameFamily::Zcl, .cluster = "hvacThermostat", .type_mask = type_bit(MessageType::Command),
    .command_id = 0x01, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ClientToServer, .fn = {.zcl_fn = fz_schedule_text},
    .user_config = nullptr};
extern const TzConverter kTzSlackyWeeklySchedule{.key = "weekly_schedule", .cluster = "hvacThermostat",
                                                 .cluster_id = 0x0201, .command_id = 0x01, .fn = tz_weekly_schedule,
                                                 .user_config = nullptr};

namespace {
#define THERM_FZ(CUSTOM)                                                                                         \
    &::zhc::generic::kFzHumidity, &::zhc::generic::kFzThermostatZ2m, &kFzFan, &kFzChildLock,                      \
    &kFzSlackyWeeklySchedule, &CUSTOM, &kFzSlackyScheduleText, &kFzSlackyScheduleTextC2S, &kFzBrightnessDay,      \
    &kFzBrightnessNight, &kFzHumidityOffset
const FzConverter* const kFzBase[] = {THERM_FZ(kFzCustomBase)};
const FzConverter* const kFzHyst[] = {THERM_FZ(kFzCustomHyst)};
const FzConverter* const kFzR0B[] = {THERM_FZ(kFzCustomR0B)};
const FzConverter* const kFzR0D[] = {THERM_FZ(kFzCustomR0D)};
#undef THERM_FZ
#define THERM_TZ(SENSOR)                                                                                         \
    &::zhc::generic::kTzThermostatSystemModeZ2m, &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,           \
    &::zhc::generic::kTzThermostatLocalTemperatureCalibrationInt8, &::zhc::generic::kTzMinHeatSetpointLimit,          \
    &::zhc::generic::kTzMaxHeatSetpointLimit, &::zhc::generic::kTzThermostatProgrammingOperationMode,             \
    &kTzChildLock, &kTzSlackyWeeklySchedule, &kTzLookup[5], &kTzBrightness[0], &kTzBrightness[1], &SENSOR,       \
    &kTzNum[0], &kTzNum[1], &kTzNum[2], &kTzNum[3], &kTzBinary[0], &kTzNum[4], &kTzNum[5], &kTzBinary[1],          \
    &kTzLookup[0], &kTzLookup[1], &kTzLookup[2], &kTzBinary[3], &kTzBinary[2], &kTzBinary[4], &kTzLookup[3],     \
    &kTzLookup[4], &kTzNum[6], &kTzBinary[5], &kTzBinary[6], &kTzNum[7]
const TzConverter* const kTzAll[] = {THERM_TZ(kTzSensor3)};
const TzConverter* const kTzR0B[] = {THERM_TZ(kTzSensor2)};
#undef THERM_TZ

// ── THERM_SLACKY_DIY_R01 ──
constexpr const char* kER01_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER01_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER01_system_mode[] = {"off", "heat"};
constexpr const char* kER01_running_state[] = {"idle", "heat"};
constexpr const char* kModelsR01[] = {"Tuya_Thermostat_r01"};
constexpr Expose kExpR01[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER01_programming_operation_mode, sizeof(kER01_programming_operation_mode) / sizeof(kER01_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER01_sensor, sizeof(kER01_sensor) / sizeof(kER01_sensor[0])},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 1},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER01_system_mode, sizeof(kER01_system_mode) / sizeof(kER01_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER01_running_state, sizeof(kER01_running_state) / sizeof(kER01_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Schedule for the working week", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR01[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}};
constexpr ReportingSpec kRepR01[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR01_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR01_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR01_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR01_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR01_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR01[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR01_0, sizeof(kReadR01_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR01_1, sizeof(kReadR01_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR01_2, sizeof(kReadR01_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR01_3, sizeof(kReadR01_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR01_4, sizeof(kReadR01_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R02 ──
constexpr const char* kER02_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER02_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER02_system_mode[] = {"off", "heat"};
constexpr const char* kER02_running_state[] = {"idle", "heat"};
constexpr const char* kModelsR02[] = {"Tuya_Thermostat_r02"};
constexpr Expose kExpR02[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER02_programming_operation_mode, sizeof(kER02_programming_operation_mode) / sizeof(kER02_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER02_sensor, sizeof(kER02_sensor) / sizeof(kER02_sensor[0])},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"frost_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against minimum freezing temperature", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"heat_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against maximum heating temperature", nullptr, 0, ExposeCategory::State, 25, 70, 1},
    {"outdoor_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured from the floor outer sensor", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER02_system_mode, sizeof(kER02_system_mode) / sizeof(kER02_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER02_running_state, sizeof(kER02_running_state) / sizeof(kER02_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Monday's schedule", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, "Tuesday's schedule", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, "Wednesday's schedule", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, "Thursday's schedule", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, "Friday's schedule", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR02[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}};
constexpr ReportingSpec kRepR02[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR02_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR02_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR02_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR02_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR02_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR02[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR02_0, sizeof(kReadR02_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR02_1, sizeof(kReadR02_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR02_2, sizeof(kReadR02_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR02_3, sizeof(kReadR02_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR02_4, sizeof(kReadR02_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R03 ──
constexpr const char* kER03_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER03_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER03_system_mode[] = {"off", "heat"};
constexpr const char* kER03_running_state[] = {"idle", "heat"};
constexpr const char* kModelsR03[] = {"Tuya_Thermostat_r03"};
constexpr Expose kExpR03[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER03_programming_operation_mode, sizeof(kER03_programming_operation_mode) / sizeof(kER03_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER03_sensor, sizeof(kER03_sensor) / sizeof(kER03_sensor[0])},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"frost_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against minimum freezing temperature", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"heat_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against maximum heating temperature", nullptr, 0, ExposeCategory::State, 25, 70, 1},
    {"brightness_day", ExposeType::Numeric, Access::StateSet, nullptr, "Screen brightness 06:00 - 22:00", nullptr, 0, ExposeCategory::State, 0, 8, 0},
    {"brightness_night", ExposeType::Numeric, Access::StateSet, nullptr, "Screen brightness 22:00 - 06:00", nullptr, 0, ExposeCategory::State, 0, 8, 0},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/Off Eco Mode", nullptr, 0},
    {"eco_mode_heat_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Set heat temperature in eco mode", nullptr, 0, ExposeCategory::State, 5, 45, 1},
    {"outdoor_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured from the floor outer sensor", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER03_system_mode, sizeof(kER03_system_mode) / sizeof(kER03_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER03_running_state, sizeof(kER03_running_state) / sizeof(kER03_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Monday's schedule", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, "Tuesday's schedule", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, "Wednesday's schedule", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, "Thursday's schedule", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, "Friday's schedule", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR03[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}, {1, 0x0008}, {2, 0x0008}};
constexpr ReportingSpec kRepR03[] = {
    {1, 0x0008, 0x0000, 0x20, 0, 3600, 0, 0},
    {2, 0x0008, 0x0000, 0x20, 0, 3600, 0, 0},
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF003, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0xF004, 0x29, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR03_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR03_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR03_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR03_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR03_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR03[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR03_0, sizeof(kReadR03_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR03_1, sizeof(kReadR03_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR03_2, sizeof(kReadR03_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR03_3, sizeof(kReadR03_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR03_4, sizeof(kReadR03_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R04 ──
constexpr const char* kER04_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER04_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER04_system_mode[] = {"off", "heat"};
constexpr const char* kER04_running_state[] = {"idle", "heat"};
constexpr const char* kModelsR04[] = {"Tuya_Thermostat_r04"};
constexpr Expose kExpR04[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER04_programming_operation_mode, sizeof(kER04_programming_operation_mode) / sizeof(kER04_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER04_sensor, sizeof(kER04_sensor) / sizeof(kER04_sensor[0])},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"frost_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against minimum freezing temperature", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"heat_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against maximum heating temperature", nullptr, 0, ExposeCategory::State, 25, 70, 1},
    {"brightness_day", ExposeType::Numeric, Access::StateSet, nullptr, "Screen brightness", nullptr, 0, ExposeCategory::State, 0, 9, 0},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/Off Eco Mode", nullptr, 0},
    {"eco_mode_heat_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Set heat temperature in eco mode", nullptr, 0, ExposeCategory::State, 5, 45, 1},
    {"outdoor_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured from the floor outer sensor", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER04_system_mode, sizeof(kER04_system_mode) / sizeof(kER04_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER04_running_state, sizeof(kER04_running_state) / sizeof(kER04_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Monday's schedule", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, "Tuesday's schedule", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, "Wednesday's schedule", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, "Thursday's schedule", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, "Friday's schedule", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR04[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}, {1, 0x0008}};
constexpr ReportingSpec kRepR04[] = {
    {1, 0x0008, 0x0000, 0x20, 0, 3600, 0, 0},
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF003, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0xF004, 0x29, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR04_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR04_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR04_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR04_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR04_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR04[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR04_0, sizeof(kReadR04_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR04_1, sizeof(kReadR04_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR04_2, sizeof(kReadR04_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR04_3, sizeof(kReadR04_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR04_4, sizeof(kReadR04_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R05 ──
constexpr const char* kER05_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER05_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER05_system_mode[] = {"off", "heat"};
constexpr const char* kER05_running_state[] = {"idle", "heat"};
constexpr const char* kModelsR05[] = {"Tuya_Thermostat_r05"};
constexpr Expose kExpR05[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER05_programming_operation_mode, sizeof(kER05_programming_operation_mode) / sizeof(kER05_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER05_sensor, sizeof(kER05_sensor) / sizeof(kER05_sensor[0])},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"heat_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against maximum heating temperature", nullptr, 0, ExposeCategory::State, 25, 70, 1},
    {"outdoor_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured from the floor outer sensor", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER05_system_mode, sizeof(kER05_system_mode) / sizeof(kER05_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER05_running_state, sizeof(kER05_running_state) / sizeof(kER05_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Monday's schedule", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, "Tuesday's schedule", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, "Wednesday's schedule", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, "Thursday's schedule", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, "Friday's schedule", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR05[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}};
constexpr ReportingSpec kRepR05[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR05_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR05_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR05_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR05_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR05_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR05[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR05_0, sizeof(kReadR05_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR05_1, sizeof(kReadR05_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR05_2, sizeof(kReadR05_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR05_3, sizeof(kReadR05_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR05_4, sizeof(kReadR05_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R06 ──
constexpr const char* kER06_brightness_level[] = {"Off", "Low", "Medium", "High"};
constexpr const char* kER06_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER06_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER06_system_mode[] = {"off", "heat"};
constexpr const char* kER06_running_state[] = {"idle", "heat"};
constexpr const char* kER06_schedule_mode[] = {"Off", "5+2", "6+1", "7"};
constexpr const char* kER06_settings_reset[] = {"Default"};
constexpr const char* kModelsR06[] = {"Tuya_Thermostat_r06"};
constexpr Expose kExpR06[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"sound", ExposeType::Binary, Access::StateSet, nullptr, "Sound On/Off", nullptr, 0},
    {"relay_type", ExposeType::Binary, Access::StateSet, nullptr, "Relay type NC/NO", nullptr, 0},
    {"brightness_level", ExposeType::Enum, Access::StateSet, nullptr, "Screen brightness", kER06_brightness_level, sizeof(kER06_brightness_level) / sizeof(kER06_brightness_level[0])},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER06_programming_operation_mode, sizeof(kER06_programming_operation_mode) / sizeof(kER06_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER06_sensor, sizeof(kER06_sensor) / sizeof(kER06_sensor[0])},
    {"hysteresis_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 5, 100, 5, 1},   // 0.5..10 step 0.5
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 95, 1},
    {"frost_protect_on_off", ExposeType::Binary, Access::StateSet, nullptr, "Frost protection", nullptr, 0},
    {"heat_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against maximum heating temperature", nullptr, 0, ExposeCategory::State, 35, 60, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},   // 5..45 step 0.5
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -99, 99, 1, 1},   // -9.9..9.9 step 0.1
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER06_system_mode, sizeof(kER06_system_mode) / sizeof(kER06_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER06_running_state, sizeof(kER06_running_state) / sizeof(kER06_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Schedule for the working week", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Weekend schedule", nullptr, 0},
    {"schedule_mode", ExposeType::Enum, Access::StateSet, nullptr, "Schedule mode", kER06_schedule_mode, sizeof(kER06_schedule_mode) / sizeof(kER06_schedule_mode[0])},
    {"settings_reset", ExposeType::Enum, Access::Set, nullptr, "Default settings", kER06_settings_reset, sizeof(kER06_settings_reset) / sizeof(kER06_settings_reset[0])},
};
constexpr BindingSpec kBindR06[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}};
constexpr ReportingSpec kRepR06[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF005, 0x10, 0, 3600, 0, 0},
    {1, 0x0201, 0xF008, 0x10, 0, 3600, 0, 0},
    {1, 0x0201, 0xF00A, 0x10, 0, 3600, 0, 0},
    {1, 0x0201, 0xF009, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0xF007, 0x30, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR06_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR06_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR06_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR06_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR06_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR06[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR06_0, sizeof(kReadR06_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR06_1, sizeof(kReadR06_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR06_2, sizeof(kReadR06_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR06_3, sizeof(kReadR06_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR06_4, sizeof(kReadR06_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R07 ──
constexpr const char* kER07_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER07_system_mode[] = {"off", "heat", "cool", "fan_only"};
constexpr const char* kER07_running_state[] = {"idle", "heat", "cool", "fan_only"};
constexpr const char* kER07_fan_mode[] = {"low", "medium", "high", "auto"};
constexpr const char* kModelsR07[] = {"Tuya_Thermostat_r07"};
constexpr Expose kExpR07[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER07_programming_operation_mode, sizeof(kER07_programming_operation_mode) / sizeof(kER07_programming_operation_mode[0])},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/Off Eco Mode", nullptr, 0},
    {"eco_mode_cool_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Set cool temperature in eco mode", nullptr, 0, ExposeCategory::State, 10, 30, 1},
    {"eco_mode_heat_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Set heat temperature in eco mode", nullptr, 0, ExposeCategory::State, 10, 30, 1},
    {"fan_control", ExposeType::Binary, Access::StateSet, nullptr, "On/Off Fan Control", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER07_system_mode, sizeof(kER07_system_mode) / sizeof(kER07_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER07_running_state, sizeof(kER07_running_state) / sizeof(kER07_running_state[0])},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the fan", kER07_fan_mode, sizeof(kER07_fan_mode) / sizeof(kER07_fan_mode[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Monday's schedule", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, "Tuesday's schedule", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, "Wednesday's schedule", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, "Thursday's schedule", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, "Friday's schedule", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR07[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}};
constexpr ReportingSpec kRepR07[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF003, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0xF004, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF00B, 0x29, 0, 3600, 0, 0},
    {1, 0x0202, 0xF000, 0x10, 0, 3600, 0, 0},
    {1, 0x0202, 0x0000, 0x30, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR07_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR07_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR07_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR07_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR07_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR07[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR07_0, sizeof(kReadR07_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR07_1, sizeof(kReadR07_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR07_2, sizeof(kReadR07_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR07_3, sizeof(kReadR07_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR07_4, sizeof(kReadR07_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R08 ──
constexpr const char* kER08_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER08_system_mode[] = {"off", "heat"};
constexpr const char* kER08_running_state[] = {"idle", "heat"};
constexpr const char* kModelsR08[] = {"Tuya_Thermostat_r08"};
constexpr Expose kExpR08[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER08_programming_operation_mode, sizeof(kER08_programming_operation_mode) / sizeof(kER08_programming_operation_mode[0])},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/Off Sleep Mode", nullptr, 0},
    {"external_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "External temperature calibration", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER08_system_mode, sizeof(kER08_system_mode) / sizeof(kER08_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER08_running_state, sizeof(kER08_running_state) / sizeof(kER08_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Schedule for the working week", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR08[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}};
constexpr ReportingSpec kRepR08[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF003, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0xF00C, 0x28, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR08_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR08_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR08_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR08_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR08_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR08[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR08_0, sizeof(kReadR08_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR08_1, sizeof(kReadR08_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR08_2, sizeof(kReadR08_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR08_3, sizeof(kReadR08_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR08_4, sizeof(kReadR08_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R09 ──
constexpr const char* kER09_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER09_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER09_system_mode[] = {"off", "heat"};
constexpr const char* kER09_running_state[] = {"idle", "heat"};
constexpr const char* kER09_settings_reset[] = {"Default"};
constexpr const char* kModelsR09[] = {"Tuya_Thermostat_r09"};
constexpr Expose kExpR09[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"mode_child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Child lock mode - all/partial", nullptr, 0},
    {"relay_type", ExposeType::Binary, Access::StateSet, nullptr, "Relay type NC/NO", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER09_programming_operation_mode, sizeof(kER09_programming_operation_mode) / sizeof(kER09_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER09_sensor, sizeof(kER09_sensor) / sizeof(kER09_sensor[0])},
    {"hysteresis_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 1, 5, 0},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"frost_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against minimum freezing temperature", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"heat_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against maximum heating temperature", nullptr, 0, ExposeCategory::State, 25, 70, 1},
    {"brightness_day", ExposeType::Numeric, Access::StateSet, nullptr, "Screen brightness 06:00 - 22:00", nullptr, 0, ExposeCategory::State, 0, 8, 0},
    {"brightness_night", ExposeType::Numeric, Access::StateSet, nullptr, "Screen brightness 22:00 - 06:00", nullptr, 0, ExposeCategory::State, 0, 8, 0},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/Off Sleep Mode", nullptr, 0},
    {"eco_mode_heat_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Set heat temperature in eco mode", nullptr, 0, ExposeCategory::State, 5, 45, 1},
    {"external_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "External temperature calibration", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"outdoor_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured from the floor outer sensor", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER09_system_mode, sizeof(kER09_system_mode) / sizeof(kER09_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER09_running_state, sizeof(kER09_running_state) / sizeof(kER09_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Monday's schedule", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, "Tuesday's schedule", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, "Wednesday's schedule", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, "Thursday's schedule", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, "Friday's schedule", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
    {"settings_reset", ExposeType::Enum, Access::Set, nullptr, "Default settings", kER09_settings_reset, sizeof(kER09_settings_reset) / sizeof(kER09_settings_reset[0])},
};
constexpr BindingSpec kBindR09[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}, {1, 0x0008}, {2, 0x0008}};
constexpr ReportingSpec kRepR09[] = {
    {1, 0x0008, 0x0000, 0x20, 0, 3600, 0, 0},
    {2, 0x0008, 0x0000, 0x20, 0, 3600, 0, 0},
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF00A, 0x10, 0, 3600, 0, 0},
    {1, 0x0201, 0xF003, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0xF00C, 0x28, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR09_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR09_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR09_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR09_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0, 0x0D, 0xF0};
constexpr std::uint8_t kReadR09_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR09[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR09_0, sizeof(kReadR09_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR09_1, sizeof(kReadR09_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR09_2, sizeof(kReadR09_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR09_3, sizeof(kReadR09_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR09_4, sizeof(kReadR09_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R0A ──
constexpr const char* kER0A_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER0A_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER0A_system_mode[] = {"off", "heat"};
constexpr const char* kER0A_running_state[] = {"idle", "heat"};
constexpr const char* kModelsR0A[] = {"Tuya_Thermostat_r0A"};
constexpr Expose kExpR0A[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER0A_programming_operation_mode, sizeof(kER0A_programming_operation_mode) / sizeof(kER0A_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER0A_sensor, sizeof(kER0A_sensor) / sizeof(kER0A_sensor[0])},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 0, 20, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 20, 50, 1},
    {"heat_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against maximum heating temperature", nullptr, 0, ExposeCategory::State, 25, 70, 1},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/Off Eco Mode", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 1, 50, 1},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER0A_system_mode, sizeof(kER0A_system_mode) / sizeof(kER0A_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER0A_running_state, sizeof(kER0A_running_state) / sizeof(kER0A_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Schedule for the working week", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR0A[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}};
constexpr ReportingSpec kRepR0A[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR0A_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR0A_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR0A_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR0A_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR0A_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR0A[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR0A_0, sizeof(kReadR0A_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR0A_1, sizeof(kReadR0A_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR0A_2, sizeof(kReadR0A_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR0A_3, sizeof(kReadR0A_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR0A_4, sizeof(kReadR0A_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R0B ──
constexpr const char* kER0B_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER0B_sensor[] = {"Inner (IN)", "Outer (OU)"};
constexpr const char* kER0B_screen_sleep_mode[] = {"Off", "Dim", "On"};
constexpr const char* kER0B_system_mode[] = {"off", "heat"};
constexpr const char* kER0B_running_state[] = {"idle", "heat"};
constexpr const char* kModelsR0B[] = {"Tuya_Thermostat_r0B"};
constexpr Expose kExpR0B[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER0B_programming_operation_mode, sizeof(kER0B_programming_operation_mode) / sizeof(kER0B_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER0B_sensor, sizeof(kER0B_sensor) / sizeof(kER0B_sensor[0])},
    {"screen_sleep_mode", ExposeType::Enum, Access::StateSet, nullptr, "Screen sleep mode of brightness", kER0B_screen_sleep_mode, sizeof(kER0B_screen_sleep_mode) / sizeof(kER0B_screen_sleep_mode[0])},
    {"hysteresis_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 1, 5, 0},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 35, 50, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 1, 50, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER0B_system_mode, sizeof(kER0B_system_mode) / sizeof(kER0B_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER0B_running_state, sizeof(kER0B_running_state) / sizeof(kER0B_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Schedule for the working week", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR0B[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}};
constexpr ReportingSpec kRepR0B[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR0B_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR0B_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR0B_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR0B_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR0B_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR0B[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR0B_0, sizeof(kReadR0B_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR0B_1, sizeof(kReadR0B_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR0B_2, sizeof(kReadR0B_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR0B_3, sizeof(kReadR0B_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR0B_4, sizeof(kReadR0B_4), 0, 0}
};
// ── THERM_SLACKY_DIY_R0C ──
constexpr const char* kER0C_programming_operation_mode[] = {"setpoint", "schedule"};
constexpr const char* kER0C_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER0C_system_mode[] = {"off", "heat"};
constexpr const char* kER0C_running_state[] = {"idle", "heat"};
constexpr const char* kModelsR0C[] = {"Tuya_Thermostat_r0C"};
constexpr Expose kExpR0C[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER0C_programming_operation_mode, sizeof(kER0C_programming_operation_mode) / sizeof(kER0C_programming_operation_mode[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER0C_sensor, sizeof(kER0C_sensor) / sizeof(kER0C_sensor[0])},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 15, 45, 1},
    {"frost_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against minimum freezing temperature", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"heat_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against maximum heating temperature", nullptr, 0, ExposeCategory::State, 25, 70, 1},
    {"brightness_day", ExposeType::Numeric, Access::StateSet, nullptr, "Screen brightness", nullptr, 0, ExposeCategory::State, 0, 9, 0},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, "On/Off Eco Mode", nullptr, 0},
    {"eco_mode_heat_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Set heat temperature in eco mode", nullptr, 0, ExposeCategory::State, 5, 45, 1},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Offset to add/subtract to the inside humidity", nullptr, 0, ExposeCategory::State, -95, 95, 1},
    {"outdoor_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured from the floor outer sensor", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER0C_system_mode, sizeof(kER0C_system_mode) / sizeof(kER0C_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER0C_running_state, sizeof(kER0C_running_state) / sizeof(kER0C_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Monday's schedule", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, "Tuesday's schedule", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, "Wednesday's schedule", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, "Thursday's schedule", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, "Friday's schedule", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
};
constexpr BindingSpec kBindR0C[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}, {1, 0x0405}, {1, 0x0008}};
constexpr ReportingSpec kRepR0C[] = {
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 10, 0},
    {1, 0x0405, 0xF005, 0x29, 0, 3600, 0, 0},
    {1, 0x0008, 0x0000, 0x20, 0, 3600, 0, 0},
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF003, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0xF004, 0x29, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR0C_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR0C_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR0C_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR0C_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR0C_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr std::uint8_t kReadR0C_5[] = {0x00, 0x00, 0x05, 0xF0};
constexpr ConfigStep kStepsR0C[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR0C_0, sizeof(kReadR0C_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR0C_1, sizeof(kReadR0C_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR0C_2, sizeof(kReadR0C_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR0C_3, sizeof(kReadR0C_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR0C_4, sizeof(kReadR0C_4), 0, 0},
    {ConfigStepOp::Read, 1, 0x0405, 0x00, 0, kReadR0C_5, sizeof(kReadR0C_5), 0, 0}
};
// ── THERM_SLACKY_DIY_R0D ──
constexpr const char* kER0D_brightness_level[] = {"Off", "Low", "Medium", "High"};
constexpr const char* kER0D_screen_sleep_time[] = {"10s", "20s", "30s", "40s", "50s", "60s"};
constexpr const char* kER0D_programming_operation_mode[] = {"setpoint", "schedule", "schedule_with_preheat", "eco"};
constexpr const char* kER0D_sensor[] = {"Inner (IN)", "All (AL)", "Outer (OU)"};
constexpr const char* kER0D_system_mode[] = {"off", "heat"};
constexpr const char* kER0D_running_state[] = {"idle", "heat"};
constexpr const char* kER0D_settings_reset[] = {"Default"};
constexpr const char* kModelsR0D[] = {"Tuya_Thermostat_r0D"};
constexpr Expose kExpR0D[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"brightness_level", ExposeType::Enum, Access::StateSet, nullptr, "Screen idle brightness", kER0D_brightness_level, sizeof(kER0D_brightness_level) / sizeof(kER0D_brightness_level[0])},
    {"screen_sleep_time", ExposeType::Enum, Access::StateSet, nullptr, "Screen sleep timeout", kER0D_screen_sleep_time, sizeof(kER0D_screen_sleep_time) / sizeof(kER0D_screen_sleep_time[0])},
    {"led_indicator", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables light ring indicator", nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Setpoint or Schedule mode", kER0D_programming_operation_mode, sizeof(kER0D_programming_operation_mode) / sizeof(kER0D_programming_operation_mode[0])},
    {"hysteresis_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger activity", nullptr, 0},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 15, 1},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 35, 45, 1},
    {"frost_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against minimum freezing temperature", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"heat_protect", ExposeType::Numeric, Access::StateSet, "°C", "Protection against maximum heating temperature", nullptr, 0, ExposeCategory::State, 10, 70, 1},
    {"eco_mode_cool_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Set cool temperature in eco mode", nullptr, 0, ExposeCategory::State, 10, 30, 1},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kER0D_sensor, sizeof(kER0D_sensor) / sizeof(kER0D_sensor[0])},
    {"outdoor_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured from the floor outer sensor", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 45, 1},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -10, 10, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kER0D_system_mode, sizeof(kER0D_system_mode) / sizeof(kER0D_system_mode[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kER0D_running_state, sizeof(kER0D_running_state) / sizeof(kER0D_running_state[0])},
    {"weekly_schedule", ExposeType::String, Access::StateSet, nullptr, "Weekly schedule: {dayofweek: [days], transitions: [{transitionTime, heatSetpoint}]}", nullptr, 0},
    {"schedule_monday", ExposeType::String, Access::State, nullptr, "Monday's schedule", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::State, nullptr, "Tuesday's schedule", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::State, nullptr, "Wednesday's schedule", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::State, nullptr, "Thursday's schedule", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::State, nullptr, "Friday's schedule", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::State, nullptr, "Saturday's schedule", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::State, nullptr, "Sunday's schedule", nullptr, 0},
    {"settings_reset", ExposeType::Enum, Access::Set, nullptr, "Default settings", kER0D_settings_reset, sizeof(kER0D_settings_reset) / sizeof(kER0D_settings_reset[0])},
};
constexpr BindingSpec kBindR0D[] = {{1, 0x0201}, {1, 0x0204}, {1, 0x0202}};
constexpr ReportingSpec kRepR0D[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0}
};
constexpr std::uint8_t kReadR0D_0[] = {0x01, 0x00};
constexpr std::uint8_t kReadR0D_1[] = {0x00, 0x00};
constexpr std::uint8_t kReadR0D_2[] = {0x00, 0x00};
constexpr std::uint8_t kReadR0D_3[] = {0x00, 0x00, 0x01, 0x00, 0x03, 0x00, 0x04, 0x00, 0x15, 0x00, 0x16, 0x00, 0x10, 0x00, 0x12, 0x00, 0x25, 0x00, 0x1C, 0x00, 0x29, 0x00, 0x19, 0x00, 0x00, 0xF0, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x0B, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x07, 0xF0, 0x08, 0xF0, 0x09, 0xF0, 0x0A, 0xF0, 0x0C, 0xF0};
constexpr std::uint8_t kReadR0D_4[] = {0x00, 0x00, 0x00, 0xF0};
constexpr ConfigStep kStepsR0D[] = {
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kReadR0D_0, sizeof(kReadR0D_0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadR0D_1, sizeof(kReadR0D_1), 0, 0},
    {ConfigStepOp::Read, 2, 0x0008, 0x00, 0, kReadR0D_2, sizeof(kReadR0D_2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadR0D_3, sizeof(kReadR0D_3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0202, 0x00, 0, kReadR0D_4, sizeof(kReadR0D_4), 0, 0}
};

}  // namespace

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R01{
    .zigbee_models=kModelsR01, .zigbee_models_count=sizeof(kModelsR01)/sizeof(kModelsR01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R01", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR01, .exposes_count=sizeof(kExpR01)/sizeof(kExpR01[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBase, .from_zigbee_count=sizeof(kFzBase)/sizeof(kFzBase[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR01, .bindings_count=sizeof(kBindR01)/sizeof(kBindR01[0]),
    .reports=kRepR01, .reports_count=sizeof(kRepR01)/sizeof(kRepR01[0]),
    .config_steps=kStepsR01, .config_steps_count=sizeof(kStepsR01)/sizeof(kStepsR01[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R02{
    .zigbee_models=kModelsR02, .zigbee_models_count=sizeof(kModelsR02)/sizeof(kModelsR02[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R02", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR02, .exposes_count=sizeof(kExpR02)/sizeof(kExpR02[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBase, .from_zigbee_count=sizeof(kFzBase)/sizeof(kFzBase[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR02, .bindings_count=sizeof(kBindR02)/sizeof(kBindR02[0]),
    .reports=kRepR02, .reports_count=sizeof(kRepR02)/sizeof(kRepR02[0]),
    .config_steps=kStepsR02, .config_steps_count=sizeof(kStepsR02)/sizeof(kStepsR02[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R03{
    .zigbee_models=kModelsR03, .zigbee_models_count=sizeof(kModelsR03)/sizeof(kModelsR03[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R03", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR03, .exposes_count=sizeof(kExpR03)/sizeof(kExpR03[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBase, .from_zigbee_count=sizeof(kFzBase)/sizeof(kFzBase[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR03, .bindings_count=sizeof(kBindR03)/sizeof(kBindR03[0]),
    .reports=kRepR03, .reports_count=sizeof(kRepR03)/sizeof(kRepR03[0]),
    .config_steps=kStepsR03, .config_steps_count=sizeof(kStepsR03)/sizeof(kStepsR03[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R04{
    .zigbee_models=kModelsR04, .zigbee_models_count=sizeof(kModelsR04)/sizeof(kModelsR04[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R04", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR04, .exposes_count=sizeof(kExpR04)/sizeof(kExpR04[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBase, .from_zigbee_count=sizeof(kFzBase)/sizeof(kFzBase[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR04, .bindings_count=sizeof(kBindR04)/sizeof(kBindR04[0]),
    .reports=kRepR04, .reports_count=sizeof(kRepR04)/sizeof(kRepR04[0]),
    .config_steps=kStepsR04, .config_steps_count=sizeof(kStepsR04)/sizeof(kStepsR04[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R05{
    .zigbee_models=kModelsR05, .zigbee_models_count=sizeof(kModelsR05)/sizeof(kModelsR05[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R05", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR05, .exposes_count=sizeof(kExpR05)/sizeof(kExpR05[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBase, .from_zigbee_count=sizeof(kFzBase)/sizeof(kFzBase[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR05, .bindings_count=sizeof(kBindR05)/sizeof(kBindR05[0]),
    .reports=kRepR05, .reports_count=sizeof(kRepR05)/sizeof(kRepR05[0]),
    .config_steps=kStepsR05, .config_steps_count=sizeof(kStepsR05)/sizeof(kStepsR05[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R06{
    .zigbee_models=kModelsR06, .zigbee_models_count=sizeof(kModelsR06)/sizeof(kModelsR06[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R06", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR06, .exposes_count=sizeof(kExpR06)/sizeof(kExpR06[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzHyst, .from_zigbee_count=sizeof(kFzHyst)/sizeof(kFzHyst[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR06, .bindings_count=sizeof(kBindR06)/sizeof(kBindR06[0]),
    .reports=kRepR06, .reports_count=sizeof(kRepR06)/sizeof(kRepR06[0]),
    .config_steps=kStepsR06, .config_steps_count=sizeof(kStepsR06)/sizeof(kStepsR06[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R07{
    .zigbee_models=kModelsR07, .zigbee_models_count=sizeof(kModelsR07)/sizeof(kModelsR07[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R07", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR07, .exposes_count=sizeof(kExpR07)/sizeof(kExpR07[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBase, .from_zigbee_count=sizeof(kFzBase)/sizeof(kFzBase[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR07, .bindings_count=sizeof(kBindR07)/sizeof(kBindR07[0]),
    .reports=kRepR07, .reports_count=sizeof(kRepR07)/sizeof(kRepR07[0]),
    .config_steps=kStepsR07, .config_steps_count=sizeof(kStepsR07)/sizeof(kStepsR07[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R08{
    .zigbee_models=kModelsR08, .zigbee_models_count=sizeof(kModelsR08)/sizeof(kModelsR08[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R08", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR08, .exposes_count=sizeof(kExpR08)/sizeof(kExpR08[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBase, .from_zigbee_count=sizeof(kFzBase)/sizeof(kFzBase[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR08, .bindings_count=sizeof(kBindR08)/sizeof(kBindR08[0]),
    .reports=kRepR08, .reports_count=sizeof(kRepR08)/sizeof(kRepR08[0]),
    .config_steps=kStepsR08, .config_steps_count=sizeof(kStepsR08)/sizeof(kStepsR08[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R09{
    .zigbee_models=kModelsR09, .zigbee_models_count=sizeof(kModelsR09)/sizeof(kModelsR09[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R09", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR09, .exposes_count=sizeof(kExpR09)/sizeof(kExpR09[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzHyst, .from_zigbee_count=sizeof(kFzHyst)/sizeof(kFzHyst[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR09, .bindings_count=sizeof(kBindR09)/sizeof(kBindR09[0]),
    .reports=kRepR09, .reports_count=sizeof(kRepR09)/sizeof(kRepR09[0]),
    .config_steps=kStepsR09, .config_steps_count=sizeof(kStepsR09)/sizeof(kStepsR09[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R0A{
    .zigbee_models=kModelsR0A, .zigbee_models_count=sizeof(kModelsR0A)/sizeof(kModelsR0A[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R0A", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR0A, .exposes_count=sizeof(kExpR0A)/sizeof(kExpR0A[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBase, .from_zigbee_count=sizeof(kFzBase)/sizeof(kFzBase[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR0A, .bindings_count=sizeof(kBindR0A)/sizeof(kBindR0A[0]),
    .reports=kRepR0A, .reports_count=sizeof(kRepR0A)/sizeof(kRepR0A[0]),
    .config_steps=kStepsR0A, .config_steps_count=sizeof(kStepsR0A)/sizeof(kStepsR0A[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R0B{
    .zigbee_models=kModelsR0B, .zigbee_models_count=sizeof(kModelsR0B)/sizeof(kModelsR0B[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R0B", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR0B, .exposes_count=sizeof(kExpR0B)/sizeof(kExpR0B[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzR0B, .from_zigbee_count=sizeof(kFzR0B)/sizeof(kFzR0B[0]),
    .to_zigbee=kTzR0B, .to_zigbee_count=sizeof(kTzR0B)/sizeof(kTzR0B[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR0B, .bindings_count=sizeof(kBindR0B)/sizeof(kBindR0B[0]),
    .reports=kRepR0B, .reports_count=sizeof(kRepR0B)/sizeof(kRepR0B[0]),
    .config_steps=kStepsR0B, .config_steps_count=sizeof(kStepsR0B)/sizeof(kStepsR0B[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R0C{
    .zigbee_models=kModelsR0C, .zigbee_models_count=sizeof(kModelsR0C)/sizeof(kModelsR0C[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R0C", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR0C, .exposes_count=sizeof(kExpR0C)/sizeof(kExpR0C[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBase, .from_zigbee_count=sizeof(kFzBase)/sizeof(kFzBase[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR0C, .bindings_count=sizeof(kBindR0C)/sizeof(kBindR0C[0]),
    .reports=kRepR0C, .reports_count=sizeof(kRepR0C)/sizeof(kRepR0C[0]),
    .config_steps=kStepsR0C, .config_steps_count=sizeof(kStepsR0C)/sizeof(kStepsR0C[0]),
};

extern const PreparedDefinition kDef_THERM_SLACKY_DIY_R0D{
    .zigbee_models=kModelsR0D, .zigbee_models_count=sizeof(kModelsR0D)/sizeof(kModelsR0D[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="THERM_SLACKY_DIY_R0D", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExpR0D, .exposes_count=sizeof(kExpR0D)/sizeof(kExpR0D[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzR0D, .from_zigbee_count=sizeof(kFzR0D)/sizeof(kFzR0D[0]),
    .to_zigbee=kTzAll, .to_zigbee_count=sizeof(kTzAll)/sizeof(kTzAll[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindR0D, .bindings_count=sizeof(kBindR0D)/sizeof(kBindR0D[0]),
    .reports=kRepR0D, .reports_count=sizeof(kRepR0D)/sizeof(kRepR0D[0]),
    .config_steps=kStepsR0D, .config_steps_count=sizeof(kStepsR0D)/sizeof(kStepsR0D[0]),
};

}  // namespace zhc::devices::slacky_diy
