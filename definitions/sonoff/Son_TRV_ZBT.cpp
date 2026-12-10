// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: SONOFF TRV-ZBT thermostatic radiator valve. z2m's customSonoffTrvzbt is cluster 0xFC11, which the
// library labels manuSpecificWoolley (the converters below use that name).
// z2m: fz.thermostat (library) with occupied_heating_setpoint 5..30, local_temperature_calibration -10..10,
//   system_mode off / auto / heat, running_state idle / heat; m.battery; customSonoffTrvzbt (0xFC11) attributes:
//   fault_status (faultCode bits 0..5 joined ", ", "none" / "unknown"), screen_direction ("0" / "90" / "180" /
//   "270"), child_lock, open_window, frost_protection_temperature (/ 100), temperature_sensor_select (0 local,
//   1 / 3 remote, 2 remote_source_offline), external_temperature_input (/ 100), idle / closing steps, the three
//   valve voltages (mV), heating / idle valve position (%), temperature_accuracy (/ 100),
//   smart_temperature_control (ON 2 / OFF 1), low_battery_valve_state (close 0 / open_30 30),
//   heat_percentage_hour, valve_travel_calibration (calibrate 0), motor_travel_calibration_status (0 success).
//   Configure: bind hvacThermostat (+ genPowerCfg for m.battery), report localTemp {0, 3600, 50},
//   occupiedHeatingSetpoint {0, 3600, 10}, systemMode {10, 3600}, battery {3600, MAX, 10}; read the
//   thermostat and the 0xFC11 attributes.
// Fix round 1 (W5-T1): temporary mode (temporary_mode_mode / _duration / _target_temperature: a timer or boost
//   change is z2m's three writes as three records of one Write Attributes frame), the weekly schedule
//   (schedule_active_group, schedule_group_to_edit, weekly_schedule_<day>: scheduleGroup 0x13; configure reads
//   the active group, whose answer asks for that group's schedule), remote_temperature_linkage /
//   remote_setpoint_temperature (0x601E) and open_window_detected (0x6030), ZCL arrays the decoder now walks,
//   bluetooth_pairing (command 0x10) and its status; configure also reads the battery.
// C10 phase B: the linkage ON and a setpoint while unlinked, and a temporary-mode duration / temperature while the
//   mode is disabled, are state-only writes (z2m keeps them in its state, no frame); a weekly_schedule_<day> of up to
//   12 transitions is kept whole (the hub keeps texts up to 1,023 bytes since C10 phase A).
// Not ported, with the reason (hub capabilities):
//   - read_temperature_control_history (type, time_range start / end) and temperature_control_history: the answer
//     is a JSON object past the hub's 1,023-byte text bound (a day: 3 series of 24 points of about 75 bytes, about
//     5.4 KB; even one hour of three series is about 250 bytes, a month 3 x 30 points);
//   - identify, OTA.
// SONOFF + MiBoxer parity round, task 7: the fractional bounds and steps of the exposes through value_decimals (setpoint,
//   temporary_mode_target_temperature and remote_setpoint_temperature 5..30 step 0.5, frost 5..15 step 0.5, calibration
//   -10..10 step 0.2, external_temperature_input 0..99.9 step 0.1, temperature_accuracy -1..-0.2 step 0.2).
// TRV-ZBL (z2m sonoff.ts #TRV-ZBL) shares these converters; see its block below kRep.
// z2m-source: sonoff.ts #TRV-ZBT #TRV-ZBL
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink_cmd.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/state_only.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;

bool fz_fault_status(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("16");   // faultCode 0x0010
    if (!v || v->type != ValueType::Uint) return false;
    static constexpr const char* kFaults[] = {
        "temperature_sensor_issue_detected", "valve_adjustment_issue_detected",
        "battery_too_low_please_replace_the_batteries", "battery_too_low_for_firmware_upgrade",
        "battery_status_abnormal", "external_temperature_sensor_connection_issue" };
    const std::uint32_t bits = static_cast<std::uint32_t>(v->u) & 0xFFFFu;
    char buf[256];
    std::size_t off = 0;
    for (unsigned b = 0; b < sizeof(kFaults) / sizeof(kFaults[0]); ++b) {
        if (!(bits & (1u << b))) continue;
        off += static_cast<std::size_t>(std::snprintf(buf + off, sizeof(buf) - off, "%s%s", off ? ", " : "", kFaults[b]));
    }
    if (off == 0) off = static_cast<std::size_t>(std::snprintf(buf, sizeof(buf), "%s", bits ? "unknown" : "none"));
    else if (bits & ~0x3Fu) off += static_cast<std::size_t>(std::snprintf(buf + off, sizeof(buf) - off, ", unknown"));
    const char* s = ctx.alloc_str(buf, off);
    if (!s) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put("fault_status", o);
}
constexpr FzConverter kFzFaultStatus{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_fault_status }, .user_config = nullptr };

#define LK(t) t, sizeof(t) / sizeof(t[0])
constexpr g::ZclWriteLookup kScreen[] = { {"0", 0}, {"90", 1}, {"180", 2}, {"270", 3} };
constexpr g::ZclWriteLookup kLock[] = { {"LOCK", 1}, {"UNLOCK", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kOnOff[] = { {"ON", 1}, {"OFF", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kSensor[] = {
    {"local_temperature", 0}, {"remote_temperature", 1}, {"remote_source_offline", 2}, {"remote_temperature", 3} };
constexpr g::ZclWriteLookup kSmart[] = { {"ON", 2}, {"OFF", 1}, {"true", 2}, {"false", 1} };
constexpr g::ZclWriteLookup kLowBattery[] = { {"close", 0}, {"open_30", 30} };
constexpr g::ZclWriteLookup kCalibrate[] = { {"calibrate", 0} };
constexpr g::ZclAttrRow kRows[] = {
    {0x0021, "screen_direction", 1, LK(kScreen)},
    {0x0000, "child_lock", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6000, "open_window", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6002, "frost_protection_temperature", 100},
    {0x600E, "temperature_sensor_select", 1, LK(kSensor)},
    {0x600D, "external_temperature_input", 100},
    {0x6003, "idle_steps"},
    {0x6004, "closing_steps"},
    {0x6005, "valve_opening_limit_voltage"},
    {0x6006, "valve_closing_limit_voltage"},
    {0x6007, "valve_motor_running_voltage"},
    {0x600B, "heating_valve_position"},
    {0x600C, "idle_valve_position"},
    {0x6011, "temperature_accuracy", 100},
    {0x601C, "low_battery_valve_state", 1, LK(kLowBattery)},
    {0x6033, "heat_percentage_hour"},
};
constexpr g::ZclAttrMap kMap{ kRows, sizeof(kRows) / sizeof(kRows[0]) };
constexpr FzConverter kFzCustom = g::zcl_attr_fz("manuSpecificWoolley", &kMap);

// smart_temperature_control: ON when temperatureControlMode is 2 (m.binary valueOn ["ON", 0x02]);
// motor_travel_calibration_status: "success" for 0, else "fail".
bool fz_custom_flags(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = msg.payload.find("24595"); v && v->type == ValueType::Uint) {   // 0x6013
        Value o{}; o.type = ValueType::Bool; o.b = v->u == 2;
        any |= out.put("smart_temperature_control", o);
    }
    if (const Value* v = msg.payload.find("24631"); v && v->type == ValueType::Uint) {   // 0x6037
        Value o{}; o.type = ValueType::StringRef; o.str = v->u == 0 ? "success" : "fail";
        any |= out.put("motor_travel_calibration_status", o);
    }
    return any;
}
constexpr FzConverter kFzCustomFlags{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_custom_flags }, .user_config = nullptr };

constexpr ::zhc::generic::ZclWriteLookup kH3Lk_kSpecs_11[] = {{"calibrate", 1}};   // W6-H3: z2m's words / values
constexpr g::ZclWriteSpec kSpecs[] = {
    {"screen_direction", 0x0021, 0x20, 0, LK(kScreen)},
    {"child_lock", 0x0000, 0x10, 0, LK(kLock), ::zhc::generic::kZclWriteBinary},
    {"open_window", 0x6000, 0x10, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinary},
    {"frost_protection_temperature", 0x6002, 0x29, 0, nullptr, 0, 0, 100},
    {"temperature_sensor_select", 0x600E, 0x20, 0, LK(kSensor)},
    {"external_temperature_input", 0x600D, 0x29, 0, nullptr, 0, 0, 100},
    {"heating_valve_position", 0x600B, 0x20, 0, nullptr, 0},
    {"idle_valve_position", 0x600C, 0x20, 0, nullptr, 0},
    {"temperature_accuracy", 0x6011, 0x29, 0, nullptr, 0, 0, 100},
    {"smart_temperature_control", 0x6013, 0x30, 0, LK(kSmart), ::zhc::generic::kZclWriteBinary},
    {"low_battery_valve_state", 0x601C, 0x20, 0, LK(kLowBattery)},
    {"valve_travel_calibration", 0x6036, 0x10, 0, kH3Lk_kSpecs_11, sizeof(kH3Lk_kSpecs_11) / sizeof(kH3Lk_kSpecs_11[0])},
};
#undef LK
constexpr TzConverter kTzCustom[] = {
    g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[0]), g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[1]),
    g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[2]), g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[3]),
    g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[4]), g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[5]),
    g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[6]), g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[7]),
    g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[8]), g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[9]),
    g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[10]), g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecs[11]),
};
static_assert(sizeof(kTzCustom) / sizeof(kTzCustom[0]) == sizeof(kSpecs) / sizeof(kSpecs[0]));

// ── W5-T1 fix round 1: temporary mode, weekly schedule, remote linkage, open window, Bluetooth pairing ──
// z2m sonoffExtend.trvzbtTemporaryMode / trvzbtWeeklySchedule / trvzbtReadScheduleOnConfigure /
// trvzbtRemoteTemperatureLinkage / trvzbtHvacNotification / trvzbtBluetoothPairing (sonoff.ts 2970-3528).
// z2m's meta.state is the hub's kept state (ctx.state_text); its in-memory schedule-group cache is the kept
// schedule_group_to_edit / schedule_active_group.

// A number from the set value: a number, or numeric text.
bool as_number(const Value& v, double& out) {
    switch (v.type) {
        case ValueType::Float: out = static_cast<double>(v.f); return std::isfinite(out);
        case ValueType::Int:   out = static_cast<double>(v.i); return true;
        case ValueType::Uint:  out = static_cast<double>(v.u); return true;
        case ValueType::StringRef: {
            if (!v.str || !*v.str) return false;
            char* end = nullptr;
            out = std::strtod(v.str, &end);
            return end && *end == '\0' && std::isfinite(out);
        }
        default: return false;
    }
}
bool kept_text(RuntimeContext& ctx, const char* key, char (&buf)[96]) {
    buf[0] = '\0';
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, buf, sizeof buf)) return false;
    buf[sizeof buf - 1] = '\0';
    return buf[0] != '\0';
}
bool kept_number(RuntimeContext& ctx, const char* key, double& out) {
    char b[96];
    if (!kept_text(ctx, key, b)) return false;
    char* end = nullptr;
    out = std::strtod(b, &end);
    return end && *end == '\0' && std::isfinite(out);
}
// A ZCL frame head on 0xFC11 (no manufacturer code): write (0x10, default response off) or command (0x11).
std::size_t head(std::span<std::uint8_t> f, std::uint8_t fc, std::uint8_t cmd) {
    f[0] = fc; f[1] = 0; f[2] = cmd;
    return 3;
}
void put16(std::span<std::uint8_t> f, std::size_t& p, std::uint32_t v) {
    f[p++] = static_cast<std::uint8_t>(v & 0xFF); f[p++] = static_cast<std::uint8_t>((v >> 8) & 0xFF);
}

// Temporary mode (0x6014 mode: boost 0, timer 1, disabled 0xFF; 0x6015 seconds; 0x6016 °C x 100).
constexpr const char* kTmpModes[] = { "disabled", "timer", "boost" };
constexpr std::uint8_t kTmpModeRaw[] = { 0xFF, 1, 0 };
struct TmpState { int mode; double duration; double target; };
int tmp_mode_index(const char* s) {
    for (std::size_t i = 0; s && i < sizeof(kTmpModes) / sizeof(kTmpModes[0]); ++i)
        if (std::strcmp(s, kTmpModes[i]) == 0) return static_cast<int>(i);
    return -1;
}
bool tmp_duration_ok(double d) { return d >= 1 && d <= 1440; }
bool tmp_target_ok(double t) { return t >= 5 && t <= 30; }
void tmp_boost(TmpState& s) {   // applySonoffTemporaryModeBoost
    if (s.mode != 2) return;
    if (s.duration > 180) s.duration = 180;
    s.target = 30;
}
// getSonoffTemporaryModeState over the kept state, with the reported mode / duration put in first.
TmpState tmp_state(RuntimeContext& ctx, int mode, double duration, bool have_duration) {
    char b[96];
    if (mode < 0 && kept_text(ctx, "temporary_mode_mode", b)) mode = tmp_mode_index(b);
    if (mode < 0) mode = 0;
    double d = 0, t = 0;
    if (!have_duration && !kept_number(ctx, "temporary_mode_duration", d)) d = 0;
    if (have_duration) d = duration;
    if (!tmp_duration_ok(d)) d = 5;   // z2m's default, also for boost
    if (!kept_number(ctx, "temporary_mode_target_temperature", t) || !tmp_target_ok(t)) t = 30;
    TmpState s{mode, d, t};
    tmp_boost(s);
    return s;
}
bool put_tmp(const TmpState& s, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value m{}; m.type = ValueType::StringRef; m.str = kTmpModes[s.mode];
    Value d{}; d.type = ValueType::Float; d.f = static_cast<float>(s.duration);
    Value t{}; t.type = ValueType::Float; t.f = static_cast<float>(s.target);
    return out.put("temporary_mode_mode", m) && out.put("temporary_mode_duration", d) &&
           out.put("temporary_mode_target_temperature", t);
}
bool fz_temporary_mode(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* m = msg.payload.find("24596");   // 0x6014
    const Value* d = msg.payload.find("24597");   // 0x6015
    const Value* t = msg.payload.find("24598");   // 0x6016
    if (!m && !d && !t) return false;
    int mode = -1;
    if (m && m->type == ValueType::Uint)
        for (std::size_t i = 0; i < sizeof(kTmpModeRaw); ++i) if (m->u == kTmpModeRaw[i]) mode = static_cast<int>(i);
    const bool have_d = d && d->type == ValueType::Uint && tmp_duration_ok(static_cast<double>(d->u) / 60.0);
    TmpState s = tmp_state(ctx, mode, have_d ? static_cast<double>(d->u) / 60.0 : 0, have_d);
    if (s.mode == 1 && t && t->type == ValueType::Int && tmp_target_ok(static_cast<double>(t->i) / 100.0))
        s.target = static_cast<double>(t->i) / 100.0;
    tmp_boost(s);
    return put_tmp(s, ctx, out);
}
constexpr FzConverter kFzTemporaryMode{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_temporary_mode }, .user_config = nullptr };
// resolveSonoffTemporaryModeSet. A timer / boost change is the three writes z2m makes (time, temperature, mode),
// as three records of one Write Attributes frame in that order. A duration or temperature changed while the
// mode is disabled z2m only keeps in its state: a state-only write (C10), used when the mode is next started.
// The set value over the kept state (resolveSonoffTemporaryModeSet), shared with TP-WGZBA.
bool tmp_apply(std::string_view key, const Value& in, RuntimeContext& ctx, TmpState& s) {
    s = tmp_state(ctx, -1, 0, false);
    double kd = 0;
    const bool kept_d = kept_number(ctx, "temporary_mode_duration", kd) && tmp_duration_ok(kd);
    double v = 0;
    if (key == "temporary_mode_mode") {
        if (in.type != ValueType::StringRef || (s.mode = tmp_mode_index(in.str)) < 0) return false;
        if (!kept_d) s.duration = 5;
    } else if (key == "temporary_mode_duration") {
        if (!as_number(in, v) || !tmp_duration_ok(v)) return false;
        s.duration = v;
    } else if (key == "temporary_mode_target_temperature") {
        if (!as_number(in, v) || !tmp_target_ok(v)) return false;
        s.target = v;
    } else {
        return false;
    }
    tmp_boost(s);
    return true;
}
bool tz_temporary_mode(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                       RuntimeContext& ctx, std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    TmpState s{};
    if (!tmp_apply(key, in, ctx, s)) return false;
    if (f.size() < 19) return false;
    std::size_t p = head(f, 0x10, 0x02);
    const auto rec = [&](std::uint16_t attr, std::uint8_t type) { put16(f, p, attr); f[p++] = type; };
    const std::uint32_t secs = static_cast<std::uint32_t>(std::lround(s.duration * 60));
    const std::uint32_t temp = static_cast<std::uint32_t>(static_cast<std::int32_t>(std::lround(s.target * 100)));
    if (s.mode == 0) {
        if (key != "temporary_mode_mode") return state_only(n);
        rec(0x6014, 0x20); f[p++] = 0xFF;
    } else {
        rec(0x6015, 0x23); put16(f, p, secs); put16(f, p, secs >> 16);
        rec(0x6016, 0x29); put16(f, p, temp);
        rec(0x6014, 0x20); f[p++] = kTmpModeRaw[s.mode];
    }
    n = p;
    return true;
}

// TP-WGZBA (z2m tpWgzbaTemporaryMode): the same state rules; a set sends setTemporaryMode 0x11 [mode (disabled 0,
// boost 1, timer 2), seconds u32, °C x 100 int16] (disabled: mode and four zero bytes), default response off. A
// duration / temperature changed while disabled z2m keeps in its state only and sends nothing: a state-only write
// (C10). The device answers 0x11 [status, mode, ...]; status 0 sets the mode.
constexpr std::uint8_t kTpCmdMode[] = { 0, 2, 1 };   // by kTmpModes index
bool tz_tp_temporary_mode(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                          RuntimeContext& ctx, std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    TmpState s{};
    if (!tmp_apply(key, in, ctx, s)) return false;
    if (s.mode == 0 && key != "temporary_mode_mode") return state_only(n);
    std::uint8_t body[7] = { kTpCmdMode[s.mode], 0, 0, 0, 0, 0, 0 };
    std::size_t len = 5;
    if (s.mode != 0) {
        const std::uint32_t secs = static_cast<std::uint32_t>(std::lround(s.duration * 60));
        const std::int16_t temp = static_cast<std::int16_t>(std::lround(s.target * 100));
        for (int i = 0; i < 4; ++i) body[1 + i] = static_cast<std::uint8_t>(secs >> (8 * i));
        body[5] = static_cast<std::uint8_t>(temp & 0xFF);
        body[6] = static_cast<std::uint8_t>((static_cast<std::uint16_t>(temp) >> 8) & 0xFF);
        len = 7;
    }
    return ::zhc::sonoff::ewelink_cmd_frame(f, n, 0x11, body, len, false);
}
bool fz_tp_temporary_answer(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                            RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto p = msg.raw_body;
    if (p.size() < 6 || p[0] != 0x00 || p[1] > 2) return false;
    static constexpr int kIndex[] = { 0, 2, 1 };   // command mode -> kTmpModes index
    TmpState s = tmp_state(ctx, kIndex[p[1]], 0, false);
    return put_tmp(s, ctx, out);
}

// TP-WGZBA remote temperature source (remoteTemperatureSource): remoteAttributeLinkage 0x601E, an array of
// uint8 [count, 0, 0, then records type, length, data]; a type-1 record holds the sensor status (0 local, 1 / 3
// remote, 2 remote offline) and the external temperature (int16 °C x 100). All zero (or no record) = local. A set
// writes [01 01 00 01 03 status temp_lo temp_hi], the other value from the kept state: the select defaults to
// remote_temperature, and a non-local select needs a kept external_temperature_input (z2m refuses otherwise).
std::span<const std::uint8_t> array_elements(const Value* v);   // below, with the TRV-ZBT linkage
constexpr const char* kTpSensorValues[] = { "local_temperature", "remote_temperature", "remote_source_offline" };
bool fz_tp_remote_source(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto b = array_elements(msg.payload.find("24606"));
    if (b.empty()) return false;
    bool rest_zero = true;
    for (std::size_t i = 3; i < b.size(); ++i) rest_zero = rest_zero && b[i] == 0;
    bool all_zero = rest_zero;
    for (std::size_t i = 0; i < b.size() && i < 3; ++i) all_zero = all_zero && b[i] == 0;
    Value sel{}; sel.type = ValueType::StringRef;
    if (all_zero || (b.size() >= 3 && b[0] == 0 && rest_zero)) {
        sel.str = kTpSensorValues[0];
        return out.put("temperature_sensor_select", sel);
    }
    if (b.size() < 3) return false;
    std::size_t off = 3;
    for (unsigned parsed = 0; off + 1 < b.size() && parsed < b[0]; ++parsed) {
        const std::uint8_t type = b[off], len = b[off + 1];
        off += 2;
        if (off + len > b.size()) break;
        const std::size_t at = off;
        off += len;
        if (type != 0x01 || len != 0x03 || b[at] > 3) continue;
        sel.str = kTpSensorValues[b[at] == 3 ? 1 : b[at]];
        Value t{}; t.type = ValueType::Float;
        t.f = std::round(static_cast<float>(static_cast<std::int16_t>(b[at + 1] | (b[at + 2] << 8))) / 10.0f) / 10.0f;
        return out.put("temperature_sensor_select", sel) && out.put("external_temperature_input", t);
    }
    return false;
}
bool tz_tp_remote_source(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                         RuntimeContext& ctx, std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    char b[96];
    int sel = 1;
    if (kept_text(ctx, "temperature_sensor_select", b)) {
        sel = -1;
        for (int i = 0; i < 3; ++i) if (std::strcmp(b, kTpSensorValues[i]) == 0) sel = i;
        if (sel < 0) return false;
    }
    double ext = 0;
    bool have_ext = kept_number(ctx, "external_temperature_input", ext) && ext >= 0 && ext <= 99.9;
    if (key == "external_temperature_input") {
        if (!as_number(in, ext) || ext < 0 || ext > 99.9 + 1e-9) return false;
    } else {
        if (in.type != ValueType::StringRef || !in.str) return false;
        sel = -1;
        for (int i = 0; i < 3; ++i) if (std::strcmp(in.str, kTpSensorValues[i]) == 0) sel = i;
        if (sel < 0) return false;
        if (!have_ext) {
            if (sel != 0) return false;
            ext = 0;
        }
    }
    const std::int16_t raw = static_cast<std::int16_t>(std::lround(ext * 100));
    const std::uint8_t frame[] = { 0x10, 0x00, 0x02, 0x1E, 0x60, 0x48, 0x20, 0x08, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03,
                                   std::uint8_t(sel), std::uint8_t(raw & 0xFF),
                                   std::uint8_t((static_cast<std::uint16_t>(raw) >> 8) & 0xFF) };
    if (f.size() < sizeof(frame)) return false;
    std::memcpy(f.data(), frame, sizeof(frame));
    n = sizeof(frame);
    return true;
}

// Weekly schedule: three groups ("1".."3" = 0..2), the scheduleGroup command 0x13 with a LIST_UINT8 body.
constexpr const char* kDays[] = { "sunday", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday" };
constexpr const char* kGroups[] = { "1", "2", "3" };
int group_index(const char* s) {
    for (int i = 0; s && i < 3; ++i) if (std::strcmp(s, kGroups[i]) == 0) return i;
    return -1;
}
// getSonoffTrvzbtScheduleSelectedNum: the group being edited, else the active one, else 1.
int selected_group(RuntimeContext& ctx) {
    char b[96];
    int g = kept_text(ctx, "schedule_group_to_edit", b) ? group_index(b) : -1;
    if (g < 0 && kept_text(ctx, "schedule_active_group", b)) g = group_index(b);
    return g < 0 ? 0 : g;
}
struct Transition { std::uint16_t time; std::int16_t setpoint; };
// parseSonoffTrvzbtScheduleString: up to 12 "HH:mm/temperature" separated by spaces, sorted as text, the first
// at 00:00, 5..30 °C with up to two decimals.
int parse_schedule(const char* text, Transition (&out)[12]) {
    char tok[12][16];
    int n = 0;
    for (const char* p = text; p && *p;) {
        while (*p == ' ' || *p == '\t' || *p == '\n') ++p;
        if (!*p) break;
        const char* e = p;
        while (*e && *e != ' ' && *e != '\t' && *e != '\n') ++e;
        const std::size_t len = static_cast<std::size_t>(e - p);
        if (n == 12 || len >= sizeof(tok[0])) return -1;
        std::memcpy(tok[n], p, len);
        tok[n++][len] = '\0';
        p = e;
    }
    if (n == 0) return -1;
    const char* sorted[12];
    for (int i = 0; i < n; ++i) sorted[i] = tok[i];
    std::sort(sorted, sorted + n, [](const char* a, const char* b) { return std::strcmp(a, b) < 0; });
    for (int i = 0; i < n; ++i) {
        const char* t = sorted[i];
        const auto dig = [](char c) { return c >= '0' && c <= '9'; };
        if (!dig(t[0]) || !dig(t[1]) || t[2] != ':' || !dig(t[3]) || !dig(t[4]) || t[5] != '/') return -1;
        const int hh = (t[0] - '0') * 10 + (t[1] - '0'), mm = (t[3] - '0') * 10 + (t[4] - '0');
        if (hh > 23 || mm > 59) return -1;
        const char* q = t + 6;
        if (!dig(*q)) return -1;
        while (dig(*q)) ++q;
        if (*q == '.') {
            ++q;
            int k = 0;
            while (dig(*q)) { ++q; ++k; }
            if (k < 1 || k > 2) return -1;
        }
        if (*q) return -1;
        const double temp = std::strtod(t + 6, nullptr);
        if (temp < 5 || temp > 30) return -1;
        out[i] = {static_cast<std::uint16_t>(hh * 60 + mm), static_cast<std::int16_t>(std::lround(temp * 100))};
    }
    return out[0].time == 0 ? n : -1;
}
bool tz_weekly_schedule(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition&,
                        RuntimeContext& ctx, std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    const int day = static_cast<int>(reinterpret_cast<std::uintptr_t>(self.user_config));
    if (in.type != ValueType::StringRef || day < 0 || day > 6) return false;
    (void)key;
    Transition tr[12];
    const int count = parse_schedule(in.str, tr);
    if (count < 1 || f.size() < 3 + 6 + 4 * static_cast<std::size_t>(count)) return false;
    std::size_t p = head(f, 0x11, 0x13);
    const std::uint8_t hdr[] = { 0x01, 0x01, static_cast<std::uint8_t>(selected_group(ctx)),
                                 static_cast<std::uint8_t>(count), static_cast<std::uint8_t>(1u << day), 0x01 };
    for (std::uint8_t b : hdr) f[p++] = b;
    for (int i = 0; i < count; ++i) {
        put16(f, p, tr[i].time);
        put16(f, p, static_cast<std::uint16_t>(tr[i].setpoint));
    }
    n = p;
    return true;
}
bool tz_schedule_group(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                       RuntimeContext&, std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    const int g = in.type == ValueType::StringRef ? group_index(in.str)
                : in.type == ValueType::Uint && in.u >= 1 && in.u <= 3 ? static_cast<int>(in.u) - 1 : -1;
    if (g < 0) return false;
    std::size_t p = 0;
    if (key == "schedule_active_group") {   // write weeklyScheduleActiveNum
        p = head(f, 0x10, 0x02);
        put16(f, p, 0x601D); f[p++] = 0x20; f[p++] = static_cast<std::uint8_t>(g);
    } else {                                // schedule_group_to_edit: read that group's schedule
        p = head(f, 0x11, 0x13);
        f[p++] = 0x01; f[p++] = 0x00; f[p++] = static_cast<std::uint8_t>(g);
    }
    n = p;
    return true;
}
// weeklyScheduleActiveNum: the active group, also as the group to edit while none is chosen. The answer to the
// configure read asks for that group's schedule (trvzbtReadScheduleOnConfigure): the configure's Callback step
// marks scratch[kScheduleAsk] just before that read, and the first answer clears it.
constexpr std::size_t kScheduleAsk = 0;
bool cb_schedule_ask(std::uint16_t, std::uint8_t, RuntimeContext& ctx) {
    if (DeviceRuntimeState* st = ctx.device_state()) st->scratch[kScheduleAsk] = 1;
    return true;
}
bool fz_schedule_active(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("24605");   // 0x601D
    if (!v || v->type != ValueType::Uint || v->u > 2) return false;
    const std::uint8_t g = static_cast<std::uint8_t>(v->u);
    Value o{}; o.type = ValueType::StringRef; o.str = kGroups[g];
    bool any = out.put("schedule_active_group", o);
    char b[96];
    if (!kept_text(ctx, "schedule_group_to_edit", b) || group_index(b) < 0) any |= out.put("schedule_group_to_edit", o);
    DeviceRuntimeState* st = ctx.device_state();
    if (msg.type == MessageType::ReadResponse && st && st->scratch[kScheduleAsk] && ctx.configure_cmd) {
        st->scratch[kScheduleAsk] = 0;
        const std::uint8_t body[] = { 0x01, 0x00, g };
        ctx.configure_cmd(ctx.device_index, msg.src_endpoint, 0xFC11, 0x13, body, sizeof(body),
                          kStepFlagDisableDefaultResponse, 0, 0);
    }
    return any;
}
constexpr FzConverter kFzScheduleActive{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_schedule_active }, .user_config = nullptr };
// formatSonoffTrvzbtScheduleTransitions: valid transitions by time, "HH:mm/temperature" (JS number text).
std::size_t format_schedule(Transition* tr, int n, char* buf, std::size_t cap) {
    // An insertion sort (at most 12): std::sort's insertion pass trips -Warray-bounds on the P4 build (W6-H4).
    auto before = [](const Transition& a, const Transition& b) {
        return a.time != b.time ? a.time < b.time : a.setpoint < b.setpoint; };
    for (int i = 1; i < n; ++i)
        for (int j = i; j > 0 && before(tr[j], tr[j - 1]); --j) std::swap(tr[j], tr[j - 1]);
    std::size_t off = 0;
    for (int i = 0; i < n; ++i) {
        const int sp = tr[i].setpoint;
        if (tr[i].time >= 24 * 60 || sp < 500 || sp > 3000) continue;
        char t[12];
        if (sp % 100 == 0) std::snprintf(t, sizeof t, "%d", sp / 100);
        else if (sp % 10 == 0) std::snprintf(t, sizeof t, "%d.%d", sp / 100, (sp % 100) / 10);
        else std::snprintf(t, sizeof t, "%d.%02d", sp / 100, sp % 100);
        const int w = std::snprintf(buf + off, cap - off, "%s%02u:%02u/%s", off ? " " : "", tr[i].time / 60u,
                                    tr[i].time % 60u, t);
        if (w < 0 || static_cast<std::size_t>(w) >= cap - off) break;
        off += static_cast<std::size_t>(w);
    }
    buf[off] = '\0';
    return off;
}
// scheduleGroup 0x13 from the valve: a read response (the group's days) or a write response (status), mirrored
// only for the group being edited (shouldMirrorSonoffTrvzbtSelectedSchedule).
bool fz_schedule_cmd(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto p = msg.raw_body;
    if (p.size() < 4 || p[0] != 0x01 || p[2] > 2) return false;
    const std::uint8_t g = p[2];
    const bool mirror = g == selected_group(ctx);
    if (p[1] == 0x01) {
        if (!mirror) return false;
        Value o{}; o.type = ValueType::StringRef; o.str = p[3] == 0x00 ? "success" : "fail";
        return out.put("weekly_schedule_status", o);
    }
    if (p[1] != 0x00 || p.size() < 6) return false;
    const unsigned count = p[3], days = p[4], mode = p[5];
    Transition tr[12];
    int n = 0;
    std::size_t off = 6;
    for (unsigned i = 0; i < count; ++i) {
        if (off + 2 > p.size()) return false;
        const std::uint16_t time = static_cast<std::uint16_t>(p[off] | (p[off + 1] << 8));
        off += 2;
        std::int16_t heat = 0;
        if (mode & 0x01) {
            if (off + 2 > p.size()) return false;
            heat = static_cast<std::int16_t>(p[off] | (p[off + 1] << 8));
            off += 2;
        }
        if (mode & 0x02) {
            if (off + 2 > p.size()) return false;
            off += 2;
        }
        if (n < 12) tr[n++] = {time, heat};
    }
    if (!mirror) return false;
    char buf[160];
    const std::size_t len = format_schedule(tr, n, buf, sizeof buf);
    const char* text = ctx.alloc_str(buf, len);
    if (!text) return false;
    Value grp{}; grp.type = ValueType::StringRef; grp.str = kGroups[g];
    bool any = out.put("schedule_group_to_edit", grp);
    char key[32];
    for (unsigned d = 0; d < 7; ++d) {
        if (!(days & (1u << d))) continue;
        std::snprintf(key, sizeof key, "weekly_schedule_%s", kDays[d]);
        const char* k = ctx.alloc_str(key, std::strlen(key));
        Value o{}; o.type = ValueType::StringRef; o.str = text;
        if (k) any |= out.put(k, o);
    }
    return any;
}
#define FZ_CMD(name, F, cmd, dir) constexpr FzConverter name{ \
    .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley", .type_mask = type_bit(MessageType::Command), \
    .command_id = cmd, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, \
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::dir, \
    .fn = { .zcl_fn = F }, .user_config = nullptr }
FZ_CMD(kFzScheduleCmd, fz_schedule_cmd, 0x13, ServerToClient);
FZ_CMD(kFzScheduleCmdC, fz_schedule_cmd, 0x13, ClientToServer);

// Remote temperature linkage (0x601E) and the HVAC notification (0x6030): ZCL arrays of uint8.
std::span<const std::uint8_t> array_elements(const Value* v) {
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 3) return {};
    return v->bytes.subspan(3);   // after the element type and the count
}
bool fz_remote_linkage(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const auto b = array_elements(msg.payload.find("24606")); b.size() >= 3) {   // parseSonoffTrvzbtRemote…
        const unsigned count = b[0];
        std::size_t off = 3;
        for (unsigned parsed = 0; off + 1 < b.size() && parsed < count; ++parsed) {
            const std::uint8_t type = b[off], len = b[off + 1];
            off += 2;
            if (off + len > b.size()) break;
            const std::size_t at = off;
            off += len;
            if (type != 0x02 || len != 0x03) continue;
            if (b[at] > 0x03) break;
            Value l{}; l.type = ValueType::Bool; l.b = b[at] == 0x01 || b[at] == 0x03;
            Value t{}; t.type = ValueType::Float;
            t.f = static_cast<float>(static_cast<std::int16_t>(b[at + 1] | (b[at + 2] << 8))) / 100.0f;
            any |= out.put("remote_temperature_linkage", l);
            any |= out.put("remote_setpoint_temperature", t);
            break;
        }
    }
    if (const auto b = array_elements(msg.payload.find("24624")); b.size() >= 3 && b[0] == 0x00 && b[1] >= 1) {
        Value o{}; o.type = ValueType::Bool; o.b = b[2] == 0x01;
        any |= out.put("open_window_detected", o);
    }
    return any;
}
constexpr FzConverter kFzRemoteLinkage{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_remote_linkage }, .user_config = nullptr };
int on_off(const Value& v) {
    if (v.type == ValueType::Bool) return v.b ? 1 : 0;
    if (v.type != ValueType::StringRef || !v.str) return -1;
    if (std::strcmp(v.str, "ON") == 0 || std::strcmp(v.str, "true") == 0) return 1;
    if (std::strcmp(v.str, "OFF") == 0 || std::strcmp(v.str, "false") == 0) return 0;
    return -1;
}
// buildSonoffTrvzbtRemoteTemperatureLinkage written as the ARRAY attribute 0x601E, exactly where z2m writes: OFF
// (with the kept setpoint, else 0) and a setpoint while the kept linkage is ON. ON, and a setpoint while not
// linked, z2m keeps in its state only and sends nothing: state-only writes (C10). Junk is refused.
bool tz_remote_linkage(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                       RuntimeContext& ctx, std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    double temp = 0;
    int linked = 0;
    if (key == "remote_temperature_linkage") {
        if ((linked = on_off(in)) < 0) return false;
        if (linked) return state_only(n);   // ON: z2m keeps it in its state
        if (!kept_number(ctx, "remote_setpoint_temperature", temp) || temp < 5 || temp > 30) temp = 0;
    } else {
        if (!as_number(in, temp) || temp < 5 || temp > 30) return false;
        char b[96];
        linked = kept_text(ctx, "remote_temperature_linkage", b) &&
                 (std::strcmp(b, "1") == 0 || std::strcmp(b, "ON") == 0 || std::strcmp(b, "true") == 0);
        if (!linked) return state_only(n);   // z2m: state only
    }
    if (f.size() < 17) return false;
    std::size_t p = head(f, 0x10, 0x02);
    put16(f, p, 0x601E); f[p++] = 0x48; f[p++] = 0x20; put16(f, p, 8);
    const std::uint8_t body[] = { 0x01, 0x01, 0x00, 0x02, 0x03, static_cast<std::uint8_t>(linked) };
    for (std::uint8_t b : body) f[p++] = b;
    put16(f, p, static_cast<std::uint16_t>(static_cast<std::int16_t>(std::lround(temp * 100))));
    n = p;
    return true;
}

// Bluetooth pairing: command 0x10 [0x03, 0x01, start 1 / stop 2]; the valve answers [0x03, status].
bool tz_bluetooth(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                  std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    if (in.type != ValueType::StringRef || !in.str) return false;
    const std::uint8_t ev = std::strcmp(in.str, "start") == 0 ? 0x01 : std::strcmp(in.str, "stop") == 0 ? 0x02 : 0;
    if (!ev) return false;
    std::size_t p = head(f, 0x11, 0x10);
    f[p++] = 0x03; f[p++] = 0x01; f[p++] = ev;
    n = p;
    return true;
}
bool fz_bluetooth(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto p = msg.raw_body;
    if (p.size() < 2 || p[0] != 0x03) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = p[1] == 0x00 ? "success" : "fail";
    return out.put("bluetooth_pairing_status", o);
}
FZ_CMD(kFzBluetooth, fz_bluetooth, 0x10, ServerToClient);
FZ_CMD(kFzBluetoothC, fz_bluetooth, 0x10, ClientToServer);
#undef FZ_CMD

#define TZ(k, fn, cmd, cfg) TzConverter{k, "manuSpecificWoolley", 0xFC11, cmd, fn, cfg}
const TzConverter kTzExtra[] = {
    TZ("temporary_mode_mode", tz_temporary_mode, 0x02, nullptr),
    TZ("temporary_mode_duration", tz_temporary_mode, 0x02, nullptr),
    TZ("temporary_mode_target_temperature", tz_temporary_mode, 0x02, nullptr),
    TZ("schedule_active_group", tz_schedule_group, 0x02, nullptr),
    TZ("schedule_group_to_edit", tz_schedule_group, 0x13, nullptr),
    TZ("weekly_schedule_sunday", tz_weekly_schedule, 0x13, reinterpret_cast<const void*>(std::uintptr_t{0})),
    TZ("weekly_schedule_monday", tz_weekly_schedule, 0x13, reinterpret_cast<const void*>(std::uintptr_t{1})),
    TZ("weekly_schedule_tuesday", tz_weekly_schedule, 0x13, reinterpret_cast<const void*>(std::uintptr_t{2})),
    TZ("weekly_schedule_wednesday", tz_weekly_schedule, 0x13, reinterpret_cast<const void*>(std::uintptr_t{3})),
    TZ("weekly_schedule_thursday", tz_weekly_schedule, 0x13, reinterpret_cast<const void*>(std::uintptr_t{4})),
    TZ("weekly_schedule_friday", tz_weekly_schedule, 0x13, reinterpret_cast<const void*>(std::uintptr_t{5})),
    TZ("weekly_schedule_saturday", tz_weekly_schedule, 0x13, reinterpret_cast<const void*>(std::uintptr_t{6})),
    TZ("remote_temperature_linkage", tz_remote_linkage, 0x02, nullptr),
    TZ("remote_setpoint_temperature", tz_remote_linkage, 0x02, nullptr),
    TZ("bluetooth_pairing", tz_bluetooth, 0x10, nullptr),
};
#undef TZ

// z2m-source: v26.139.0 (W6-H3): TRV-ZBT's valve_travel_calibration writes {calibrate: 0}; TRV-ZBL's writes 1.
constexpr g::ZclWriteSpec kSpecCalibrateZbt{"valve_travel_calibration", 0x6036, 0x10, 0, kCalibrate, sizeof(kCalibrate) / sizeof(kCalibrate[0])};
constexpr TzConverter kTzCalibrateZbt = g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpecCalibrateZbt);
const TzConverter* const kTz[] = {
    &g::kTzThermostat, &g::kTzThermostatOccupiedHeatingSetpoint, &g::kTzThermostatLocalTemperatureCalibrationPm10,
    &kTzCustom[0], &kTzCustom[1], &kTzCustom[2], &kTzCustom[3], &kTzCustom[4], &kTzCustom[5], &kTzCustom[6],
    &kTzCustom[7], &kTzCustom[8], &kTzCustom[9], &kTzCustom[10], &kTzCalibrateZbt,
    &kTzExtra[0], &kTzExtra[1], &kTzExtra[2], &kTzExtra[3], &kTzExtra[4], &kTzExtra[5], &kTzExtra[6], &kTzExtra[7],
    &kTzExtra[8], &kTzExtra[9], &kTzExtra[10], &kTzExtra[11], &kTzExtra[12], &kTzExtra[13], &kTzExtra[14] };
const FzConverter* const kFz[] = { &g::kFzThermostatZ2m, &g::kFzBattery, &kFzFaultStatus, &kFzCustom, &kFzCustomFlags,
    &kFzTemporaryMode, &kFzScheduleActive, &kFzScheduleCmd, &kFzScheduleCmdC, &kFzRemoteLinkage, &kFzBluetooth,
    &kFzBluetoothC };

constexpr const char* kModes[] = { "off", "auto", "heat" };
constexpr const char* kRunning[] = { "idle", "heat" };
constexpr const char* kScreenValues[] = { "0", "90", "180", "270" };
constexpr const char* kSensorValues[] = { "local_temperature", "remote_temperature", "remote_source_offline" };
constexpr const char* kLowBatteryValues[] = { "close", "open_30" };
constexpr const char* kCalibrateValues[] = { "calibrate" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define DEG "\xC2\xB0""C"
#define DIAG(key, unit) {key, ExposeType::Numeric, Access::State, unit, nullptr, nullptr, 0, ExposeCategory::Diagnostic}
#define SCHED(key) {key, ExposeType::String, Access::StateSet, nullptr, \
    "Transitions of the day for the group being edited, 'HH:mm/temperature' separated by spaces, the first at " \
    "00:00, up to 12, 5-30 " DEG, nullptr, 0}
constexpr const char* kBluetoothValues[] = { "start", "stop" };
constexpr const char* kBluetoothStatus[] = { "success", "fail" };
constexpr Expose kExp[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, DEG, "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 50, 300, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, DEG, "Current temperature measured on the device", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, DEG,
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -100, 100, 2, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the thermostat", N(kModes)},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", N(kRunning)},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"fault_status", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"screen_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kScreenValues), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"open_window", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"frost_protection_temperature", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0,
     ExposeCategory::Config, 50, 150, 5, 1},
    {"temperature_sensor_select", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kSensorValues),
     ExposeCategory::Config},
    {"external_temperature_input", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0,
     ExposeCategory::Config, 0, 999, 1, 1},
    DIAG("idle_steps", nullptr), DIAG("closing_steps", nullptr), DIAG("valve_opening_limit_voltage", "mV"),
    DIAG("valve_closing_limit_voltage", "mV"), DIAG("valve_motor_running_voltage", "mV"),
    {"heating_valve_position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config,
     0, 100, 1},
    {"idle_valve_position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config,
     0, 100, 1},
    {"temperature_accuracy", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0, ExposeCategory::Config,
     -10, -2, 2, 1},
    {"smart_temperature_control", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Config},
    {"temporary_mode_mode", ExposeType::Enum, Access::StateSet, nullptr, "Temporary mode: boost or timer",
     N(kTmpModes)},
    {"temporary_mode_duration", ExposeType::Numeric, Access::StateSet, "minutes",
     "Boost Mode: Sets maximum TRV temperature for up to 180 minutes. Timer Mode: Customizes temperature and "
     "duration, up to 24 hours.", nullptr, 0, ExposeCategory::State, 1, 1440, 1},
    {"temporary_mode_target_temperature", ExposeType::Numeric, Access::StateSet, DEG,
     "Target temperature of the timer mode (boost uses 30)", nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"low_battery_valve_state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kLowBatteryValues),
     ExposeCategory::Config},
    {"schedule_active_group", ExposeType::Enum, Access::StateSet, nullptr,
     "Schedule group the valve follows in auto mode", N(kGroups)},
    {"schedule_group_to_edit", ExposeType::Enum, Access::StateSet, nullptr,
     "Schedule group the weekly_schedule_* values read and write", N(kGroups)},
    SCHED("weekly_schedule_sunday"), SCHED("weekly_schedule_monday"), SCHED("weekly_schedule_tuesday"),
    SCHED("weekly_schedule_wednesday"), SCHED("weekly_schedule_thursday"), SCHED("weekly_schedule_friday"),
    SCHED("weekly_schedule_saturday"),
    {"remote_temperature_linkage", ExposeType::Binary, Access::StateSet, nullptr,
     "Enables or disables target temperature linkage with the thermostat.", nullptr, 0},
    {"remote_setpoint_temperature", ExposeType::Numeric, Access::StateSet, DEG,
     "Target temperature received from the thermostat while linkage is enabled.",
     nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"open_window_detected", ExposeType::Binary, Access::State, nullptr, "An open window was detected", nullptr, 0},
    {"heat_percentage_hour", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic,
     0, 100, 1},
    {"valve_travel_calibration", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kCalibrateValues),
     ExposeCategory::Config},
    {"motor_travel_calibration_status", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Diagnostic},
    {"bluetooth_pairing", ExposeType::Enum, Access::Set, nullptr, "Start or stop Bluetooth pairing",
     N(kBluetoothValues), ExposeCategory::Config},
    {"bluetooth_pairing_status", ExposeType::Enum, Access::State, nullptr, "Result of the last Bluetooth pairing",
     N(kBluetoothStatus), ExposeCategory::Diagnostic},
};
constexpr const char* kOrientationValues[] = { "standard", "flipped" };
constexpr Expose kExpZbl[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, DEG, "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 50, 300, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, DEG, "Current temperature measured on the device", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, DEG,
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -100, 100, 2, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the thermostat", N(kModes)},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", N(kRunning)},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"fault_status", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"screen_orientation", ExposeType::Enum, Access::StateSet, nullptr, "Select the display orientation.",
     N(kOrientationValues), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"open_window", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"frost_protection_temperature", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0,
     ExposeCategory::Config, 50, 150, 5, 1},
    {"temperature_sensor_select", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kSensorValues),
     ExposeCategory::Config},
    {"external_temperature_input", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0,
     ExposeCategory::Config, 0, 999, 1, 1},
    DIAG("idle_steps", nullptr), DIAG("closing_steps", nullptr), DIAG("valve_opening_limit_voltage", "mV"),
    DIAG("valve_closing_limit_voltage", "mV"), DIAG("valve_motor_running_voltage", "mV"),
    {"heating_valve_position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config,
     0, 100, 1},
    {"idle_valve_position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config,
     0, 100, 1},
    {"temperature_accuracy", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0, ExposeCategory::Config,
     -10, -2, 2, 1},
    {"smart_temperature_control", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Config},
    {"low_battery_valve_state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kLowBatteryValues),
     ExposeCategory::Config},
    {"heat_percentage_hour", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic,
     0, 100, 1},
    {"valve_travel_calibration", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kCalibrateValues),
     ExposeCategory::Config},
    {"motor_travel_calibration_status", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Diagnostic},
    {"temporary_mode_mode", ExposeType::Enum, Access::StateSet, nullptr, "Temporary mode: boost or timer",
     N(kTmpModes)},
    {"temporary_mode_duration", ExposeType::Numeric, Access::StateSet, "minutes",
     "Boost Mode: Sets maximum TRV temperature for up to 180 minutes. Timer Mode: Customizes temperature and "
     "duration, up to 24 hours.", nullptr, 0, ExposeCategory::State, 1, 1440, 1},
    {"temporary_mode_target_temperature", ExposeType::Numeric, Access::StateSet, DEG,
     "Target temperature of the timer mode (boost uses 30)", nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"schedule_active_group", ExposeType::Enum, Access::StateSet, nullptr,
     "Schedule group the valve follows in auto mode", N(kGroups)},
    {"schedule_group_to_edit", ExposeType::Enum, Access::StateSet, nullptr,
     "Schedule group the weekly_schedule_* values read and write", N(kGroups)},
    SCHED("weekly_schedule_sunday"), SCHED("weekly_schedule_monday"), SCHED("weekly_schedule_tuesday"),
    SCHED("weekly_schedule_wednesday"), SCHED("weekly_schedule_thursday"), SCHED("weekly_schedule_friday"),
    SCHED("weekly_schedule_saturday"),
    {"remote_temperature_linkage", ExposeType::Binary, Access::StateSet, nullptr,
     "Enables or disables target temperature linkage with the thermostat.", nullptr, 0},
    {"remote_setpoint_temperature", ExposeType::Numeric, Access::StateSet, DEG,
     "Target temperature received from the thermostat while linkage is enabled.",
     nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"open_window_detected", ExposeType::Binary, Access::State, nullptr, "An open window was detected", nullptr, 0},
};
#undef SCHED
#undef N
#undef DEG
#undef DIAG
constexpr BindingSpec kBind[] = { {1, 0x0201}, {0, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 50, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0},
    {1, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0},
    {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
};
constexpr std::uint8_t kReadThermostat[] = { 0x00, 0x00, 0x10, 0x00, 0x12, 0x00, 0x1C, 0x00, 0x29, 0x00 };
constexpr std::uint8_t kReadCustomA[] = {
    0x00, 0x00, 0x10, 0x00, 0x21, 0x00, 0x00, 0x60, 0x02, 0x60, 0x03, 0x60, 0x04, 0x60, 0x05, 0x60 };
constexpr std::uint8_t kReadCustomB[] = {
    0x06, 0x60, 0x07, 0x60, 0x0B, 0x60, 0x0C, 0x60, 0x0D, 0x60, 0x0E, 0x60, 0x11, 0x60, 0x13, 0x60 };
constexpr std::uint8_t kReadCustomC[] = { 0x1C, 0x60, 0x33, 0x60, 0x37, 0x60 };
// Temporary mode, active schedule group (its response asks for the group's schedule), remote linkage; battery.
constexpr std::uint8_t kReadCustomD[] = { 0x14, 0x60, 0x15, 0x60, 0x16, 0x60, 0x1D, 0x60, 0x1E, 0x60 };
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
#define READ(cl, ids) {ConfigStepOp::Read, 1, cl, 0, 0, ids, sizeof(ids), 0, 0}
constexpr ConfigStep kSteps[] = {
    READ(0x0201, kReadThermostat), READ(0xFC11, kReadCustomA), READ(0xFC11, kReadCustomB), READ(0xFC11, kReadCustomC),
    {ConfigStepOp::Callback, 1, 0, 0, 0, nullptr, 0, 0, 0},   // cb_schedule_ask: the next 0x601D answer asks
    READ(0xFC11, kReadCustomD), READ(0x0001, kReadBattery) };
constexpr ConfigCallbackFn kCallbacks[] = { cb_schedule_ask };
#undef READ
// ── TRV-ZBL: the same customSonoffTrvzbt cluster; screen_orientation (standard 0 / flipped 2) replaces
// screen_direction, temperature_accuracy -1..-0.2. Configure (m.thermostat): bind hvacThermostat, report
// localTemp {0, 1 h, 50}, occupiedHeatingSetpoint {0, 1 h, 10}, systemMode {10, 1 h, 0}; m.battery without
// reporting; the custom attributes z2m lists read in batches.
constexpr g::ZclWriteLookup kOrientation[] = { {"standard", 0}, {"flipped", 2} };
constexpr g::ZclAttrRow kRowsZbl[] = { {0x0021, "screen_orientation", 1, kOrientation, 2} };
constexpr g::ZclAttrMap kMapZbl{ kRowsZbl, 1 };
constexpr FzConverter kFzOrientation = g::zcl_attr_fz("manuSpecificWoolley", &kMapZbl);
constexpr g::ZclWriteSpec kOrientationSpec{"screen_orientation", 0x0021, 0x20, 0, kOrientation, 2};
constexpr TzConverter kTzOrientation = g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kOrientationSpec);
// kFzCustom's screen_direction row stays: a 0 / 2 report also yields screen_direction, which TRV-ZBL does not expose.
// TRV-ZBL has TRV-ZBT's temporary mode, weekly schedule, remote linkage and open window (the same z2m extends),
// not its Bluetooth pairing or history.
// TRV-ZBL's remote temperature source is z2m's remoteTemperatureSource("customSonoffTrvzbt"): TP-WGZBA's 0x601E
// array, not TRV-ZBT's 0x600E / 0x600D attributes (W5-T2c fix round 1).
constexpr FzConverter kFzZblRemoteSource{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_tp_remote_source }, .user_config = nullptr };
constexpr TzConverter kTzZblRemoteSource[] = {
    {"temperature_sensor_select", "manuSpecificWoolley", 0xFC11, 0x02, tz_tp_remote_source, nullptr},
    {"external_temperature_input", "manuSpecificWoolley", 0xFC11, 0x02, tz_tp_remote_source, nullptr} };
const FzConverter* const kFzZbl[] = {
    &g::kFzThermostatZ2m, &g::kFzBattery, &kFzFaultStatus, &kFzCustom, &kFzCustomFlags, &kFzOrientation,
    &kFzTemporaryMode, &kFzScheduleActive, &kFzScheduleCmd, &kFzScheduleCmdC, &kFzRemoteLinkage, &kFzZblRemoteSource };
const TzConverter* const kTzZbl[] = {
    &g::kTzThermostat, &g::kTzThermostatOccupiedHeatingSetpoint, &g::kTzThermostatLocalTemperatureCalibrationPm10,
    &kTzOrientation, &kTzCustom[1], &kTzCustom[2], &kTzCustom[3], &kTzZblRemoteSource[0], &kTzZblRemoteSource[1],
    &kTzCustom[6], &kTzCustom[7], &kTzCustom[8], &kTzCustom[9], &kTzCustom[10], &kTzCustom[11],
    &kTzExtra[0], &kTzExtra[1], &kTzExtra[2], &kTzExtra[3], &kTzExtra[4], &kTzExtra[5], &kTzExtra[6], &kTzExtra[7],
    &kTzExtra[8], &kTzExtra[9], &kTzExtra[10], &kTzExtra[11], &kTzExtra[12], &kTzExtra[13] };
constexpr BindingSpec kBindZbl[] = { {0, 0x0201} };
constexpr ReportingSpec kRepZbl[] = {
    {0, 0x0201, 0x0000, 0x29, 0, 3600, 50, 0},
    {0, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0},
    {0, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0},
};
#define A(x) std::uint8_t((x) & 0xFF), std::uint8_t((x) >> 8)
constexpr std::uint8_t kReadZblA[] = { A(0x0000), A(0x0010), A(0x0021), A(0x6000), A(0x6002), A(0x6003), A(0x6004) };
constexpr std::uint8_t kReadZblB[] = { A(0x6005), A(0x6006), A(0x6007), A(0x600B), A(0x600C), A(0x6011), A(0x6013) };
constexpr std::uint8_t kReadZblC[] = { A(0x6014), A(0x6016), A(0x601C), A(0x601D), A(0x601E), A(0x6033), A(0x6037) };
#undef A
constexpr ConfigStep kStepsZbl[] = {
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadZblA, sizeof(kReadZblA), 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadZblB, sizeof(kReadZblB), 0, 0},
    {ConfigStepOp::Callback, 1, 0, 0, 0, nullptr, 0, 0, 0},   // cb_schedule_ask (trvzbtReadScheduleOnConfigure)
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadZblC, sizeof(kReadZblC), 0, 0} };
constexpr const char* kModelsZbl[] = { "TRV-ZBL" };
constexpr const char* kModels[] = { "TRV-ZBT" };
}  // namespace

extern const PreparedDefinition kDef_TRV_ZBT{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TRV-ZBT", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .config_callbacks=kCallbacks, .config_callbacks_count=sizeof(kCallbacks)/sizeof(kCallbacks[0]),
};

// Shared with TP-WGZBA (Son_W5_T2.cpp): the temporary-mode report, its command and answer, the remote source.
extern const FzConverter kFzSonoffTemporaryModeReport = kFzTemporaryMode;
#define TP_FZ(name, F, cmd, dir) extern const FzConverter name{ .family = FrameFamily::Zcl, \
    .cluster = "manuSpecificWoolley", .type_mask = type_bit(cmd == WILDCARD_CMD_ID ? MessageType::AttributeReport \
    : MessageType::Command) | (cmd == WILDCARD_CMD_ID ? type_bit(MessageType::ReadResponse) : 0), .command_id = cmd, \
    .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, \
    .direction = Direction::dir, .fn = { .zcl_fn = F }, .user_config = nullptr };
TP_FZ(kFzTpWgzbaTemporaryAnswer, fz_tp_temporary_answer, 0x11, ServerToClient)
TP_FZ(kFzTpWgzbaTemporaryAnswerC, fz_tp_temporary_answer, 0x11, ClientToServer)
TP_FZ(kFzTpWgzbaRemoteSource, fz_tp_remote_source, WILDCARD_CMD_ID, ServerToClient)
#undef TP_FZ
extern const TzConverter kTzTpWgzbaTemporaryMode[] = {
    {"temporary_mode_mode", "manuSpecificWoolley", 0xFC11, 0x11, tz_tp_temporary_mode, nullptr},
    {"temporary_mode_duration", "manuSpecificWoolley", 0xFC11, 0x11, tz_tp_temporary_mode, nullptr},
    {"temporary_mode_target_temperature", "manuSpecificWoolley", 0xFC11, 0x11, tz_tp_temporary_mode, nullptr},
    {"temperature_sensor_select", "manuSpecificWoolley", 0xFC11, 0x02, tz_tp_remote_source, nullptr},
    {"external_temperature_input", "manuSpecificWoolley", 0xFC11, 0x02, tz_tp_remote_source, nullptr} };
// W5-T2c: TP-WGZBA's weekly schedule (tpWgzbaWeeklySchedule / tpWgzbaReadScheduleOnConfigure) is TRV-ZBT's protocol
// (weeklyScheduleActiveNum 0x601D, scheduleGroup 0x13, groups "1".."3", selected ?? active ?? 0), so it shares
// these converters and the configure callback.
extern const FzConverter kFzSonoffScheduleActive = kFzScheduleActive;
extern const FzConverter kFzSonoffScheduleCmd = kFzScheduleCmd;
extern const FzConverter kFzSonoffScheduleCmdC = kFzScheduleCmdC;
#define TZ(k, fn, cmd, day) TzConverter{k, "manuSpecificWoolley", 0xFC11, cmd, fn, \
    reinterpret_cast<const void*>(std::uintptr_t{day})}
extern const TzConverter kTzSonoffSchedule[] = {
    TZ("schedule_active_group", tz_schedule_group, 0x02, 0), TZ("schedule_group_to_edit", tz_schedule_group, 0x13, 0),
    TZ("weekly_schedule_sunday", tz_weekly_schedule, 0x13, 0), TZ("weekly_schedule_monday", tz_weekly_schedule, 0x13, 1),
    TZ("weekly_schedule_tuesday", tz_weekly_schedule, 0x13, 2),
    TZ("weekly_schedule_wednesday", tz_weekly_schedule, 0x13, 3),
    TZ("weekly_schedule_thursday", tz_weekly_schedule, 0x13, 4),
    TZ("weekly_schedule_friday", tz_weekly_schedule, 0x13, 5),
    TZ("weekly_schedule_saturday", tz_weekly_schedule, 0x13, 6) };
#undef TZ
bool sonoff_schedule_ask(std::uint16_t device_index, std::uint8_t ep, RuntimeContext& ctx) {
    return cb_schedule_ask(device_index, ep, ctx);
}
// The last configure step (tpWgzbaReadScheduleOnConfigure's fallback): when no 0x601D answer used the mark, ask for
// the group being edited (else the active one, else "1") anyway, as z2m does when its read fails (W5-T2c fix round 1).
bool sonoff_schedule_ask_fallback(std::uint16_t, std::uint8_t ep, RuntimeContext& ctx) {
    DeviceRuntimeState* st = ctx.device_state();
    if (!st || !st->scratch[kScheduleAsk] || !ctx.configure_cmd) return true;
    st->scratch[kScheduleAsk] = 0;
    const std::uint8_t body[] = { 0x01, 0x00, static_cast<std::uint8_t>(selected_group(ctx)) };
    ctx.configure_cmd(ctx.device_index, ep, 0xFC11, 0x13, body, sizeof(body), kStepFlagDisableDefaultResponse, 0, 0);
    return true;
}

extern const PreparedDefinition kDef_TRV_ZBL{
    .zigbee_models=kModelsZbl, .zigbee_models_count=sizeof(kModelsZbl)/sizeof(kModelsZbl[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TRV-ZBL", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExpZbl, .exposes_count=sizeof(kExpZbl)/sizeof(kExpZbl[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzZbl, .from_zigbee_count=sizeof(kFzZbl)/sizeof(kFzZbl[0]),
    .to_zigbee=kTzZbl, .to_zigbee_count=sizeof(kTzZbl)/sizeof(kTzZbl[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindZbl, .bindings_count=sizeof(kBindZbl)/sizeof(kBindZbl[0]),
    .reports=kRepZbl, .reports_count=sizeof(kRepZbl)/sizeof(kRepZbl[0]),
    .config_steps=kStepsZbl, .config_steps_count=sizeof(kStepsZbl)/sizeof(kStepsZbl[0]),
    .config_callbacks=kCallbacks, .config_callbacks_count=sizeof(kCallbacks)/sizeof(kCallbacks[0]),
};

}  // namespace zhc::devices::sonoff
