// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Danfoss 014G2461 — Ally thermostat (white-labelled as Danfoss 014G2463, Hive UK7004240, Popp 701721).
// W6-T6a: written from z2m v26.139.0 run on this model (w6t5b/run.js): danfossExtend.* — the custom hvacThermostat /
// hvacUserInterfaceCfg / haDiagnostic attributes (code 0x1246, decoded only with it), danfossThermostat (setpoints
// through danfossSetpointCommand 0x40: occupied_heating_setpoint twice, _scheduled once), danfossTriggerTime2 (text
// 'HH:MM'), danfossWeeklySchedule (schedule_<day> text via set / getWeeklySchedule), fzLocal.danfoss_system_status_code
// (text), setTime on configure and on announce (genTime write from the hub clock; skipped while it is unset).
// configure = z2m's (binds, reporting, reads, getWeeklySchedule).
// Not ported: m.poll danfossTime (daily setTime; polls run for awake devices only and take at most 65535 s),
// danfoss_preheat_command / thermostat_clear_weekly_schedule (no expose), the 0.5 / 0.1 expose steps (int bounds).
// Binary exposes publish true / false (house rule; z2m words: thermostat_orientation vertical = true,
// viewing_direction upside-down = true — z2m decodes viewing_direction as `normal` whatever the device reports).
// z2m-source: danfoss.ts #014G2461.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>

namespace zhc::devices::danfoss {
namespace {

using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::kZclAttrFlagBool;

constexpr std::uint16_t kMfg = 0x1246;   // Zcl.ManufacturerCode.DANFOSS_A_S

// ── danfossExtend m.binary / m.numeric / m.enumLookup attributes (hvacThermostat, code 0x1246) ──
constexpr ZclWriteLookup kLkWindowOpen[] = { {"quarantine", 0}, {"closed", 1}, {"hold", 2}, {"open", 3}, {"external_open", 4} };
constexpr ZclWriteLookup kLkDayOfWeek[] = { {"sunday", 0}, {"monday", 1}, {"tuesday", 2}, {"wednesday", 3}, {"thursday", 4},
                                            {"friday", 5}, {"saturday", 6}, {"away_or_vacation", 7} };
constexpr ZclWriteLookup kLkRunControl[] = { {"idle", 0}, {"initiate_adaptation", 1}, {"cancel_adaptation", 2} };
constexpr ZclWriteLookup kLkRunStatus[] = { {"none", 0}, {"in_progress", 1}, {"found", 2}, {"lost", 4}, {"lost_in_progress", 5} };
constexpr ZclWriteLookup kLkHeatingSystem[] = { {"auto_system", 0}, {"boiler_heating", 1}, {"default_heating", 2} };
constexpr ZclWriteLookup kLkOrientation[] = { {"horizontal", 0}, {"vertical", 1} };
constexpr ZclWriteLookup kLkViewing[] = { {"normal", 0}, {"upside-down", 1} };
constexpr ZclWriteLookup kLkKeypad[] = { {"unlock", 0}, {"lock", 1} };
#define ZHC_N(a) static_cast<std::uint8_t>(sizeof(a) / sizeof((a)[0]))

constexpr ZclAttrRow kRows[] = {
    {0x4000, "window_open_internal", 1, kLkWindowOpen, ZHC_N(kLkWindowOpen)},
    {0x4003, "window_open_external", 1, nullptr, 0, kZclAttrFlagBool},
    {0x4010, "day_of_week", 1, kLkDayOfWeek, ZHC_N(kLkDayOfWeek)},
    {0x4012, "mounted_mode_active", 1, nullptr, 0, kZclAttrFlagBool},
    {0x4013, "mounted_mode_control", 1, nullptr, 0, kZclAttrFlagBool},
    {0x4014, "thermostat_orientation", 1, nullptr, 0, kZclAttrFlagBool},   // vertical = true
    {0x4015, "external_measured_room_sensor"},
    {0x4016, "radiator_covered", 1, nullptr, 0, kZclAttrFlagBool},
    {0x4020, "algorithm_scale_factor"},
    {0x4030, "heat_available", 1, nullptr, 0, kZclAttrFlagBool},
    {0x4031, "heat_required", 1, nullptr, 0, kZclAttrFlagBool},
    {0x4032, "load_balancing_enable", 1, nullptr, 0, kZclAttrFlagBool},
    {0x4040, "load_room_mean"},
    {0x404A, "load_estimate"},
    {0x404B, "regulation_setpoint_offset", 10},
    {0x404C, "adaptation_run_control", 1, kLkRunControl, ZHC_N(kLkRunControl)},
    {0x404D, "adaptation_run_status", 1, kLkRunStatus, ZHC_N(kLkRunStatus)},
    {0x404E, "adaptation_run_settings", 1, nullptr, 0, kZclAttrFlagBool},
    {0x404F, "preheat_status", 1, nullptr, 0, kZclAttrFlagBool},
    {0x4050, "preheat_time"},
    {0x4051, "window_open_feature", 1, nullptr, 0, kZclAttrFlagBool},
    {0x4059, "heating_system_mode", 1, kLkHeatingSystem, ZHC_N(kLkHeatingSystem)},
};
constexpr ZclAttrMap kMap{kRows, ZHC_N(kRows), kMfg};
constexpr FzConverter kFzAttrs = ::zhc::generic::zcl_attr_fz("hvacThermostat", &kMap);

constexpr FzConverter fz(const char* cluster, ::zhc::FromZigbeeFn fn, MessageType type = MessageType::AttributeReport,
               std::uint16_t cmd = ::zhc::WILDCARD_CMD_ID) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = cluster,
        .type_mask = type == MessageType::Command ? type_bit(MessageType::Command)
                                                  : type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id = cmd, .attr_id = ::zhc::WILDCARD_ATTR_ID, .endpoint = ::zhc::WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
        .fn = {.zcl_fn = fn}, .user_config = nullptr};
}

bool coded(const DecodedMessage& msg) { return msg.manufacturer_specific && msg.manufacturer_code == kMfg; }

bool put_word(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* w) {
    Value o{}; o.type = ValueType::StringRef; o.str = w;
    return w && out.put(key, o);
}

bool raw_int(const Value* v, std::int64_t& r) {
    if (!v) return false;
    if (v->type == ValueType::Uint) { r = static_cast<std::int64_t>(v->u); return true; }
    if (v->type == ValueType::Int) { r = v->i; return true; }
    if (v->type == ValueType::Bool) { r = v->b ? 1 : 0; return true; }
    return false;
}

// danfossThermostat's extra converter: occupiedHeatingSetpoint → occupied_heating_setpoint and
// occupied_heating_setpoint_scheduled (precisionRound(raw, 2) / 100); running_state = (danfossOutputStatus ??
// danfossHeatRequired) === 1 ? heat : idle. danfossTriggerTime2: minutes → 'HH:MM', 65535 → 'undefined'.
bool fz_ally_thermostat(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = msg.payload.find("18")) {
        any |= ::zhc::generic::put_thermostat_celsius(out, "occupied_heating_setpoint", v, 100, false);
        any |= ::zhc::generic::put_thermostat_celsius(out, "occupied_heating_setpoint_scheduled", v, 100, false);
    }
    if (!coded(msg)) return any;
    std::int64_t r = 0;
    const Value* os = msg.payload.find("16656");
    if (raw_int(os ? os : msg.payload.find("16433"), r)) any |= put_word(out, "running_state", r == 1 ? "heat" : "idle");
    if (raw_int(msg.payload.find("16401"), r)) {
        char t[32];   // any int64: "-153722867280912930:-08" = 23
        const int n = r == 65535 ? std::snprintf(t, sizeof t, "undefined")
                                 : std::snprintf(t, sizeof t, "%02lld:%02lld", static_cast<long long>(r / 60),
                                                 static_cast<long long>(r % 60));
        if (n > 0 && static_cast<std::size_t>(n) < sizeof t)
            any |= put_word(out, "trigger_time", ctx.alloc_str(t, static_cast<std::size_t>(n)));
    }
    return any;
}

// keypadLockout (enumLookup fzConvert): > 0 lock, else unlock. danfossViewingDirection (m.binary valueOn
// ['upside-down', true]): z2m compares the ENUM8 number with `true`, which never holds — always 'normal' (false).
bool fz_ally_ui(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    std::int64_t r = 0;
    if (raw_int(msg.payload.find("1"), r)) any |= put_word(out, "keypad_lockout", r > 0 ? "lock" : "unlock");
    if (coded(msg) && msg.payload.find("16384")) {
        Value o{}; o.type = ValueType::Bool; o.b = false;
        any |= out.put("viewing_direction", o);
    }
    return any;
}

// fzLocal.danfoss_system_status_code: the set bits of danfossSystemStatusCode by constants.danfossAllySystemStatusCode,
// joined with ',' ('ok' for none).
bool fz_ally_status(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr struct { int bit; const char* name; } kBits[] = {
        {0, "top_pcb_sensor_error"}, {1, "side_pcb_sensor_error"}, {2, "non_volatile_memory_error"},
        {3, "unknown_hw_error"}, {5, "motor_error"}, {7, "invalid_internal_communication"},
        {9, "invalid_clock_information"}, {11, "radio_communication_error"}, {12, "encoder_jammed"},
        {13, "low_battery"}, {14, "critical_low_battery"}};
    std::int64_t r = 0;
    if (!coded(msg) || !raw_int(msg.payload.find("16384"), r)) return false;
    char t[256];
    std::size_t n = 0;
    for (const auto& b : kBits) {
        if (!(r & (std::int64_t{1} << b.bit))) continue;
        n += static_cast<std::size_t>(std::snprintf(t + n, sizeof t - n, "%s%s", n ? "," : "", b.name));
    }
    if (n == 0) n = static_cast<std::size_t>(std::snprintf(t, sizeof t, "ok"));
    return put_word(out, "system_status_code", ctx.alloc_str(t, n));
}

constexpr const char* kScheduleKeys[] = { "schedule_sunday", "schedule_monday", "schedule_tuesday", "schedule_wednesday",
                                          "schedule_thursday", "schedule_friday", "schedule_saturday" };

// danfossWeeklySchedule fromZigbee (commandGetWeeklyScheduleRsp): 'HH:MM/<heatSetpoint / 100>' per transition, joined
// with ' ', published for every day in dayofweek. Transitions: time u16, heat i16 when mode bit 0, cool i16 when bit 1.
bool fz_ally_schedule(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto b = msg.raw_body;
    if (b.size() < 3) return false;
    const unsigned n = b[0], days = b[1], mode = b[2];
    if (!(mode & 0x01)) return false;
    const std::size_t step = 2 + ((mode & 0x01) ? 2 : 0) + ((mode & 0x02) ? 2 : 0);
    if (b.size() < 3 + n * step) return false;
    char t[256];
    std::size_t len = 0;
    for (unsigned i = 0; i < n; ++i) {
        const std::size_t o = 3 + i * step;
        const unsigned tm = b[o] | (b[o + 1] << 8);
        const int heat = static_cast<std::int16_t>(b[o + 2] | (b[o + 3] << 8));
        char num[16];
        std::snprintf(num, sizeof num, "%.2f", heat / 100.0);   // JS number text: no trailing zeros
        char* e = num + std::strlen(num) - 1;
        while (*e == '0') *e-- = '\0';
        if (*e == '.') *e = '\0';
        len += static_cast<std::size_t>(std::snprintf(t + len, sizeof t - len, "%s%02u:%02u/%s", i ? " " : "", tm / 60,
                                                      tm % 60, num));
        if (len >= sizeof t) return false;
    }
    const char* text = ctx.alloc_str(t, len);
    if (!text) return false;
    bool any = false;
    for (int d = 0; d < 7; ++d)
        if (days & (1u << d)) any |= put_word(out, kScheduleKeys[d], text);
    return any;
}

double number_of(const Value& v, bool& ok) {
    ok = true;
    if (v.type == ValueType::Float) return v.f;
    if (v.type == ValueType::Int) return static_cast<double>(v.i);
    if (v.type == ValueType::Uint) return static_cast<double>(v.u);
    ok = false;
    return 0;
}

// danfossThermostat setpoint converter: danfossSetpointCommand 0x40 {setpointType enum8, setpoint int16 =
// Math.round(value * 2) * 50}, code 0x1246, default response on (no response command). occupied_heating_setpoint
// (type 1, aggressive) is sent twice, occupied_heating_setpoint_scheduled (type 0) once.
bool tz_ally_setpoint(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                      RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& size) {
    bool ok = false;
    const double v = number_of(input, ok);
    if (!ok || !std::isfinite(v)) return false;
    const double sp = std::floor(v * 2 + 0.5) * 50;
    if (sp < -32768 || sp > 32767 || out.size() < 8) return false;
    const bool scheduled = key == "occupied_heating_setpoint_scheduled";
    if (!scheduled && ctx.tz_frame == 0) ctx.tz_frames_after = 1;
    const auto s = static_cast<std::uint16_t>(static_cast<std::int16_t>(sp));
    const std::uint8_t f[] = {0x05, kMfg & 0xFF, kMfg >> 8, 0x00, 0x40, static_cast<std::uint8_t>(scheduled ? 0 : 1),
                              static_cast<std::uint8_t>(s & 0xFF), static_cast<std::uint8_t>(s >> 8)};
    std::memcpy(out.data(), f, sizeof f);
    size = sizeof f;
    return true;
}

// Text → number as JS Number(): optional blanks around a decimal integer; "" = 0.
bool js_int(std::string_view s, long& out) {
    while (!s.empty() && s.front() == ' ') s.remove_prefix(1);
    while (!s.empty() && s.back() == ' ') s.remove_suffix(1);
    out = 0;
    for (char c : s) {
        if (c < '0' || c > '9' || out > 100000) return false;
        out = out * 10 + (c - '0');
    }
    return true;
}

bool put_write_u16(std::span<std::uint8_t> out, std::size_t& size, std::uint16_t attr, unsigned v) {
    if (out.size() < 10) return false;
    const std::uint8_t f[] = {0x14, kMfg & 0xFF, kMfg >> 8, 0x00, 0x02, static_cast<std::uint8_t>(attr & 0xFF),
                              static_cast<std::uint8_t>(attr >> 8), 0x21, static_cast<std::uint8_t>(v & 0xFF),
                              static_cast<std::uint8_t>(v >> 8)};
    std::memcpy(out.data(), f, sizeof f);
    size = sizeof f;
    return true;
}

// danfossTriggerTime2 convertSet: 'HH:MM' → hours * 60 + minutes, 'undefined' (any case) or a non-text value →
// 65535; a malformed time is refused (z2m throws), so is one past UINT16.
bool tz_ally_trigger_time(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                          RuntimeContext&, std::span<std::uint8_t> out, std::size_t& size) {
    unsigned v = 65535;
    if (input.type == ValueType::StringRef && input.str) {
        const std::string_view s = input.str;
        bool undef = s.size() == 9;
        for (std::size_t i = 0; undef && i < 9; ++i) undef = std::tolower(static_cast<unsigned char>(s[i])) == "undefined"[i];
        if (!undef) {
            const std::size_t c = s.find(':');
            long h = 0, m = 0;
            if (c == std::string_view::npos || !js_int(s.substr(0, c), h)) return false;
            std::string_view rest = s.substr(c + 1);
            rest = rest.substr(0, rest.find(':'));   // JS split: a third part is ignored
            if (!js_int(rest, m) || h * 60 + m > 65535) return false;
            v = static_cast<unsigned>(h * 60 + m);
        }
    }
    return put_write_u16(out, size, 0x4011, v);
}

// danfossWeeklySchedule convertSet: setWeeklySchedule 0x01 {numoftrans, dayofweek = the key's day bit, mode 1 (heat),
// transitions [{transitionTime u16, heatSetpoint int16 = round(t * 100)}]}; each blank-separated transition must match
// ^(\d{1,2}):(\d{2})\/(\d+(\.\d+)?)$, at most 10 (herdsman numoftrans max).
bool tz_ally_schedule(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                      RuntimeContext&, std::span<std::uint8_t> out, std::size_t& size) {
    int day = -1;
    for (int d = 0; d < 7; ++d)
        if (key == kScheduleKeys[d]) day = d;
    if (day < 0 || input.type != ValueType::StringRef || !input.str || out.size() < 6 + 10 * 4) return false;
    std::string_view s = input.str;
    std::uint8_t* f = out.data();
    f[0] = 0x01; f[1] = 0x00; f[2] = 0x01; f[4] = static_cast<std::uint8_t>(1u << day); f[5] = 0x01;
    std::size_t p = 6;
    unsigned n = 0;
    auto digits = [](std::string_view x) {
        if (x.empty()) return false;
        for (char c : x) if (c < '0' || c > '9') return false;
        return true;
    };
    while (!s.empty()) {
        const std::size_t sp = s.find(' ');
        const std::string_view tok = s.substr(0, sp);
        s = sp == std::string_view::npos ? std::string_view{} : s.substr(sp + 1);
        if (tok.empty()) continue;
        const std::size_t c = tok.find(':'), sl = tok.find('/');
        if (c == std::string_view::npos || sl == std::string_view::npos || sl < c) return false;
        const std::string_view hh = tok.substr(0, c), mm = tok.substr(c + 1, sl - c - 1), tt = tok.substr(sl + 1);
        const std::size_t dot = tt.find('.');
        if (hh.size() < 1 || hh.size() > 2 || !digits(hh) || mm.size() != 2 || !digits(mm) ||
            !digits(tt.substr(0, dot)) || (dot != std::string_view::npos && !digits(tt.substr(dot + 1))) || n == 10)
            return false;
        const unsigned tm = static_cast<unsigned>((hh[0] - '0') * (hh.size() == 2 ? 10 : 1) + (hh.size() == 2 ? hh[1] - '0' : 0)) * 60 +
                            static_cast<unsigned>((mm[0] - '0') * 10 + (mm[1] - '0'));
        const double t = std::strtod(std::string(tt).c_str(), nullptr);
        const double heat = std::floor(t * 100 + 0.5);
        if (heat > 32767) return false;
        const auto h = static_cast<std::uint16_t>(static_cast<std::int16_t>(heat));
        f[p++] = static_cast<std::uint8_t>(tm & 0xFF); f[p++] = static_cast<std::uint8_t>(tm >> 8);
        f[p++] = static_cast<std::uint8_t>(h & 0xFF); f[p++] = static_cast<std::uint8_t>(h >> 8);
        ++n;
    }
    f[3] = static_cast<std::uint8_t>(n);
    size = p;
    return true;
}

// setTime (configure, announce): genTime write {time UTC, timeStatus 0x02, timeZone, dstStart, dstEnd, dstShift}
// from the hub clock as herdsman's getTimeClusterAttributes; nothing while the hub clock is unset.
bool send_time(RuntimeContext& ctx) {
    ::zhc::TimeAttrs t{};
    if (!ctx.wall_clock || !ctx.wall_clock(t) || !ctx.configure_cmd) return false;
    std::uint8_t p[39];   // 5 records of 7 bytes + timeStatus 4 (was 34: the last record overran it; W6-H4 P4 build)
    std::size_t n = 0;
    auto rec = [&](std::uint16_t attr, std::uint8_t type, std::uint32_t v, int len) {
        p[n++] = static_cast<std::uint8_t>(attr & 0xFF); p[n++] = static_cast<std::uint8_t>(attr >> 8); p[n++] = type;
        for (int i = 0; i < len; ++i) p[n++] = static_cast<std::uint8_t>(v >> (8 * i));
    };
    rec(0x0000, 0xE2, t.time, 4);
    rec(0x0001, 0x18, 0x02, 1);
    rec(0x0002, 0x2B, static_cast<std::uint32_t>(t.time_zone), 4);
    rec(0x0003, 0x23, t.dst_start, 4);
    rec(0x0004, 0x23, t.dst_end, 4);
    rec(0x0005, 0x2B, static_cast<std::uint32_t>(t.dst_shift), 4);
    return ctx.configure_cmd(ctx.device_index, 1, 0x000A, 0x02, p, static_cast<std::uint8_t>(n),
                             ::zhc::kStepFlagProfileWide | ::zhc::kStepFlagDisableDefaultResponse, 0, 0);
}
bool cfg_time(std::uint16_t, std::uint8_t, RuntimeContext& ctx) {
    ::zhc::TimeAttrs t{};
    return !(ctx.wall_clock && ctx.wall_clock(t)) || send_time(ctx);
}
void on_event(std::uint16_t, ::zhc::EventId event, RuntimeContext& ctx) {
    if (event == ::zhc::EventId::Announce) send_time(ctx);
}
constexpr ::zhc::ConfigCallbackFn kCallbacks[] = { cfg_time };
constexpr std::uint8_t kGetSchedule[] = { 0x7F, 0x01 };   // daystoreturn all, modetoreturn heat

constexpr FzConverter kFzThermostat = fz("hvacThermostat", fz_ally_thermostat);
constexpr FzConverter kFzUi = fz("hvacUserInterfaceCfg", fz_ally_ui);
constexpr FzConverter kFzStatus = fz("haDiagnostic", fz_ally_status);
constexpr FzConverter kFzSchedule = fz("hvacThermostat", fz_ally_schedule, MessageType::Command, 0x00);

constexpr TzConverter tz(const char* key, std::uint16_t cluster_id, ::zhc::ToZigbeeFn fn, const void* cfg = nullptr) {
    return TzConverter{.key = key, .cluster = cluster_id == 0x0204 ? "hvacUserInterfaceCfg" : "hvacThermostat",
                       .cluster_id = cluster_id, .command_id = 0x02, .fn = fn, .user_config = cfg};
}
// m.binary / m.numeric / m.enumLookup writes (code 0x1246); keypad_lockout (enumLookup unlock 0 / lock 1, no code).
constexpr ZclWriteSpec kSpecMountedModeControl{"mounted_mode_control", 0x4013, 0x10, kMfg, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
constexpr ZclWriteSpec kSpecOrientation{"thermostat_orientation", 0x4014, 0x10, kMfg, kLkOrientation, ZHC_N(kLkOrientation), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr ZclWriteSpec kSpecViewing{"viewing_direction", 0x4000, 0x30, kMfg, kLkViewing, ZHC_N(kLkViewing), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr ZclWriteSpec kSpecHeatAvailable{"heat_available", 0x4030, 0x10, kMfg, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
constexpr ZclWriteSpec kSpecExternalSensor{"external_measured_room_sensor", 0x4015, 0x29, kMfg, nullptr, 0};
constexpr ZclWriteSpec kSpecRadiatorCovered{"radiator_covered", 0x4016, 0x10, kMfg, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
constexpr ZclWriteSpec kSpecWindowFeature{"window_open_feature", 0x4051, 0x10, kMfg, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
constexpr ZclWriteSpec kSpecWindowExternal{"window_open_external", 0x4003, 0x10, kMfg, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
constexpr ZclWriteSpec kSpecDayOfWeek{"day_of_week", 0x4010, 0x30, kMfg, kLkDayOfWeek, ZHC_N(kLkDayOfWeek)};
constexpr ZclWriteSpec kSpecScaleFactor{"algorithm_scale_factor", 0x4020, 0x20, kMfg, nullptr, 0};
constexpr ZclWriteSpec kSpecLoadBalancing{"load_balancing_enable", 0x4032, 0x10, kMfg, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
constexpr ZclWriteSpec kSpecLoadRoomMean{"load_room_mean", 0x4040, 0x29, kMfg, nullptr, 0};
constexpr ZclWriteSpec kSpecRunSettings{"adaptation_run_settings", 0x404E, 0x18, kMfg, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
constexpr ZclWriteSpec kSpecRunControl{"adaptation_run_control", 0x404C, 0x30, kMfg, kLkRunControl, ZHC_N(kLkRunControl)};
constexpr ZclWriteSpec kSpecOffset{"regulation_setpoint_offset", 0x404B, 0x28, kMfg, nullptr, 0, 0, 10};
constexpr ZclWriteSpec kSpecHeatingSystem{"heating_system_mode", 0x4059, 0x20, kMfg, kLkHeatingSystem, ZHC_N(kLkHeatingSystem)};
constexpr ZclWriteSpec kSpecKeypad{"keypad_lockout", 0x0001, 0x30, 0, kLkKeypad, ZHC_N(kLkKeypad)};
#define ZHC_W(name, spec, cl) constexpr TzConverter name = ::zhc::generic::zcl_write_tz(cl == 0x0204 ? "hvacUserInterfaceCfg" : "hvacThermostat", cl, &spec);
#define ZHC_R(name, spec) constexpr TzConverter name = ::zhc::generic::type_range_write_tz("hvacThermostat", 0x0201, &spec);
ZHC_W(kTzMountedModeControl, kSpecMountedModeControl, 0x0201)
ZHC_W(kTzOrientation, kSpecOrientation, 0x0201)
ZHC_W(kTzViewing, kSpecViewing, 0x0204)
ZHC_W(kTzHeatAvailable, kSpecHeatAvailable, 0x0201)
ZHC_R(kTzExternalSensor, kSpecExternalSensor)
ZHC_W(kTzRadiatorCovered, kSpecRadiatorCovered, 0x0201)
ZHC_W(kTzWindowFeature, kSpecWindowFeature, 0x0201)
ZHC_W(kTzWindowExternal, kSpecWindowExternal, 0x0201)
ZHC_W(kTzDayOfWeek, kSpecDayOfWeek, 0x0201)
ZHC_R(kTzScaleFactor, kSpecScaleFactor)
ZHC_W(kTzLoadBalancing, kSpecLoadBalancing, 0x0201)
ZHC_R(kTzLoadRoomMean, kSpecLoadRoomMean)
ZHC_W(kTzRunSettings, kSpecRunSettings, 0x0201)
ZHC_W(kTzRunControl, kSpecRunControl, 0x0201)
ZHC_W(kTzOffset, kSpecOffset, 0x0201)
ZHC_W(kTzHeatingSystem, kSpecHeatingSystem, 0x0201)
ZHC_W(kTzKeypad, kSpecKeypad, 0x0204)
#undef ZHC_W
#undef ZHC_R
constexpr TzConverter kTzSetpoint = tz("occupied_heating_setpoint", 0x0201, tz_ally_setpoint);
constexpr TzConverter kTzSetpointScheduled = tz("occupied_heating_setpoint_scheduled", 0x0201, tz_ally_setpoint);
constexpr TzConverter kTzTriggerTime = tz("trigger_time", 0x0201, tz_ally_trigger_time);
constexpr TzConverter kTzSchedule[] = {
    tz("schedule_sunday", 0x0201, tz_ally_schedule), tz("schedule_monday", 0x0201, tz_ally_schedule),
    tz("schedule_tuesday", 0x0201, tz_ally_schedule), tz("schedule_wednesday", 0x0201, tz_ally_schedule),
    tz("schedule_thursday", 0x0201, tz_ally_schedule), tz("schedule_friday", 0x0201, tz_ally_schedule),
    tz("schedule_saturday", 0x0201, tz_ally_schedule)};
#undef ZHC_N

constexpr const char* kV_system_mode[] = { "heat" };
constexpr const char* kV_running_state[] = { "idle", "heat" };
constexpr const char* kV_programming_operation_mode[] = { "setpoint", "schedule", "schedule_with_preheat", "eco" };
constexpr const char* kV_heating_system_mode[] = { "auto_system", "boiler_heating", "default_heating" };
constexpr const char* kV_keypad_lockout[] = { "unlock", "lock" };
constexpr const char* kV_setpoint_change_source[] = { "manual", "schedule", "externally" };
constexpr const char* kV_window_open_internal[] = { "quarantine", "closed", "hold", "open", "external_open" };
constexpr const char* kV_day_of_week[] = { "sunday", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday", "away_or_vacation" };
constexpr const char* kV_adaptation_run_status[] = { "none", "in_progress", "found", "lost", "lost_in_progress" };
constexpr const char* kV_adaptation_run_control[] = { "idle", "initiate_adaptation", "cancel_adaptation" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzThermostatZ2mUnmapped,
    &kFzAttrs,
    &kFzThermostat,
    &kFzUi,
    &kFzStatus,
    &kFzSchedule,
};
const TzConverter* const kTz[] = {
    &kTzSetpoint,
    &kTzSetpointScheduled,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzMinHeatSetpointLimit,
    &::zhc::generic::kTzMaxHeatSetpointLimit,
    &::zhc::generic::kTzThermostatProgrammingOperationMode,
    &kTzHeatingSystem,
    &kTzKeypad,
    &kTzMountedModeControl,
    &kTzOrientation,
    &kTzViewing,
    &kTzHeatAvailable,
    &kTzExternalSensor,
    &kTzRadiatorCovered,
    &kTzWindowFeature,
    &kTzWindowExternal,
    &kTzDayOfWeek,
    &kTzTriggerTime,
    &kTzScaleFactor,
    &kTzLoadBalancing,
    &kTzLoadRoomMean,
    &kTzRunSettings,
    &kTzRunControl,
    &kTzOffset,
    &kTzSchedule[0],
    &kTzSchedule[1],
    &kTzSchedule[2],
    &kTzSchedule[3],
    &kTzSchedule[4],
    &kTzSchedule[5],
    &kTzSchedule[6],
};
constexpr Expose kExp[] = {
    {"system_status_code", ExposeType::String, Access::State, nullptr, "Diagnostic error codes (e.g. 'invalid_clock_information,low_battery'). 'ok' when no errors.", nullptr, 0, ExposeCategory::Diagnostic},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"pi_heating_demand", ExposeType::Numeric, Access::State, "%", "Position of the valve (= demanded heat) where 0% is fully closed and 100% is fully open", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "Running state based on danfossOutputStatus and danfossHeatRequired", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit", nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"programming_operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Controls how programming affects the thermostat. Possible values: setpoint (only use specified setpoint), schedule (follow programmed setpoint schedule), schedule_with_preheat (follow programmed setpoint schedule with pre-heating). Changing this value does not clear programmed schedules.", kV_programming_operation_mode, sizeof(kV_programming_operation_mode) / sizeof(kV_programming_operation_mode[0]), ExposeCategory::State},
    {"occupied_heating_setpoint_scheduled", ExposeType::Numeric, Access::StateSet, "°C", "Scheduled change of the setpoint. Alternative method for changing the setpoint. In contrast to occupied heating setpoint it does not trigger an aggressive response from the actuator. (more suitable for scheduled changes)", nullptr, 0, ExposeCategory::State, 5, 35, 0},
    {"abs_max_heat_setpoint_limit", ExposeType::Numeric, Access::State, "°C", "Absolute Maximum Heating Setpoint Limit for the device. Adjust the 'Max heat setpoint limit' accordingly.", nullptr, 0, ExposeCategory::Diagnostic},
    {"abs_min_heat_setpoint_limit", ExposeType::Numeric, Access::State, "°C", "Absolute Minimum Heating Setpoint Limit for the device. Adjust the 'Min heat setpoint limit' accordingly.", nullptr, 0, ExposeCategory::Diagnostic},
    {"heating_system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Heating system type, use `boiler_heating` to improve regulation in boiler setups", kV_heating_system_mode, sizeof(kV_heating_system_mode) / sizeof(kV_heating_system_mode[0]), ExposeCategory::Config},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"keypad_lockout", ExposeType::Enum, Access::StateSet, nullptr, "Enables/disables physical input on the device", kV_keypad_lockout, sizeof(kV_keypad_lockout) / sizeof(kV_keypad_lockout[0]), ExposeCategory::Config},
    {"mounted_mode_active", ExposeType::Binary, Access::State, nullptr, "Is the unit in mounting mode. This is set to `false` for mounted (already on the radiator) or `true` for not mounted (after factory reset)", nullptr, 0, ExposeCategory::Diagnostic},
    {"mounted_mode_control", ExposeType::Binary, Access::StateSet, nullptr, "Set the unit mounting mode. `false` Go to Mounted Mode or `true` Go to Mounting Mode", nullptr, 0, ExposeCategory::Config},
    {"thermostat_orientation", ExposeType::Binary, Access::StateSet, nullptr, "Thermostat Orientation. This is important for the PID in how it assesses temperature.", nullptr, 0, ExposeCategory::Config},
    {"viewing_direction", ExposeType::Binary, Access::StateSet, nullptr, "Viewing/display direction", nullptr, 0, ExposeCategory::Config},
    {"heat_available", ExposeType::Binary, Access::StateSet, nullptr, "Not clear how this affects operation. However, it would appear that the device does not execute any motor functions if this is set to false. This may be a means to conserve battery during periods that the heating system is not energized (e.g. during summer).", nullptr, 0, ExposeCategory::Config},
    {"heat_required", ExposeType::Binary, Access::State, nullptr, "Whether or not the unit needs warm water.", nullptr, 0, ExposeCategory::Diagnostic},
    {"setpoint_change_source", ExposeType::Enum, Access::State, nullptr, "Values observed", kV_setpoint_change_source, sizeof(kV_setpoint_change_source) / sizeof(kV_setpoint_change_source[0]), ExposeCategory::Diagnostic},
    {"external_measured_room_sensor", ExposeType::Numeric, Access::StateSet, nullptr, "The temperature sensor of the TRV is — due to its design — relatively close to the heat source (i.e. the hot water in the radiator). Thus there are situations where the `local_temperature` measured by the TRV is not accurate enough: If the radiator is covered behind curtains or furniture, if the room is rather big, or if the radiator itself is big and the flow temperature is high, then the temperature in the room may easily diverge from the `local_temperature` measured by the TRV by 5°C to 8°C. In this case you might choose to use an external room sensor and send the measured value of the external room sensor to the `External_measured_room_sensor` property. The way the TRV operates on the `External_measured_room_sensor` depends on the setting of the `Radiator_covered` property: If `Radiator_covered` is `false` (Auto Offset Mode): You *must* set the `External_measured_room_sensor` property *at least* every 3 hours. After 3 hours the TRV disables this function and resets the value of the `External_measured_room_sensor` property to -8000 (disabled). You *should* set the `External_measured_room_sensor` property *at most* every 30 minutes or every 0.1°C change in measured room temperature. If `Radiator_covered` is `true` (Room Sensor Mode): You *must* set the `External_measured_room_sensor` property *at least* every 30 minutes. After 35 minutes the TRV disables this function and resets the value of the `External_measured_room_sensor` property to -8000 (disabled). You *should* set the `External_measured_room_sensor` property *at most* every 5 minutes or every 0.1°C change in measured room temperature. The unit of this value is 0.01 `°C` (so e.g. 21°C would be represented as 2100).", nullptr, 0, ExposeCategory::State, -8000, 3500, 0},
    {"radiator_covered", ExposeType::Binary, Access::StateSet, nullptr, "Controls whether the TRV should solely rely on an external room sensor or operate in offset mode. `false` = Auto Offset Mode (use this e.g. for exposed radiators) or `true` = Room Sensor Mode (use this e.g. for covered radiators). Please note that this flag only controls how the TRV operates on the value of `External_measured_room_sensor`; only setting this flag without setting the `External_measured_room_sensor` has no (noticeable?) effect.", nullptr, 0, ExposeCategory::State},
    {"window_open_feature", ExposeType::Binary, Access::StateSet, nullptr, "Whether or not the window open feature is enabled", nullptr, 0, ExposeCategory::Config},
    {"window_open_internal", ExposeType::Enum, Access::State, nullptr, "0=Quarantine, 1=Windows are closed, 2=Hold - Windows are maybe about to open, 3=Open window detected, 4=In window open state from external but detected closed locally", kV_window_open_internal, sizeof(kV_window_open_internal) / sizeof(kV_window_open_internal[0]), ExposeCategory::Diagnostic},
    {"window_open_external", ExposeType::Binary, Access::StateSet, nullptr, "Set if the window is open or closed. This setting will trigger a change in the internal window and heating demand.", nullptr, 0, ExposeCategory::State},
    {"day_of_week", ExposeType::Enum, Access::StateSet, nullptr, "Exercise day of week: 0=Sun...6=Sat, 7=undefined", kV_day_of_week, sizeof(kV_day_of_week) / sizeof(kV_day_of_week[0]), ExposeCategory::Config},
    {"trigger_time", ExposeType::String, Access::StateSet, nullptr, "Exercise trigger time. Format: 'HH:MM' (e.g., '14:30'). Send 'undefined' to disable. Note: during DST, the valve may exercise earlier than configured due to a firmware limitation (the TRV uses standard time instead of wall-clock time)", nullptr, 0, ExposeCategory::Config},
    {"algorithm_scale_factor", ExposeType::Numeric, Access::StateSet, nullptr, "Scale factor of setpoint filter timeconstant (\"aggressiveness\" of control algorithm) 1= Quick ... 5=Moderate ... 10=Slow", nullptr, 0, ExposeCategory::State, 1, 10, 0},
    {"load_balancing_enable", ExposeType::Binary, Access::StateSet, nullptr, "Whether or not the thermostat acts as standalone thermostat or shares load with other thermostats in the room. The gateway must update load_room_mean if enabled.", nullptr, 0, ExposeCategory::State},
    {"load_room_mean", ExposeType::Numeric, Access::StateSet, nullptr, "Mean radiator load for room calculated by gateway for load balancing purposes (-8000=undefined)", nullptr, 0, ExposeCategory::State, -8000, 3600, 0},
    {"load_estimate", ExposeType::Numeric, Access::State, nullptr, "Load estimate on this radiator", nullptr, 0, ExposeCategory::State, -8000, 3600, 0},
    {"preheat_status", ExposeType::Binary, Access::State, nullptr, "Specific for pre-heat running in Zigbee Weekly Schedule mode", nullptr, 0, ExposeCategory::State},
    {"preheat_time", ExposeType::Numeric, Access::State, nullptr, "Timestamp of the scheduled setpoint currently being preheated to (read-only)", nullptr, 0, ExposeCategory::State},
    {"adaptation_run_status", ExposeType::Enum, Access::State, nullptr, "Status of adaptation run: None (before first run), In Progress, Valve Characteristic Found, Valve Characteristic Lost", kV_adaptation_run_status, sizeof(kV_adaptation_run_status) / sizeof(kV_adaptation_run_status[0]), ExposeCategory::State},
    {"adaptation_run_settings", ExposeType::Binary, Access::StateSet, nullptr, "Automatic adaptation run enabled (the one during the night)", nullptr, 0, ExposeCategory::State},
    {"adaptation_run_control", ExposeType::Enum, Access::StateSet, nullptr, "Adaptation run control: Initiate Adaptation Run or Cancel Adaptation Run", kV_adaptation_run_control, sizeof(kV_adaptation_run_control) / sizeof(kV_adaptation_run_control[0]), ExposeCategory::State},
    {"regulation_setpoint_offset", ExposeType::Numeric, Access::StateSet, "°C", "Regulation SetPoint Offset in range -2.5°C to 2.5°C in steps of 0.1°C.", nullptr, 0, ExposeCategory::Config},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, up to 6 transitions, e.g. \"06:00/21 22:00/17\"", nullptr, 0, ExposeCategory::State},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, up to 6 transitions, e.g. \"06:00/21 22:00/17\"", nullptr, 0, ExposeCategory::State},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, up to 6 transitions, e.g. \"06:00/21 22:00/17\"", nullptr, 0, ExposeCategory::State},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, up to 6 transitions, e.g. \"06:00/21 22:00/17\"", nullptr, 0, ExposeCategory::State},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, up to 6 transitions, e.g. \"06:00/21 22:00/17\"", nullptr, 0, ExposeCategory::State},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, up to 6 transitions, e.g. \"06:00/21 22:00/17\"", nullptr, 0, ExposeCategory::State},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, up to 6 transitions, e.g. \"06:00/21 22:00/17\"", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0B05}, {1, 0x0201}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0B05, 0x4000, 0x19, 0, 3600, 1, 0x1246},
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0x0000},
    {1, 0x0201, 0x0008, 0x20, 0, 3600, 0, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x40 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x12, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x1C, 0x00 };
constexpr std::uint8_t kRead4[] = { 0x08, 0x00 };
constexpr std::uint8_t kRead5[] = { 0x16, 0x00 };
constexpr std::uint8_t kRead6[] = { 0x15, 0x00 };
constexpr std::uint8_t kRead7[] = { 0x25, 0x00 };
constexpr std::uint8_t kRead8[] = { 0x01, 0x00 };
constexpr std::uint8_t kRead9[] = { 0x04, 0x00 };
constexpr std::uint8_t kRead10[] = { 0x03, 0x00 };
constexpr std::uint8_t kRead11[] = { 0x59, 0x40 };
constexpr std::uint8_t kRead12[] = { 0x21, 0x00 };
constexpr std::uint8_t kRead13[] = { 0x12, 0x40 };
constexpr std::uint8_t kRead14[] = { 0x13, 0x40 };
constexpr std::uint8_t kRead15[] = { 0x14, 0x40 };
constexpr std::uint8_t kRead16[] = { 0x00, 0x40 };
constexpr std::uint8_t kRead17[] = { 0x30, 0x40 };
constexpr std::uint8_t kRead18[] = { 0x31, 0x40 };
constexpr std::uint8_t kRead19[] = { 0x15, 0x40 };
constexpr std::uint8_t kRead20[] = { 0x16, 0x40 };
constexpr std::uint8_t kRead21[] = { 0x51, 0x40 };
constexpr std::uint8_t kRead22[] = { 0x00, 0x40 };
constexpr std::uint8_t kRead23[] = { 0x03, 0x40 };
constexpr std::uint8_t kRead24[] = { 0x10, 0x40 };
constexpr std::uint8_t kRead25[] = { 0x20, 0x40 };
constexpr std::uint8_t kRead26[] = { 0x32, 0x40 };
constexpr std::uint8_t kRead27[] = { 0x40, 0x40 };
constexpr std::uint8_t kRead28[] = { 0x4A, 0x40 };
constexpr std::uint8_t kRead29[] = { 0x4F, 0x40 };
constexpr std::uint8_t kRead30[] = { 0x50, 0x40 };
constexpr std::uint8_t kRead31[] = { 0x4D, 0x40 };
constexpr std::uint8_t kRead32[] = { 0x4E, 0x40 };
constexpr std::uint8_t kRead33[] = { 0x4C, 0x40 };
constexpr std::uint8_t kRead34[] = { 0x4B, 0x40 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0B05, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead5, sizeof(kRead5), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead6, sizeof(kRead6), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead7, sizeof(kRead7), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead8, sizeof(kRead8), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead9, sizeof(kRead9), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead10, sizeof(kRead10), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead11, sizeof(kRead11), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead12, sizeof(kRead12), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead13, sizeof(kRead13), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead14, sizeof(kRead14), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead15, sizeof(kRead15), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0204, 0x00, 0, kRead16, sizeof(kRead16), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead17, sizeof(kRead17), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead18, sizeof(kRead18), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead19, sizeof(kRead19), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead20, sizeof(kRead20), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead21, sizeof(kRead21), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead22, sizeof(kRead22), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead23, sizeof(kRead23), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead24, sizeof(kRead24), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead25, sizeof(kRead25), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead26, sizeof(kRead26), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead27, sizeof(kRead27), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead28, sizeof(kRead28), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead29, sizeof(kRead29), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead30, sizeof(kRead30), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead31, sizeof(kRead31), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead32, sizeof(kRead32), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead33, sizeof(kRead33), 0, 0x1246},
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead34, sizeof(kRead34), 0, 0x1246},
    {ConfigStepOp::Callback, 1, 0, 0, 0, nullptr, 0, 0, 0},
    // z2m {disableResponse: true} only skips the await; the frame keeps its default response.
    {ConfigStepOp::Cmd, 1, 0x0201, 0x02, 0, kGetSchedule, sizeof(kGetSchedule), 0, 0},
};
constexpr const char* kModels[] = { "eTRV0100", "eTRV0101", "eTRV0103", "TRV001", "TRV003", "eT093WRO", "eT093WRG" };
constexpr WhiteLabel kWl[] = { {"Danfoss", "014G2463"}, {"Hive", "UK7004240"}, {"Popp", "701721"} };

}  // namespace

extern const PreparedDefinition kDef_D014G2461{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="014G2461", .vendor="Danfoss",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWl, .white_labels_count=sizeof(kWl)/sizeof(kWl[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=on_event,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .config_callbacks=kCallbacks, .config_callbacks_count=sizeof(kCallbacks)/sizeof(kCallbacks[0]),
};

}  // namespace zhc::devices::danfoss
