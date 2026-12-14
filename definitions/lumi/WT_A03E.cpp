// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Aqara WT-A03E — Radiator thermostat W600.
// z2m-source: lumi.ts #WT-A03E (lumi.airrtc.aeu005)
//
// Ported (no lumi_basic in z2m):
//   * w600Thermostat's stateless part: fz.thermostat on endpoint 1 (local
//     temperature, calibration -5..5, occupied heating setpoint 5-30, hold duration),
//     tempSetpointHold as override_active, endpoint 2's localTemp as
//     local_temperature_internal; preset 0x0311 {home 1, away 2, sleep 3, vacation 5,
//     wind_down 6, none 255}; running_state from the valve position (> 0 heat, 0 idle).
//   * w600Heartbeat (0x00F7): battery tag 0x18, voltage tag 0x17, tag 0x9C's status
//     byte 4 (0x0D / 0x0E window open, 0x10 valve alarm, 0x00 neither).
//   * calibrate 0x0270, calibrated 0x027B {not_ready, ready, error, in_progress},
//     temperature_control_abnormal_notification 0x0274, display_flip 0x0330,
//     window_detection 0x0273, child_lock 0x0277, anti_freeze_temperature 0x0279
//     (u32, 0.01 °C), w600ValvePosition 0x0360 (float %).
//   * configure: bind hvacThermostat, report localTemp / occupiedHeatingSetpoint
//     {MIN, 1 h, 0.1 °C}; read 0x0271 / 0x027D / 0x0311, 0x0280 / 0x027E, 0x0317 and
//     the hold.
// The setpoint and preset writes are z2m's first write only: z2m also switches
// heating on first when it is off, and sets the hold (tempSetpointHold = 1) while the
// schedule runs — it decides from the device state and its own timers.
//   * system_mode (deriveW600SystemMode: 0x0271 heating off → off, heating + 0x027D
//     schedule → auto, heating without → heat; the half a report lacks from the hub's
//     kept system_mode / schedule, as z2m from meta.state) and w600Schedule's
//     `schedule` ON / OFF; heating off also publishes schedule OFF, override_active
//     false, running_state idle. The write is z2m's three frames (access round 2026-12-14):
//     0x0271 heating (off 0 / heat, auto 1), 0x027D schedule (auto 1, else 0), hvacThermostat
//     tempSetpointHold = 0; z2m's state it returns (system_mode, schedule, override_active,
//     running_state) comes back from the device's reports.
//   * w600ExternalTempSensor's read side (endpoint 1): sensor 0x0280 {0 internal,
//     1 external}, external_temperature_problem = 0x027E == 2. The sensor /
//     external_temperature_input writes are 0xFFF2 binding sequences: deferred.
//   * w600PresetTemperatureTable: 0x0317 [count, count x (id, 0, 0, u16 LE 0.01 °C)] →
//     preset_<name>_temperature; a write sends the whole table (one frame), the four
//     presets not written from the hub's kept state (z2m: its cache or meta.state),
//     5-30 °C in 0.5 °C steps.
// Deferred: weekly_schedule_* / save_schedule / clear_schedule / schedule_upload_status
// (an OTA-image upload), customTimeResponse, identify. The sensor / external_temperature_input
// writes: z2m's createW600ExternalTempSensor arms an external-sensor binding (0xFFF2 frames
// with the device's IEEE address, request / answer cycles, timers), the hub has no device
// address in the write context: `sensor` stays read-only (PROGRESS.md of the access round).
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <string_view>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/lumi/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lumi {
namespace {

using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
using ::zhc::lumi::lumi_setting_tz;
using ::zhc::generic::ZclWriteLookup;

constexpr ZclWriteLookup kPresetLut[] = {{"home", 1}, {"away", 2}, {"sleep", 3}, {"vacation", 5}, {"wind_down", 6}};
constexpr ZclWriteLookup kPresetNoneLut[] = {{"none", 255}};
constexpr ZclWriteLookup kCalibratedLut[] = {{"not_ready", 0}, {"ready", 1}, {"error", 2}, {"in_progress", 3}};

constexpr LumiSetting kPreset{0x0311, 0x20, LumiSettingKind::Enum, 1, 0, kPresetLut, std::size(kPresetLut)};
constexpr LumiSetting kPresetNone{0x0311, 0x20, LumiSettingKind::Enum, 1, 0, kPresetNoneLut, std::size(kPresetNoneLut)};
constexpr LumiSetting kCalibrate{0x0270, 0x20, LumiSettingKind::Command};
constexpr LumiSetting kCalibrated{0x027B, 0x20, LumiSettingKind::Enum, 1, 0, kCalibratedLut, std::size(kCalibratedLut)};
constexpr LumiSetting kAbnormal{0x0274, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kDisplayFlip{0x0330, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kWindowDetection{0x0273, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kChildLock{0x0277, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kAntiFreeze{0x0279, 0x23, LumiSettingKind::Numeric, 1, 0, nullptr, 0, 100};

constexpr TzConverter kTzPreset = lumi_setting_tz("preset", &kPreset);
constexpr TzConverter kTzCalibrate = lumi_setting_tz("calibrate", &kCalibrate);
constexpr TzConverter kTzAbnormal = lumi_setting_tz("temperature_control_abnormal_notification", &kAbnormal);
constexpr TzConverter kTzDisplayFlip = lumi_setting_tz("display_flip", &kDisplayFlip);
constexpr TzConverter kTzWindowDetection = lumi_setting_tz("window_detection", &kWindowDetection);
constexpr TzConverter kTzChildLock = lumi_setting_tz("child_lock", &kChildLock);
constexpr TzConverter kTzAntiFreeze = lumi_setting_tz("anti_freeze_temperature", &kAntiFreeze);

constexpr ::zhc::lumi::LumiStateRead kStateRows[] = {{"preset", &kPresetNone}, {"calibrated", &kCalibrated}};
constexpr ::zhc::lumi::LumiStateReads kStates{kStateRows, std::size(kStateRows)};
constexpr FzConverter kFzStates = ::zhc::lumi::lumi_setting_read_converter(&kStates);

constexpr FzConverter lumi_fz(FromZigbeeFn fn) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "manuSpecificLumi",
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fn },
        .user_config       = nullptr,
    };
}

// w600Thermostat's fz.thermostat: endpoint 2 is the internal sensor; the hold is override_active.
bool fz_w600_thermostat(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                   RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> t{};
    if (!::zhc::generic::fz_thermostat_z2m(msg, self, def, ctx, t)) return false;
    bool any = false;
    for (std::uint8_t i = 0; i < t.count; ++i) {
        const char* key = t.items[i].key;
        if (msg.src_endpoint == 2) {
            if (std::strcmp(key, "local_temperature") == 0) any |= out.put("local_temperature_internal", t.items[i].value);
            continue;
        }
        if (std::strcmp(key, "temperature_setpoint_hold") == 0) key = "override_active";
        any |= out.put(key, t.items[i].value);
    }
    return any;
}
constexpr FzConverter kFzW600Thermostat{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_w600_thermostat },
    .user_config       = nullptr,
};

// w600ValvePosition (0x0360 float, precision 2) and the running state it gives.
bool fz_valve(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("864");
    if (!v || v->type != ValueType::Float || !(v->f == v->f)) return false;
    Value p{}; p.type = ValueType::Float; p.f = std::round(v->f * 100.0f) / 100.0f;
    out.put("position", p);
    if (v->f < 0) return true;
    Value r{}; r.type = ValueType::StringRef; r.str = v->f > 0 ? "heat" : "idle";
    return out.put("running_state", r);
}
constexpr FzConverter kFzValve = lumi_fz(fz_valve);

// w600Heartbeat: 0x00F7 records [tag, type, value]; 0x17 voltage, 0x18 battery, 0x9C status buffer.
bool fz_heartbeat(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* raw = msg.payload.find("247");
    if (!raw || raw->type != ValueType::BytesRef) return false;
    const auto b = raw->bytes;
    bool any = false;
    std::size_t i = 0;
    while (i + 2 <= b.size()) {
        const std::uint8_t tag = b[i], type = b[i + 1];
        i += 2;
        std::size_t len = 0;
        switch (type) {
            case 0x10: case 0x20: case 0x30: case 0x28: len = 1; break;
            case 0x21: case 0x31: case 0x29: len = 2; break;
            case 0x23: len = 4; break;
            case 0x41:
                if (i + 1 > b.size()) return any;
                len = b[i];
                ++i;
                break;
            default: return any;   // z2m stops at a type it does not know
        }
        if (i + len > b.size()) return any;
        std::uint32_t u = 0;
        for (std::size_t k = 0; k < len && type != 0x41; ++k) u |= std::uint32_t(b[i + k]) << (8 * k);
        if (tag == 0x18 && type != 0x41) {
            Value o{}; o.type = ValueType::Uint; o.u = u > 100 ? 100 : u;
            any |= out.put("battery", o);
        } else if (tag == 0x17 && type != 0x41 && u > 0) {
            Value o{}; o.type = ValueType::Uint; o.u = u;
            any |= out.put("voltage", o);
        } else if (tag == 0x9C && type == 0x41 && len >= 8) {
            const std::uint8_t s = b[i + 4];
            Value o{}; o.type = ValueType::Bool;
            if (s == 0x00 || s == 0x0D || s == 0x0E) { o.b = s != 0x00; any |= out.put("window_open", o); }
            if (s == 0x00 || s == 0x0D || s == 0x0E || s == 0x10) { o.b = s == 0x10; any |= out.put("valve_alarm", o); }
        }
        i += len;
    }
    return any;
}
constexpr FzConverter kFzHeartbeat = lumi_fz(fz_heartbeat);

// The hub's kept text of `key` (z2m meta.state), or false.
bool kept(RuntimeContext& ctx, const char* key, char* buf, std::size_t cap) {
    return ctx.state_text && ctx.state_text(ctx.device_index, key, buf, cap);
}
// parseW600HeatingEnabled / parseW600BinaryEnabled on a kept text: 1, 0, or -1 unknown.
int kept_flag(RuntimeContext& ctx, const char* key, const char* on1, const char* on2, const char* off) {
    char b[16];
    if (!kept(ctx, key, b, sizeof(b))) return -1;
    for (char& c : b) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (std::strcmp(b, on1) == 0 || std::strcmp(b, on2) == 0) return 1;
    return std::strcmp(b, off) == 0 || std::strcmp(b, "false") == 0 ? 0 : -1;
}

struct W600Preset { std::uint8_t id; const char* key; };
constexpr W600Preset kPresetTable[] = {   // W600_PRESET_ORDER
    {1, "preset_home_temperature"}, {2, "preset_away_temperature"}, {3, "preset_sleep_temperature"},
    {5, "preset_vacation_temperature"}, {6, "preset_wind_down_temperature"}};

bool put_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put(key, o);
}
bool put_bool(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value o{}; o.type = ValueType::Bool; o.b = b;
    return out.put(key, o);
}

// w600Thermostat / w600Schedule / w600ExternalTempSensor / w600PresetTemperatureTable
// on manuSpecificLumi (see the header).
bool fz_w600_lumi(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    auto u = [&msg](const char* id, std::uint64_t& n) {
        const Value* v = msg.payload.find(id);
        if (!v || v->type != ValueType::Uint) return false;
        n = v->u;
        return true;
    };
    bool any = false;
    std::uint64_t heat = 0, sched = 0, n = 0;
    const bool has_heat = u("625", heat);     // 0x0271
    const bool has_sched = u("637", sched);   // 0x027D
    if (has_heat || has_sched) {
        const int heating = has_heat ? (heat == 1 ? 1 : 0) : kept_flag(ctx, "system_mode", "heat", "auto", "off");
        const int schedule = has_sched ? (sched == 1 ? 1 : 0) : kept_flag(ctx, "schedule", "on", "true", "off");
        const char* mode = heating == 0                    ? "off"
                         : heating == 1 && schedule == 1 ? "auto"
                         : heating == 1 && schedule == 0 ? "heat" : nullptr;
        if (mode) any |= put_str(out, "system_mode", mode);
        if (has_sched) any |= put_str(out, "schedule", heating != 0 && sched == 1 ? "ON" : "OFF");
        if (heating == 0) {
            put_str(out, "schedule", "OFF");
            put_bool(out, "override_active", false);
            any |= put_str(out, "running_state", "idle");
        }
    }
    if (msg.src_endpoint == 1) {
        if (u("640", n) && n <= 1) any |= put_str(out, "sensor", n == 1 ? "external" : "internal");   // 0x0280
        if (u("638", n)) any |= put_bool(out, "external_temperature_problem", n == 2);                // 0x027E
    }
    if (const Value* t = msg.payload.find("791"); t && t->type == ValueType::BytesRef && !t->bytes.empty()) {   // 0x0317
        const auto b = t->bytes;
        for (std::size_t i = 0, off = 1; i < b[0] && off + 5 <= b.size(); ++i, off += 5) {
            for (const W600Preset& p : kPresetTable) {
                if (p.id != b[off]) continue;
                Value o{}; o.type = ValueType::Float;
                o.f = static_cast<float>(b[off + 3] | (b[off + 4] << 8)) / 100.0f;
                any |= out.put(p.key, o);
            }
        }
    }
    return any;
}
constexpr FzConverter kFzW600Lumi = lumi_fz(fz_w600_lumi);

// w600PresetTemperatureTable write: the whole table, the written preset from the input
// (parseW600HalfDegreeTemperature: 5-30 °C, 0.5 °C steps), the others kept.
bool tz_preset_temperature(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                           RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    double d = 0;
    if (in.type == ValueType::Float)     d = in.f;
    else if (in.type == ValueType::Int)  d = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint) d = static_cast<double>(in.u);
    else return false;
    if (!std::isfinite(d) || d < 5 || d > 30) return false;
    const long scaled = std::lround(d * 100);
    if (scaled % 50 != 0) return false;
    std::uint8_t table[1 + std::size(kPresetTable) * 5] = {static_cast<std::uint8_t>(std::size(kPresetTable))};
    for (std::size_t i = 0; i < std::size(kPresetTable); ++i) {
        long c = scaled;
        if (key != kPresetTable[i].key) {   // the kept value ("Read the preset temperature properties first.")
            char b[32];
            char* end = nullptr;
            if (!kept(ctx, kPresetTable[i].key, b, sizeof(b))) return false;
            const double v = std::strtod(b, &end);
            if (end == b || !std::isfinite(v) || v < 0 || v > 655) return false;
            c = std::lround(v * 100);
        }
        std::uint8_t* e = table + 1 + i * 5;
        e[0] = kPresetTable[i].id;
        e[3] = static_cast<std::uint8_t>(c);
        e[4] = static_cast<std::uint8_t>(c >> 8);
    }
    const std::uint8_t h[] = {0x14, 0x5F, 0x11, 0x00, 0x02, 0x17, 0x03, 0x41, std::uint8_t(sizeof(table))};
    if (out.size() < sizeof(h) + sizeof(table)) return false;
    std::memcpy(out.data(), h, sizeof(h));
    std::memcpy(out.data() + sizeof(h), table, sizeof(table));
    out_size = sizeof(h) + sizeof(table);
    return true;
}
constexpr TzConverter preset_temperature_tz(const char* key) {
    return TzConverter{ .key = key, .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
                        .fn = tz_preset_temperature, .user_config = nullptr };
}
constexpr TzConverter kTzPresetTemperatures[] = {
    preset_temperature_tz(kPresetTable[0].key), preset_temperature_tz(kPresetTable[1].key),
    preset_temperature_tz(kPresetTable[2].key), preset_temperature_tz(kPresetTable[3].key),
    preset_temperature_tz(kPresetTable[4].key),
};

// lumi.ts holdDurationConverter: an integer 0..65535 (a fraction throws) written by attribute ID with writeUndiv
// (0x03; herdsman skips the cluster's 1440 max that the generic tz.thermostat_temperature_setpoint_hold_duration
// enforces). The write frame is built as a plain write, then its command byte becomes writeUndiv.
constexpr ::zhc::generic::ZclWriteSpec kSpecHoldDuration{"temperature_setpoint_hold_duration", 0x0024, 0x21, 0, nullptr, 0};
bool tz_hold_duration(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                      RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (in.type == ValueType::Float && in.f != std::floor(in.f)) return false;
    if (!::zhc::generic::tz_type_range_write(key, in, self, def, ctx, out, n) || n < 3) return false;
    out[2] = 0x03;   // [fc 0x10, tsn, cmd]: writeAttributes → writeAttributesUndivided
    return true;
}
constexpr TzConverter kTzHoldDuration{.key = "temperature_setpoint_hold_duration", .cluster = "hvacThermostat",
                                      .cluster_id = 0x0201, .command_id = 0x03, .fn = tz_hold_duration,
                                      .user_config = &kSpecHoldDuration};

// z2m systemModeConverter (createW600Thermostat): parseW600EnumName {off, heat, auto} (trim, lower case); off -> 0x0271 = 0, 0x027D = 0, tempSetpointHold = 0;
// heat -> 1, 0, hold 0; auto -> 1, 1, hold 0: three frames in this order (the main frame is the first, the other two follow it).
bool tz_system_mode(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                    std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (in.type != ValueType::StringRef || !in.str) return false;
    // normalizeW600EnumKey: trim, lower case ("heat", " Heat ", "HEAT" are one word)
    const char* p = in.str;
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') ++p;
    std::size_t len = std::strlen(p);
    while (len && (p[len - 1] == ' ' || p[len - 1] == '\t' || p[len - 1] == '\n' || p[len - 1] == '\r')) --len;
    char w[8] = {};
    if (len == 0 || len >= sizeof(w)) return false;
    for (std::size_t k = 0; k < len; ++k) w[k] = static_cast<char>(std::tolower(static_cast<unsigned char>(p[k])));
    int mode;
    if (std::strcmp(w, "off") == 0) mode = 0;
    else if (std::strcmp(w, "heat") == 0) mode = 1;
    else if (std::strcmp(w, "auto") == 0) mode = 2;
    else return false;
    if (ctx.tz_frame == 0) ctx.tz_frames_after = 2;
    if (ctx.tz_frame == 2) {   // tempSetpointHold = 0 (enum8) on hvacThermostat, a plain write
        static constexpr std::uint8_t kHold[] = {0x10, 0x00, 0x02, 0x23, 0x00, 0x30, 0x00};
        if (out.size() < sizeof(kHold)) return false;
        std::memcpy(out.data(), kHold, sizeof(kHold));
        ctx.tz_cluster_override = 0x0201;
        n = sizeof(kHold);
        return true;
    }
    const std::uint16_t attr = ctx.tz_frame == 0 ? 0x0271 : 0x027D;
    const std::uint8_t value = ctx.tz_frame == 0 ? (mode == 0 ? 0 : 1) : (mode == 2 ? 1 : 0);
    const std::uint8_t f[] = {0x14, 0x5F, 0x11, 0x00, 0x02, std::uint8_t(attr), std::uint8_t(attr >> 8), 0x20, value};
    if (out.size() < sizeof(f)) return false;
    std::memcpy(out.data(), f, sizeof(f));
    n = sizeof(f);
    return true;
}
constexpr TzConverter kTzSystemMode{.key = "system_mode", .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
                                    .fn = tz_system_mode, .user_config = nullptr};

const FzConverter* const kFz[] = {
    &kFzW600Thermostat,
    &kFzW600Lumi,
    &kFzStates,     // preset none, calibrated + the LumiSetting writers' read-back
    &kFzValve,
    &kFzHeartbeat,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibrationPm5,
    &kTzHoldDuration,
    &kTzSystemMode,
    &kTzPreset, &kTzCalibrate, &kTzAbnormal, &kTzDisplayFlip, &kTzWindowDetection, &kTzChildLock, &kTzAntiFreeze,
    &kTzPresetTemperatures[0], &kTzPresetTemperatures[1], &kTzPresetTemperatures[2], &kTzPresetTemperatures[3],
    &kTzPresetTemperatures[4],
};
constexpr const char* kModels[] = { "lumi.airrtc.aeu005" };
constexpr const char* kRunningStates[] = { "idle", "heat" };
constexpr const char* kPresets[] = { "home", "away", "sleep", "vacation", "wind_down", "none" };
constexpr const char* kCalibrateValues[] = { "start" };
constexpr const char* kCalibratedValues[] = { "not_ready", "ready", "error", "in_progress" };
constexpr const char* kSystemModes[] = { "off", "heat", "auto" };
constexpr const char* kSensors[] = { "internal", "external" };
#define ZHC_W600_PRESET_TEMPERATURE(key, desc) \
    {key, ExposeType::Numeric, Access::StateSet, "°C", desc, nullptr, 0, ExposeCategory::Config, 5, 30}

constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Battery percentage", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"valve_alarm", ExposeType::Binary, Access::State, nullptr,
     "Indicates whether temperature control abnormal notification has reported an active alert", nullptr, 0},
    {"window_open", ExposeType::Binary, Access::State, nullptr,
     "Indicates whether open window detection has reported an open window", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature used by the thermostat",
     nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C",
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -5, 5},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 30},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunningStates,
     std::size(kRunningStates)},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Selected preset scene", kPresets, std::size(kPresets)},
    {"temperature_setpoint_hold_duration", ExposeType::Numeric, Access::StateSet, "min",
     "Duration in minutes for the current manual override. 0 means until next schedule event, 65535 means "
     "indefinitely.", nullptr, 0, ExposeCategory::Config, 0, 65535},
    {"override_active", ExposeType::Binary, Access::State, nullptr, "Temporary manual override active", nullptr, 0},
    {"local_temperature_internal", ExposeType::Numeric, Access::State, "°C",
     "Temperature measured by the thermostat's internal sensor", nullptr, 0, ExposeCategory::Diagnostic},
    {"calibrate", ExposeType::Enum, Access::Set, nullptr, "Start valve calibration", kCalibrateValues,
     std::size(kCalibrateValues), ExposeCategory::Config},
    {"calibrated", ExposeType::Enum, Access::State, nullptr, "Valve calibration state", kCalibratedValues,
     std::size(kCalibratedValues)},
    {"temperature_control_abnormal_notification", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable or disable reporting of abnormal temperature control status", nullptr, 0, ExposeCategory::Config},
    {"display_flip", ExposeType::Binary, Access::StateSet, nullptr, "Flip the display orientation", nullptr, 0,
     ExposeCategory::Config},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable or disable open window detection", nullptr, 0, ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Lock or unlock the physical controls on the device",
     nullptr, 0, ExposeCategory::Config},
    {"anti_freeze_temperature", ExposeType::Numeric, Access::StateSet, "°C",
     "Minimum temperature limit for frost protection", nullptr, 0, ExposeCategory::Config, 5, 15},
    {"position", ExposeType::Numeric, Access::State, "%", "Position of the valve, 100% is fully open", nullptr, 0,
     ExposeCategory::State, 0, 100},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kSystemModes,
     std::size(kSystemModes)},
    {"sensor", ExposeType::Enum, Access::State, nullptr,
     "Choose whether the thermostat uses its internal sensor or data provided via 'External Sensor Temperature'",
     kSensors, std::size(kSensors)},
    {"external_temperature_problem", ExposeType::Binary, Access::State, nullptr,
     "Thermostat fell back to its internal sensor after 75 minutes without a fresh external temperature", nullptr, 0,
     ExposeCategory::Diagnostic},
    ZHC_W600_PRESET_TEMPERATURE("preset_home_temperature", "Home preset temperature"),
    ZHC_W600_PRESET_TEMPERATURE("preset_away_temperature", "Away preset temperature"),
    ZHC_W600_PRESET_TEMPERATURE("preset_sleep_temperature", "Sleep preset temperature"),
    ZHC_W600_PRESET_TEMPERATURE("preset_vacation_temperature", "Vacation preset temperature"),
    ZHC_W600_PRESET_TEMPERATURE("preset_wind_down_temperature", "Wind-down preset temperature"),
};
#undef ZHC_W600_PRESET_TEMPERATURE

static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_dae2f7da3bcf;
constexpr ReportingSpec kReports[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0, kReportFlagOptional},   // localTemp
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0, kReportFlagOptional},   // occupiedHeatingSetpoint
};
constexpr std::uint8_t kReadLumi[] = { 0x71, 0x02, 0x7D, 0x02, 0x11, 0x03 };
constexpr std::uint8_t kReadSensor[] = { 0x80, 0x02, 0x7E, 0x02 };   // w600ExternalTempSensor configure
constexpr std::uint8_t kReadPresetTable[] = { 0x17, 0x03 };         // w600PresetTemperatureTable configure
constexpr std::uint8_t kReadThermostat[] = { 0x23, 0x00, 0x10, 0x00, 0x24, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadLumi, sizeof(kReadLumi), 0, 0x115F },
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadSensor, sizeof(kReadSensor), 0, 0x115F },
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadPresetTable, sizeof(kReadPresetTable), 0, 0x115F },
    { ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadThermostat, sizeof(kReadThermostat), 0, 0 },
};

}  // namespace

extern const PreparedDefinition kDefWT_A03E{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="WT-A03E",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps,.config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::lumi
