// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Gluon ST001 FCU thermostat with minimum temperature limit (TS0601 _TZE200_d2nady2a / _TZE204_d2nady2a).
// z2m: tuyaBase({dp: true, forceTimeUpdates: true, timeStart: "1970"}) — the time answer counts from 1970
//   (tuya_time_start 1), forced updates come from the library's list.
//   DP1 power: on -> system_mode = the last mode DP2 reported (cool when none yet), off -> "off".
//   DP2 mode: cool 0 / heat 1 / fan_only 2 -> system_mode (remembered for DP1).
//   A system_mode write sends DP1 off for "off", else DP1 on then DP2 cool 0 / heat 1 / fan_only 2 — one
//   setData frame carrying both datapoints, in z2m's order (z2m sends them as two frames).
//   DP16 current_heating_setpoint, DP19 max_temperature, DP26 min_temperature, DP102 deadzone_temperature
//   (raw °C), DP24 local_temperature (/ 10), DP27 local_temperature_calibration (12-bit wrap: -9 is 4087, z2m localTemperatureCalibration), DP40 child_lock
//   (LOCK / UNLOCK), DP49 fan_mode (low 0 / medium 1 / high 2 / auto 3), DP103 preset (manual true / auto
//   false), DP101 schedule: 36 bytes = weekdays, saturday, sunday x 4 x [hour, minute, temperature x 2],
//   published as `schedule` and `schedule_text` "HH:MM/T …" (12 segments); a schedule_text write needs
//   exactly 12 "HH:MM/T" segments (T in whole or half degrees) and sends them back as DP101.
// Deferred: z2m's device options control_sequence_of_operation (system modes without heat),
//   expose_device_state (a separate `state` switch) and wake_before_power_transition (DP1 on, 120 ms, before
//   a power change) — the hub has no per-device options; their defaults apply (all four modes, no state,
//   no wake-up). The mcuVersionRequest tuyaBase sends at configure.
// z2m-source: gluon.ts #ST001
#include <cstdio>
#include <cstring>

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/calibration_4096.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::gluon {
namespace {
namespace t = ::zhc::tuya;

constexpr const char* kModes[] = { "cool", "heat", "fan_only" };

// The last mode DP2 reported, kept in the device's runtime slot (scratch[0] = mode + 1).
bool expand_power(const t::TuyaDpMapEntry&, const Value& raw, RuntimeContext& ctx,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Bool) return false;
    const char* mode = "off";
    if (raw.b) {
        mode = "cool";
        if (DeviceRuntimeState* st = ctx.device_state())
            if (st->scratch[0] >= 1 && st->scratch[0] <= 3) mode = kModes[st->scratch[0] - 1];
    }
    Value v{}; v.type = ValueType::StringRef; v.str = mode;
    out.put("system_mode", v);
    return true;
}
bool expand_mode(const t::TuyaDpMapEntry&, const Value& raw, RuntimeContext& ctx,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Uint || raw.u > 2) return false;
    if (DeviceRuntimeState* st = ctx.device_state()) st->scratch[0] = static_cast<std::uint8_t>(raw.u + 1);
    Value v{}; v.type = ValueType::StringRef; v.str = kModes[raw.u];
    out.put("system_mode", v);
    return true;
}
// "HH:MM/T" per segment, T = byte / 2 as a JS number prints (20, 20.5).
bool expand_schedule(const t::TuyaDpMapEntry&, const Value& raw, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 36) return false;
    char buf[12 * 12];
    std::size_t off = 0;
    for (std::size_t i = 0; i < 36; i += 3) {
        const unsigned t2 = raw.bytes[i + 2];
        const int n = std::snprintf(buf + off, sizeof(buf) - off, (t2 & 1) ? "%s%02u:%02u/%u.5" : "%s%02u:%02u/%u",
                                    off ? " " : "", raw.bytes[i], raw.bytes[i + 1], t2 / 2);
        if (n <= 0 || off + static_cast<std::size_t>(n) >= sizeof(buf)) return false;
        off += static_cast<std::size_t>(n);
    }
    const char* s = ctx.alloc_str(buf, off);
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    out.put("schedule", v);
    out.put("schedule_text", v);
    return true;
}

static constexpr const auto& kFanModes = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb;
static constexpr const auto& kPresets = ::zhc::shared_tables::kTbl_TuyaEnumEntry_47ccb84f546d;
struct cfg {
    static constexpr t::TuyaDpMapEntry e[] = {
        { 1, "system_mode", TuyaDpType::Bool, 1, nullptr, 0, 0, 0.0f, &expand_power, nullptr },
        { 2, "system_mode", TuyaDpType::Enum, 1, nullptr, 0, 0, 0.0f, &expand_mode, nullptr },
        t::dp::numeric(16, "current_heating_setpoint"),
        t::dp::numeric(19, "max_temperature"),
        t::dp::numeric(24, "local_temperature", 10),
        t::dp::numeric(26, "min_temperature"),
        t::dp::calibration_4096(27),   // z2m localTemperatureCalibration: a 12-bit wrap (-9 -> 4087), no divisor (F3b)
        t::dp::binary(40, "child_lock"),
        t::dp::enum_lookup(49, "fan_mode", kFanModes, sizeof(kFanModes) / sizeof(kFanModes[0])),
        { 101, "schedule_text", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_schedule, nullptr },
        t::dp::numeric(102, "deadzone_temperature"),
        { 103, "preset", TuyaDpType::Bool, 1, kPresets, sizeof(kPresets) / sizeof(kPresets[0]), t::kTuyaDpFlagBoolEnum },
    };
    static constexpr t::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = t::factory::TuyaRw<cfg>;

// setData header: fc, tsn (patched by the hub), cmd 0x00, sequence 1.
std::size_t put_header(std::span<std::uint8_t> out) {
    out[0] = 0x01; out[1] = 0x00; out[2] = 0x00; out[3] = 0x00; out[4] = 0x01;
    return 5;
}
std::size_t put_dp(std::span<std::uint8_t> out, std::size_t o, std::uint8_t dp, TuyaDpType type,
                   const std::uint8_t* v, std::size_t n) {
    out[o] = dp; out[o + 1] = static_cast<std::uint8_t>(type); out[o + 2] = 0; out[o + 3] = static_cast<std::uint8_t>(n);
    std::memcpy(out.data() + o + 4, v, n);
    return o + 4 + n;
}
bool tz_system_mode(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    // z2m-source: v26.139.0 gluon.ts:100-126 (W6-H3 fix 3, F2-1): v === "off" sends DP1 false; any other value — Bool,
    // number, "OFF", any word — sends DP1 true, then DP2 for an exact "cool" / "heat" / "fan_only".
    out_size = 0;
    if (out.size() < 15) return false;
    const bool str = input.type == ValueType::StringRef && input.str;
    int mode = -1;
    for (int i = 0; str && i < 3; ++i) if (std::strcmp(input.str, kModes[i]) == 0) mode = i;
    const bool off = str && std::strcmp(input.str, "off") == 0;
    // Two dataRequests, as z2m: DP1 in frame 0, the mode's DP2 in the frame after it (W6-H3 fix 6, F5-3).
    if (ctx.tz_frame == 0) {
        const std::uint8_t power = off ? 0 : 1;
        out_size = put_dp(out, put_header(out), 1, TuyaDpType::Bool, &power, 1);
        if (mode >= 0) ctx.tz_frames_after = 1;
        return true;
    }
    if (ctx.tz_frame > 1 || mode < 0) return false;
    const std::uint8_t m = static_cast<std::uint8_t>(mode);
    out_size = put_dp(out, put_header(out), 2, TuyaDpType::Enum, &m, 1);
    return true;
}
// 12 space-separated "HH:MM/T" segments, T whole or .5 (.0 accepted) degrees, 0..39.5.
bool tz_schedule_text(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                      RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (input.type != ValueType::StringRef || !input.str || out.size() < 9 + 36) return false;
    std::uint8_t sched[36];
    const char* p = input.str;
    for (int seg = 0; seg < 12; ++seg) {
        while (*p == ' ') ++p;
        unsigned h = 0, m = 0, tw = 0, tf = 0;
        int used = 0;
        if (std::sscanf(p, "%2u:%2u/%u%n", &h, &m, &tw, &used) != 3 || used < 7 || p[2] != ':') return false;
        p += used;
        if (*p == '.') {
            if (p[1] != '0' && p[1] != '5') return false;
            tf = p[1] == '5' ? 1 : 0;
            p += 2;
        }
        if (h > 23 || m > 59 || tw > 39 || (*p != ' ' && *p != '\0')) return false;
        sched[seg * 3] = static_cast<std::uint8_t>(h);
        sched[seg * 3 + 1] = static_cast<std::uint8_t>(m);
        sched[seg * 3 + 2] = static_cast<std::uint8_t>(tw * 2 + tf);
    }
    while (*p == ' ') ++p;
    if (*p) return false;
    out_size = put_dp(out, put_header(out), 101, TuyaDpType::Raw, sched, sizeof(sched));
    return true;
}
constexpr TzConverter kTzSystemMode{
    .key = "system_mode", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = tz_system_mode, .user_config = nullptr };
// z2m-source: v26.139.0 gluon.ts DP103 preset: sendDataPointBool(103, v === "manual") — any other value (true, a
// number, "MANUAL") sends false (W6-H3 fix 4).
bool tz_preset(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
               std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (out.size() < 10) return false;
    const std::uint8_t manual = input.type == ValueType::StringRef && input.str && std::strcmp(input.str, "manual") == 0;
    out_size = put_dp(out, put_header(out), 103, TuyaDpType::Bool, &manual, 1);
    return true;
}
constexpr TzConverter kTzPreset{
    .key = "preset", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = tz_preset, .user_config = nullptr };
constexpr TzConverter kTzScheduleText{
    .key = "schedule_text", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = tz_schedule_text, .user_config = nullptr };
// The special writers first; every other key goes through the datapoint map.
const TzConverter* const kTz[] = { &kTzSystemMode, &kTzPreset, &kTzScheduleText, &t::Calibration4096<27>::tz, FX::tz_list[0] };

constexpr const char* kModeValues[] = { "off", "cool", "heat", "fan_only" };
constexpr const char* kFanModeValues[] = { "low", "medium", "high", "auto" };
constexpr const char* kPresetValues[] = { "auto", "manual" };
constexpr Expose kExp[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C", "Current temperature measured on the device",
     nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kModeValues,
     sizeof(kModeValues) / sizeof(kModeValues[0])},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the fan", kFanModeValues,
     sizeof(kFanModeValues) / sizeof(kFanModeValues[0])},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", "Temperature setpoint", nullptr,
     0, ExposeCategory::State, 5, 35, 1},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)",
     kPresetValues, sizeof(kPresetValues) / sizeof(kPresetValues[0])},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C",
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -9, 9, 1},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     nullptr, 0},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", "Lowest setpoint that can be selected",
     nullptr, 0, ExposeCategory::State, 5, 20, 0},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", "Maximum temperature", nullptr, 0,
     ExposeCategory::State, 30, 45, 0},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", "Hysteresis", nullptr, 0,
     ExposeCategory::State, 1, 5, 0},
    {"schedule_text", ExposeType::String, Access::StateSet, nullptr,
     "Weekly schedule in the format \"HH:MM/TT HH:MM/TT ...\" (12 segments)", nullptr, 0},
};
constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus[] = { "_TZE200_d2nady2a", "_TZE204_d2nady2a" };
}  // namespace

extern const PreparedDefinition kDef_ST001{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ST001", .vendor="Gluon",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .tuya_time_start=1,   // timeStart "1970"
};

}  // namespace zhc::devices::gluon
