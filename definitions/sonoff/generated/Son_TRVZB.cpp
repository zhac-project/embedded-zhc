// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sonoff TRVZB — Zigbee thermostatic radiator valve.
// W6-T6a: written from z2m v26.139.0 run on this model (w6t5b/run.js): fz.thermostat + fz.battery, the
// customSonoffTrvzb (0xFC11, labelled manuSpecificWoolley here) m.numeric / m.binary / m.enumLookup extends,
// sonoffExtend.weeklySchedule (weekly_schedule_<day> via set / getWeeklySchedule), m.customTimeResponse("1970_UTC")
// (the definition answers genTime reads). configure = z2m's.
// Binary exposes publish true / false (child_lock LOCK = true, open_window ON = true).
// Not as z2m: several weekly_schedule_<day> keys in one message go out one frame per day (z2m batches days with the
// same schedule into one frame — same schedules on the device).
// SONOFF + MiBoxer parity round, task 7: the fractional expose bounds and steps (value_decimals: setpoint / timer target /
// frost 4..35 step 0.5, calibration -12.7..12.7 step 0.2, external 0..99.9 step 0.1, accuracy -1..-0.2 step 0.2) and the reads
// of every other m.numeric / m.binary / m.enumLookup attribute at configure.
// z2m-source: sonoff.ts #TRVZB.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string_view>
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {

namespace g = ::zhc::generic;
#define LK(t) t, static_cast<std::uint8_t>(sizeof(t) / sizeof(t[0]))

// customSonoffTrvzb (0xFC11, no manufacturer code; the library labels the cluster manuSpecificWoolley).
constexpr g::ZclWriteLookup kScreen[] = { {"standard", 2}, {"flipped", 0} };
constexpr g::ZclWriteLookup kLock[] = { {"LOCK", 1}, {"UNLOCK", 0} };
constexpr g::ZclWriteLookup kOnOff[] = { {"ON", 1}, {"OFF", 0} };
// getSonoffTemperatureSensorSelect: 3 (external sensor back online) reads as remote_temperature too.
constexpr g::ZclWriteLookup kSensor[] = {
    {"local_temperature", 0}, {"remote_temperature", 1}, {"remote_source_offline", 2}, {"remote_temperature", 3} };
constexpr g::ZclWriteLookup kTemporaryMode[] = { {"boost", 0}, {"timer", 1} };
constexpr g::ZclWriteLookup kSmart[] = { {"true", 2}, {"false", 0} };   // valueOn [true, 2] / valueOff [false, 0]
constexpr g::ZclAttrRow kRows[] = {
    {0x0021, "screen_orientation", 1, LK(kScreen)},
    {0x0000, "child_lock", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6000, "open_window", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6002, "frost_protection_temperature", 100},
    {0x600E, "temperature_sensor_select", 1, LK(kSensor)},
    {0x600D, "external_temperature_input", 100, nullptr, 0, 0, 1},
    {0x6003, "idle_steps"},
    {0x6004, "closing_steps"},
    {0x6005, "valve_opening_limit_voltage"},
    {0x6006, "valve_closing_limit_voltage"},
    {0x6007, "valve_motor_running_voltage"},
    {0x600B, "valve_opening_degree"},
    {0x600C, "valve_closing_degree"},
    {0x6011, "temperature_accuracy", 100},
    {0x6014, "temporary_mode_select", 1, LK(kTemporaryMode)},
    {0x6015, "temporary_mode_duration", 60},
};
constexpr g::ZclAttrMap kMap{ kRows, sizeof(kRows) / sizeof(kRows[0]) };
constexpr FzConverter kFzCustom = g::zcl_attr_fz("manuSpecificWoolley", &kMap);

constexpr FzConverter fz(const char* cluster, ::zhc::FromZigbeeFn fn, MessageType type, Direction dir) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = cluster,
        .type_mask = type == MessageType::AttributeReport
                         ? type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse)
                         : type_bit(type),
        .command_id = type == MessageType::Command ? std::uint16_t{0x00} : ::zhc::WILDCARD_CMD_ID,
        .attr_id = ::zhc::WILDCARD_ATTR_ID, .endpoint = ::zhc::WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = dir, .fn = {.zcl_fn = fn}, .user_config = nullptr};
}

// smart_temperature_control (m.binary valueOn [true, 2]): raw === 2; timer_mode_target_temp
// (trvzbTimerModeTempFzConvert): temporaryModeTemp / 100, a raw 0 (no timer target set) is not published.
bool fz_trvzb_flags(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = msg.payload.find("24599"); v && v->type == ValueType::Uint) {   // 0x6017
        Value o{}; o.type = ValueType::Bool; o.b = v->u == 2;
        any |= out.put("smart_temperature_control", o);
    }
    if (const Value* v = msg.payload.find("24598"); v && v->type == ValueType::Int && v->i != 0) {   // 0x6016
        Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(v->i) / 100.0f;
        any |= out.put("timer_mode_target_temp", o);
    }
    return any;
}

constexpr const char* kDays[] = { "weekly_schedule_sunday", "weekly_schedule_monday", "weekly_schedule_tuesday",
                                  "weekly_schedule_wednesday", "weekly_schedule_thursday", "weekly_schedule_friday",
                                  "weekly_schedule_saturday" };

// sonoffExtend.weeklySchedule fromZigbee (commandGetWeeklyScheduleRsp): weekly_schedule_<first day of dayofweek> =
// 'HH:mm/<heatSetpoint / 100>' per transition, sorted as text, joined with ' '.
bool fz_trvzb_schedule(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto b = msg.raw_body;
    if (b.size() < 3) return false;
    const unsigned n = b[0], days = b[1], mode = b[2];
    int day = -1;
    for (int d = 0; d < 7 && day < 0; ++d)
        if (days & (1u << d)) day = d;
    if (day < 0 || !(mode & 0x01) || n > 10) return false;
    const std::size_t step = 4 + ((mode & 0x02) ? 2 : 0);
    if (b.size() < 3 + n * step) return false;
    char items[10][24];
    for (unsigned i = 0; i < n; ++i) {
        const std::size_t o = 3 + i * step;
        const unsigned tm = b[o] | (b[o + 1] << 8);
        const int heat = static_cast<std::int16_t>(b[o + 2] | (b[o + 3] << 8));
        char num[16];
        std::snprintf(num, sizeof num, "%.2f", heat / 100.0);   // JS number text: no trailing zeros
        char* e = num + std::strlen(num) - 1;
        while (*e == '0') *e-- = '\0';
        if (*e == '.') *e = '\0';
        std::snprintf(items[i], sizeof items[i], "%02u:%02u/%s", tm / 60, tm % 60, num);
    }
    const char* order[10];
    for (unsigned i = 0; i < n; ++i) order[i] = items[i];
    std::sort(order, order + n, [](const char* a, const char* c) { return std::strcmp(a, c) < 0; });
    char t[256];
    std::size_t len = 0;
    for (unsigned i = 0; i < n; ++i)
        len += static_cast<std::size_t>(std::snprintf(t + len, sizeof t - len, "%s%s", i ? " " : "", order[i]));
    const char* text = ctx.alloc_str(t, len);
    if (!text) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = text;
    return out.put(kDays[day], o);
}

// m.customTimeResponse("1970_UTC"): a genTime read is answered with time = Unix seconds (UTC) and localTime = Unix
// seconds + the zone's offset, with the read's TSN; before the hub clock is set the hub's generic answer goes out.
bool fz_trvzb_time(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    constexpr std::uint32_t kUnix2000 = 946684800u;
    ::zhc::TimeAttrs t{};
    if (!ctx.configure_cmd || !ctx.wall_clock || !ctx.wall_clock(t)) return false;
    const struct { std::uint8_t attr, type; std::uint32_t v; } rec[] = {
        {0x00, 0xE2, t.time + kUnix2000}, {0x07, 0x23, t.local_time + kUnix2000} };
    std::uint8_t b[16];
    std::size_t n = 0;
    for (const auto& r : rec) {
        b[n++] = r.attr; b[n++] = 0x00; b[n++] = 0x00; b[n++] = r.type;
        for (int i = 0; i < 4; ++i) b[n++] = static_cast<std::uint8_t>(r.v >> (8 * i));
    }
    return ctx.configure_cmd(ctx.device_index, msg.src_endpoint, 0x000A, 0x01, b, static_cast<std::uint8_t>(n),
                             ::zhc::kStepFlagProfileWide | ::zhc::kStepFlagServerToClient |
                                 ::zhc::kStepFlagDisableDefaultResponse | ::zhc::kStepFlagReplyTsn,
                             0, msg.transaction_sequence);
}

constexpr FzConverter kFzFlags = fz("manuSpecificWoolley", fz_trvzb_flags, MessageType::AttributeReport, Direction::ServerToClient);
constexpr FzConverter kFzSchedule = fz("hvacThermostat", fz_trvzb_schedule, MessageType::Command, Direction::ServerToClient);
constexpr FzConverter kFzTime = fz("genTime", fz_trvzb_time, MessageType::Read, Direction::ClientToServer);

// sonoffExtend.weeklySchedule convertSet: up to 6 blank-separated 'HH:mm/temperature' transitions (00-23:00-59, the
// temperature a whole or .5 number in 4..35), sorted as text, the first at 00:00; setWeeklySchedule {numoftrans,
// dayofweek = the key's day bit, mode 1 (heat), transitions [{time u16, heatSetpoint int16 = round(t * 100)}]}.
bool tz_trvzb_schedule(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                       RuntimeContext&, std::span<std::uint8_t> out, std::size_t& size) {
    int day = -1;
    for (int d = 0; d < 7; ++d)
        if (key == kDays[d]) day = d;
    if (day < 0 || in.type != ValueType::StringRef || !in.str || out.size() < 6 + 6 * 4) return false;
    std::string_view s = in.str;
    std::string_view tok[7];
    unsigned n = 0;
    for (;;) {   // split(" "): every blank separates, an empty piece fails the pattern
        const std::size_t sp = s.find(' ');
        if (n == 7) return false;
        tok[n++] = s.substr(0, sp);
        if (sp == std::string_view::npos) break;
        s = s.substr(sp + 1);
    }
    if (n > 6) return false;
    std::sort(tok, tok + n);
    std::uint8_t* f = out.data();
    f[0] = 0x01; f[1] = 0x00; f[2] = 0x01; f[3] = static_cast<std::uint8_t>(n);
    f[4] = static_cast<std::uint8_t>(1u << day); f[5] = 0x01;
    std::size_t p = 6;
    auto dig = [](char c) { return c >= '0' && c <= '9'; };
    for (unsigned i = 0; i < n; ++i) {
        const std::string_view x = tok[i];
        if (x.size() < 7 || x[2] != ':' || x[5] != '/' || !dig(x[0]) || !dig(x[1]) || !dig(x[3]) || !dig(x[4])) return false;
        const unsigned h = (x[0] - '0') * 10 + (x[1] - '0'), m = (x[3] - '0') * 10 + (x[4] - '0');
        if (h > 23 || x[3] > '5') return false;
        std::string_view t = x.substr(6);
        const bool half = t.size() > 2 && t.substr(t.size() - 2) == ".5";
        if (half) t.remove_suffix(2);
        if (t.empty()) return false;
        unsigned whole = 0;
        for (char c : t) {
            if (!dig(c) || whole > 1000) return false;
            whole = whole * 10 + static_cast<unsigned>(c - '0');
        }
        const unsigned heat = whole * 100 + (half ? 50 : 0);
        if (heat < 400 || heat > 3500 || (i == 0 && h * 60 + m != 0)) return false;
        const unsigned tm = h * 60 + m;
        f[p++] = static_cast<std::uint8_t>(tm & 0xFF); f[p++] = static_cast<std::uint8_t>(tm >> 8);
        f[p++] = static_cast<std::uint8_t>(heat & 0xFF); f[p++] = static_cast<std::uint8_t>(heat >> 8);
    }
    size = p;
    return true;
}

// smart_temperature_control: BITMAP8 true 2 / false 0.
constexpr g::ZclWriteSpec kSpecs[] = {
    {"screen_orientation", 0x0021, 0x20, 0, LK(kScreen)},
    {"child_lock", 0x0000, 0x10, 0, LK(kLock)},
    {"open_window", 0x6000, 0x10, 0, LK(kOnOff)},
    {"frost_protection_temperature", 0x6002, 0x29, 0, nullptr, 0, 0, 100, -32768, 32767},
    {"temperature_sensor_select", 0x600E, 0x20, 0, LK(kSensor)},
    {"external_temperature_input", 0x600D, 0x29, 0, nullptr, 0, 0, 100, -32768, 32767},
    {"valve_opening_degree", 0x600B, 0x20, 0, nullptr, 0},
    {"valve_closing_degree", 0x600C, 0x20, 0, nullptr, 0},
    {"temperature_accuracy", 0x6011, 0x29, 0, nullptr, 0, 0, 100, -32768, 32767},
    {"temporary_mode_select", 0x6014, 0x20, 0, LK(kTemporaryMode)},
    {"temporary_mode_duration", 0x6015, 0x23, 0, nullptr, 0, 0, 60, 0, 0x7FFFFFFF},
    {"timer_mode_target_temp", 0x6016, 0x29, 0, nullptr, 0, 0, 100, -32768, 32767},
    {"smart_temperature_control", 0x6017, 0x18, 0, LK(kSmart)},
};
#undef LK
constexpr TzConverter w(const g::ZclWriteSpec* s) { return g::type_range_write_tz("manuSpecificWoolley", 0xFC11, s); }
constexpr TzConverter kTzCustom[] = { w(&kSpecs[0]), w(&kSpecs[1]), w(&kSpecs[2]), w(&kSpecs[3]), w(&kSpecs[4]),
                                      w(&kSpecs[5]), w(&kSpecs[6]), w(&kSpecs[7]), w(&kSpecs[8]), w(&kSpecs[9]),
                                      w(&kSpecs[10]), w(&kSpecs[11]), w(&kSpecs[12]) };
static_assert(sizeof(kTzCustom) / sizeof(kTzCustom[0]) == sizeof(kSpecs) / sizeof(kSpecs[0]));
constexpr TzConverter sched(const char* key) {
    return TzConverter{.key = key, .cluster = "hvacThermostat", .cluster_id = 0x0201, .command_id = 0x01,
                       .fn = tz_trvzb_schedule, .user_config = nullptr};
}
constexpr TzConverter kTzSchedule[] = { sched(kDays[0]), sched(kDays[1]), sched(kDays[2]), sched(kDays[3]),
                                        sched(kDays[4]), sched(kDays[5]), sched(kDays[6]) };

constexpr const char* kV_system_mode[] = { "off", "auto", "heat" };
constexpr const char* kV_running_state[] = { "idle", "heat" };
constexpr const char* kV_temporary_mode_select[] = { "boost", "timer" };
constexpr const char* kV_temperature_sensor_select[] = { "local_temperature", "remote_temperature", "remote_source_offline" };
constexpr const char* kV_screen_orientation[] = { "standard", "flipped" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::generic::kFzBattery,
    &kFzCustom,
    &kFzFlags,
    &kFzSchedule,
    &kFzTime,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibrationInt8,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &kTzCustom[0],
    &kTzCustom[1],
    &kTzCustom[2],
    &kTzCustom[3],
    &kTzCustom[4],
    &kTzCustom[5],
    &kTzCustom[6],
    &kTzCustom[7],
    &kTzCustom[8],
    &kTzCustom[9],
    &kTzCustom[10],
    &kTzCustom[11],
    &kTzCustom[12],
    &kTzSchedule[0],
    &kTzSchedule[1],
    &kTzSchedule[2],
    &kTzSchedule[3],
    &kTzSchedule[4],
    &kTzSchedule[5],
    &kTzSchedule[6],
};
constexpr Expose kExp[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 40, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0, ExposeCategory::State},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -127, 127, 2, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the thermostat", kV_system_mode, sizeof(kV_system_mode) / sizeof(kV_system_mode[0]), ExposeCategory::State},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kV_running_state, sizeof(kV_running_state) / sizeof(kV_running_state[0]), ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"timer_mode_target_temp", ExposeType::Numeric, Access::StateSet, "°C", "In timer mode, the temperature can be set to 4-35 ℃.", nullptr, 0, ExposeCategory::Config, 40, 350, 5, 1},
    {"temporary_mode_duration", ExposeType::Numeric, Access::StateSet, "minutes", "Boost Mode: Sets maximum TRV temperature for up to 180 minutes.Timer Mode: Customizes temperature and duration, up to 24 hours.", nullptr, 0, ExposeCategory::Config, 0, 1440, 1},
    {"temporary_mode_select", ExposeType::Enum, Access::StateSet, nullptr, "Boost mode: Activates maximum TRV temperature for a user-defined duration, enabling rapid heating. Timer Mode: Allows customization of temperature and duration for precise heating control.After the set duration, the system will return to its previous normal mode and temperature.", kV_temporary_mode_select, sizeof(kV_temporary_mode_select) / sizeof(kV_temporary_mode_select[0]), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0, ExposeCategory::Config},
    {"open_window", ExposeType::Binary, Access::StateSet, nullptr, "Automatically turns off the radiator when local temperature drops by more than 1.5°C in 4.5 minutes.", nullptr, 0, ExposeCategory::Config},
    {"frost_protection_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Minimum temperature at which to automatically turn on the radiator, if system mode is off, to prevent pipes freezing.", nullptr, 0, ExposeCategory::Config, 40, 350, 5, 1},
    {"temperature_sensor_select", ExposeType::Enum, Access::StateSet, nullptr, "Select the temperature source used for control.local_temperature: Uses the built-in sensor.remote_temperature: Uses the external temperature sensor.remote_source_offline: The external sensor is offline, so the device automatically uses the built-in sensor.When the external sensor reconnects, the device reports 0x03 and switches back to the external temperature sensor.", kV_temperature_sensor_select, sizeof(kV_temperature_sensor_select) / sizeof(kV_temperature_sensor_select[0]), ExposeCategory::State},
    {"external_temperature_input", ExposeType::Numeric, Access::StateSet, "°C", "The value of an external temperature sensor. Note: synchronisation of this value with the external temperature sensor needs to happen outside of Zigbee2MQTT.", nullptr, 0, ExposeCategory::Config, 0, 999, 1, 1},
    {"idle_steps", ExposeType::Numeric, Access::State, nullptr, "Number of steps used for calibration (no-load steps)", nullptr, 0, ExposeCategory::Diagnostic},
    {"closing_steps", ExposeType::Numeric, Access::State, nullptr, "Number of steps it takes to close the valve", nullptr, 0, ExposeCategory::Diagnostic},
    {"valve_opening_limit_voltage", ExposeType::Numeric, Access::State, "mV", "Valve opening limit voltage", nullptr, 0, ExposeCategory::Diagnostic},
    {"valve_closing_limit_voltage", ExposeType::Numeric, Access::State, "mV", "Valve closing limit voltage", nullptr, 0, ExposeCategory::Diagnostic},
    {"valve_motor_running_voltage", ExposeType::Numeric, Access::State, "mV", "Valve motor running voltage", nullptr, 0, ExposeCategory::Diagnostic},
    {"valve_opening_degree", ExposeType::Numeric, Access::StateSet, "%", "Valve open position (percentage) control. If the opening degree is set to 100%, the valve is fully open when it is opened. If the opening degree is set to 0%, the valve is fully closed when it is opened, and the default value is 100%. Note: only version v1.1.4 or higher is supported.", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"valve_closing_degree", ExposeType::Numeric, Access::StateSet, "%", "Valve closed position (percentage) control. If the closing degree is set to 100%, the valve is fully closed when it is closed. If the closing degree is set to 0%, the valve is fully opened when it is closed, and the default value is 100%. Note: Only version v1.1.4 or higher is supported.", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"temperature_accuracy", ExposeType::Numeric, Access::StateSet, "°C", "Temperature control accuracy. The range is -0.2 ~ -1°C, with an interval of 0.2, and the default is -1. If the temperature control accuracy is selected as -1°C (default value) and the target temperature is 26 degrees, then TRVZB will close the valve when the room temperature reaches 26 degrees and open the valve at 25 degrees. If -0.4°C is chosen as the temperature control accuracy, then the valve will close when the room temperature reaches 26 degrees and open at 25.6 degrees.Note: Only version v1.3.0 or higher is supported.", nullptr, 0, ExposeCategory::Config, -10, -2, 2, 1},
    {"weekly_schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "The preset heating schedule to use when the system mode is set to \"auto\" (indicated with ⏲ on the TRV). Up to 6 transitions can be defined per day, where a transition is expressed in the format 'HH:mm/temperature', each separated by a space. The first transition for each day must start at 00:00 and the valid temperature range is 4-35°C (in 0.5°C steps). The temperature will be set at the time of the first transition until the time of the next transition, e.g. '04:00/20 10:00/25' will result in the temperature being set to 20°C at 04:00 until 10:00, when it will change to 25°C.", nullptr, 0, ExposeCategory::Config},
    {"weekly_schedule_monday", ExposeType::String, Access::StateSet, nullptr, "The preset heating schedule to use when the system mode is set to \"auto\" (indicated with ⏲ on the TRV). Up to 6 transitions can be defined per day, where a transition is expressed in the format 'HH:mm/temperature', each separated by a space. The first transition for each day must start at 00:00 and the valid temperature range is 4-35°C (in 0.5°C steps). The temperature will be set at the time of the first transition until the time of the next transition, e.g. '04:00/20 10:00/25' will result in the temperature being set to 20°C at 04:00 until 10:00, when it will change to 25°C.", nullptr, 0, ExposeCategory::Config},
    {"weekly_schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "The preset heating schedule to use when the system mode is set to \"auto\" (indicated with ⏲ on the TRV). Up to 6 transitions can be defined per day, where a transition is expressed in the format 'HH:mm/temperature', each separated by a space. The first transition for each day must start at 00:00 and the valid temperature range is 4-35°C (in 0.5°C steps). The temperature will be set at the time of the first transition until the time of the next transition, e.g. '04:00/20 10:00/25' will result in the temperature being set to 20°C at 04:00 until 10:00, when it will change to 25°C.", nullptr, 0, ExposeCategory::Config},
    {"weekly_schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "The preset heating schedule to use when the system mode is set to \"auto\" (indicated with ⏲ on the TRV). Up to 6 transitions can be defined per day, where a transition is expressed in the format 'HH:mm/temperature', each separated by a space. The first transition for each day must start at 00:00 and the valid temperature range is 4-35°C (in 0.5°C steps). The temperature will be set at the time of the first transition until the time of the next transition, e.g. '04:00/20 10:00/25' will result in the temperature being set to 20°C at 04:00 until 10:00, when it will change to 25°C.", nullptr, 0, ExposeCategory::Config},
    {"weekly_schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "The preset heating schedule to use when the system mode is set to \"auto\" (indicated with ⏲ on the TRV). Up to 6 transitions can be defined per day, where a transition is expressed in the format 'HH:mm/temperature', each separated by a space. The first transition for each day must start at 00:00 and the valid temperature range is 4-35°C (in 0.5°C steps). The temperature will be set at the time of the first transition until the time of the next transition, e.g. '04:00/20 10:00/25' will result in the temperature being set to 20°C at 04:00 until 10:00, when it will change to 25°C.", nullptr, 0, ExposeCategory::Config},
    {"weekly_schedule_friday", ExposeType::String, Access::StateSet, nullptr, "The preset heating schedule to use when the system mode is set to \"auto\" (indicated with ⏲ on the TRV). Up to 6 transitions can be defined per day, where a transition is expressed in the format 'HH:mm/temperature', each separated by a space. The first transition for each day must start at 00:00 and the valid temperature range is 4-35°C (in 0.5°C steps). The temperature will be set at the time of the first transition until the time of the next transition, e.g. '04:00/20 10:00/25' will result in the temperature being set to 20°C at 04:00 until 10:00, when it will change to 25°C.", nullptr, 0, ExposeCategory::Config},
    {"weekly_schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "The preset heating schedule to use when the system mode is set to \"auto\" (indicated with ⏲ on the TRV). Up to 6 transitions can be defined per day, where a transition is expressed in the format 'HH:mm/temperature', each separated by a space. The first transition for each day must start at 00:00 and the valid temperature range is 4-35°C (in 0.5°C steps). The temperature will be set at the time of the first transition until the time of the next transition, e.g. '04:00/20 10:00/25' will result in the temperature being set to 20°C at 04:00 until 10:00, when it will change to 25°C.", nullptr, 0, ExposeCategory::Config},
    {"smart_temperature_control", ExposeType::Binary, Access::StateSet, nullptr, "Enable adaptive valve control using a PID algorithm. When enabled, \"Valve Opening Percentage\" and \"Temperature Accuracy\" are unavailable.", nullptr, 0, ExposeCategory::State},
    {"screen_orientation", ExposeType::Enum, Access::StateSet, nullptr, "Select the display orientation.", kV_screen_orientation, sizeof(kV_screen_orientation) / sizeof(kV_screen_orientation[0]), ExposeCategory::Config},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_dae2f7da3bcf;
constexpr ReportingSpec kRep[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x10, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00, 0x00, 0x60, 0x02, 0x60, 0x03, 0x60, 0x04, 0x60, 0x05, 0x60, 0x06, 0x60, 0x07, 0x60, 0x0E, 0x60 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0xFC11, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    // The extends' reads (setupConfigureForReporting, every GET attribute): timer_mode_target_temp, temporary_mode_duration /
    // _select, external_temperature_input, valve_opening / closing_degree, temperature_accuracy, smart_temperature_control,
    // screen_orientation (the other m.numeric / m.binary attributes are in the definition's own read above).
    ::zhc::sonoff::ew_read<0x6016, 0x6015, 0x6014, 0x600D>(),
    ::zhc::sonoff::ew_read<0x600B, 0x600C, 0x6011, 0x6017>(),
    ::zhc::sonoff::ew_read<0x0021>(),
};
constexpr const char* kModels[] = { "TRVZB" };

}  // namespace

extern const PreparedDefinition kDef_TRVZB{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TRVZB", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sonoff
