// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF BASIC-ZB1GSP, S61SZBTPB, MINI-ZB1GSP, MINI-ZB1GP (power relays / meters), SNZB-09P (siren),
// SNZB-06P24 (presence sensor), TP-WGZBA (thermostat panel), SWV-ZF2 (two-zone water valve) and the one-outlet
// SWV-ZFE (with flow meter) / SWV-ZNE (without) water valves (W6-T6b).
// z2m's customClusterEwelink / customSonoffTpWgzba is 0xFC11 (the library's label manuSpecificWoolley).
// z2m (sonoff.ts), the parts ported:
//   Relays: m.onOff (state, power_on_behavior; MINI-ZB1GP has no relay); network_indicator (networkLed 0x0001);
//   turbo_mode (radioPower 0x0012, MINI); delayed_power_on_state / _time (0x0014 / 0x0015 half seconds),
//   external_trigger_mode (0x0016), detach_relay_outlet1 (0x0019, flat) and action (detachRelayActionEvent
//   0x0028) on MINI-ZB1GSP; the MINI fault code (faultCode 0x0010 TLV type 7 length 2: bit 0 device_overheated
//   (MINI-ZB1GSP only), bit 1 metering_communication_error, bit 2 overload_protection; "Alarm Active" -> true);
//   meter values: power = signed int32 0x7006 / 1000, current 0x7004 / 1000 (BASIC / S61: 0 unless the relay is
//   ON, z2m's fix for a device that keeps reporting), voltage 0x7005, energy_today / _month / _yesterday
//   0x7009..0x700B, total_energy 0x701E, output energies 0x7018 / 0x7019 / 0x701F (all / 1000), frequency
//   0x7029 / 100, today_runtime 0x701C and lifetime 0x701D / 3600 (h); S61 total_energy_consumption =
//   seMetering currentSummDelivered as reported; protections (BASIC / S61): outlet_control_protect 0x7007,
//   ac_current / ac_voltage / ac_power max overload enable (0x700C / 0x700E / 0x7010) and value (0x700D /
//   0x700F / 0x7011, / 1000). Configure: the binds z2m makes on endpoint 1; BASIC / S61 report the energies
//   {60, 1 h, 50}, power {10 s, MAX, 0} and current {10 s, MAX, 2}; S61 reports onOff {1, 1800, 0}; both read
//   the meter values and settings; MINI reads faultCode.
//   SNZB-09P: power_supply_mode 0x0024 (battery 0 / external 1), battery (percentage / 2, 255 dropped, only 100
//   kept while on external power), alarm_sound_enable 0x2026, alarm_light_enable 0x2022, tamper (spilt
//   0x2000), alarm_sound_type 0x2023, alarm_volume_level 0x2024, alarm_duration 0x2025 (1-900 s); configure binds
//   the custom cluster, reads spilt (manufacturer 0x1286) and sets up m.battery's report.
//   SNZB-06P24: illuminance, occupancy (no reporting), pir_o_to_u_delay (msOccupancySensing 0x0010, 15-65535 s),
//   enable_occupancy_zone_1..7 (occupancyZoneEnable 0x2016 BITMAP16, zone 1 = bits 0+1, zone N = bit N; a write
//   sends the whole bitmap from the zones' kept state), illuminance_calibration 0x2018 (int16 lx),
//   radar_sensitivity 0x2021 (int8 -6..6); configure binds genPowerCfg + ssIasZone and reads the delay and zones.
//   TP-WGZBA: fz.thermostat with off / auto / heat; child_lock 0x0000, open_window 0x6000,
//   frost_protection_temperature 0x6002 (/ 100), radar_sensitivity 0x6020, radar_do_not_disturb 0x6021,
//   active / standby / night brightness 0x6023 / 0x6024 / 0x6025 (0-8), night_mode 0x6026, relay outputs
//   0x6028 (bit 0 underfloor, bit 1 boiler; a write sends both bits, the other from kept state), ntc_temperature
//   / ntc_sensor_status 0x6031 (status codes 0x8000..0x8300, below -273.15 °C invalid), ntc_overheat_protection
//   0x6034 and its temperature 0x6032 (/ 100), radar_detection 0x6035, bluetooth_pairing 0x0029 (start 1);
//   configure binds hvacThermostat, reads localTemperatureCalibration and the custom attributes.
//   SWV-ZF2: endpoints 1 / 2 (state_1 / state_2, no power-on behaviour), flow (msFlowMeasurement / 10, endpoint 1,
//   0xFFFF dropped), battery, child_lock 0x0000, valve_abnormal_state (0x500C bits joined ","), real-time and
//   hourly irrigation duration (per endpoint) / volume (0x5006 / 0x5007 / 0x501C / 0x501B); configure binds
//   genOnOff on both endpoints, reads onOff and 0x500C, binds genPollCtrl, reports flow {10, 1 h, 1} and battery.
// C9 (the reply path) adds: SNZB-09P reads genPowerCfg batteryPercentageRemaining when power_supply_mode turns
//   external (powerSupplyModeWithChangeBatteryState); SWV-ZF2 answers the valve's genTime read itself
//   (swvznGenTimeCompatResponse: time, timeZone, localTime, dstStart, dstEnd, dstShift, the read's TSN) — the hub
//   then sends no generic answer (answers_read).
// Fix round 1 adds, through the shared eWeLink builder (ewelink_cmd.hpp): inching_control / inching_time /
//   inching_mode (inchingControlSet flattened; protocolData 0x01 sub 0x17 with z2m's XOR byte, code 0x1286; the
//   other two values from the kept state), clear_history (clearHistory 0x0C), SNZB-06P24 spatial_learning
//   (command 0x04; z2m's Date.now() sequence is the hub's uptime in ms: no wall clock) and spatial_learning_state,
//   SNZB-09P siren_on (alertCommand 0x0F, alarmStatus 0x202E / alert events), TP-WGZBA hysteresis_low / _high
//   (0x601F structure, the other value kept or z2m's default -2 / 2), radar_do_not_disturb_period /
//   night_mode_period (0x6022 / 0x6027 structures, "HH:mm-HH:mm"), open_window_detected (0x6030 array) and
//   factory_reset (genBasic resetFactDefault).
// W5-T2b adds MINI-ZB1GSP / MINI-ZB1GP power_protector (localFastSceneConfiguration 0x7016, flattened, written whole
//   from the kept state, read at configure); the GP decodes 0x7016 although z2m's GP cluster lacks it (the kept-state
//   writes need it).
// Still deferred, with the reason:
//   - records (24 h / 30 days / 6 months, temperature control history): multi-frame answers z2m publishes as JSON
//     past the hub's 1,023-byte text bound (C10 phase B sizes: 24 h = 24 records of about 100 bytes, 30 days 30, a
//     temperature-control day 3 x 24 points; only 6 months of a one-channel valve would fit);
//   - (W5-T2c) TP-WGZBA weekly schedule: TRV-ZBT's converters (Son_TRV_ZBT.cpp, the same 0x601D / 0x13 protocol);
//     configure marks the 0x601D read whose answer asks for that group's schedule (tpWgzbaReadScheduleOnConfigure);
//   - (W5-T2c) SWV-ZF2 water_flow_unit, manual defaults, seasonal adjustment, valve alarm settings, schedule status,
//     rain delay and the irrigation plan report are ported below (the report as flat keys; C10 phase B adds the plan
//     write irrigation_plan_settings_<ep> as one object value, z2m's atomic composite); the unified-unit
//     firmware gate is a kept water_flow_unit; no null is published (z2m's nulls on start / standby, plan removal);
//     irrigation_schedule_status GET (no get access in the library);
//   - (fix round 2) TP-WGZBA temporary mode (setTemporaryMode 0x11 and its answer) and remote temperature source
//     (0x601E) are ported in Son_TRV_ZBT.cpp, sharing TRV-ZBT's state rules; a duration / temperature changed while
//     the mode is disabled is a state-only write (C10 phase B), as z2m keeps it in its state;
//   - SNZB-09P chime sound types (firmware-gated); BASIC-ZB1GSP's firmware-gated
//     legacy onOff reporting and output-energy reads; SNZB-09P's battery = null when external power comes with a
//     kept battery other than 100 (the library publishes no null);
//   - TP-WGZBA ntc_temperature null on a sensor fault (the library publishes no null: left out, status set); OTA.
// W6-T6b SWV-ZFE / SWV-ZNE: the SWV-ZF2 converters in single-outlet mode (z2m's sonoffExtend with no endpoint
//   names: keys without the outlet suffix, any endpoint) and, for ZNE, without the flow meter (z2m hasFlowMeter
//   false: manual defaults = irrigation_duration only, written with duration mode / liter / volume 10 / fail-safe 10;
//   plans and schedule status without units, amounts and fail-safe, mode duration or duration_with_interval);
//   real-time duration / volume byte-swapped (bigEndianNumericFzConvert). Deferred as SWV-ZF2: records (24 h / 30 /
//   180 days), irrigation_schedule_status GET, nulls; ZFE exposes both water_flow_unit and irrigation_amount_unit
//   (z2m picks one by firmware version, which the library does not know).
// z2m-source: sonoff.ts #BASIC-ZB1GSP #S61SZBTPB #MINI-ZB1GSP #MINI-ZB1GP #SNZB-09P #SNZB-06P24 #TP-WGZBA #SWV-ZF2
//   #SWV-ZFE #SWV-ZNE
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "definitions/sonoff/ewelink_cmd.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"

namespace zhc::devices::sonoff {
// TP-WGZBA temporary mode and remote temperature source: shared with TRV-ZBT's resolution (Son_TRV_ZBT.cpp).
extern const FzConverter kFzSonoffTemporaryModeReport;
extern const FzConverter kFzTpWgzbaTemporaryAnswer;
extern const FzConverter kFzTpWgzbaTemporaryAnswerC;
extern const FzConverter kFzTpWgzbaRemoteSource;
extern const TzConverter kTzTpWgzbaTemporaryMode[5];
// TP-WGZBA weekly schedule: TRV-ZBT's converters (Son_TRV_ZBT.cpp).
extern const FzConverter kFzSonoffScheduleActive;
extern const FzConverter kFzSonoffScheduleCmd;
extern const FzConverter kFzSonoffScheduleCmdC;
extern const TzConverter kTzSonoffSchedule[9];
bool sonoff_schedule_ask(std::uint16_t device_index, std::uint8_t ep, RuntimeContext& ctx);
bool sonoff_schedule_ask_fallback(std::uint16_t device_index, std::uint8_t ep, RuntimeContext& ctx);
namespace {
namespace g = ::zhc::generic;
namespace s = ::zhc::sonoff;
constexpr const char* kEw = "manuSpecificWoolley";
#define LK(t) t, sizeof(t) / sizeof(t[0])

const Value* attr_of(const DecodedMessage& msg, const char* id) { return msg.payload.find(id); }
bool put_bool(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value v{}; v.type = ValueType::Bool; v.b = b;
    return out.put(key, v);
}
bool put_float(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, float f) {
    Value v{}; v.type = ValueType::Float; v.f = f;
    return out.put(key, v);
}
// A kept Bool comes back "1" / "0" (or ON / OFF); -1 unknown.
int kept_bool(const RuntimeContext& ctx, const char* key) {
    static constexpr const char* kLabels[] = { "1", "ON", "true", "0", "OFF", "false" };
    const int i = ctx.state_index(key, kLabels, 6);
    return i < 0 ? -1 : (i < 3 ? 1 : 0);
}
// writeAttributes, one attribute (fc 0x10: no default response, as the library's other writes).
bool write_frame(std::uint16_t attr, std::uint8_t type, std::uint32_t v, std::size_t len, std::span<std::uint8_t> out,
                 std::size_t& n) {
    if (out.size() < 6 + len) return false;
    out[0] = 0x10; out[1] = 0x00; out[2] = 0x02;
    out[3] = static_cast<std::uint8_t>(attr); out[4] = static_cast<std::uint8_t>(attr >> 8); out[5] = type;
    for (std::size_t i = 0; i < len; ++i) out[6 + i] = static_cast<std::uint8_t>(v >> (8 * i));
    n = 6 + len;
    return true;
}
bool truthy(const Value& v, bool& b) {
    if (v.type == ValueType::Bool) { b = v.b; return true; }
    if (v.type == ValueType::Uint) { b = v.u != 0; return true; }
    if (v.type == ValueType::StringRef && v.str) {
        if (!std::strcmp(v.str, "ON") || !std::strcmp(v.str, "true")) { b = true; return true; }
        if (!std::strcmp(v.str, "OFF") || !std::strcmp(v.str, "false")) { b = false; return true; }
    }
    return false;
}
using FzFn = bool (*)(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&);
using TzFn = bool (*)(std::string_view, const Value&, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                      std::span<std::uint8_t>, std::size_t&);
constexpr FzConverter ew_fz(FzFn fn, const void* cfg = nullptr, const char* cluster = "manuSpecificWoolley") {
    return FzConverter{ .family = FrameFamily::Zcl, .cluster = cluster,
        .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
        .fn = { .zcl_fn = fn }, .user_config = cfg };
}
constexpr TzConverter ew_tz(const char* key, TzFn fn) {
    return TzConverter{ .key = key, .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11, .command_id = 0x02,
                        .fn = fn, .user_config = nullptr };
}

// A number from a set value (number or numeric text).
bool num_of(const Value& v, double& d) {
    if (v.type == ValueType::Float) { d = v.f; return std::isfinite(d); }
    if (v.type == ValueType::Uint) { d = static_cast<double>(v.u); return true; }
    if (v.type == ValueType::Int) { d = static_cast<double>(v.i); return true; }
    if (v.type == ValueType::StringRef && v.str && *v.str) {
        char* end = nullptr;
        d = std::strtod(v.str, &end);
        return end && *end == '\0' && std::isfinite(d);
    }
    return false;
}
bool kept_num(const RuntimeContext& ctx, const char* key, double& d) {
    char b[48];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, b, sizeof b)) return false;
    b[sizeof b - 1] = '\0';
    Value v{}; v.type = ValueType::StringRef; v.str = b;
    return num_of(v, d);
}
// A Bool / word from a set value or the kept state: 1 true, 0 false, -1 neither. `on` / `off` are z2m's words.
int bool_word(const Value& v, const char* on, const char* off) {
    if (v.type == ValueType::Bool) return v.b ? 1 : 0;
    if (v.type == ValueType::Uint) return v.u ? 1 : 0;
    if (v.type == ValueType::StringRef && v.str) {
        if (!std::strcmp(v.str, on) || !std::strcmp(v.str, "true") || !std::strcmp(v.str, "1")) return 1;
        if (!std::strcmp(v.str, off) || !std::strcmp(v.str, "false") || !std::strcmp(v.str, "0")) return 0;
    }
    return -1;
}
int kept_word(const RuntimeContext& ctx, const char* key, const char* on, const char* off) {
    char b[48];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, b, sizeof b)) return -1;
    b[sizeof b - 1] = '\0';
    Value v{}; v.type = ValueType::StringRef; v.str = b;
    return bool_word(v, on, off);
}
constexpr TzConverter ew_cmd_tz(const char* key, TzFn fn, std::uint8_t cmd, const void* cfg = nullptr,
                                std::uint16_t cluster_id = 0xFC11, const char* cluster = "manuSpecificWoolley") {
    return TzConverter{ .key = key, .cluster = cluster, .cluster_id = cluster_id, .command_id = cmd, .fn = fn,
                        .user_config = cfg };
}

// ── eWeLink commands (z2m sonoffExtend) ─────────────────────────────
// inchingControlSet, flattened: inching_control (ENABLE / DISABLE), inching_time (0.5 s steps up to the
// definition's maximum, user_config), inching_mode (ON / OFF). A write of one sends all three, the other two from
// the kept state; z2m treats a missing control / mode as enabled / ON and a missing time as 0.
bool tz_inching(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition&,
                RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    const double max_time = *static_cast<const double*>(self.user_config);
    int control = kept_word(ctx, "inching_control", "ENABLE", "DISABLE");
    int mode = kept_word(ctx, "inching_mode", "ON", "OFF");
    double time = 0;
    if (!kept_num(ctx, "inching_time", time)) time = 0;
    if (key == "inching_control") { if ((control = bool_word(v, "ENABLE", "DISABLE")) < 0) return false; }
    else if (key == "inching_mode") { if ((mode = bool_word(v, "ON", "OFF")) < 0) return false; }
    else if (!num_of(v, time) || time < 0.5 || time > max_time) return false;
    const long half = static_cast<long>(time * 2 + 0.5);
    const std::uint8_t data[] = { std::uint8_t((control != 0 ? 0x80 : 0x00) | (mode != 0 ? 0x01 : 0x00)), 0x00,
                                  std::uint8_t(half & 0xFF), std::uint8_t((half >> 8) & 0xFF), 0x00, 0x00 };
    return ::zhc::sonoff::ewelink_protocol_frame(out, n, 0x17, data, sizeof(data));
}
constexpr double kInchingMax = 3599.5;
constexpr double kInchingMaxMini = 86399.5;
constexpr TzConverter kTzInching[] = {
    ew_cmd_tz("inching_control", tz_inching, 0x01, &kInchingMax), ew_cmd_tz("inching_time", tz_inching, 0x01, &kInchingMax),
    ew_cmd_tz("inching_mode", tz_inching, 0x01, &kInchingMax) };
constexpr TzConverter kTzInchingMini[] = {
    ew_cmd_tz("inching_control", tz_inching, 0x01, &kInchingMaxMini),
    ew_cmd_tz("inching_time", tz_inching, 0x01, &kInchingMaxMini),
    ew_cmd_tz("inching_mode", tz_inching, 0x01, &kInchingMaxMini) };
// clearConsumptionHistory: clearHistory 0x0C {deviceType 2, deviceLength 1, eventType 0}, default response on.
bool tz_clear_history(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                      std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str || std::strcmp(v.str, "clear") != 0) return false;   // z2m lowercases
    const std::uint8_t body[] = { 0x02, 0x01, 0x00 };
    return ::zhc::sonoff::ewelink_cmd_frame(out, n, 0x0C, body, sizeof(body), true);
}
constexpr TzConverter kTzClearHistory = ew_cmd_tz("clear_history", tz_clear_history, 0x0C);
constexpr const char* kClearValues[] = { "clear" };

constexpr bool kFlag = true;
// power_protector (z2m localFastSceneConfiguration, MINI): attribute 0x7016, an ARRAY of uint8 [0x00, 0x01, 0x01,
// then records type, length, value]; type 2 is the protector: [enabled, max current mA u32, max power mW u32,
// external switch only recovery, max voltage mV u32 (bit 31 = enabled), min voltage likewise, auto recovery, 1].
// Flattened as the composite's features; a write sends the whole record (fc 0x10, as herdsman's write), the
// values not written from the kept state; z2m needs every field, so a missing kept value refuses the write. The
// switch fields exist on MINI-ZB1GSP only (user_config set); MINI-ZB1GP writes them false, as z2m's cached default.
std::uint32_t le32(std::span<const std::uint8_t> b, std::size_t at) {
    return std::uint32_t(b[at]) | std::uint32_t(b[at + 1]) << 8 | std::uint32_t(b[at + 2]) << 16 |
           std::uint32_t(b[at + 3]) << 24;
}
bool fz_protector(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = attr_of(msg, "28694");   // 0x7016
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 6) return false;
    const auto b = v->bytes.subspan(3);
    for (std::size_t i = 3; i + 1 < b.size();) {
        const std::uint8_t type = b[i], len = b[i + 1];
        i += 2;
        if (i + len > b.size()) return false;
        const auto val = b.subspan(i, len);
        i += len;
        if (type != 0x02 || len < 19) continue;
        const std::uint32_t mx = le32(val, 10), mn = le32(val, 14);
        put_float(out, "max_current_protect", le32(val, 1) / 1000.0f);
        put_float(out, "max_power_protect", le32(val, 5) / 1000.0f);
        put_bool(out, "max_voltage_protect_enabled", mx & 0x80000000u);
        put_float(out, "max_voltage_protect", (mx & 0x7FFFFFFFu) / 1000.0f);
        put_bool(out, "min_voltage_protect_enabled", mn & 0x80000000u);
        put_float(out, "min_voltage_protect", (mn & 0x7FFFFFFFu) / 1000.0f);
        if (self.user_config) {
            put_bool(out, "external_switch_only_recovery", val[9] == 1);
            put_bool(out, "auto_recovery", val[18] == 1);
        }
        return true;
    }
    return false;
}
struct ProtNum { const char* key; double min, max; };
constexpr ProtNum kProtNums[] = {
    {"max_current_protect", 0.1, 16}, {"max_power_protect", 2, 3840}, {"max_voltage_protect", 85, 277},
    {"min_voltage_protect", 85, 277} };
constexpr const char* kProtBools[] = {
    "max_voltage_protect_enabled", "min_voltage_protect_enabled", "external_switch_only_recovery", "auto_recovery" };
bool tz_protector(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition&,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    const bool has_switch = self.user_config != nullptr;
    double num[4];
    int flag[4];
    for (int i = 0; i < 4; ++i) {
        const bool mine = key == kProtNums[i].key;
        if (mine ? !num_of(v, num[i]) : !kept_num(ctx, kProtNums[i].key, num[i])) return false;
        if (num[i] < kProtNums[i].min - 1e-9 || num[i] > kProtNums[i].max + 1e-9) return false;
    }
    for (int i = 0; i < 4; ++i) {
        if (i >= 2 && !has_switch) { flag[i] = 0; continue; }
        flag[i] = key == kProtBools[i] ? bool_word(v, "true", "false") : kept_word(ctx, kProtBools[i], "true", "false");
        if (flag[i] < 0) return false;
    }
    auto u32 = [](std::uint8_t* p, std::uint32_t x) { for (int i = 0; i < 4; ++i) p[i] = std::uint8_t(x >> (8 * i)); };
    std::uint8_t f[34] = { 0x10, 0x00, 0x02, 0x16, 0x70, 0x48, 0x20, 0x19, 0x00, 0x00, 0x01, 0x01, 0x02, 0x14, 0x01 };
    u32(f + 15, std::uint32_t(std::lround(num[0] * 1000)));
    u32(f + 19, std::uint32_t(std::lround(num[1] * 1000)));
    f[23] = std::uint8_t(flag[2]);
    u32(f + 24, (flag[0] ? 0x80000000u : 0) | (std::uint32_t(std::lround(num[2] * 1000)) & 0x7FFFFFFFu));
    u32(f + 28, (flag[1] ? 0x80000000u : 0) | (std::uint32_t(std::lround(num[3] * 1000)) & 0x7FFFFFFFu));
    f[32] = std::uint8_t(flag[3]);
    f[33] = 0x01;
    if (out.size() < sizeof(f)) return false;
    std::memcpy(out.data(), f, sizeof(f));
    n = sizeof(f);
    return true;
}
constexpr FzConverter kFzProtectorSwitch = ew_fz(fz_protector, &kFlag);
constexpr FzConverter kFzProtector = ew_fz(fz_protector);
#define PROT_TZ(k, cfg) TzConverter{ .key = k, .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11, \
    .command_id = 0x02, .fn = tz_protector, .user_config = cfg }
constexpr TzConverter kTzProtectorSwitch[] = {
    PROT_TZ("max_current_protect", &kFlag), PROT_TZ("max_power_protect", &kFlag),
    PROT_TZ("max_voltage_protect_enabled", &kFlag), PROT_TZ("max_voltage_protect", &kFlag),
    PROT_TZ("min_voltage_protect_enabled", &kFlag), PROT_TZ("min_voltage_protect", &kFlag),
    PROT_TZ("external_switch_only_recovery", &kFlag), PROT_TZ("auto_recovery", &kFlag) };
constexpr TzConverter kTzProtector[] = {
    PROT_TZ("max_current_protect", nullptr), PROT_TZ("max_power_protect", nullptr),
    PROT_TZ("max_voltage_protect_enabled", nullptr), PROT_TZ("max_voltage_protect", nullptr),
    PROT_TZ("min_voltage_protect_enabled", nullptr), PROT_TZ("min_voltage_protect", nullptr) };
#undef PROT_TZ

// ── relays and meters ───────────────────────────────────────────────
// power: signedInt32MilliToValue; current: / 1000, 0 unless the relay is ON (BASIC / S61, user_config set).
bool fz_ew_power(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = attr_of(msg, "28678"); v && v->type == ValueType::Uint)   // 0x7006
        any |= put_float(out, "power",
                         static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(v->u))) / 1000.0f);
    if (const Value* v = attr_of(msg, "28676"); v && v->type == ValueType::Uint)   // 0x7004
        any |= put_float(out, "current",
                         (self.user_config && kept_bool(ctx, "state") != 1) ? 0.0f : static_cast<float>(v->u) / 1000.0f);
    return any;
}
constexpr FzConverter kFzPowerOff0 = ew_fz(fz_ew_power, &kFlag);
constexpr FzConverter kFzPower = ew_fz(fz_ew_power);

// MINI fault code: TLV type 7, length 2, bits; user_config non-null = has a switch (device_overheated).
bool fz_fault(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = attr_of(msg, "16");   // 0x0010
    if (!v || v->type != ValueType::Uint) return false;
    const std::uint32_t tlv = static_cast<std::uint32_t>(v->u);
    if (((tlv >> 24) & 0xFF) != 0x07 || ((tlv >> 16) & 0xFF) != 0x02) return false;
    if (self.user_config) put_bool(out, "device_overheated", tlv & 0x1);
    put_bool(out, "metering_communication_error", tlv & 0x2);
    return put_bool(out, "overload_protection", tlv & 0x4);
}
constexpr FzConverter kFzFaultSwitch = ew_fz(fz_fault, &kFlag);
constexpr FzConverter kFzFault = ew_fz(fz_fault);

constexpr g::ZclWriteLookup kDetachActions[] = {
    {"single_click", 1}, {"double_click", 2}, {"long_press", 3}, {"switch_on", 4}, {"switch_off", 5} };
constexpr g::ZclAttrRow kMeterRows[] = {
    {0x7005, "voltage", 1000}, {0x7009, "energy_today", 1000}, {0x700A, "energy_month", 1000},
    {0x700B, "energy_yesterday", 1000}, {0x701E, "total_energy", 1000}, {0x7018, "output_energy_today", 1000},
    {0x7019, "output_energy_month", 1000}, {0x701F, "total_output_energy", 1000}, {0x7029, "frequency", 100},
    {0x701C, "today_runtime", 3600}, {0x701D, "lifetime", 3600},
    {0x7007, "outlet_control_protect", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x700C, "ac_current_max_overload_enable", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x700D, "ac_current_max_overload", 1000},
    {0x700E, "ac_voltage_max_overload_enable", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x700F, "ac_voltage_max_overload", 1000},
    {0x7010, "ac_power_max_overload_enable", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x7011, "ac_power_max_overload", 1000},
    {0x0014, "delayed_power_on_state", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x0015, "delayed_power_on_time", 2},
    {0x0028, "action", 1, LK(kDetachActions)},
};
constexpr g::ZclAttrMap kMeterMap{ kMeterRows, sizeof(kMeterRows) / sizeof(kMeterRows[0]) };
constexpr FzConverter kFzMeter = g::zcl_attr_fz(kEw, &kMeterMap);
constexpr s::EwelinkCfg kEwNet{ s::kEwNetworkIndicator };
constexpr s::EwelinkCfg kEwNetTurbo{ s::kEwNetworkIndicator | s::kEwTurboMode };
constexpr s::EwelinkCfg kEwMiniGsp{ s::kEwNetworkIndicator | s::kEwTurboMode | s::kEwExternalTrigger | s::kEwDetachRelay };
constexpr FzConverter kFzEwNet = s::ewelink_fz(&kEwNet);
constexpr FzConverter kFzEwNetTurbo = s::ewelink_fz(&kEwNetTurbo);
constexpr FzConverter kFzEwMiniGsp = s::ewelink_fz(&kEwMiniGsp);
constexpr g::ZclAttrRow kSummRows[] = { {0x0000, "total_energy_consumption"} };
constexpr g::ZclAttrMap kSummMap{ kSummRows, 1 };
constexpr FzConverter kFzSumm = g::zcl_attr_fz("seMetering", &kSummMap);

constexpr g::ZclWriteLookup kOnOff[] = { {"ON", 1}, {"OFF", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteSpec kProtSpecs[] = {
    {"outlet_control_protect", 0x7007, 0x20, 0, LK(kOnOff)},
    {"ac_current_max_overload_enable", 0x700C, 0x20, 0, LK(kOnOff)},
    {"ac_current_max_overload", 0x700D, 0x23, 0, nullptr, 0, 0, 1000},
    {"ac_voltage_max_overload_enable", 0x700E, 0x20, 0, LK(kOnOff)},
    {"ac_voltage_max_overload", 0x700F, 0x23, 0, nullptr, 0, 0, 1000},
    {"ac_power_max_overload_enable", 0x7010, 0x20, 0, LK(kOnOff)},
    {"ac_power_max_overload", 0x7011, 0x23, 0, nullptr, 0, 0, 1000},
    {"delayed_power_on_state", 0x0014, 0x10, 0, LK(kOnOff)},
};
#define W(i) g::zcl_write_tz(kEw, 0xFC11, &kProtSpecs[i])
constexpr TzConverter kTzProt[] = { W(0), W(1), W(2), W(3), W(4), W(5), W(6), W(7) };
#undef W

const FzConverter* const kFzBasic[] = {
    &g::kFzOnOff, &g::kFzPowerOnBehavior1, &kFzEwNet, &kFzPowerOff0, &kFzMeter };
const FzConverter* const kFzS61[] = {
    &g::kFzOnOff, &g::kFzPowerOnBehavior1, &kFzEwNet, &kFzPowerOff0, &kFzMeter, &kFzSumm };
const FzConverter* const kFzMiniGsp[] = {
    &g::kFzOnOff, &g::kFzPowerOnBehavior1, &kFzEwMiniGsp, &kFzPower, &kFzMeter, &kFzFaultSwitch, &kFzProtectorSwitch };
const FzConverter* const kFzMiniGp[] = { &kFzEwNetTurbo, &kFzPower, &kFzMeter, &kFzFault, &kFzProtector };
const TzConverter* const kTzProtected[] = {
    &g::kTzOnOff, &g::kTzPowerOnBehavior1, &s::kTzEwNetworkIndicator, &kTzProt[0], &kTzProt[1], &kTzProt[2],
    &kTzProt[3], &kTzProt[4], &kTzProt[5], &kTzProt[6], &kTzInching[0], &kTzInching[1], &kTzInching[2],
    &kTzClearHistory };
const TzConverter* const kTzMiniGsp[] = {
    &g::kTzOnOff, &g::kTzPowerOnBehavior1, &s::kTzEwNetworkIndicator, &s::kTzEwTurboMode, &kTzProt[7],
    &s::kTzEwDelayedTime, &s::kTzEwTriggerMode, &s::kTzEwDetach1, &kTzInchingMini[0], &kTzInchingMini[1],
    &kTzInchingMini[2], &kTzProtectorSwitch[0], &kTzProtectorSwitch[1], &kTzProtectorSwitch[2],
    &kTzProtectorSwitch[3], &kTzProtectorSwitch[4], &kTzProtectorSwitch[5], &kTzProtectorSwitch[6],
    &kTzProtectorSwitch[7] };
const TzConverter* const kTzMiniGp[] = { &s::kTzEwNetworkIndicator, &s::kTzEwTurboMode, &kTzProtector[0],
    &kTzProtector[1], &kTzProtector[2], &kTzProtector[3], &kTzProtector[4], &kTzProtector[5] };

#define N(a) a, sizeof(a) / sizeof(a[0])
#define RO(k, unit) {k, ExposeType::Numeric, Access::State, unit, nullptr, nullptr, 0}
#define DIAG_BOOL(k) {k, ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic}
#define CFG_BOOL(k) {k, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config}
#define CFG_NUM(k, unit, lo, hi) {k, ExposeType::Numeric, Access::StateSet, unit, nullptr, nullptr, 0, \
    ExposeCategory::Config, lo, hi, 0}
#define RELAY {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0}, \
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(g::kPowerOnBehaviorValues), \
     ExposeCategory::Config}
#define PROTECT CFG_BOOL("outlet_control_protect"), CFG_BOOL("ac_current_max_overload_enable"), \
    CFG_NUM("ac_current_max_overload", "A", 0, 32), CFG_BOOL("ac_voltage_max_overload_enable"), \
    CFG_NUM("ac_voltage_max_overload", "V", 1, 300), CFG_BOOL("ac_power_max_overload_enable"), \
    CFG_NUM("ac_power_max_overload", "W", 1, 8000)
#define METER RO("power", "W"), RO("current", "A"), RO("voltage", "V")
#define OUTPUT RO("output_energy_today", "kWh"), RO("output_energy_month", "kWh"), RO("total_output_energy", "kWh")
#define INCHING(max) {"inching_control", ExposeType::Binary, Access::Set, nullptr, "Enable / disable inching", nullptr, \
     0, ExposeCategory::Config}, \
    {"inching_time", ExposeType::Numeric, Access::Set, "seconds", "Time after which the switch is toggled back", \
     nullptr, 0, ExposeCategory::Config, 0, max, 0}, \
    {"inching_mode", ExposeType::Binary, Access::Set, nullptr, "Inching turns the switch on (ON) or off (OFF)", \
     nullptr, 0, ExposeCategory::Config}
// max_current_protect: z2m's minimum is 0.1 A; Expose bounds are whole numbers, so 0 here and tz_protector refuses
// below 0.1 (W5-T2b review M2).
#define PROTECTOR CFG_NUM("max_current_protect", "A", 0, 16), CFG_NUM("max_power_protect", "W", 2, 3840), \
    CFG_BOOL("max_voltage_protect_enabled"), CFG_NUM("max_voltage_protect", "V", 85, 277), \
    CFG_BOOL("min_voltage_protect_enabled"), CFG_NUM("min_voltage_protect", "V", 85, 277)
#define CLEAR {"clear_history", ExposeType::Enum, Access::Set, nullptr, nullptr, N(kClearValues)}
constexpr const char* kDetachActionValues[] = { "single_click", "double_click", "long_press", "switch_on", "switch_off" };
constexpr Expose kExpBasic[] = {
    RELAY, CFG_BOOL("network_indicator"), METER, RO("energy_today", "kWh"), RO("energy_month", "kWh"),
    RO("energy_yesterday", "kWh"), RO("total_energy", "kWh"), OUTPUT, PROTECT, INCHING(3600), CLEAR };
constexpr Expose kExpS61[] = {
    RELAY, CFG_BOOL("network_indicator"), METER, RO("total_energy_consumption", "kWh"), RO("energy_today", "kWh"),
    RO("energy_month", "kWh"), RO("energy_yesterday", "kWh"), PROTECT, INCHING(3600), CLEAR };
constexpr Expose kExpMiniGsp[] = {
    RELAY, CFG_BOOL("network_indicator"), CFG_BOOL("turbo_mode"), CFG_BOOL("delayed_power_on_state"),
    CFG_NUM("delayed_power_on_time", "s", 0, 3600),
    {"external_trigger_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(s::kEwTriggerModeValues),
     ExposeCategory::Config},
    CFG_BOOL("detach_relay_outlet1"),
    METER, RO("frequency", "Hz"), RO("today_runtime", "h"), RO("lifetime", "h"), RO("energy_today", "kWh"),
    RO("energy_month", "kWh"), RO("total_energy", "kWh"), OUTPUT, DIAG_BOOL("device_overheated"),
    DIAG_BOOL("metering_communication_error"), DIAG_BOOL("overload_protection"),
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)",
     N(kDetachActionValues)}, INCHING(86400), PROTECTOR, CFG_BOOL("external_switch_only_recovery"),
    CFG_BOOL("auto_recovery") };
constexpr Expose kExpMiniGp[] = {
    CFG_BOOL("network_indicator"), CFG_BOOL("turbo_mode"), METER, RO("energy_today", "kWh"), RO("energy_month", "kWh"),
    RO("total_energy", "kWh"), OUTPUT, DIAG_BOOL("metering_communication_error"), DIAG_BOOL("overload_protection"),
    PROTECTOR };
#undef RELAY
#undef INCHING
#undef PROTECTOR
#undef CLEAR
#undef PROTECT
#undef METER
#undef OUTPUT

constexpr BindingSpec kBindMeterPlug[] = { {1, 0x0006}, {1, 0xFC11}, {1, 0x0702} };
constexpr BindingSpec kBindMini[] = { {1, 0x0006}, {1, 0xFC11} };
#define EW_REP(attr, min, max, ch) {1, 0xFC11, attr, 0x23, min, max, ch, 0}
constexpr ReportingSpec kRepBasic[] = {
    EW_REP(0x700A, 60, 3600, 50), EW_REP(0x700B, 60, 3600, 50), EW_REP(0x7009, 60, 3600, 50),
    EW_REP(0x701E, 60, 3600, 50), EW_REP(0x7006, 10, 65000, 0), EW_REP(0x7004, 10, 65000, 2),
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0} };   // reporting.currentSummDelivered (W6-T3b)
constexpr ReportingSpec kRepS61[] = {
    {1, 0x0006, 0x0000, 0x10, 1, 1800, 0, 0},
    EW_REP(0x700A, 60, 3600, 50), EW_REP(0x700B, 60, 3600, 50), EW_REP(0x7009, 60, 3600, 50),
    EW_REP(0x701E, 60, 3600, 50), EW_REP(0x7006, 10, 65000, 0), EW_REP(0x7004, 10, 65000, 2),
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0} };   // reporting.currentSummDelivered (W6-T3b)
#undef EW_REP
// BASIC (basicZB1GSPConfigureReadAttributes) / S61: the meter values and settings no report brings.
constexpr std::uint8_t kReadMeter[] = { 0x04, 0x70, 0x05, 0x70, 0x06, 0x70, 0x03, 0x70, 0x07, 0x70, 0x1E, 0x70 };
constexpr std::uint8_t kReadProtect[] = { 0x0C, 0x70, 0x0D, 0x70, 0x0E, 0x70, 0x0F, 0x70, 0x10, 0x70, 0x11, 0x70 };
constexpr ConfigStep kStepsMeter[] = {
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadMeter, sizeof(kReadMeter), 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadProtect, sizeof(kReadProtect), 0, 0},
    ZHC_METER_READ_EP(1, 0x0702, g::kReadMeteringScale) };   // reporting.readMeteringMultiplierDivisor (W6-T3b)
// faultCode; localFastSceneConfiguration 0x7016 so power_protector can be written after pairing (W5-T2b review I1;
// z2m's MINI-ZB1GP cluster lacks 0x7016, the GP may answer unsupported).
constexpr std::uint8_t kReadFault[] = { 0x10, 0x00, 0x16, 0x70 };
constexpr ConfigStep kStepsMini[] = { {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadFault, sizeof(kReadFault), 0, 0} };

// ── SNZB-09P ────────────────────────────────────────────────────────
constexpr g::ZclWriteLookup kSupply[] = { {"battery", 0}, {"external", 1} };
constexpr g::ZclWriteLookup kSound[] = {
    {"siren_classic", 0x00}, {"siren_steady", 0x01}, {"siren_rising", 0x03}, {"siren_warning", 0x05},
    {"siren_rapid", 0x06}, {"siren_emergency", 0x08}, {"tone_chirp", 0x02}, {"tone_hi_lo", 0x04},
    {"tone_intermittent", 0x07}, {"tone_pulse", 0x09} };
constexpr g::ZclWriteLookup kVolume[] = { {"low", 0x00}, {"medium", 0x01}, {"high", 0x02}, {"max", 0x03} };
constexpr g::ZclAttrRow kSirenRows[] = {
    {0x0024, "power_supply_mode", 1, LK(kSupply)},
    {0x2026, "alarm_sound_enable", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x2022, "alarm_light_enable", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x2000, "tamper", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x2023, "alarm_sound_type", 1, LK(kSound)},
    {0x2024, "alarm_volume_level", 1, LK(kVolume)},
    {0x2025, "alarm_duration"},
};
constexpr g::ZclAttrMap kSirenMap{ kSirenRows, sizeof(kSirenRows) / sizeof(kSirenRows[0]) };
constexpr FzConverter kFzSiren = g::zcl_attr_fz(kEw, &kSirenMap);
// fzLocal.snzb_09p_battery: percentage / 2; 255 dropped; on external power only a 100 % report is kept.
bool fz_siren_battery(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = attr_of(msg, "33");   // 0x0021
    if (!v || v->type != ValueType::Uint || v->u >= 255) return false;
    static constexpr const char* kModes[] = { "battery", "external" };
    if (ctx.state_index("power_supply_mode", kModes, 2) == 1 && v->u != 200) return false;
    return put_float(out, "battery", static_cast<float>(v->u) / 2.0f);
}
constexpr FzConverter kFzSirenBattery = ew_fz(fz_siren_battery, nullptr, "genPowerCfg");
// power_supply_mode external -> msg.endpoint.read("genPowerCfg", ["batteryPercentageRemaining"]).
bool fz_supply_read(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    const Value* v = attr_of(msg, "36");   // 0x0024
    if (v && v->type == ValueType::Uint && v->u == 1 && ctx.configure_read) {
        static constexpr std::uint8_t kBattery[] = { 0x21, 0x00 };
        ctx.configure_read(ctx.device_index, msg.src_endpoint, 0x0001, kBattery, 1, 0);
    }
    return false;   // power_supply_mode itself comes from kFzSiren
}
constexpr FzConverter kFzSirenSupply = ew_fz(fz_supply_read, nullptr, kEw);
constexpr g::ZclWriteSpec kSirenSpecs[] = {
    {"alarm_sound_enable", 0x2026, 0x10, 0, LK(kOnOff)},
    {"alarm_light_enable", 0x2022, 0x10, 0, LK(kOnOff)},
    {"alarm_sound_type", 0x2023, 0x30, 0, LK(kSound)},
    {"alarm_volume_level", 0x2024, 0x30, 0, LK(kVolume)},
    {"alarm_duration", 0x2025, 0x21, 0, nullptr, 0},
};
#define W(i) g::zcl_write_tz(kEw, 0xFC11, &kSirenSpecs[i])
constexpr TzConverter kTzSiren[] = { W(0), W(1), W(2), W(3), W(4) };
#undef W
// siren_on (z2m tzLocal / fzLocal snzb_09p_alert, snzb_09p_alarm_status): alertCommand 0x0F with [0] to sound,
// [1] to stop (default response off); the siren reports alarmStatus 0x202E (0 none, 1 manual, 2 scene) and sends
// alertCommand [4, type] — on unless the type is none.
bool tz_siren(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
              std::span<std::uint8_t> out, std::size_t& n) {
    const int on = bool_word(v, "ON", "OFF");
    if (on < 0) return false;
    const std::uint8_t body[] = { std::uint8_t(on ? 0 : 1) };
    return ::zhc::sonoff::ewelink_cmd_frame(out, n, 0x0F, body, 1, false);
}
bool fz_siren_alarm(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::uint64_t type = 3;
    if (msg.type == MessageType::Command) {
        if (msg.command_id != 0x0F || msg.raw_body.size() < 2 || msg.raw_body[0] != 4) return false;
        type = msg.raw_body[1];
    } else if (const Value* v = attr_of(msg, "8238"); v && v->type == ValueType::Uint) {   // 0x202E
        type = v->u;
    }
    if (type > 2) return false;
    return put_bool(out, "siren_on", type != 0);
}
constexpr FzConverter kFzSirenAlarm = ew_fz(fz_siren_alarm);
#define ALERT_FZ(name, dir) constexpr FzConverter name{ .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley", \
    .type_mask = type_bit(MessageType::Command), .command_id = 0x0F, .attr_id = WILDCARD_ATTR_ID, \
    .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::dir, \
    .fn = { .zcl_fn = fz_siren_alarm }, .user_config = nullptr };
ALERT_FZ(kFzSirenAlert, ServerToClient)
ALERT_FZ(kFzSirenAlertC, ClientToServer)
#undef ALERT_FZ
constexpr TzConverter kTzSirenOn = ew_cmd_tz("siren_on", tz_siren, 0x0F);
const FzConverter* const kFzSirenList[] = { &kFzSirenBattery, &kFzSiren, &kFzSirenSupply, &kFzSirenAlarm, &kFzSirenAlert, &kFzSirenAlertC };
const TzConverter* const kTzSirenList[] = { &kTzSiren[0], &kTzSiren[1], &kTzSiren[2], &kTzSiren[3], &kTzSiren[4],
                                            &kTzSirenOn };
constexpr const char* kSupplyValues[] = { "battery", "external" };
constexpr const char* kSoundValues[] = {
    "siren_classic", "siren_steady", "siren_rising", "siren_warning", "siren_rapid", "siren_emergency", "tone_chirp",
    "tone_hi_lo", "tone_intermittent", "tone_pulse" };
constexpr const char* kVolumeValues[] = { "low", "medium", "high", "max" };
constexpr Expose kExpSiren[] = {
    {"power_supply_mode", ExposeType::Enum, Access::State, nullptr, "Current power source of the device.",
     N(kSupplyValues), ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    CFG_BOOL("alarm_sound_enable"), CFG_BOOL("alarm_light_enable"),
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"alarm_sound_type", ExposeType::Enum, Access::StateSet, nullptr, "Select the alarm sound preset.",
     N(kSoundValues), ExposeCategory::Config},
    {"alarm_volume_level", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kVolumeValues),
     ExposeCategory::Config},
    CFG_NUM("alarm_duration", "s", 1, 900),
    {"siren_on", ExposeType::Binary, Access::Set, nullptr,
     "Sound the siren using the configured sound, light, volume, and duration.", nullptr, 0},
};
constexpr BindingSpec kBindSiren[] = { {1, 0xFC11}, {0, 0x0001} };
constexpr ReportingSpec kRepSiren[] = { {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0} };
constexpr std::uint8_t kReadSpilt[] = { 0x00, 0x20 };
constexpr ConfigStep kStepsSiren[] = {
    {ConfigStepOp::Read, 1, 0xFC11, 0, kStepFlagManuSpecific, kReadSpilt, sizeof(kReadSpilt), 0, 0x1286} };

// ── SNZB-06P24 ──────────────────────────────────────────────────────
constexpr const char* kZoneKeys[] = { "enable_occupancy_zone_1", "enable_occupancy_zone_2", "enable_occupancy_zone_3",
    "enable_occupancy_zone_4", "enable_occupancy_zone_5", "enable_occupancy_zone_6", "enable_occupancy_zone_7" };
constexpr std::size_t kZones = sizeof(kZoneKeys) / sizeof(kZoneKeys[0]);
std::uint16_t zone_bits(std::size_t zone) { return zone == 0 ? 0x0003 : static_cast<std::uint16_t>(1u << (zone + 1)); }
bool fz_zones(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = attr_of(msg, "8214");   // 0x2016
    if (!v || v->type != ValueType::Uint || v->u == 0) return false;   // z2m: a zero bitmap publishes nothing
    for (std::size_t z = 0; z < kZones; ++z) put_bool(out, kZoneKeys[z], (v->u & zone_bits(z)) != 0);
    return true;
}
bool tz_zone(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
             std::span<std::uint8_t> out, std::size_t& n) {
    bool on;
    if (!truthy(v, on)) return false;
    std::uint16_t bitmap = 0;
    for (std::size_t z = 0; z < kZones; ++z) {
        if (key == kZoneKeys[z]) { if (on) bitmap |= zone_bits(z); }
        else if (kept_bool(ctx, kZoneKeys[z]) == 1) bitmap |= zone_bits(z);
    }
    return write_frame(0x2016, 0x19, bitmap, 2, out, n);
}
constexpr FzConverter kFzZones = ew_fz(fz_zones);
constexpr TzConverter kTzZones[] = {
    ew_tz(kZoneKeys[0], tz_zone), ew_tz(kZoneKeys[1], tz_zone), ew_tz(kZoneKeys[2], tz_zone),
    ew_tz(kZoneKeys[3], tz_zone), ew_tz(kZoneKeys[4], tz_zone), ew_tz(kZoneKeys[5], tz_zone),
    ew_tz(kZoneKeys[6], tz_zone) };
constexpr g::ZclAttrRow kPresenceRows[] = { {0x2018, "illuminance_calibration"}, {0x2021, "radar_sensitivity"} };
constexpr g::ZclAttrMap kPresenceMap{ kPresenceRows, 2 };
constexpr FzConverter kFzPresence = g::zcl_attr_fz(kEw, &kPresenceMap);
constexpr g::ZclAttrRow kDelayRows[] = { {0x0010, "pir_o_to_u_delay"} };
constexpr g::ZclAttrMap kDelayMap{ kDelayRows, 1 };
constexpr FzConverter kFzDelay = g::zcl_attr_fz("msOccupancySensing", &kDelayMap);
constexpr g::ZclWriteSpec kPresenceSpecs[] = {
    {"illuminance_calibration", 0x2018, 0x29, 0, nullptr, 0},
    {"radar_sensitivity", 0x2021, 0x28, 0, nullptr, 0},
    {"pir_o_to_u_delay", 0x0010, 0x21, 0, nullptr, 0},
};
constexpr TzConverter kTzPresence[] = {
    g::zcl_write_tz(kEw, 0xFC11, &kPresenceSpecs[0]), g::zcl_write_tz(kEw, 0xFC11, &kPresenceSpecs[1]),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &kPresenceSpecs[2]) };
// spatialLearning: command 0x04 [0x00, sequence u64 LE], default response on. z2m's sequence is Date.now(); the
// library has no wall clock and sends the hub's uptime in ms (a unique sequence the sensor echoes). Answers:
// command 0x04 [0x01, seq, expected end] = Learning, [0x02, seq, state, reason] = Clear (0, 0) or Failed.
bool tz_spatial(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str || std::strcmp(v.str, "start_learning") != 0) return false;
    const std::uint64_t seq = ctx.now();
    std::uint8_t body[9] = { 0x00 };
    for (int i = 0; i < 8; ++i) body[1 + i] = static_cast<std::uint8_t>(seq >> (8 * i));
    return ::zhc::sonoff::ewelink_cmd_frame(out, n, 0x04, body, sizeof(body), true);
}
bool fz_spatial(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto b = msg.raw_body;
    const char* state = nullptr;
    if (b.size() >= 17 && b[0] == 0x01) state = "Learning";
    else if (b.size() >= 11 && b[0] == 0x02) state = (b[9] == 0 && b[10] == 0) ? "Clear" : "Failed";
    if (!state) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = state;
    return out.put("spatial_learning_state", o);
}
#define SPATIAL_FZ(name, dir) constexpr FzConverter name{ .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley", \
    .type_mask = type_bit(MessageType::Command), .command_id = 0x04, .attr_id = WILDCARD_ATTR_ID, \
    .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::dir, \
    .fn = { .zcl_fn = fz_spatial }, .user_config = nullptr };
SPATIAL_FZ(kFzSpatial, ServerToClient)
SPATIAL_FZ(kFzSpatialC, ClientToServer)
#undef SPATIAL_FZ
constexpr TzConverter kTzSpatial = ew_cmd_tz("spatial_learning", tz_spatial, 0x04);
constexpr const char* kSpatialValues[] = { "start_learning" };
constexpr const char* kSpatialStates[] = { "Clear", "Learning", "Failed" };
const FzConverter* const kFzPresenceList[] = {
    &g::kFzIlluminance, &g::kFzOccupancy, &kFzDelay, &kFzZones, &kFzPresence, &kFzSpatial, &kFzSpatialC };
const TzConverter* const kTzPresenceList[] = {
    &kTzPresence[2], &kTzZones[0], &kTzZones[1], &kTzZones[2], &kTzZones[3], &kTzZones[4], &kTzZones[5], &kTzZones[6],
    &kTzPresence[0], &kTzPresence[1], &kTzSpatial };
constexpr Expose kExpPresence[] = {
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy",
     nullptr, 0},
    CFG_NUM("pir_o_to_u_delay", "s", 15, 65535),
    CFG_BOOL("enable_occupancy_zone_1"), CFG_BOOL("enable_occupancy_zone_2"), CFG_BOOL("enable_occupancy_zone_3"),
    CFG_BOOL("enable_occupancy_zone_4"), CFG_BOOL("enable_occupancy_zone_5"), CFG_BOOL("enable_occupancy_zone_6"),
    CFG_BOOL("enable_occupancy_zone_7"),
    CFG_NUM("illuminance_calibration", "lx", -1000, 1000),
    {"radar_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config,
     -6, 6, 1},
    {"spatial_learning", ExposeType::Enum, Access::Set, nullptr, "Start space learning calibration",
     N(kSpatialValues), ExposeCategory::Config},
    {"spatial_learning_state", ExposeType::Enum, Access::State, nullptr, "Current state of space learning",
     N(kSpatialStates)},
};
constexpr BindingSpec kBindPresence[] = { {1, 0x0001}, {1, 0x0500} };
constexpr std::uint8_t kReadDelay[] = { 0x10, 0x00 };
constexpr std::uint8_t kReadZones[] = { 0x16, 0x20 };
constexpr ConfigStep kStepsPresence[] = {
    {ConfigStepOp::Read, 1, 0x0406, 0, 0, kReadDelay, sizeof(kReadDelay), 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadZones, sizeof(kReadZones), 0, 0} };

// ── TP-WGZBA ────────────────────────────────────────────────────────
constexpr g::ZclWriteLookup kLock[] = { {"LOCK", 1}, {"UNLOCK", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kEnable[] = { {"enable", 1}, {"disable", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kStart[] = { {"start", 1}, {"stop", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kRadarLevels[] = { {"low", 0}, {"medium", 1}, {"high", 2} };
constexpr g::ZclAttrRow kPanelRows[] = {
    {0x0000, "child_lock", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x0029, "bluetooth_pairing", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6000, "open_window", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6002, "frost_protection_temperature", 100},
    {0x6020, "radar_sensitivity", 1, LK(kRadarLevels)},
    {0x6021, "radar_do_not_disturb", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6023, "active_brightness"}, {0x6024, "standby_brightness"}, {0x6025, "night_brightness"},
    {0x6026, "night_mode", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6032, "ntc_overheat_protection_temperature", 100},
    {0x6034, "ntc_overheat_protection", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6035, "radar_detection", 1, nullptr, 0, g::kZclAttrFlagBool},
};
constexpr g::ZclAttrMap kPanelMap{ kPanelRows, sizeof(kPanelRows) / sizeof(kPanelRows[0]) };
constexpr FzConverter kFzPanel = g::zcl_attr_fz(kEw, &kPanelMap);
constexpr const char* kRelayValues[] = { "normally_open_no", "normally_closed_nc" };
constexpr const char* kUnderfloor = "hydronic_underfloor_heating_relay_output";
constexpr const char* kBoiler = "boiler_dry_contact_output";
constexpr const char* kNtcStatus[] = { "ok", "invalid_unknown", "not_connected", "short_circuit", "adc_invalid" };
// relayOutputType bits and currentNtcTemperature (0x8000 / 0x8100 / 0x8200 / 0x8300 status codes; below
// -273.15 °C invalid_unknown; else / 100).
bool fz_panel_special(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = attr_of(msg, "24616"); v && v->type == ValueType::Uint) {   // 0x6028
        Value a{}; a.type = ValueType::StringRef; a.str = kRelayValues[v->u & 1];
        Value b{}; b.type = ValueType::StringRef; b.str = kRelayValues[(v->u >> 1) & 1];
        any |= out.put(kUnderfloor, a);
        any |= out.put(kBoiler, b);
    }
    const Value* t = attr_of(msg, "24625");   // 0x6031
    if (t && (t->type == ValueType::Int || t->type == ValueType::Uint)) {
        const std::uint16_t raw = static_cast<std::uint16_t>(t->type == ValueType::Int ? t->i : t->u);
        const std::int16_t sv = static_cast<std::int16_t>(raw);
        const char* status = kNtcStatus[0];
        if (raw == 0x8000 || raw == 0x8100 || raw == 0x8200 || raw == 0x8300) status = kNtcStatus[1 + ((raw >> 8) & 3)];
        else if (sv < -27315) status = kNtcStatus[1];
        else any |= put_float(out, "ntc_temperature", sv / 100.0f);
        Value st{}; st.type = ValueType::StringRef; st.str = status;
        any |= out.put("ntc_sensor_status", st);
    }
    return any;
}
constexpr FzConverter kFzPanelSpecial = ew_fz(fz_panel_special);
bool tz_relay(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
              std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str) return false;
    int sel = -1;
    for (int i = 0; i < 2; ++i) if (!std::strcmp(v.str, kRelayValues[i])) sel = i;
    if (sel < 0) return false;
    const bool underfloor = key == kUnderfloor;
    const int other = ctx.state_index(underfloor ? kBoiler : kUnderfloor, kRelayValues, 2);
    const unsigned o = other < 0 ? 0u : static_cast<unsigned>(other);
    const unsigned bits = underfloor ? (unsigned(sel) | (o << 1)) : (o | (unsigned(sel) << 1));
    return write_frame(0x6028, 0x18, bits, 1, out, n);
}
constexpr g::ZclWriteSpec kPanelSpecs[] = {
    {"child_lock", 0x0000, 0x10, 0, LK(kLock)},
    {"bluetooth_pairing", 0x0029, 0x20, 0, LK(kStart)},
    {"open_window", 0x6000, 0x10, 0, LK(kOnOff)},
    {"frost_protection_temperature", 0x6002, 0x29, 0, nullptr, 0, 0, 100},
    {"radar_sensitivity", 0x6020, 0x20, 0, LK(kRadarLevels)},
    {"radar_do_not_disturb", 0x6021, 0x10, 0, LK(kEnable)},
    {"active_brightness", 0x6023, 0x20, 0, nullptr, 0},
    {"standby_brightness", 0x6024, 0x20, 0, nullptr, 0},
    {"night_brightness", 0x6025, 0x20, 0, nullptr, 0},
    {"night_mode", 0x6026, 0x10, 0, LK(kEnable)},
    {"ntc_overheat_protection_temperature", 0x6032, 0x29, 0, nullptr, 0, 0, 100},
    {"ntc_overheat_protection", 0x6034, 0x10, 0, LK(kOnOff)},
    {"radar_detection", 0x6035, 0x10, 0, LK(kEnable)},
};
#define W(i) g::zcl_write_tz(kEw, 0xFC11, &kPanelSpecs[i])
constexpr TzConverter kTzPanel[] = { W(0), W(1), W(2), W(3), W(4), W(5), W(6), W(7), W(8), W(9), W(10), W(11), W(12),
    ew_tz("hydronic_underfloor_heating_relay_output", tz_relay), ew_tz("boiler_dry_contact_output", tz_relay) };
#undef W
// temperatureControlThreshold 0x601F: ZCL structure of two int16 (low, high) in °C x 100 (z2m
// tpWgzbaTemperatureHysteresis); a write sends both, the other from the kept state or z2m's default (-2 / 2).
// radarDoNotDisturbPeriod 0x6022 / screenNightModePeriod 0x6027: two uint16 minutes, text "HH:mm-HH:mm".
// hvacMessageNotification 0x6030: array of uint8 [0, count >= 1, open window]. factory_reset: genBasic 0x00.
bool struct_pair(const Value* v, std::uint8_t type, std::int32_t& a, std::int32_t& b) {
    if (!v || v->type != ValueType::BytesRef) return false;
    const auto d = v->bytes;
    if (d.size() < 8 || d[0] < 2 || d[2] != type || d[5] != type) return false;
    const std::uint16_t ra = std::uint16_t(d[3] | d[4] << 8), rb = std::uint16_t(d[6] | d[7] << 8);
    a = type == 0x29 ? std::int16_t(ra) : ra;
    b = type == 0x29 ? std::int16_t(rb) : rb;
    return true;
}
bool write_struct_pair(std::uint16_t attr, std::uint8_t type, std::int32_t a, std::int32_t b,
                       std::span<std::uint8_t> out, std::size_t& n) {
    if (out.size() < 14) return false;
    const std::uint8_t f[] = { 0x10, 0x00, 0x02, std::uint8_t(attr), std::uint8_t(attr >> 8), 0x4C, 0x02, 0x00, type,
                               std::uint8_t(a), std::uint8_t(a >> 8), type, std::uint8_t(b), std::uint8_t(b >> 8) };
    std::memcpy(out.data(), f, sizeof(f));
    n = sizeof(f);
    return true;
}
const char* hhmm(RuntimeContext& ctx, std::int32_t a, std::int32_t b) {
    auto clamp = [](std::int32_t m) { return m < 0 ? 0 : m > 1439 ? 1439 : m; };
    a = clamp(a); b = clamp(b);
    char buf[11];
    const std::int32_t parts[] = { a / 60, a % 60, b / 60, b % 60 };
    for (int i = 0; i < 4; ++i) {
        buf[i * 3] = static_cast<char>('0' + parts[i] / 10);
        buf[i * 3 + 1] = static_cast<char>('0' + parts[i] % 10);
        if (i < 3) buf[i * 3 + 2] = i == 1 ? '-' : ':';
    }
    return ctx.alloc_str(buf, 11);
}
bool fz_panel_struct(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    std::int32_t a, b;
    if (struct_pair(attr_of(msg, "24607"), 0x29, a, b)) {   // 0x601F
        any |= put_float(out, "hysteresis_low", a / 100.0f);
        any |= put_float(out, "hysteresis_high", b / 100.0f);
    }
    static constexpr struct { const char* id; const char* key; } kPeriods[] = {
        {"24610", "radar_do_not_disturb_period"}, {"24615", "night_mode_period"} };   // 0x6022, 0x6027
    for (const auto& p : kPeriods) {
        if (!struct_pair(attr_of(msg, p.id), 0x21, a, b)) continue;
        if (const char* t = hhmm(ctx, a, b)) {
            Value o{}; o.type = ValueType::StringRef; o.str = t;
            any |= out.put(p.key, o);
        }
    }
    if (const Value* v = attr_of(msg, "24624"); v && v->type == ValueType::BytesRef && v->bytes.size() >= 6) {   // 0x6030
        const auto e = v->bytes.subspan(3);
        if (e[0] == 0x00 && e[1] >= 1) any |= put_bool(out, "open_window_detected", e[2] == 0x01);
    }
    return any;
}
constexpr FzConverter kFzPanelStruct = ew_fz(fz_panel_struct);
bool tz_hysteresis(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition&,
                   RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    double low = -2, high = 2, x;
    if (!num_of(v, x)) return false;
    double kept;
    if (key == "hysteresis_low") {
        if (x < -2.6 - 1e-9 || x > -0.2 + 1e-9) return false;
        low = x;
        if (kept_num(ctx, "hysteresis_high", kept)) high = kept;
    } else {
        if (x < -1e-9 || x > 2.6 + 1e-9) return false;
        high = x;
        if (kept_num(ctx, "hysteresis_low", kept)) low = kept;
    }
    return write_struct_pair(0x601F, 0x29, std::int32_t(std::lround(low * 100)), std::int32_t(std::lround(high * 100)),
                             out, n);
}
int parse_hhmm(const char* s) {
    if (!s || std::strlen(s) != 5 || s[2] != ':') return -1;
    for (int i : {0, 1, 3, 4}) if (s[i] < '0' || s[i] > '9') return -1;
    const int h = (s[0] - '0') * 10 + (s[1] - '0'), m = (s[3] - '0') * 10 + (s[4] - '0');
    return h > 23 || m > 59 ? -1 : h * 60 + m;
}
bool tz_period(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
               std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str || std::strlen(v.str) != 11 || v.str[5] != '-') return false;
    char a[6], b[6];
    std::memcpy(a, v.str, 5); a[5] = '\0';
    std::memcpy(b, v.str + 6, 5); b[5] = '\0';
    const int start = parse_hhmm(a), end = parse_hhmm(b);
    if (start < 0 || end < 0) return false;
    return write_struct_pair(key == "night_mode_period" ? 0x6027 : 0x6022, 0x21, start, end, out, n);
}
bool tz_factory_reset(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                      std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str || std::strcmp(v.str, "reset") != 0) return false;
    return ::zhc::sonoff::ewelink_cmd_frame(out, n, 0x00, nullptr, 0, false);
}
constexpr TzConverter kTzPanelStruct[] = {
    ew_tz("hysteresis_low", tz_hysteresis), ew_tz("hysteresis_high", tz_hysteresis),
    ew_tz("radar_do_not_disturb_period", tz_period), ew_tz("night_mode_period", tz_period),
    ew_cmd_tz("factory_reset", tz_factory_reset, 0x00, nullptr, 0x0000, "genBasic") };
constexpr const char* kResetValues[] = { "reset" };
constexpr const char* kTmpModeValues[] = { "disabled", "timer", "boost" };
constexpr const char* kSensorSelectValues[] = { "local_temperature", "remote_temperature", "remote_source_offline" };
const FzConverter* const kFzPanelList[] = { &g::kFzThermostatZ2m, &kFzPanel, &kFzPanelSpecial, &kFzPanelStruct,
    &kFzSonoffTemporaryModeReport, &kFzTpWgzbaTemporaryAnswer, &kFzTpWgzbaTemporaryAnswerC, &kFzTpWgzbaRemoteSource,
    &kFzSonoffScheduleActive, &kFzSonoffScheduleCmd, &kFzSonoffScheduleCmdC };
const TzConverter* const kTzPanelList[] = {
    &g::kTzThermostat, &g::kTzThermostatOccupiedHeatingSetpoint, &g::kTzThermostatLocalTemperatureCalibration,
    &kTzPanel[0], &kTzPanel[1], &kTzPanel[2], &kTzPanel[3], &kTzPanel[4], &kTzPanel[5], &kTzPanel[6], &kTzPanel[7],
    &kTzPanel[8], &kTzPanel[9], &kTzPanel[10], &kTzPanel[11], &kTzPanel[12], &kTzPanel[13], &kTzPanel[14],
    &kTzPanelStruct[0], &kTzPanelStruct[1], &kTzPanelStruct[2], &kTzPanelStruct[3], &kTzPanelStruct[4],
    &kTzTpWgzbaTemporaryMode[0], &kTzTpWgzbaTemporaryMode[1], &kTzTpWgzbaTemporaryMode[2],
    &kTzTpWgzbaTemporaryMode[3], &kTzTpWgzbaTemporaryMode[4], &kTzSonoffSchedule[0], &kTzSonoffSchedule[1],
    &kTzSonoffSchedule[2], &kTzSonoffSchedule[3], &kTzSonoffSchedule[4], &kTzSonoffSchedule[5], &kTzSonoffSchedule[6],
    &kTzSonoffSchedule[7], &kTzSonoffSchedule[8] };
constexpr const char* kPanelGroups[] = { "1", "2", "3" };
constexpr const char* kPanelModes[] = { "off", "auto", "heat" };
constexpr const char* kPanelRunning[] = { "idle", "heat" };
constexpr const char* kRadarLevelValues[] = { "low", "medium", "high" };
#define DEG "\xC2\xB0""C"
#define BRIGHT(k) CFG_NUM(k, nullptr, 0, 8)
#define PANEL_SCHED(k) {k, ExposeType::String, Access::StateSet, nullptr, \
    "The preset heating schedule to use when the system mode is set to \"auto\". Up to 12 transitions can be " \
    "defined per day, where a transition is expressed in the format 'HH:mm/temperature'. The first transition for " \
    "each day must start at 00:00 and the valid temperature range is 5-30" DEG ".", nullptr, 0, ExposeCategory::Config}
constexpr Expose kExpPanel[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, DEG, "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 30, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, DEG, "Current temperature measured on the device",
     nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, DEG,
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -10, 10, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the thermostat", N(kPanelModes)},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", N(kPanelRunning)},
    CFG_BOOL("child_lock"), CFG_BOOL("open_window"), CFG_NUM("frost_protection_temperature", DEG, 5, 15),
    {kUnderfloor, ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kRelayValues), ExposeCategory::Config},
    {kBoiler, ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kRelayValues), ExposeCategory::Config},
    {"ntc_temperature", ExposeType::Numeric, Access::State, DEG, "Current external NTC temperature", nullptr, 0},
    {"ntc_sensor_status", ExposeType::Enum, Access::State, nullptr, "Status of the external NTC sensor.",
     N(kNtcStatus), ExposeCategory::Diagnostic},
    CFG_BOOL("ntc_overheat_protection"), CFG_NUM("ntc_overheat_protection_temperature", DEG, 20, 50),
    CFG_BOOL("radar_detection"),
    {"radar_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kRadarLevelValues),
     ExposeCategory::Config},
    CFG_BOOL("radar_do_not_disturb"), BRIGHT("standby_brightness"), BRIGHT("active_brightness"), CFG_BOOL("night_mode"),
    BRIGHT("night_brightness"), CFG_BOOL("bluetooth_pairing"),
    CFG_NUM("hysteresis_low", DEG, -3, 0), CFG_NUM("hysteresis_high", DEG, 0, 3),
    {"radar_do_not_disturb_period", ExposeType::String, Access::StateSet, nullptr, "HH:mm-HH:mm", nullptr, 0,
     ExposeCategory::Config},
    {"night_mode_period", ExposeType::String, Access::StateSet, nullptr, "HH:mm-HH:mm", nullptr, 0,
     ExposeCategory::Config},
    {"open_window_detected", ExposeType::Binary, Access::State, nullptr,
     "Indicates whether open window detection was triggered.", nullptr, 0},
    {"factory_reset", ExposeType::Enum, Access::Set, nullptr, nullptr, N(kResetValues), ExposeCategory::Config},
    {"temporary_mode_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Disabled exits temporary mode. Boost runs the heating at 30°C. Timer runs the heating at a custom temperature "
     "and duration.", N(kTmpModeValues)},
    {"temporary_mode_duration", ExposeType::Numeric, Access::StateSet, "minutes", nullptr, nullptr, 0,
     ExposeCategory::State, 1, 1440, 1},
    {"temporary_mode_target_temperature", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0,
     ExposeCategory::State, 5, 30, 0},
    {"temperature_sensor_select", ExposeType::Enum, Access::StateSet, nullptr,
     "Temperature source used for control", N(kSensorSelectValues)},
    {"external_temperature_input", ExposeType::Numeric, Access::StateSet, DEG,
     "The value of an external temperature sensor", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    // tpWgzbaWeeklySchedule (W5-T2c).
    {"schedule_active_group", ExposeType::Enum, Access::StateSet, nullptr,
     "The schedule group currently used in Auto mode.", N(kPanelGroups), ExposeCategory::Config},
    {"schedule_group_to_edit", ExposeType::Enum, Access::StateSet, nullptr,
     "Select the schedule group to view or edit.", N(kPanelGroups), ExposeCategory::Config},
    PANEL_SCHED("weekly_schedule_sunday"), PANEL_SCHED("weekly_schedule_monday"), PANEL_SCHED("weekly_schedule_tuesday"),
    PANEL_SCHED("weekly_schedule_wednesday"), PANEL_SCHED("weekly_schedule_thursday"),
    PANEL_SCHED("weekly_schedule_friday"), PANEL_SCHED("weekly_schedule_saturday"),
};
#undef PANEL_SCHED
#undef BRIGHT
#undef DEG
constexpr BindingSpec kBindPanel[] = { {1, 0x0201} };
constexpr std::uint8_t kReadCalibration[] = { 0x10, 0x00 };
#define A(x) std::uint8_t((x) & 0xFF), std::uint8_t((x) >> 8)
constexpr std::uint8_t kReadPanel1[] = { A(0x0000), A(0x0029), A(0x6000), A(0x6002), A(0x6014), A(0x6015), A(0x6016),
                                         A(0x601D) };
constexpr std::uint8_t kReadPanel2[] = { A(0x601F), A(0x6020), A(0x6021), A(0x6022), A(0x6023), A(0x6024), A(0x6025),
                                         A(0x6026) };
constexpr std::uint8_t kReadPanel3[] = { A(0x6027), A(0x6028), A(0x601E), A(0x6031), A(0x6032), A(0x6034), A(0x6035) };
#undef A
constexpr ConfigStep kStepsPanel[] = {
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kReadCalibration, sizeof(kReadCalibration), 0, 0},
    // tpWgzbaReadScheduleOnConfigure: the next 0x601D answer asks for that group's schedule.
    {ConfigStepOp::Callback, 1, 0, 0, 0, nullptr, 0, 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadPanel1, sizeof(kReadPanel1), 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadPanel2, sizeof(kReadPanel2), 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadPanel3, sizeof(kReadPanel3), 0, 0},
    // z2m awaits the 0x601D read and falls back only when it fails: wait for the answer (it asks for the active
    // group's schedule and clears the mark), then, if none came, ask for the selected group (else "1").
    {ConfigStepOp::Wait, 0, 0, 0, 0, nullptr, 0, 3000},
    {ConfigStepOp::Callback, 1, 0, 1, 0, nullptr, 0, 0, 0} };

// ── SWV-ZF2 ─────────────────────────────────────────────────────────
// flow: msFlowMeasurement measuredValue / 10, endpoint 1 only, 0xFFFF (unknown) dropped.
bool fz_flow(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = attr_of(msg, "0");
    if (msg.src_endpoint != 1 || !v || v->type != ValueType::Uint || v->u >= 0xFFFF) return false;
    return put_float(out, "flow", static_cast<float>(v->u) / 10.0f);
}
constexpr FzConverter kFzFlow = ew_fz(fz_flow, nullptr, "msFlowMeasurement");
// W6-T6b: the one-outlet valves share these converters. SWV-ZF2 = two outlets with a flow meter (keys suffixed
// _1 / _2 through the endpoint map), SWV-ZFE one outlet with a flow meter, SWV-ZNE one outlet without (z2m's
// sonoffExtend(hasFlowMeter, endpointNames) parameters); a converter's user_config names the valve, nullptr = ZF2.
struct SwvCfg { bool single; bool flow; };
constexpr SwvCfg kSwvZf2{false, true};
constexpr SwvCfg kSwvZfe{true, true};
constexpr SwvCfg kSwvZne{true, false};
const SwvCfg& swv_cfg(const void* p) { return p ? *static_cast<const SwvCfg*>(p) : kSwvZf2; }
// valveAbnormalState bits: 0 water_shortage_channel_1, 1 water_leakage, 3 fail_safe_channel_1,
// 4 water_shortage_channel_2, 5 fail_safe_channel_2; joined "," in that order, 0 = normal. One outlet (ZFE):
// water_shortage, water_leakage, fail_safe; bits 4 / 5 ignored.
struct AbnormalBit { std::uint8_t bit; const char* name; };
constexpr AbnormalBit kAbnormal[] = {
    {0x01, "water_shortage_channel_1"}, {0x02, "water_leakage"}, {0x08, "fail_safe_channel_1"},
    {0x10, "water_shortage_channel_2"}, {0x20, "fail_safe_channel_2"} };
constexpr AbnormalBit kAbnormalSingle[] = { {0x01, "water_shortage"}, {0x02, "water_leakage"}, {0x08, "fail_safe"} };
bool fz_valve(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = attr_of(msg, "20492");   // 0x500C
    if (!v || v->type != ValueType::Uint) return false;
    char buf[112] = "normal";
    std::size_t len = v->u == 0 ? 6 : 0;
    const std::span<const AbnormalBit> bits = swv_cfg(self.user_config).single
        ? std::span<const AbnormalBit>(kAbnormalSingle) : std::span<const AbnormalBit>(kAbnormal);
    for (const auto& a : bits) {
        if (!(v->u & a.bit)) continue;
        const std::size_t l = std::strlen(a.name);
        if (len) buf[len++] = ',';
        std::memcpy(buf + len, a.name, l);
        len += l;
    }
    if (!len) return false;   // only unknown bits
    const char* str = ctx.alloc_str(buf, len);
    if (!str) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = str;
    return out.put("valve_abnormal_state", o);
}
constexpr FzConverter kFzValve = ew_fz(fz_valve);
constexpr FzConverter kFzValve1 = ew_fz(fz_valve, &kSwvZfe);   // one outlet: water_shortage / fail_safe
constexpr g::ZclAttrRow kValveRows[] = {
    {0x0000, "child_lock", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x5006, "real_time_irrigation_duration"}, {0x5007, "real_time_irrigation_volume"},
    {0x501C, "hour_irrigation_duration"}, {0x501B, "hour_irrigation_volume"} };
constexpr g::ZclAttrMap kValveMap{ kValveRows, sizeof(kValveRows) / sizeof(kValveRows[0]) };
constexpr FzConverter kFzValveAttrs = g::zcl_attr_fz(kEw, &kValveMap);
// One-outlet valves: real-time duration (and volume, ZFE) through z2m's bigEndianNumericFzConvert (the UINT32 as
// herdsman reads it, byte-swapped); hourly values and child_lock as reported.
std::uint32_t swap32(std::uint64_t u) {
    return std::uint32_t((u & 0xFF) << 24 | (u & 0xFF00) << 8 | (u >> 8 & 0xFF00) | (u >> 24 & 0xFF));
}
bool fz_rt_be(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = attr_of(msg, "20486"); v && v->type == ValueType::Uint)   // 0x5006
        any |= put_float(out, "real_time_irrigation_duration", float(swap32(v->u)));
    if (const Value* v = attr_of(msg, "20487"); v && v->type == ValueType::Uint && swv_cfg(self.user_config).flow)
        any |= put_float(out, "real_time_irrigation_volume", float(swap32(v->u)));   // 0x5007
    return any;
}
constexpr FzConverter kFzRtZfe = ew_fz(fz_rt_be, &kSwvZfe);
constexpr FzConverter kFzRtZne = ew_fz(fz_rt_be, &kSwvZne);
constexpr g::ZclAttrRow kZfeRows[] = {
    {0x0000, "child_lock", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x501C, "hour_irrigation_duration"}, {0x501B, "hour_irrigation_volume"} };
constexpr g::ZclAttrMap kZfeMap{ kZfeRows, sizeof(kZfeRows) / sizeof(kZfeRows[0]) };
constexpr FzConverter kFzZfeAttrs = g::zcl_attr_fz(kEw, &kZfeMap);
constexpr g::ZclAttrRow kZneRows[] = {
    {0x0000, "child_lock", 1, nullptr, 0, g::kZclAttrFlagBool}, {0x501C, "hour_irrigation_duration"} };
constexpr g::ZclAttrMap kZneMap{ kZneRows, sizeof(kZneRows) / sizeof(kZneRows[0]) };
constexpr FzConverter kFzZneAttrs = g::zcl_attr_fz(kEw, &kZneMap);
constexpr g::ZclWriteSpec kValveLockSpec{"child_lock", 0x0000, 0x10, 0, LK(kLock)};
constexpr TzConverter kTzValveLock = g::zcl_write_tz(kEw, 0xFC11, &kValveLockSpec);
// ── SWV-ZF2 settings (W5-T2c): waterFlowUnit, manualDefaultSettings, seasonalWateringAdjustment, valveAlarmSettings.
// z2m gates the unified units (0x5021 and imperial gallon in the amount-unit codes) on firmware >= 1.0.9 through
// softwareBuildID, which the library does not know: a kept water_flow_unit (only that firmware reports 0x5021)
// stands in for the gate. ponytail: proxy gate, read genBasic swBuildId at interview (W1-T2 class item) to drop it.
constexpr const char* kFlowUnits[] = { "liter", "us_gallon", "imperial_gallon" };   // 0x5021 codes 0 / 1 / 2
constexpr double kLitersPer[] = { 1.0, 3.785411784, 4.54609 };                      // per kFlowUnits entry
int flow_unit_of(const char* s) {   // SWVZNENormalizeWaterFlowUnit
    if (!s) return -1;
    if (!std::strcmp(s, "gallon") || !std::strcmp(s, "US gallon")) return 1;
    for (int i = 0; i < 3; ++i) if (!std::strcmp(s, kFlowUnits[i])) return i;
    return -1;
}
int list_index(const char* s, const char* const* list, int n) {
    for (int i = 0; s && i < n; ++i) if (!std::strcmp(s, list[i])) return i;
    return -1;
}
int kept_flow_unit(const RuntimeContext& ctx) { return ctx.state_index("water_flow_unit", kFlowUnits, 3); }
// The amount-unit code (0x501D / 0x501F / commands 0x06 / 0x09: 0 US gallon, 1 liter, 2 imperial gallon from the
// unified firmware) as a kFlowUnits index; -1 unknown.
int amount_unit_of(bool unified, std::uint8_t code) {
    if (code == 0) return 1;
    if (code == 1) return 0;
    return code == 2 && unified ? 2 : -1;
}
int amount_unit_of(const RuntimeContext& ctx, std::uint8_t code) { return amount_unit_of(kept_flow_unit(ctx) >= 0, code); }
std::uint8_t amount_unit_code(int unit) { return unit == 1 ? 0 : unit == 0 ? 1 : 2; }
std::uint16_t be16(std::span<const std::uint8_t> b, std::size_t at) { return std::uint16_t(b[at] << 8 | b[at + 1]); }
// A ZCL array of uint8 (0x48, element 0x20) written whole (z2m entity.write, herdsman's default fc 0x10).
bool write_u8_array(std::uint16_t attr, const std::uint8_t* el, std::size_t len, std::span<std::uint8_t> out,
                    std::size_t& n) {
    if (out.size() < 9 + len) return false;
    const std::uint8_t h[] = { 0x10, 0x00, 0x02, std::uint8_t(attr), std::uint8_t(attr >> 8), 0x48, 0x20,
                               std::uint8_t(len), 0x00 };
    std::memcpy(out.data(), h, sizeof(h));
    std::memcpy(out.data() + sizeof(h), el, len);
    n = sizeof(h) + len;
    return true;
}
// The set value for `name` when it is the key written, else the kept one. z2m fills an unknown field with a default
// (its user sends the whole composite); with flat keys the write is refused instead (fix round 1, I3) — configure
// reads the three arrays, so the kept values exist once the valve has answered.
bool field_num(std::string_view key, const char* name, const Value& v, const RuntimeContext& ctx, double& out) {
    return key == name ? num_of(v, out) : kept_num(ctx, name, out);
}
int field_bool(std::string_view key, const char* name, const Value& v, const RuntimeContext& ctx) {
    return key == name ? bool_word(v, "true", "false") : kept_word(ctx, name, "true", "false");
}
bool is_u16(double d) { return d >= 0 && d <= 0xFFFF && d == std::floor(d); }
constexpr const char* kMonths[] = { "january", "february", "march", "april", "may", "june", "july", "august",
                                    "september", "october", "november", "december" };
constexpr const char* kManualModes[] = { "duration", "capacity" };
bool fz_valve_settings(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (!swv_cfg(self.user_config).flow) {   // SWV-ZNE: the manual duration and the seasonal adjustment only
        if (const Value* v = attr_of(msg, "20509"); v && v->type == ValueType::BytesRef && v->bytes.size() >= 3 + 12) {
            const auto a = v->bytes.subspan(3);
            const std::uint16_t total = be16(a, 1), duration = be16(a, 3);
            any |= put_float(out, "irrigation_duration", duration ? duration : total);
        }
        if (const Value* v = attr_of(msg, "20510"); v && v->type == ValueType::BytesRef && v->bytes.size() >= 3 + 12) {
            const auto a = v->bytes.subspan(3);
            for (int i = 0; i < 12; ++i) any |= put_float(out, kMonths[i], a[i] / 10.0f);
        }
        return any;
    }
    // The flow unit this frame reports (configure reads 0x5021 and 0x501D together): it, not the one kept before the
    // frame, is the unit the manual amount is shown in (z2m reads 0x5021 first).
    int frame_unit = -1;
    if (const Value* v = attr_of(msg, "20513"); v && v->type == ValueType::Uint && v->u < 3) {   // 0x5021
        const int unit = frame_unit = static_cast<int>(v->u);
        Value o{}; o.type = ValueType::StringRef; o.str = kFlowUnits[unit];
        any |= out.put("water_flow_unit", o);
        // The manual amount follows the new unit (z2m converts the kept amount from the kept unit); a 0x501D in the
        // same frame publishes the amount itself.
        double amount = 0;
        const int from = kept_flow_unit(ctx);
        if (from >= 0 && from != unit && !attr_of(msg, "20509") && kept_num(ctx, "irrigation_amount", amount))
            any |= put_float(out, "irrigation_amount", float(std::round(amount * kLitersPer[from] / kLitersPer[unit])));
    }
    if (const Value* v = attr_of(msg, "20509"); v && v->type == ValueType::BytesRef && v->bytes.size() >= 3 + 12) {
        const auto a = v->bytes.subspan(3);   // 0x501D manualDefaultSettings
        const std::uint16_t total = be16(a, 1), duration = be16(a, 3), volume = be16(a, 8);
        any |= put_float(out, "irrigation_duration", duration ? duration : total);
        Value m{}; m.type = ValueType::StringRef; m.str = kManualModes[a[0] == 1 ? 1 : 0];
        any |= out.put("irrigation_mode", m);
        const int shown = frame_unit >= 0 ? frame_unit : kept_flow_unit(ctx), unit = amount_unit_of(shown >= 0, a[7]);
        any |= put_float(out, "irrigation_amount", unit >= 0 && shown >= 0
            ? float(std::round(volume * kLitersPer[unit] / kLitersPer[shown])) : float(volume));
        // Legacy firmware (no unified unit): z2m publishes the frame's unit as irrigation_amount_unit and writes it
        // back; unified firmware drops it (its unit is water_flow_unit).
        if (shown < 0 && unit >= 0) {
            Value u{}; u.type = ValueType::StringRef; u.str = kFlowUnits[unit];
            any |= out.put("irrigation_amount_unit", u);
        }
        any |= put_float(out, "fail_safe", be16(a, 10));
    }
    if (const Value* v = attr_of(msg, "20510"); v && v->type == ValueType::BytesRef && v->bytes.size() >= 3 + 12) {
        const auto a = v->bytes.subspan(3);   // 0x501E seasonalWateringAdjustment, tenths
        for (int i = 0; i < 12; ++i) any |= put_float(out, kMonths[i], a[i] / 10.0f);
    }
    if (const Value* v = attr_of(msg, "20512"); v && v->type == ValueType::BytesRef && v->bytes.size() >= 3 + 4) {
        const auto a = v->bytes.subspan(3);   // 0x5020 valveAlarmSettings
        any |= put_bool(out, "enable_alarm_water_shortage", a[0] & 0x01);
        any |= put_bool(out, "enable_alarm_water_leak", a[0] & 0x02);
        any |= put_bool(out, "enable_water_shortage_auto_close", a[0] & 0x08);
        any |= put_float(out, "alarm_water_shortage_duration", a[1]);
        any |= put_float(out, "alarm_water_leak_duration", a[2]);
    }
    return any;
}
constexpr FzConverter kFzValveSettings = ew_fz(fz_valve_settings);
constexpr FzConverter kFzValveSettingsZne = ew_fz(fz_valve_settings, &kSwvZne);
bool tz_valve_settings(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition&,
                       RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    if (key == "irrigation_duration" && !swv_cfg(self.user_config).flow) {
        // SWV-ZNE (no flow meter): z2m sends duration mode, interval 10, liter, volume 10, fail-safe 10.
        double duration = 0;
        if (!num_of(v, duration) || !is_u16(duration)) return false;
        const auto d = std::uint16_t(duration);
        const std::uint8_t el[12] = { 0x00, std::uint8_t(d >> 8), std::uint8_t(d), std::uint8_t(d >> 8), std::uint8_t(d),
                                      0x00, 0x0A, amount_unit_code(0), 0x00, 0x0A, 0x00, 0x0A };
        return write_u8_array(0x501D, el, sizeof(el), out, n);
    }
    if (key == "water_flow_unit") {   // z2m skips the write on firmware < 1.0.9 (the stand-in gate: a reported unit)
        const int unit = v.type == ValueType::StringRef ? flow_unit_of(v.str) : -1;
        return unit >= 0 && kept_flow_unit(ctx) >= 0 && write_frame(0x5021, 0x20, std::uint32_t(unit), 1, out, n);
    }
    for (int i = 0; i < 12; ++i) {
        if (key != kMonths[i]) continue;
        std::uint8_t el[12];
        for (int m = 0; m < 12; ++m) {
            double d = 1;
            if (!field_num(key, kMonths[m], v, ctx, d)) return false;
            el[m] = std::uint8_t(std::lround(std::min(2.0, std::max(0.1, d)) * 10));
        }
        return write_u8_array(0x501E, el, sizeof(el), out, n);
    }
    if (key == "irrigation_duration" || key == "irrigation_mode" || key == "irrigation_amount" || key == "fail_safe" ||
        key == "irrigation_amount_unit") {
        double duration = 0, amount = 0, fail_safe = 0;
        if (!field_num(key, "irrigation_duration", v, ctx, duration) || !field_num(key, "irrigation_amount", v, ctx, amount) ||
            !field_num(key, "fail_safe", v, ctx, fail_safe) || !is_u16(duration) || !is_u16(amount) ||
            !is_u16(fail_safe)) return false;
        const int mode = key == "irrigation_mode"
            ? (v.type == ValueType::StringRef ? list_index(v.str, kManualModes, 2) : -1)
            : ctx.state_index("irrigation_mode", kManualModes, 2);
        // The amount unit as z2m: the unified water_flow_unit, else the valve's own kept irrigation_amount_unit; a
        // written irrigation_amount_unit (SWV-ZFE, legacy firmware: liter / us_gallon) replaces both.
        int unit = kept_flow_unit(ctx);
        if (unit < 0) unit = ctx.state_index("irrigation_amount_unit", kFlowUnits, 2);
        if (key == "irrigation_amount_unit") {
            unit = v.type == ValueType::StringRef ? flow_unit_of(v.str) : -1;
            if (unit == 2 && kept_flow_unit(ctx) < 0) return false;
        }
        if (mode < 0 || unit < 0) return false;
        const auto d = std::uint16_t(duration), a = std::uint16_t(amount), f = std::uint16_t(fail_safe);
        const std::uint8_t el[12] = { std::uint8_t(mode), std::uint8_t(d >> 8), std::uint8_t(d), std::uint8_t(d >> 8),
            std::uint8_t(d), 0x00, 0x0A, amount_unit_code(unit), std::uint8_t(a >> 8), std::uint8_t(a),
            std::uint8_t(f >> 8), std::uint8_t(f) };
        return write_u8_array(0x501D, el, sizeof(el), out, n);
    }
    // valve_alarm_settings: the bits and durations not written come from the kept state.
    const int shortage = field_bool(key, "enable_alarm_water_shortage", v, ctx);
    const int leak = field_bool(key, "enable_alarm_water_leak", v, ctx);
    const int close = field_bool(key, "enable_water_shortage_auto_close", v, ctx);
    double short_min = 0, leak_min = 0;
    if (shortage < 0 || leak < 0 || close < 0 || !field_num(key, "alarm_water_shortage_duration", v, ctx, short_min) ||
        !field_num(key, "alarm_water_leak_duration", v, ctx, leak_min) || short_min < 0 || short_min > 255 ||
        leak_min < 0 || leak_min > 255) return false;
    const std::uint8_t el[4] = { std::uint8_t((shortage ? 0x01 : 0) | (leak ? 0x02 : 0) | (close ? 0x08 : 0)),
                                 std::uint8_t(std::lround(short_min)), std::uint8_t(std::lround(leak_min)), 0x00 };
    return write_u8_array(0x5020, el, sizeof(el), out, n);
}
constexpr TzConverter kTzValveSettings[] = {
    ew_tz("water_flow_unit", tz_valve_settings), ew_tz("irrigation_duration", tz_valve_settings),
    ew_tz("irrigation_mode", tz_valve_settings), ew_tz("irrigation_amount", tz_valve_settings),
    ew_tz("fail_safe", tz_valve_settings), ew_tz("january", tz_valve_settings), ew_tz("february", tz_valve_settings),
    ew_tz("march", tz_valve_settings), ew_tz("april", tz_valve_settings), ew_tz("may", tz_valve_settings),
    ew_tz("june", tz_valve_settings), ew_tz("july", tz_valve_settings), ew_tz("august", tz_valve_settings),
    ew_tz("september", tz_valve_settings), ew_tz("october", tz_valve_settings), ew_tz("november", tz_valve_settings),
    ew_tz("december", tz_valve_settings), ew_tz("enable_alarm_water_shortage", tz_valve_settings),
    ew_tz("enable_alarm_water_leak", tz_valve_settings), ew_tz("enable_water_shortage_auto_close", tz_valve_settings),
    ew_tz("alarm_water_shortage_duration", tz_valve_settings), ew_tz("alarm_water_leak_duration", tz_valve_settings) };
constexpr TzConverter kTzAmountUnit = ew_tz("irrigation_amount_unit", tz_valve_settings);           // SWV-ZFE
constexpr TzConverter kTzZneDuration = ew_cmd_tz("irrigation_duration", tz_valve_settings, 0x02, &kSwvZne);
// ── SWV-ZF2 times (W5-T2c). The valve counts local seconds since 2000-01-01; z2m converts with its host's UTC offset
// (lib/sonoff.ts) and prints ISO 8601 with that offset. The host's offset comes from ctx.wall_clock (time zone +
// the DST shift inside this year's DST window); without it no time is published and no dated command is sent.
constexpr std::int64_t kUnix2000 = 946684800;
bool host_clock(const RuntimeContext& ctx, TimeAttrs& t) { return ctx.wall_clock && ctx.wall_clock(t); }
std::int32_t offset_at(const TimeAttrs& t, std::int64_t at2000) {   // getRuntimeLocalOffsetSeconds
    const bool dst = t.dst_start != 0xFFFFFFFFu && t.dst_end != 0xFFFFFFFFu && at2000 >= t.dst_start &&
                     at2000 <= t.dst_end;
    return t.time_zone + (dst ? t.dst_shift : 0);
}
std::int64_t days_from_civil(std::int64_t y, unsigned m, unsigned d) {   // H. Hinnant; days since 1970-01-01
    y -= m <= 2;
    const std::int64_t era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<std::int64_t>(doe) - 719468;
}
void civil_from_days(std::int64_t z, int& y, unsigned& m, unsigned& d) {
    z += 719468;
    const std::int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    d = doy - (153 * mp + 2) / 5 + 1;
    m = mp < 10 ? mp + 3 : mp - 9;
    y = static_cast<int>(static_cast<std::int64_t>(yoe) + era * 400 + (m <= 2));
}
// formatUtcSecondsToIsoWithOffset: local wall time `local_unix` (UTC + offset) printed with the offset.
const char* iso_local(RuntimeContext& ctx, std::int64_t local_unix, std::int32_t offset) {
    int y; unsigned mo, d;
    const std::int64_t days = (local_unix >= 0 ? local_unix : local_unix - 86399) / 86400;
    const std::int64_t sec = local_unix - days * 86400;
    civil_from_days(days, y, mo, d);
    const std::int32_t om = (offset >= 0 ? offset : -offset) / 60;
    char b[32];
    const int len = std::snprintf(b, sizeof b, "%04d-%02u-%02uT%02u:%02u:%02u%c%02d:%02d", y, mo, d,
                                  unsigned(sec / 3600), unsigned(sec / 60 % 60), unsigned(sec % 60),
                                  offset >= 0 ? '+' : '-', int(om / 60), int(om % 60));
    return len > 0 && std::size_t(len) < sizeof b ? ctx.alloc_str(b, std::size_t(len)) : nullptr;
}
bool put_text(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    if (!s) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put(key, o);
}
// parseIsoWithOffsetToUtcSeconds: YYYY-MM-DDTHH:mm[:ss[.fff]] with Z or ±HH:mm; false when invalid or before 1970.
bool parse_iso_utc(const char* s, std::int64_t& utc) {
    int y, mo, d, h, mi, sec = 0, n = 0;
    if (!s || std::sscanf(s, "%4d-%2d-%2dT%2d:%2d%n", &y, &mo, &d, &h, &mi, &n) != 5 || n != 16) return false;
    const char* p = s + n;
    if (*p == ':') {
        if (!std::isdigit(static_cast<unsigned char>(p[1])) || !std::isdigit(static_cast<unsigned char>(p[2])))
            return false;
        sec = (p[1] - '0') * 10 + (p[2] - '0');
        p += 3;
        if (*p == '.') do ++p; while (std::isdigit(static_cast<unsigned char>(*p)));
    }
    int off = 0;
    if (*p == 'Z') ++p;
    else if ((*p == '+' || *p == '-') && std::isdigit(static_cast<unsigned char>(p[1])) &&
             std::isdigit(static_cast<unsigned char>(p[2])) && p[3] == ':' &&
             std::isdigit(static_cast<unsigned char>(p[4])) && std::isdigit(static_cast<unsigned char>(p[5]))) {
        off = ((p[1] - '0') * 10 + (p[2] - '0')) * 3600 + ((p[4] - '0') * 10 + (p[5] - '0')) * 60;
        if (*p == '-') off = -off;
        p += 6;
    } else {
        return false;
    }
    if (*p || mo < 1 || mo > 12 || d < 1 || h > 23 || mi > 59 || sec > 59) return false;
    const std::int64_t days = days_from_civil(y, unsigned(mo), unsigned(d));
    int cy; unsigned cm, cd;
    civil_from_days(days, cy, cm, cd);
    if (cy != y || int(cm) != mo || int(cd) != d) return false;   // 2026-02-30
    utc = days * 86400 + h * 3600 + mi * 60 + sec - off;
    return utc >= 0;
}
std::uint32_t be32(std::span<const std::uint8_t> b, std::size_t at) {
    return std::uint32_t(b[at]) << 24 | std::uint32_t(b[at + 1]) << 16 | std::uint32_t(b[at + 2]) << 8 | b[at + 3];
}
constexpr const char* kScheduleStatus[] = { "start", "end", "running", "standby" };
constexpr const char* kScheduleTypes[] = { "automatic", "manual" };
constexpr const char* kIrrigationModes[] = { "duration", "capacity", "duration_with_interval" };
constexpr const char* kAmountUnits[] = { "us_gallon", "liter", "imperial_gallon" };   // by amount-unit code
// irrigationScheduleStatus (0x501F, per endpoint, flattened as schedule_*; the dispatch adds _<ep>) and
// rainDelayEndDatetime (0x5014: 0 = ended, "").
// The plan / schedule irrigation mode: without a flow meter z2m shows duration_with_interval or duration.
const char* swv_mode(const SwvCfg& c, std::uint8_t m) {
    return c.flow ? kIrrigationModes[m < 3 ? m : 0] : kIrrigationModes[m == 2 ? 2 : 0];
}
bool fz_valve_status(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const SwvCfg& cfg = swv_cfg(self.user_config);
    bool any = false;
    TimeAttrs t{};
    const bool clock = host_clock(ctx, t);
    // 0x5014 is UINT32: a wider value is not a date (and would overflow the seconds-since-2000 sum).
    if (const Value* v = attr_of(msg, "20500"); v && v->type == ValueType::Uint && v->u <= 0xFFFFFFFFu) {
        if (v->u == 0) any |= put_text(out, "rain_delay_end_datetime", "");
        else if (clock)
            any |= put_text(out, "rain_delay_end_datetime",
                            iso_local(ctx, std::int64_t(v->u) + kUnix2000, offset_at(t, std::int64_t(v->u))));
    }
    const Value* v = attr_of(msg, "20511");   // 0x501F
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 3 ||
        (!cfg.single && msg.src_endpoint != 1 && msg.src_endpoint != 2))
        return any;
    const auto a = v->bytes.subspan(3);
    if (a.empty() || a[0] > 3) return any;
    const bool ended = a[0] == 1 || a[0] == 2;   // end / running carry the actual end and amount
    if (a.size() < (ended ? 21u : 15u)) return any;
    any |= put_text(out, "schedule_status", kScheduleStatus[a[0]]);
    any |= put_float(out, "schedule_index", a[1]);
    if (a[2] < 2) any |= put_text(out, "schedule_type", kScheduleTypes[a[2]]);
    any |= put_text(out, "schedule_mode", swv_mode(cfg, a[3]));
    if (clock) {   // the offset now (z2m), applied to the device's local times
        const std::int32_t off = offset_at(t, std::int64_t(t.time));
        any |= put_text(out, "schedule_start_time", iso_local(ctx, std::int64_t(be32(a, 4)) + kUnix2000, off));
        any |= put_text(out, "schedule_expected_end_time", iso_local(ctx, std::int64_t(be32(a, 8)) + kUnix2000, off));
        if (ended)
            any |= put_text(out, "schedule_actual_end_time", iso_local(ctx, std::int64_t(be32(a, 12)) + kUnix2000, off));
    }
    if (!cfg.flow) return any;
    const std::size_t u = ended ? 16 : 12;
    const int unit = amount_unit_of(ctx, a[u]);
    if (unit >= 0) any |= put_text(out, "schedule_amount_unit", kFlowUnits[unit]);
    any |= put_float(out, "schedule_expected_amount", be16(a, u + 1));
    if (ended) {
        any |= put_float(out, "schedule_actual_amount", be16(a, u + 3));
        if (unit >= 0) any |= put_float(out, "actual_irrigation_amount", float(be16(a, u + 3) * kLitersPer[unit]));
    }
    return any;
}
constexpr FzConverter kFzValveStatus = ew_fz(fz_valve_status);
constexpr FzConverter kFzValveStatusZfe = ew_fz(fz_valve_status, &kSwvZfe);
constexpr FzConverter kFzValveStatusZne = ew_fz(fz_valve_status, &kSwvZne);
// rainDelay (command 0x08, disableDefaultResponse): the end time as device seconds, "0" disables.
bool tz_rain_delay(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                   std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str) return false;
    std::int64_t device = 0;
    if (std::strcmp(v.str, "0") != 0) {
        TimeAttrs t{};
        std::int64_t utc = 0;
        if (!parse_iso_utc(v.str, utc) || !host_clock(ctx, t)) return false;
        device = utc + offset_at(t, std::int64_t(t.time)) - kUnix2000;
        if (device < 0 || device > 0xFFFFFFFFll) return false;
    }
    const std::uint8_t body[4] = { std::uint8_t(device >> 24), std::uint8_t(device >> 16), std::uint8_t(device >> 8),
                                   std::uint8_t(device) };
    return s::ewelink_cmd_frame(out, n, 0x08, body, sizeof(body), false);
}
constexpr TzConverter kTzRainDelay = ew_cmd_tz("rain_delay", tz_rain_delay, 0x08);
// ── SWV-ZF2 irrigation plans (W5-T2c). z2m sets a plan with an object (irrigation_plan_settings_<ep>, command 0x06)
// and publishes the device's plan report (command 0x09) as irrigation_plan_report_<ep>; both are composites with the
// same fields. The report is published flat, irrigation_plan_<field>_<ep>, state only; the plan is written as ONE
// object value (z2m's atomic composite, C10 phase B; ruling I1: never send a plan the user did not fully specify).
// Remove is one complete command, as in z2m.
constexpr const char* kLoopModes[] = { "odd_days", "even_days", "day_interval", "weekdays" };
// The plan keys with their outlet suffix, published as they are (listed in kSkipValve): 21 suffixed keys of ~33
// bytes would not fit the dispatch's 512-byte suffix arena.
#define PLAN_KEYS(sfx) { "irrigation_plan_index" sfx, "irrigation_plan_enable_state" sfx, \
    "irrigation_plan_loop_type_mode" sfx, "irrigation_plan_loop_type_interval_days" sfx, "irrigation_plan_sunday" sfx, \
    "irrigation_plan_monday" sfx, "irrigation_plan_tuesday" sfx, "irrigation_plan_wednesday" sfx, \
    "irrigation_plan_thursday" sfx, "irrigation_plan_friday" sfx, "irrigation_plan_saturday" sfx, \
    "irrigation_plan_enable_date" sfx, "irrigation_plan_start_time" sfx, "irrigation_plan_mode" sfx, \
    "irrigation_plan_total_duration" sfx, "irrigation_plan_duration" sfx, "irrigation_plan_interval_duration" sfx, \
    "irrigation_plan_amount_unit" sfx, "irrigation_plan_amount" sfx, "irrigation_plan_fail_safe" sfx, \
    "irrigation_plan_create_datetime" sfx, "irrigation_plan_removed_report" sfx }
enum PlanKey { kPkIndex, kPkEnable, kPkLoop, kPkInterval, kPkSunday, kPkEnableDate = kPkSunday + 7, kPkStart, kPkMode,
               kPkTotal, kPkDuration, kPkIntervalDuration, kPkUnit, kPkAmount, kPkFailSafe, kPkCreate, kPkRemoved,
               kPkCount };
// Rows: outlet 1, outlet 2 (SWV-ZF2), the one outlet of SWV-ZFE / SWV-ZNE (no suffix, z2m's single-endpoint names).
constexpr const char* kPlanKeys[3][kPkCount] = { PLAN_KEYS("_1"), PLAN_KEYS("_2"), PLAN_KEYS("") };
#undef PLAN_KEYS
// irrigationPlanReport (0x09): the plan, published under irrigation_plan_<field>_<ep> (one outlet: no suffix).
bool fz_plan_report(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const SwvCfg& cfg = swv_cfg(self.user_config);
    const auto p = msg.raw_body;
    if ((!cfg.single && msg.src_endpoint != 1 && msg.src_endpoint != 2) || p.size() < 28) return false;
    const char* const* k = kPlanKeys[cfg.single ? 2 : msg.src_endpoint - 1];
    bool any = put_float(out, k[kPkIndex], p[0]);
    any |= put_bool(out, k[kPkEnable], p[1] == 1);
    if (p[2] < 4) any |= put_text(out, k[kPkLoop], kLoopModes[p[2]]);
    any |= put_float(out, k[kPkInterval], p[2] == 2 ? p[3] : 0);
    for (int d = 0; d < 7; ++d) any |= put_bool(out, k[kPkSunday + d], p[2] == 3 && (p[3] >> d & 1));
    const std::uint32_t enable_dev = be32(p, 4);
    int y; unsigned mo, d;
    civil_from_days((std::int64_t(enable_dev) + kUnix2000) / 86400, y, mo, d);
    char b[24];
    int len = std::snprintf(b, sizeof b, "%04d-%02u-%02u", y, mo, d);
    any |= put_text(out, k[kPkEnableDate], ctx.alloc_str(b, std::size_t(len)));
    const std::uint32_t start = be32(p, 9);
    len = std::snprintf(b, sizeof b, "%02u:%02u", unsigned(start / 3600 % 100), unsigned(start % 3600 / 60));
    any |= put_text(out, k[kPkStart], ctx.alloc_str(b, std::size_t(len)));
    any |= put_text(out, k[kPkMode], swv_mode(cfg, p[8]));
    any |= put_float(out, k[kPkTotal], be16(p, 13));
    any |= put_float(out, k[kPkDuration], be16(p, 15));
    any |= put_float(out, k[kPkIntervalDuration], be16(p, 17));
    if (cfg.flow) {
        if (const int unit = amount_unit_of(ctx, p[19]); unit >= 0) any |= put_text(out, k[kPkUnit], kFlowUnits[unit]);
        any |= put_float(out, k[kPkAmount], be16(p, 20));
        any |= put_float(out, k[kPkFailSafe], be16(p, 22));
    }
    TimeAttrs t{};
    if (host_clock(ctx, t)) {   // UTC seconds, printed with the offset at the enable date (z2m)
        const std::int32_t off = offset_at(t, enable_dev);
        any |= put_text(out, k[kPkCreate], iso_local(ctx, std::int64_t(be32(p, 24)) + off, off));
    }
    return any;
}
// irrigationPlanRemovedReport (0x0A): the index of a plan removed on the device.
bool fz_plan_removed(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto p = msg.raw_body;
    if ((msg.src_endpoint != 1 && msg.src_endpoint != 2) || p.empty()) return false;
    return put_float(out, kPlanKeys[msg.src_endpoint - 1][kPkRemoved], p[0]);
}
// irrigationPlanRemove (0x07, disableDefaultResponse): irrigation_plan_remove_<ep> = the plan index.
bool tz_plan_remove(std::string_view, const Value& v, const TzConverter& self, const PreparedDefinition&,
                    RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    double d = 0;
    if ((!swv_cfg(self.user_config).single && ctx.tz_endpoint != 1 && ctx.tz_endpoint != 2) || !num_of(v, d) || d < 0 ||
        d > 255 || d != std::floor(d))
        return false;
    const std::uint8_t body[1] = { std::uint8_t(d) };
    return s::ewelink_cmd_frame(out, n, 0x07, body, 1, false);
}
#define SWV_CMD_FZ(name, F, cmd, dir, cfg) constexpr FzConverter name{ .family = FrameFamily::Zcl, .cluster = kEw, \
    .type_mask = type_bit(MessageType::Command), .command_id = cmd, .attr_id = WILDCARD_ATTR_ID, \
    .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::dir, \
    .fn = { .zcl_fn = F }, .user_config = cfg };
SWV_CMD_FZ(kFzPlanReport, fz_plan_report, 0x09, ServerToClient, nullptr)
SWV_CMD_FZ(kFzPlanReportC, fz_plan_report, 0x09, ClientToServer, nullptr)
SWV_CMD_FZ(kFzPlanRemoved, fz_plan_removed, 0x0A, ServerToClient, nullptr)
SWV_CMD_FZ(kFzPlanRemovedC, fz_plan_removed, 0x0A, ClientToServer, nullptr)
SWV_CMD_FZ(kFzPlanReportZfe, fz_plan_report, 0x09, ServerToClient, &kSwvZfe)
SWV_CMD_FZ(kFzPlanReportZfeC, fz_plan_report, 0x09, ClientToServer, &kSwvZfe)
SWV_CMD_FZ(kFzPlanReportZne, fz_plan_report, 0x09, ServerToClient, &kSwvZne)
SWV_CMD_FZ(kFzPlanReportZneC, fz_plan_report, 0x09, ClientToServer, &kSwvZne)
#undef SWV_CMD_FZ
constexpr TzConverter kTzPlanRemove = ew_cmd_tz("irrigation_plan_remove", tz_plan_remove, 0x07);
constexpr TzConverter kTzPlanRemoveOne = ew_cmd_tz("irrigation_plan_remove", tz_plan_remove, 0x07, &kSwvZfe);
// irrigationPlanSettings (0x06, default response on): irrigation_plan_settings_<ep> = the whole plan as one object.
// z2m's validation: integers in their range (the default when absent or null; numeric text taken as Number()
// does), enable_date YYYY-MM-DD, start_time HH:mm and create_datetime ISO 8601 with an offset are required; an
// unknown loop type or irrigation mode falls back to odd_days / duration; anything else invalid refuses the plan.
bool plan_int(JsonSpan o, const char* key, long def, long lo, long hi, long& out) {
    JsonSpan v;
    if (!json_member(o, key, v) || json_is_null(v)) { out = def; return true; }
    double d = 0;
    char b[24];
    if (!json_number(v, d)) {
        char* end = nullptr;
        if (!json_string(v, b, sizeof b) || !*b || ((d = std::strtod(b, &end)), *end)) return false;
    }
    if (d != std::floor(d) || d < double(lo) || d > double(hi)) return false;
    out = long(d);
    return true;
}
bool plan_text(JsonSpan o, const char* key, char* b, std::size_t cap) {
    JsonSpan v;
    return json_member(o, key, v) && json_string(v, b, cap);
}
bool truthy(JsonSpan v) {   // JavaScript truthiness of a JSON value
    double d = 0;
    switch (v.kind()) {
        case 't': case '{': case '[': return true;
        case 'f': case 'n': case '\0': return false;
        case '"': return v.n > 2;
        default: return json_number(v, d) && d != 0;
    }
}
bool digits(const char* s, int n) {
    for (int i = 0; i < n; ++i) if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    return true;
}
bool tz_plan_settings(std::string_view, const Value& v, const TzConverter& self, const PreparedDefinition&,
                      RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    const SwvCfg& cfg = swv_cfg(self.user_config);
    JsonSpan o;
    if ((!cfg.single && ctx.tz_endpoint != 1 && ctx.tz_endpoint != 2) || v.type != ValueType::StringRef ||
        !json_parse(v.str, kTextMax + 1, o) || o.kind() != '{') return false;
    std::uint8_t p[28] = {};
    long index = 0, interval = 1, total = 0, duration = 0, gap = 0, amount = 0, fail_safe = 0;
    if (!plan_int(o, "plan_index", 0, 0, 5, index)) return false;
    p[0] = std::uint8_t(index);
    JsonSpan f;
    p[1] = json_member(o, "enable_state", f) && truthy(f) ? 1 : 0;
    char b[40];
    int loop = 0;
    if (plan_text(o, "loop_type_mode", b, sizeof b)) loop = std::max(0, list_index(b, kLoopModes, 4));
    std::uint8_t loop_value = 0;
    if (loop == 2) {
        if (!plan_int(o, "loop_type_interval_days", 1, 1, 30, interval)) return false;
        loop_value = std::uint8_t(interval);
    } else if (loop == 3 && json_member(o, "loop_type_week_days", f) && f.kind() == '{') {
        static constexpr const char* kDays[] = { "sunday", "monday", "tuesday", "wednesday", "thursday", "friday",
                                                 "saturday" };
        for (int d = 0; d < 7; ++d) {
            JsonSpan day;
            bool on = false;
            if (json_member(f, kDays[d], day) && json_bool(day, on) && on) loop_value |= std::uint8_t(1u << d);
        }
    }
    p[2] = std::uint8_t(loop);
    p[3] = loop_value;
    // Enable date: the local day's start as device seconds since 2000 (z2m takes the date as UTC midnight).
    if (!plan_text(o, "enable_date", b, sizeof b) || std::strlen(b) != 10 || b[4] != '-' || b[7] != '-' ||
        !digits(b, 4) || !digits(b + 5, 2) || !digits(b + 8, 2)) return false;
    const int y = std::atoi(b), mo = std::atoi(b + 5), d = std::atoi(b + 8);
    if (mo < 1 || mo > 12 || d < 1) return false;
    const std::int64_t days = days_from_civil(y, unsigned(mo), unsigned(d));
    int cy; unsigned cm, cd;
    civil_from_days(days, cy, cm, cd);
    const std::int64_t enable = days * 86400 - kUnix2000;
    if (cy != y || int(cm) != mo || int(cd) != d || enable < 0 || enable > 0xFFFFFFFFll) return false;
    for (int i = 0; i < 4; ++i) p[4 + i] = std::uint8_t(enable >> (24 - 8 * i));
    int mode = 0;
    if (plan_text(o, "irrigation_mode", b, sizeof b)) mode = std::max(0, list_index(b, kIrrigationModes, 3));
    if (!cfg.flow && mode != 2) mode = 0;   // no flow meter: duration_with_interval or duration
    p[8] = std::uint8_t(mode);
    if (!plan_text(o, "start_time", b, sizeof b) || std::strlen(b) != 5 || b[2] != ':' || !digits(b, 2) ||
        !digits(b + 3, 2)) return false;
    const int hh = std::atoi(b), mm = std::atoi(b + 3);
    if (hh > 23 || mm > 59) return false;
    const std::uint32_t start = std::uint32_t(hh * 3600 + mm * 60);
    for (int i = 0; i < 4; ++i) p[9 + i] = std::uint8_t(start >> (24 - 8 * i));
    if (!plan_int(o, "irrigation_total_duration", 10, 0, 719, total) ||
        !plan_int(o, "irrigation_duration", 2, 1, 60, duration) || !plan_int(o, "interval_duration", 3, 1, 60, gap))
        return false;
    // No flow meter: z2m sends liter, amount 10 and fail-safe 10 whatever the object holds.
    if (!cfg.flow) { amount = 10; fail_safe = 10; }
    else if (!plan_int(o, "irrigation_amount", 30, 1, 10000, amount) || !plan_int(o, "fail_safe", 10, 0, 719, fail_safe))
        return false;
    const auto put16 = [&](std::size_t at, long x) { p[at] = std::uint8_t(x >> 8); p[at + 1] = std::uint8_t(x); };
    put16(13, total);
    put16(15, duration);
    put16(17, gap);
    // The amount unit: the object's, else the unified water_flow_unit, else liter; imperial only on unified firmware.
    const bool unified = kept_flow_unit(ctx) >= 0;
    int unit = 0;
    if (!cfg.flow) unit = 0;
    else if (!json_member(o, "irrigation_amount_unit", f)) unit = unified ? kept_flow_unit(ctx) : 0;
    else if (!json_is_null(f) && (!json_string(f, b, sizeof b) || (unit = flow_unit_of(b)) < 0)) return false;
    if (unit == 2 && !unified) return false;
    p[19] = amount_unit_code(unit);
    put16(20, amount);
    put16(22, fail_safe);
    std::int64_t created = 0;
    if (!plan_text(o, "create_datetime", b, sizeof b) || !parse_iso_utc(b, created) || created > 0xFFFFFFFFll)
        return false;
    for (int i = 0; i < 4; ++i) p[24 + i] = std::uint8_t(created >> (24 - 8 * i));
    return s::ewelink_cmd_frame(out, n, 0x06, p, sizeof p, true);
}
constexpr TzConverter kTzPlanSettings = ew_cmd_tz("irrigation_plan_settings", tz_plan_settings, 0x06);
constexpr TzConverter kTzPlanSettingsZfe = ew_cmd_tz("irrigation_plan_settings", tz_plan_settings, 0x06, &kSwvZfe);
constexpr TzConverter kTzPlanSettingsZne = ew_cmd_tz("irrigation_plan_settings", tz_plan_settings, 0x06, &kSwvZne);
// swvznGenTimeCompatResponse: the valve's genTime read is answered with time, timeZone, localTime, dstStart, dstEnd
// and dstShift whatever it asked for, in that order, with its TSN (readResponse: server to client, default
// response off).
bool fz_gen_time(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    // Before SNTP the hub sends its generic answer (all UNSUPPORTED) and the valve asks again (review C9 I1).
    TimeAttrs t{};
    if (!ctx.configure_cmd || !host_clock(ctx, t)) return false;
    const struct { std::uint8_t attr, type; std::uint32_t v; } rec[] = {
        {0x00, 0xE2, t.time}, {0x02, 0x2B, static_cast<std::uint32_t>(t.time_zone)}, {0x07, 0x23, t.local_time},
        {0x03, 0x23, t.dst_start}, {0x04, 0x23, t.dst_end}, {0x05, 0x2B, static_cast<std::uint32_t>(t.dst_shift)} };
    std::uint8_t b[sizeof(rec) / sizeof(rec[0]) * 8];
    std::size_t n = 0;
    for (const auto& r : rec) {
        b[n++] = r.attr; b[n++] = 0x00; b[n++] = 0x00; b[n++] = r.type;
        for (int i = 0; i < 4; ++i) b[n++] = static_cast<std::uint8_t>(r.v >> (8 * i));
    }
    return ctx.configure_cmd(ctx.device_index, msg.src_endpoint, 0x000A, 0x01, b, static_cast<std::uint8_t>(n),
                             kStepFlagProfileWide | kStepFlagServerToClient | kStepFlagDisableDefaultResponse |
                                 kStepFlagReplyTsn, 0, msg.transaction_sequence);
}
constexpr FzConverter kFzGenTime{
    .family = FrameFamily::Zcl, .cluster = "genTime", .type_mask = type_bit(MessageType::Read),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ClientToServer,
    .fn = { .zcl_fn = fz_gen_time }, .user_config = nullptr };
const FzConverter* const kFzValveList[] = { &g::kFzOnOff, &kFzFlow, &g::kFzBattery, &kFzValve, &kFzValveAttrs,
                                            &kFzGenTime, &kFzValveSettings, &kFzValveStatus,
                                            &kFzPlanReport, &kFzPlanReportC, &kFzPlanRemoved, &kFzPlanRemovedC };
const TzConverter* const kTzValveList[] = { &g::kTzOnOff, &kTzValveLock, &kTzValveSettings[0], &kTzValveSettings[1],
    &kTzValveSettings[2], &kTzValveSettings[3], &kTzValveSettings[4], &kTzValveSettings[5], &kTzValveSettings[6],
    &kTzValveSettings[7], &kTzValveSettings[8], &kTzValveSettings[9], &kTzValveSettings[10], &kTzValveSettings[11],
    &kTzValveSettings[12], &kTzValveSettings[13], &kTzValveSettings[14], &kTzValveSettings[15], &kTzValveSettings[16],
    &kTzValveSettings[17], &kTzValveSettings[18], &kTzValveSettings[19], &kTzValveSettings[20],
    &kTzValveSettings[21], &kTzRainDelay, &kTzPlanRemove, &kTzPlanSettings };
constexpr const char* kAbnormalValues[] = {
    "normal",
    "water_shortage_channel_1",
    "water_leakage",
    "water_shortage_channel_1,water_leakage",
    "fail_safe_channel_1",
    "water_shortage_channel_1,fail_safe_channel_1",
    "water_leakage,fail_safe_channel_1",
    "water_shortage_channel_1,water_leakage,fail_safe_channel_1",
    "water_shortage_channel_2",
    "water_shortage_channel_1,water_shortage_channel_2",
    "water_leakage,water_shortage_channel_2",
    "water_shortage_channel_1,water_leakage,water_shortage_channel_2",
    "fail_safe_channel_1,water_shortage_channel_2",
    "water_shortage_channel_1,fail_safe_channel_1,water_shortage_channel_2",
    "water_leakage,fail_safe_channel_1,water_shortage_channel_2",
    "water_shortage_channel_1,water_leakage,fail_safe_channel_1,water_shortage_channel_2",
    "fail_safe_channel_2",
    "water_shortage_channel_1,fail_safe_channel_2",
    "water_leakage,fail_safe_channel_2",
    "water_shortage_channel_1,water_leakage,fail_safe_channel_2",
    "fail_safe_channel_1,fail_safe_channel_2",
    "water_shortage_channel_1,fail_safe_channel_1,fail_safe_channel_2",
    "water_leakage,fail_safe_channel_1,fail_safe_channel_2",
    "water_shortage_channel_1,water_leakage,fail_safe_channel_1,fail_safe_channel_2",
    "water_shortage_channel_2,fail_safe_channel_2",
    "water_shortage_channel_1,water_shortage_channel_2,fail_safe_channel_2",
    "water_leakage,water_shortage_channel_2,fail_safe_channel_2",
    "water_shortage_channel_1,water_leakage,water_shortage_channel_2,fail_safe_channel_2",
    "fail_safe_channel_1,water_shortage_channel_2,fail_safe_channel_2",
    "water_shortage_channel_1,fail_safe_channel_1,water_shortage_channel_2,fail_safe_channel_2",
    "water_leakage,fail_safe_channel_1,water_shortage_channel_2,fail_safe_channel_2",
    "water_shortage_channel_1,water_leakage,fail_safe_channel_1,water_shortage_channel_2,fail_safe_channel_2",
};
// Adjustment multiplier 0.1-2 (step 0.1; the library's bounds are whole numbers: 0-2, the write clamps to 0.1).
#define MONTH(k) {k, ExposeType::Numeric, Access::StateSet, nullptr, "Adjustment multiplier (1.0 = 100%)", nullptr, 0, \
    ExposeCategory::State, 0, 2, 0}
// irrigation_schedule_status_<ep> flattened (schedule_*_<ep>) and z2m's actual_irrigation_amount_<ep> (L).
#define SCHED_HEAD(sfx, modes) \
    {"schedule_status" sfx, ExposeType::Enum, Access::State, nullptr, "Schedule status", N(kScheduleStatus)}, \
    {"schedule_index" sfx, ExposeType::Numeric, Access::State, nullptr, "Schedule index", nullptr, 0}, \
    {"schedule_type" sfx, ExposeType::Enum, Access::State, nullptr, "Schedule type", N(kScheduleTypes)}, \
    {"schedule_mode" sfx, ExposeType::Enum, Access::State, nullptr, "Irrigation mode", N(modes)}, \
    {"schedule_start_time" sfx, ExposeType::String, Access::State, nullptr, "Schedule start time", nullptr, 0}, \
    {"schedule_expected_end_time" sfx, ExposeType::String, Access::State, nullptr, "Expected end time", nullptr, 0}, \
    {"schedule_actual_end_time" sfx, ExposeType::String, Access::State, nullptr, "Actual end time", nullptr, 0}
#define SCHED_STATUS(sfx) SCHED_HEAD(sfx, kIrrigationModes), \
    {"schedule_amount_unit" sfx, ExposeType::Enum, Access::State, nullptr, "Irrigation amount unit", N(kAmountUnits)}, \
    {"schedule_expected_amount" sfx, ExposeType::Numeric, Access::State, nullptr, "Expected irrigation amount", \
     nullptr, 0}, \
    {"schedule_actual_amount" sfx, ExposeType::Numeric, Access::State, nullptr, "Actual irrigation amount", nullptr, 0}, \
    {"actual_irrigation_amount" sfx, ExposeType::Numeric, Access::State, "L", \
     "Water volume reported for the current irrigation session; resets at session start", nullptr, 0}
// irrigation_plan_report_<ep> as flat state-only keys per outlet, irrigation_plan_settings_<ep> (one object, set
// only: the plan comes back as the report), irrigation_plan_remove_<ep> (z2m's {plan_index}) and
// irrigation_plan_removed_report_<ep>.
// sfx = "_1" / "_2" (SWV-ZF2) or "" (the one-outlet valves).
#define PLAN_DAY(k, sfx) {"irrigation_plan_" k sfx, ExposeType::Binary, Access::State, nullptr, \
    "Only effective when loop_type_mode is weekdays", nullptr, 0}
#define PLAN_NUM(k, sfx, unit, lo, hi, d) {"irrigation_plan_" k sfx, ExposeType::Numeric, Access::State, unit, d, \
    nullptr, 0, ExposeCategory::State, lo, hi, 0}
#define PLAN_HEAD(sfx, modes) PLAN_NUM("index", sfx, nullptr, 0, 5, "Plan index"), \
    {"irrigation_plan_enable_state" sfx, ExposeType::Binary, Access::State, nullptr, "Plan enabled", nullptr, 0}, \
    {"irrigation_plan_loop_type_mode" sfx, ExposeType::Enum, Access::State, nullptr, "Loop type", N(kLoopModes)}, \
    PLAN_NUM("loop_type_interval_days", sfx, nullptr, 1, 30, "Only effective when loop_type_mode is day_interval"), \
    PLAN_DAY("sunday", sfx), PLAN_DAY("monday", sfx), PLAN_DAY("tuesday", sfx), PLAN_DAY("wednesday", sfx), \
    PLAN_DAY("thursday", sfx), PLAN_DAY("friday", sfx), PLAN_DAY("saturday", sfx), \
    {"irrigation_plan_enable_date" sfx, ExposeType::String, Access::State, nullptr, \
     "Enable date in local YYYY-MM-DD format", nullptr, 0}, \
    {"irrigation_plan_start_time" sfx, ExposeType::String, Access::State, nullptr, \
     "Start time in local HH:mm format (24-hour, zero-padded)", nullptr, 0}, \
    {"irrigation_plan_mode" sfx, ExposeType::Enum, Access::State, nullptr, "Irrigation mode", N(modes)}, \
    PLAN_NUM("total_duration", sfx, "min", 0, 719, "Total irrigation duration"), \
    PLAN_NUM("duration", sfx, "min", 1, 60, "Irrigation duration"), \
    PLAN_NUM("interval_duration", sfx, "min", 1, 60, "Interval duration")
#define PLAN_FLOW(sfx) \
    {"irrigation_plan_amount_unit" sfx, ExposeType::Enum, Access::State, nullptr, "Irrigation amount unit", \
     N(kAmountUnits)}, \
    PLAN_NUM("amount", sfx, nullptr, 1, 10000, "Irrigation amount"), \
    PLAN_NUM("fail_safe", sfx, "min", 0, 719, "Fail-safe timeout")
#define PLAN_TAIL(sfx, desc) \
    {"irrigation_plan_create_datetime" sfx, ExposeType::String, Access::State, nullptr, \
     "Create datetime in ISO format with timezone (e.g. YYYY-MM-DDTHH:mm:ss+08:00)", nullptr, 0}, \
    {"irrigation_plan_settings" sfx, ExposeType::String, Access::Set, nullptr, desc, nullptr, 0}, \
    {"irrigation_plan_remove" sfx, ExposeType::Numeric, Access::Set, nullptr, \
     "The index of the irrigation plan to remove", nullptr, 0, ExposeCategory::State, 0, 5, 0}
#define PLAN_DESC_FLOW \
     "Set irrigation plan: one object {plan_index 0-5, enable_state, loop_type_mode (odd_days / even_days / " \
     "day_interval / weekdays), loop_type_interval_days 1-30, loop_type_week_days {sunday..saturday}, enable_date " \
     "YYYY-MM-DD, start_time HH:mm, irrigation_mode (duration / capacity / duration_with_interval), " \
     "irrigation_total_duration 0-719, irrigation_duration 1-60, interval_duration 1-60, irrigation_amount_unit, " \
     "irrigation_amount 1-10000, fail_safe 0-719, create_datetime ISO 8601 with offset}"
#define PLAN_DESC_NOFLOW \
     "Set irrigation plan: one object {plan_index 0-5, enable_state, loop_type_mode (odd_days / even_days / " \
     "day_interval / weekdays), loop_type_interval_days 1-30, loop_type_week_days {sunday..saturday}, enable_date " \
     "YYYY-MM-DD, start_time HH:mm, irrigation_mode (duration / duration_with_interval), " \
     "irrigation_total_duration 0-719, irrigation_duration 1-60, interval_duration 1-60, create_datetime ISO 8601 " \
     "with offset}"
#define PLAN(sfx) PLAN_HEAD(sfx, kIrrigationModes), PLAN_FLOW(sfx), PLAN_TAIL(sfx, PLAN_DESC_FLOW), \
    {"irrigation_plan_removed_report" sfx, ExposeType::Numeric, Access::State, nullptr, \
     "Local irrigation plan removed report", nullptr, 0, ExposeCategory::State, 0, 5, 0}
constexpr Expose kExpValve[] = {
    {"flow", ExposeType::Numeric, Access::State, "m\xC2\xB3/h", "Current water flow", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    CFG_BOOL("child_lock"),
    {"valve_abnormal_state", ExposeType::Enum, Access::State, nullptr, nullptr, N(kAbnormalValues)},
    RO("real_time_irrigation_duration_1", "min"), RO("real_time_irrigation_duration_2", "min"),
    RO("real_time_irrigation_volume", "L"), RO("hour_irrigation_duration_1", "min"),
    RO("hour_irrigation_duration_2", "min"), RO("hour_irrigation_volume", "L"),
    // W5-T2c settings.
    {"water_flow_unit", ExposeType::Enum, Access::StateSet, nullptr, "Unified water flow unit", N(kFlowUnits),
     ExposeCategory::Config},
    CFG_NUM("irrigation_duration", "min", 1, 719),
    {"irrigation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Default mode for manual irrigation",
     N(kManualModes), ExposeCategory::Config},
    CFG_NUM("irrigation_amount", nullptr, 0, 10000), CFG_NUM("fail_safe", "min", 0, 719),
    MONTH("january"), MONTH("february"), MONTH("march"), MONTH("april"), MONTH("may"), MONTH("june"), MONTH("july"),
    MONTH("august"), MONTH("september"), MONTH("october"), MONTH("november"), MONTH("december"),
    {"enable_alarm_water_shortage", ExposeType::Binary, Access::StateSet, nullptr, "Water shortage alarm", nullptr, 0},
    {"enable_alarm_water_leak", ExposeType::Binary, Access::StateSet, nullptr, "Water leak alarm", nullptr, 0},
    {"enable_water_shortage_auto_close", ExposeType::Binary, Access::StateSet, nullptr,
     "Auto close valve on water shortage", nullptr, 0},
    {"alarm_water_shortage_duration", ExposeType::Numeric, Access::StateSet, "min",
     "Water shortage trigger alarm duration", nullptr, 0, ExposeCategory::State, 1, 10, 0},
    {"alarm_water_leak_duration", ExposeType::Numeric, Access::StateSet, "min", "Water leak trigger alarm duration",
     nullptr, 0, ExposeCategory::State, 1, 3, 0},
    SCHED_STATUS("_1"), SCHED_STATUS("_2"),
    {"rain_delay", ExposeType::String, Access::Set, nullptr,
     "Schedule delay end time in ISO format with timezone (e.g. YYYY-MM-DDTHH:mm:ss+08:00), or \"0\" to disable",
     nullptr, 0},
    {"rain_delay_end_datetime", ExposeType::String, Access::State, nullptr, "User triggered delay end time.", nullptr,
     0},
    PLAN("_1"), PLAN("_2"),
};
// W6-T6b one-outlet valves (z2m sonoff.ts SWV-ZFE / SWV-ZNE): the same keys without the outlet suffix; ZNE has no
// flow meter (no amounts, units, fail-safe, alarms or abnormal state; irrigation mode duration /
// duration_with_interval). Both answer the genTime read as SWV-ZF2.
constexpr const char* kIrrigationModesNoFlow[] = { "duration", "duration_with_interval" };
constexpr const char* kManualUnits[] = { "us_gallon", "liter" };
constexpr const char* kAbnormalSingleValues[] = {
    "normal", "water_shortage", "water_leakage", "water_shortage,water_leakage", "fail_safe",
    "water_shortage,fail_safe", "water_leakage,fail_safe", "water_shortage,water_leakage,fail_safe" };
#define ONE_COMMON \
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, \
     ExposeCategory::Diagnostic, 0, 100, 0}, \
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0}, \
    CFG_BOOL("child_lock")
#define ONE_RAIN \
    {"rain_delay", ExposeType::String, Access::Set, nullptr, \
     "Schedule delay end time in ISO format with timezone (e.g. YYYY-MM-DDTHH:mm:ss+08:00), or \"0\" to disable", \
     nullptr, 0}, \
    {"rain_delay_end_datetime", ExposeType::String, Access::State, nullptr, "User triggered delay end time.", nullptr, 0}
#define ONE_MONTHS MONTH("january"), MONTH("february"), MONTH("march"), MONTH("april"), MONTH("may"), MONTH("june"), \
    MONTH("july"), MONTH("august"), MONTH("september"), MONTH("october"), MONTH("november"), MONTH("december")
constexpr Expose kExpZfe[] = {
    ONE_COMMON,
    {"valve_abnormal_state", ExposeType::Enum, Access::State, nullptr, "Valve abnormal state", N(kAbnormalSingleValues)},
    // water_flow_unit: firmware 1.0.9+ (unified units); irrigation_amount_unit: older firmware (z2m shows one of
    // them by firmware, which the library does not know — both exposed, the valve's reports fill the one it has).
    {"water_flow_unit", ExposeType::Enum, Access::StateSet, nullptr, "Unified water flow unit", N(kFlowUnits),
     ExposeCategory::Config},
    CFG_NUM("irrigation_duration", "min", 1, 719),
    {"irrigation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Default mode for manual irrigation",
     N(kManualModes), ExposeCategory::Config},
    CFG_NUM("irrigation_amount", nullptr, 0, 10000), CFG_NUM("fail_safe", "min", 0, 719),
    {"irrigation_amount_unit", ExposeType::Enum, Access::StateSet, nullptr, "Irrigation amount unit",
     N(kManualUnits), ExposeCategory::Config},
    PLAN_HEAD("", kIrrigationModes), PLAN_FLOW(""), PLAN_TAIL("", PLAN_DESC_FLOW),
    SCHED_STATUS(""), ONE_RAIN, ONE_MONTHS,
    {"enable_alarm_water_shortage", ExposeType::Binary, Access::StateSet, nullptr, "Water shortage alarm", nullptr, 0},
    {"enable_alarm_water_leak", ExposeType::Binary, Access::StateSet, nullptr, "Water leak alarm", nullptr, 0},
    {"enable_water_shortage_auto_close", ExposeType::Binary, Access::StateSet, nullptr,
     "Auto close valve on water shortage", nullptr, 0},
    {"alarm_water_shortage_duration", ExposeType::Numeric, Access::StateSet, "min",
     "Water shortage trigger alarm duration", nullptr, 0, ExposeCategory::State, 1, 10, 0},
    {"alarm_water_leak_duration", ExposeType::Numeric, Access::StateSet, "min", "Water leak trigger alarm duration",
     nullptr, 0, ExposeCategory::State, 1, 3, 0},
    RO("real_time_irrigation_duration", "min"), RO("real_time_irrigation_volume", "L"),
    RO("hour_irrigation_duration", "min"), RO("hour_irrigation_volume", "L"),
};
constexpr Expose kExpZne[] = {
    ONE_COMMON,
    CFG_NUM("irrigation_duration", "min", 1, 719),
    PLAN_HEAD("", kIrrigationModesNoFlow), PLAN_TAIL("", PLAN_DESC_NOFLOW),
    SCHED_HEAD("", kIrrigationModesNoFlow), ONE_RAIN, ONE_MONTHS,
    RO("real_time_irrigation_duration", "min"), RO("hour_irrigation_duration", "min"),
};
#undef ONE_COMMON
#undef ONE_RAIN
#undef ONE_MONTHS
#undef PLAN
#undef PLAN_HEAD
#undef PLAN_FLOW
#undef PLAN_TAIL
#undef PLAN_DESC_FLOW
#undef PLAN_DESC_NOFLOW
#undef PLAN_DAY
#undef PLAN_NUM
#undef SCHED_STATUS
#undef SCHED_HEAD
#undef MONTH
constexpr EndpointLabel kEpValve[] = { {"1", 1}, {"2", 2} };
#define PLAN_SKIP(e) kPlanKeys[e][0], kPlanKeys[e][1], kPlanKeys[e][2], kPlanKeys[e][3], kPlanKeys[e][4], \
    kPlanKeys[e][5], kPlanKeys[e][6], kPlanKeys[e][7], kPlanKeys[e][8], kPlanKeys[e][9], kPlanKeys[e][10], \
    kPlanKeys[e][11], kPlanKeys[e][12], kPlanKeys[e][13], kPlanKeys[e][14], kPlanKeys[e][15], kPlanKeys[e][16], \
    kPlanKeys[e][17], kPlanKeys[e][18], kPlanKeys[e][19], kPlanKeys[e][20], kPlanKeys[e][21]
constexpr const char* kSkipValve[] = {
    "flow", "battery", "voltage", "battery_low", "child_lock", "valve_abnormal_state", "real_time_irrigation_volume",
    "hour_irrigation_volume", "water_flow_unit", "irrigation_duration", "irrigation_mode", "irrigation_amount",
    "fail_safe", "january", "february", "march", "april", "may", "june", "july", "august", "september", "october",
    "november", "december", "enable_alarm_water_shortage", "enable_alarm_water_leak", "enable_water_shortage_auto_close",
    "alarm_water_shortage_duration", "alarm_water_leak_duration", "rain_delay_end_datetime", "irrigation_amount_unit",
    PLAN_SKIP(0),
    PLAN_SKIP(1) };
#undef PLAN_SKIP
constexpr BindingSpec kBindValve[] = { {1, 0x0006}, {2, 0x0006}, {0, 0x0020}, {0, 0x0404}, {0, 0x0001} };
constexpr ReportingSpec kRepValve[] = {
    {0, 0x0404, 0x0000, 0x21, 10, 3600, 1, 0}, {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0} };
constexpr std::uint8_t kReadOnOff[] = { 0x00, 0x00 };
// valveAbnormalState; unitOfWaterFlow (z2m reads it on firmware >= 1.0.9 only; older firmware answers
// unsupported, which keeps the unified-unit proxy off).
// Fix round 1 (I3): also the manual defaults, seasonal adjustment and alarm arrays, so a one-field write finds the
// others kept.
constexpr std::uint8_t kReadAbnormal[] = { 0x0C, 0x50, 0x21, 0x50, 0x1D, 0x50, 0x1E, 0x50, 0x20, 0x50 };
constexpr ConfigStep kStepsValve[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0, 0, kReadOnOff, sizeof(kReadOnOff), 0, 0},
    {ConfigStepOp::Read, 2, 0x0006, 0, 0, kReadOnOff, sizeof(kReadOnOff), 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadAbnormal, sizeof(kReadAbnormal), 0, 0} };
// W6-T6b SWV-ZFE / SWV-ZNE. Converters: the SWV-ZF2 ones with the valve's SwvCfg (no outlet check, no suffix; ZNE
// without the flow-meter fields).
const FzConverter* const kFzZfeList[] = { &g::kFzOnOff, &g::kFzBattery, &kFzValve1, &kFzRtZfe, &kFzZfeAttrs,
                                          &kFzGenTime, &kFzValveSettings, &kFzValveStatusZfe, &kFzPlanReportZfe,
                                          &kFzPlanReportZfeC };
const FzConverter* const kFzZneList[] = { &g::kFzOnOff, &g::kFzBattery, &kFzRtZne, &kFzZneAttrs, &kFzGenTime,
                                          &kFzValveSettingsZne, &kFzValveStatusZne, &kFzPlanReportZne,
                                          &kFzPlanReportZneC };
const TzConverter* const kTzZfeList[] = { &g::kTzOnOff, &kTzValveLock, &kTzValveSettings[0], &kTzValveSettings[1],
    &kTzValveSettings[2], &kTzValveSettings[3], &kTzValveSettings[4], &kTzValveSettings[5], &kTzValveSettings[6],
    &kTzValveSettings[7], &kTzValveSettings[8], &kTzValveSettings[9], &kTzValveSettings[10], &kTzValveSettings[11],
    &kTzValveSettings[12], &kTzValveSettings[13], &kTzValveSettings[14], &kTzValveSettings[15], &kTzValveSettings[16],
    &kTzValveSettings[17], &kTzValveSettings[18], &kTzValveSettings[19], &kTzValveSettings[20],
    &kTzValveSettings[21], &kTzAmountUnit, &kTzRainDelay, &kTzPlanRemoveOne, &kTzPlanSettingsZfe };
const TzConverter* const kTzZneList[] = { &g::kTzOnOff, &kTzValveLock, &kTzZneDuration, &kTzValveSettings[5],
    &kTzValveSettings[6], &kTzValveSettings[7], &kTzValveSettings[8], &kTzValveSettings[9], &kTzValveSettings[10],
    &kTzValveSettings[11], &kTzValveSettings[12], &kTzValveSettings[13], &kTzValveSettings[14], &kTzValveSettings[15],
    &kTzValveSettings[16], &kTzRainDelay, &kTzPlanRemoveOne, &kTzPlanSettingsZne };
// Configure (z2m): bind genOnOff, read onOff; m.battery binds genPowerCfg, reports and reads the percentage; bind
// genPollCtrl; m.binary child_lock and the STATE_GET numerics read at configure. Also read, as SWV-ZF2 (fix round 1,
// I3), the arrays a one-field write merges with (manual defaults, seasonal adjustment, alarms) and the unified unit.
constexpr BindingSpec kBindOne[] = { {1, 0x0006}, {1, 0x0001}, {1, 0x0020} };
constexpr ReportingSpec kRepOne[] = { {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0} };
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
constexpr std::uint8_t kReadZfe[] = { 0x00, 0x00, 0x06, 0x50, 0x07, 0x50, 0x1C, 0x50, 0x1B, 0x50, 0x21, 0x50, 0x1D, 0x50,
                                      0x1E, 0x50, 0x20, 0x50 };
constexpr std::uint8_t kReadZne[] = { 0x00, 0x00, 0x06, 0x50, 0x1C, 0x50, 0x1E, 0x50 };
constexpr ConfigStep kStepsZfe[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0, 0, kReadOnOff, sizeof(kReadOnOff), 0, 0},
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kReadBattery, sizeof(kReadBattery), 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadZfe, sizeof(kReadZfe), 0, 0} };
constexpr ConfigStep kStepsZne[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0, 0, kReadOnOff, sizeof(kReadOnOff), 0, 0},
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kReadBattery, sizeof(kReadBattery), 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadZne, sizeof(kReadZne), 0, 0} };
#undef LK
#undef CFG_BOOL
#undef CFG_NUM
#undef DIAG_BOOL
#undef RO
#undef N

constexpr const char* kMBasic[] = { "BASIC-ZB1GSP" };
constexpr const char* kMS61[] = { "S61SZBTPB" };
constexpr const char* kMMiniGsp[] = { "MINI-ZB1GSP" };
constexpr const char* kMMiniGp[] = { "MINI-ZB1GP" };
constexpr const char* kMSiren[] = { "SNZB-09P" };
constexpr const char* kMPresence[] = { "SNZB-06P24" };
constexpr const char* kMPanel[] = { "TP-WGZBA" };
constexpr ConfigCallbackFn kCbPanel[] = { sonoff_schedule_ask, sonoff_schedule_ask_fallback };
constexpr const char* kMValve[] = { "SWV-ZF2" };
constexpr const char* kMZfe[] = { "SWV-ZFE", "SWV-ZFU" };
constexpr const char* kMZne[] = { "SWV-ZNE", "SWV-ZNU" };
// One outlet: ewelink.cpp sizes detach_relay_outletN by the endpoint map; every key stays bare.
constexpr EndpointLabel kEpMini[] = { {"l1", 1} };
constexpr const char* kSkipMini[] = {
    "state", "power_on_behavior", "network_indicator", "turbo_mode", "delayed_power_on_state", "delayed_power_on_time",
    "external_trigger_mode", "detach_relay_outlet1", "power", "current", "voltage", "frequency", "today_runtime",
    "lifetime", "energy_today", "energy_month", "total_energy", "output_energy_today", "output_energy_month",
    "total_output_energy", "device_overheated", "metering_communication_error", "overload_protection", "action",
    "inching_control", "inching_time", "inching_mode", "max_current_protect", "max_power_protect",
    "max_voltage_protect_enabled", "max_voltage_protect", "min_voltage_protect_enabled", "min_voltage_protect",
    "external_switch_only_recovery", "auto_recovery" };
}  // namespace

#define CNT(a) sizeof(a) / sizeof(a[0])
#define SON_DEF(var, models, mdl, exp, fz, tz)                                                              \
    extern const PreparedDefinition var{                                                                    \
        .zigbee_models = models, .zigbee_models_count = CNT(models), .manufacturer_name_prefix = nullptr,   \
        .manufacturer_names = nullptr, .manufacturer_names_count = 0, .model = mdl, .vendor = "SONOFF",     \
        .meta = nullptr, .exposes = exp, .exposes_count = CNT(exp), .white_labels = nullptr,                \
        .white_labels_count = 0, .from_zigbee = fz, .from_zigbee_count = CNT(fz), .to_zigbee = tz,          \
        .to_zigbee_count = CNT(tz), .configure = nullptr, .on_event = nullptr,
SON_DEF(kDef_BASIC_ZB1GSP, kMBasic, "BASIC-ZB1GSP", kExpBasic, kFzBasic, kTzProtected)
    .bindings = kBindMeterPlug, .bindings_count = CNT(kBindMeterPlug), .reports = kRepBasic,
    .reports_count = CNT(kRepBasic), .config_steps = kStepsMeter, .config_steps_count = CNT(kStepsMeter), };
SON_DEF(kDef_S61SZBTPB, kMS61, "S61SZBTPB", kExpS61, kFzS61, kTzProtected)
    .bindings = kBindMeterPlug, .bindings_count = CNT(kBindMeterPlug), .reports = kRepS61,
    .reports_count = CNT(kRepS61), .config_steps = kStepsMeter, .config_steps_count = CNT(kStepsMeter), };
SON_DEF(kDef_MINI_ZB1GSP, kMMiniGsp, "MINI-ZB1GSP", kExpMiniGsp, kFzMiniGsp, kTzMiniGsp)
    .bindings = kBindMini, .bindings_count = CNT(kBindMini), .config_steps = kStepsMini,
    .config_steps_count = CNT(kStepsMini), .endpoint_map = kEpMini, .endpoint_map_count = CNT(kEpMini),
    .endpoint_skip_keys = kSkipMini, .endpoint_skip_keys_count = CNT(kSkipMini), };
SON_DEF(kDef_MINI_ZB1GP, kMMiniGp, "MINI-ZB1GP", kExpMiniGp, kFzMiniGp, kTzMiniGp)
    .bindings = kBindMini, .bindings_count = CNT(kBindMini), .config_steps = kStepsMini,
    .config_steps_count = CNT(kStepsMini), };
SON_DEF(kDef_SNZB_09P, kMSiren, "SNZB-09P", kExpSiren, kFzSirenList, kTzSirenList)
    .bindings = kBindSiren, .bindings_count = CNT(kBindSiren), .reports = kRepSiren, .reports_count = CNT(kRepSiren),
    .config_steps = kStepsSiren, .config_steps_count = CNT(kStepsSiren), };
SON_DEF(kDef_SNZB_06P24, kMPresence, "SNZB-06P24", kExpPresence, kFzPresenceList, kTzPresenceList)
    .bindings = kBindPresence, .bindings_count = CNT(kBindPresence), .config_steps = kStepsPresence,
    .config_steps_count = CNT(kStepsPresence), };
SON_DEF(kDef_TP_WGZBA, kMPanel, "TP-WGZBA", kExpPanel, kFzPanelList, kTzPanelList)
    .bindings = kBindPanel, .bindings_count = CNT(kBindPanel), .config_steps = kStepsPanel,
    .config_steps_count = CNT(kStepsPanel), .config_callbacks = kCbPanel, .config_callbacks_count = CNT(kCbPanel), };
SON_DEF(kDef_SWV_ZF2, kMValve, "SWV-ZF2", kExpValve, kFzValveList, kTzValveList)
    .bindings = kBindValve, .bindings_count = CNT(kBindValve), .reports = kRepValve, .reports_count = CNT(kRepValve),
    .config_steps = kStepsValve, .config_steps_count = CNT(kStepsValve), .endpoint_map = kEpValve,
    .endpoint_map_count = CNT(kEpValve), .endpoint_skip_keys = kSkipValve,
    .endpoint_skip_keys_count = CNT(kSkipValve), };
SON_DEF(kDef_SWV_ZFE, kMZfe, "SWV-ZFE", kExpZfe, kFzZfeList, kTzZfeList)
    .bindings = kBindOne, .bindings_count = CNT(kBindOne), .reports = kRepOne, .reports_count = CNT(kRepOne),
    .config_steps = kStepsZfe, .config_steps_count = CNT(kStepsZfe), };
SON_DEF(kDef_SWV_ZNE, kMZne, "SWV-ZNE", kExpZne, kFzZneList, kTzZneList)
    .bindings = kBindOne, .bindings_count = CNT(kBindOne), .reports = kRepOne, .reports_count = CNT(kRepOne),
    .config_steps = kStepsZne, .config_steps_count = CNT(kStepsZne), };
#undef SON_DEF
#undef CNT

}  // namespace zhc::devices::sonoff
