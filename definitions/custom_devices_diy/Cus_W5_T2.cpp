// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: three DiY devices of z2m's custom_devices_diy.ts.
// ELECRAM Ramses_esp32c6 (RAMSES II RF-to-Zigbee bridge): no exposes; configure sends ramsesTxCluster (0xFC01)
//   nativeMode {enabled: true} to endpoint 10 without a default response. z2m only sends it when endpoint 10 lists
//   genOta as output cluster (newer firmware); the hub cannot check that at definition time and sends it always
//   (no default response is asked for, so an old firmware ignoring it does not fail the configure). The RAMSES
//   frame exchange itself
//   (sendText / receiveChunk / ackText) is for an external integration; z2m converts none of it either.
// MakeDIY MD-GATE-ZB1 gate controller: pulse (genOnOff on to endpoint 1, PRESS only), walk (endpoint 5, the
//   same; z2m does not list it in the documented exposes), pulse_duration (genAnalogOutput presentValue on
//   endpoint 4, 0..1000 ms, read back after a write in z2m), closed / open limit contacts (genBinaryInput
//   presentValue on endpoints 2 / 3), sensor_mode (one / two limit sensors: z2m keeps it as coordinator metadata and
//   sends nothing — a state-only write since C10 phase B, read back through the kept state, default one) and
//   gate_state from the contacts heard since the start or the last mode change (z2m's process-memory cache: the
//   runtime store here), published with sensor_mode on every contact report. Configure: bind genBinaryInput on
//   2 / 3, disable the SDK's scheduled reports (max 65535; FAILURE tolerated: optional rows), read the contacts and
//   the pulse duration.
// AirWick_nRF52840 (custom cluster airwickCtrl 0xFC00 on endpoint 10, no manufacturer code; the frames reach
//   converters under the library's 0xFC00 label manuSpecificPhilips): spray (genOnOff on), mode (+ the fixed
//   schedule_info text), battery_v (/ 1000) and battery (z2m's Li-ion curve, half-percent steps), spray duration,
//   AUTO interval, seven program days (enabled, start / end as HH:MM, interval), timezone_hours (minutes / 60),
//   spray_count, reset_counter, last_spray_reason, last / next spray time (UTC seconds since 2000 formatted
//   "DD.MM.YYYY HH:MM" in the device's timezone), time_valid. forcePowerSource Battery.
// Deferred: MD-GATE gate_state "unknown" at a mode change (a write publishes only its own key: the next contact
//   report publishes the new state), the pulse_duration read-back, the gets; AirWick
//   clock sync (writing syncTime needs a wall clock: at configure, on start / announce, and when time_valid
//   reports OFF), so last / next spray times use the device's clock as reported.
// z2m-source: custom_devices_diy.ts #Ramses_esp32c6 #MD-GATE-ZB1 #AirWick_nRF52840
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/state_only.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {
namespace g = ::zhc::generic;

// ── ELECRAM Ramses_esp32c6 ──────────────────────────────────────────
constexpr std::uint8_t kNativeOn[] = { 0x01 };
constexpr ConfigStep kStepsRamses[] = {
    {ConfigStepOp::Cmd, 10, 0xFC01, 0x03, kStepFlagDisableDefaultResponse, kNativeOn,
     sizeof(kNativeOn), 0, 0} };
constexpr const char* kModelsRamses[] = { "Ramses_esp32c6" };

// ── MakeDIY MD-GATE-ZB1 ─────────────────────────────────────────────
// genOnOff "on" (no payload) for the pulse keys; z2m refuses any value but PRESS.
bool tz_press(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
              std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str || std::strcmp(v.str, "PRESS") != 0 || out.size() < 3) return false;
    out[0] = 0x11; out[1] = 0x00; out[2] = 0x01;   // cluster-specific, disable default response; on
    n = 3;
    return true;
}
constexpr TzConverter kTzPulse{ .key = "pulse", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x01,
    .fn = tz_press, .user_config = nullptr, .endpoint = 1 };
constexpr TzConverter kTzWalk{ .key = "walk", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x01,
    .fn = tz_press, .user_config = nullptr, .endpoint = 5 };
// z2m tz pulse_duration: an integer 0..1000 ms, else refused (W6-H2).
constexpr g::ZclWriteSpec kDurationSpec{"pulse_duration", 0x0055, 0x39, 0, nullptr, 0, ::zhc::generic::kZclWriteNumWhole, 1, 0, 1000};
constexpr TzConverter kTzDuration = g::zcl_write_tz("genAnalogOutput", 0x000D, &kDurationSpec, 4);
// sensor_mode: kept by the hub (state only), contacts heard so far forgotten (mdGateContacts.delete).
constexpr const char* kSensorModes[] = { "one", "two" };
enum : std::uint8_t { kGateClosed = 0, kGateOpen = 1 };   // scratch: 0 unknown, 1 inactive, 2 active
bool tz_sensor_mode(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext& ctx, std::span<std::uint8_t>, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str || (std::strcmp(v.str, "one") != 0 && std::strcmp(v.str, "two") != 0))
        return false;
    if (DeviceRuntimeState* st = ctx.device_state()) st->scratch[kGateClosed] = st->scratch[kGateOpen] = 0;
    return state_only(n);
}
constexpr TzConverter kTzSensorMode{ .key = "sensor_mode", .cluster = "genBinaryInput", .cluster_id = 0x000F,
    .command_id = 0, .fn = tz_sensor_mode, .user_config = nullptr };
// mdGateGateState.
const char* gate_state(std::uint8_t closed, std::uint8_t open, bool two) {
    if (!closed) return "unknown";
    if (!two) return closed == 2 ? "closed" : "open";
    if (!open) return "unknown";
    if (closed == 2 && open == 2) return "sensor_error";
    if (closed == 2) return "closed";
    if (open == 2) return "open";
    return "intermediate";
}
// Contacts: closed on endpoint 2, open on endpoint 3, each with sensor_mode and gate_state; pulse_duration on 4.
bool fz_gate(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");   // presentValue
    if (!v || (msg.src_endpoint != 2 && msg.src_endpoint != 3)) return false;
    bool on;
    if (v->type == ValueType::Bool) on = v->b;
    else if (v->type == ValueType::Uint && v->u <= 1) on = v->u == 1;
    else return false;
    Value b{}; b.type = ValueType::Bool; b.b = on;
    out.put(msg.src_endpoint == 2 ? "closed" : "open", b);
    std::uint8_t contact[2] = { 0, 0 };
    if (DeviceRuntimeState* st = ctx.device_state()) {
        st->scratch[msg.src_endpoint == 2 ? kGateClosed : kGateOpen] = on ? 2 : 1;
        contact[0] = st->scratch[kGateClosed];
        contact[1] = st->scratch[kGateOpen];
    } else {
        contact[msg.src_endpoint == 2 ? 0 : 1] = on ? 2 : 1;
    }
    const bool two = ctx.state_index("sensor_mode", kSensorModes, 2) == 1;
    Value m{}; m.type = ValueType::StringRef; m.str = kSensorModes[two ? 1 : 0];
    out.put("sensor_mode", m);
    Value g{}; g.type = ValueType::StringRef; g.str = gate_state(contact[0], contact[1], two);
    out.put("gate_state", g);
    return true;
}
constexpr FzConverter kFzGate{
    .family = FrameFamily::Zcl, .cluster = "genBinaryInput",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_gate }, .user_config = nullptr };
constexpr g::ZclAttrRow kDurationRows[] = { {0x0055, "pulse_duration"} };
constexpr g::ZclAttrMap kDurationMap{ kDurationRows, 1 };
constexpr FzConverter kFzDurationAny = g::zcl_attr_fz("genAnalogOutput", &kDurationMap);
constexpr FzConverter kFzDuration = [] { FzConverter c = kFzDurationAny; c.endpoint = 4; return c; }();
const FzConverter* const kFzGateList[] = { &kFzGate, &kFzDuration };
const TzConverter* const kTzGateList[] = { &kTzPulse, &kTzWalk, &kTzDuration, &kTzSensorMode };
constexpr const char* kPress[] = { "PRESS" };
constexpr Expose kExpGate[] = {
    {"pulse", ExposeType::Enum, Access::Set, nullptr,
     "Full gate pulse (TX/RX board: S1, GPIO24). Firmware enforces pulse timing and the shared cooldown.", kPress, 1},
    {"pulse_duration", ExposeType::Numeric, Access::StateSet, "ms",
     "Relay pulse duration, saved on device. Zero disables pulses. Changing this does not activate the relay",
     nullptr, 0, ExposeCategory::Config, 0, 1000, 1},
    {"gate_state", ExposeType::Enum, Access::State, nullptr,
     "One sensor: open means not at the closed limit. Two sensors: intermediate means neither limit is active; "
     "sensor_error means both are active.", nullptr, 0},
    {"sensor_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Number of limit sensors. One uses only the closed limit; two uses both limits. Stored in the hub, default "
     "one.", kSensorModes, 2, ExposeCategory::Config},
    {"closed", ExposeType::Binary, Access::State, nullptr,
     "closed limit contact (TX/RX board: GPIO0, dry contact to GND)", nullptr, 0},
    {"open", ExposeType::Binary, Access::State, nullptr,
     "open limit contact (TX/RX board: GPIO1, dry contact to GND)", nullptr, 0},
};
constexpr BindingSpec kBindGate[] = { {2, 0x000F}, {3, 0x000F} };
constexpr ReportingSpec kRepGate[] = {
    {2, 0x000F, 0x0055, 0x10, 0, 65535, 0, 0, kReportFlagOptional},
    {3, 0x000F, 0x0055, 0x10, 0, 65535, 0, 0, kReportFlagOptional},
    {4, 0x000D, 0x0055, 0x39, 0, 65535, 0x42C80000u /* 100.0f */, 0, kReportFlagOptional},
    {1, 0x0006, 0x0000, 0x10, 0, 65535, 0, 0, kReportFlagOptional},
    {5, 0x0006, 0x0000, 0x10, 0, 65535, 0, 0, kReportFlagOptional},
};
constexpr std::uint8_t kReadPresent[] = { 0x55, 0x00 };
constexpr ConfigStep kStepsGate[] = {
    {ConfigStepOp::Read, 2, 0x000F, 0, 0, kReadPresent, sizeof(kReadPresent), 0, 0},
    {ConfigStepOp::Read, 3, 0x000F, 0, 0, kReadPresent, sizeof(kReadPresent), 0, 0},
    {ConfigStepOp::Read, 4, 0x000D, 0, 0, kReadPresent, sizeof(kReadPresent), 0, 0},
};
constexpr const char* kModelsGate[] = { "MD-GATE-ZB1" };

// ── AirWick_nRF52840 ────────────────────────────────────────────────
constexpr const char* kAw = "manuSpecificPhilips";   // 0xFC00 label (airwickCtrl has no manufacturer code)
// z2m AIRWICK_LIION_CURVE_X2: {mV, battery x 2}, descending.
constexpr std::uint16_t kCurve[][2] = {
    {4200, 200}, {4180, 196}, {4160, 192}, {4140, 188}, {4120, 184}, {4100, 180}, {4080, 176}, {4060, 171},
    {4040, 166}, {4020, 160}, {4000, 154}, {3980, 148}, {3960, 142}, {3940, 135}, {3920, 128}, {3900, 120},
    {3880, 112}, {3860, 104}, {3840, 96},  {3820, 88},  {3800, 80},  {3780, 72},  {3760, 64},  {3740, 56},
    {3720, 48},  {3700, 40},  {3680, 32},  {3660, 25},  {3640, 19},  {3620, 14},  {3600, 10},  {3580, 7},
    {3560, 5},   {3540, 3},   {3520, 2},   {3500, 1},   {3400, 0} };
// Half-percent steps; -1 outside 2500..4400 mV (z2m publishes nothing).
float airwick_battery(std::uint32_t mv) {
    if (mv < 2500 || mv > 4400) return -1.0f;
    if (mv >= kCurve[0][0]) return 100.0f;
    for (std::size_t i = 1; i < sizeof(kCurve) / sizeof(kCurve[0]); ++i) {
        const std::uint32_t hi = kCurve[i - 1][0], hx = kCurve[i - 1][1], lo = kCurve[i][0], lx = kCurve[i][1];
        if (mv >= lo) return static_cast<float>(lx + ((mv - lo) * (hx - lx) + (hi - lo) / 2) / (hi - lo)) / 2.0f;
    }
    return 0.0f;
}
// Days since 1970-01-01 -> civil date (Howard Hinnant's algorithm).
void civil(std::int64_t z, int& y, unsigned& m, unsigned& d) {
    z += 719468;
    const std::int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    d = doy - (153 * mp + 2) / 5 + 1;
    m = mp < 10 ? mp + 3 : mp - 9;
    y = static_cast<int>(yoe + era * 400 + (m <= 2));
}
const char* airwick_time_text(std::uint32_t seconds, std::int32_t tz_min, RuntimeContext& ctx) {
    if (seconds == 0 || seconds == 0xFFFFFFFFu) return "\xE2\x80\x94";   // em dash, as z2m
    const std::int64_t t = static_cast<std::int64_t>(seconds) + std::int64_t{tz_min} * 60 + 946684800;   // to 1970
    std::int64_t days = t / 86400, rem = t % 86400;
    if (rem < 0) { rem += 86400; --days; }
    int y; unsigned m, d;
    civil(days, y, m, d);
    char buf[24];
    const int n = std::snprintf(buf, sizeof(buf), "%02u.%02u.%04d %02u:%02u", d, m, y, unsigned(rem / 3600),
                                unsigned(rem % 3600 / 60));
    return ctx.alloc_str(buf, static_cast<std::size_t>(n));
}
const char* minutes_text(std::uint64_t minutes, RuntimeContext& ctx) {
    if (minutes > 1439) return "\xE2\x80\x94";
    char buf[8];
    const int n = std::snprintf(buf, sizeof(buf), "%02u:%02u", unsigned(minutes / 60), unsigned(minutes % 60));
    return ctx.alloc_str(buf, static_cast<std::size_t>(n));
}
constexpr const char* kDays[] = { "mon", "tue", "wed", "thu", "fri", "sat", "sun" };
constexpr const char* kModes[] = { "OFF", "AUTO", "SCHEDULE", "PROGRAMMABLE" };
constexpr const char* kReasons[] = { "None", "Zigbee", "Button", "AUTO", "SCHEDULE", "PROGRAM" };
constexpr const char* kScheduleInfo =
    "Mon\xE2\x80\x93" "Fri 07:00\xE2\x80\x93" "22:00; Sat\xE2\x80\x93" "Sun 09:00\xE2\x80\x93"
    "22:00; every 30 min; duration is configured separately";
bool uint_of(const Value* v, std::uint64_t& u) {
    if (!v) return false;
    if (v->type == ValueType::Uint) { u = v->u; return true; }
    if (v->type == ValueType::Bool) { u = v->b ? 1 : 0; return true; }
    if (v->type == ValueType::Int && v->i >= 0) { u = static_cast<std::uint64_t>(v->i); return true; }
    return false;
}
void put_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    if (!s) return;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    out.put(key, v);
}
void put_float(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, float f) {
    Value v{}; v.type = ValueType::Float; v.f = f;
    out.put(key, v);
}
bool fz_airwick(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::size_t before = out.count;
    std::uint64_t u = 0;
    char key[8];
    const auto at = [&](std::uint16_t id) { std::snprintf(key, sizeof(key), "%u", unsigned(id)); return msg.payload.find(key); };
    if (uint_of(at(0x0000), u)) {
        put_str(out, "mode", u < 4 ? kModes[u] : "UNKNOWN");
        put_str(out, "schedule_info", kScheduleInfo);
    }
    if (uint_of(at(0x0011), u)) {
        put_float(out, "battery_v", static_cast<float>(u) / 1000.0f);
        if (const float b = airwick_battery(static_cast<std::uint32_t>(u)); b >= 0) put_float(out, "battery", b);
    }
    if (uint_of(at(0x0012), u)) { Value v{}; v.type = ValueType::Uint; v.u = u; out.put("spray_duration_ms", v); }
    if (uint_of(at(0x0001), u)) { Value v{}; v.type = ValueType::Uint; v.u = u; out.put("auto_interval_min", v); }
    std::int32_t tz = 180;   // z2m's default when neither the frame nor the state has the timezone
    if (const Value* v = at(0x0006); v && (v->type == ValueType::Int || v->type == ValueType::Uint)) {
        tz = v->type == ValueType::Int ? static_cast<std::int32_t>(v->i) : static_cast<std::int32_t>(v->u);
        put_float(out, "timezone_hours", static_cast<float>(tz) / 60.0f);
    } else if (ctx.state_text) {
        char b[48];
        if (ctx.state_text(ctx.device_index, "timezone_hours", b, sizeof b)) {
            b[sizeof b - 1] = '\0';
            tz = static_cast<std::int32_t>(std::lround(std::atof(b) * 60.0));
        }
    }
    for (unsigned i = 0; i < 7; ++i) {
        const std::uint16_t base = static_cast<std::uint16_t>(0x0020 + 8 * i);
        static constexpr const char* kSuffix[] = { "_enabled", "", "_start", "_end", "_interval_min" };
        for (unsigned k = 0; k < 5; ++k) {
            if (k == 1 || !uint_of(at(static_cast<std::uint16_t>(base + k)), u)) continue;   // +1 = days (unexposed)
            char name[32];
            const int n = std::snprintf(name, sizeof(name), "program_%s%s", kDays[i], kSuffix[k]);
            const char* kname = ctx.alloc_str(name, static_cast<std::size_t>(n));
            if (!kname) continue;
            if (k == 0) { Value v{}; v.type = ValueType::Bool; v.b = u != 0; out.put(kname, v); }
            else if (k == 4) { Value v{}; v.type = ValueType::Uint; v.u = u; out.put(kname, v); }
            else put_str(out, kname, minutes_text(u, ctx));
        }
    }
    if (uint_of(at(0x0007), u)) { Value v{}; v.type = ValueType::Uint; v.u = u; out.put("spray_count", v); }
    if (uint_of(at(0x0008), u) && u < 6) put_str(out, "last_spray_reason", kReasons[u]);
    if (uint_of(at(0x0009), u)) put_str(out, "last_spray_time", airwick_time_text(static_cast<std::uint32_t>(u), tz, ctx));
    if (uint_of(at(0x000A), u)) put_str(out, "next_spray_time", airwick_time_text(static_cast<std::uint32_t>(u), tz, ctx));
    if (uint_of(at(0x000B), u)) { Value v{}; v.type = ValueType::Bool; v.b = u != 0; out.put("time_valid", v); }
    return out.count > before;
}
constexpr FzConverter kFzAirwick{
    .family = FrameFamily::Zcl, .cluster = kAw,
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_airwick }, .user_config = nullptr };
// spray: genOnOff on (z2m default options); program start / end: "HH:MM" -> uint16 minutes.
bool tz_spray(std::string_view, const Value&, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
              std::span<std::uint8_t> out, std::size_t& n) {
    if (out.size() < 3) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = 0x01;
    n = 3;
    return true;
}
constexpr TzConverter kTzSpray{ .key = "spray", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x01,
    .fn = tz_spray, .user_config = nullptr, .endpoint = 10 };
bool tz_hhmm(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition&, RuntimeContext&,
             std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str || out.size() < 8) return false;
    unsigned h = 0, m = 0;
    char tail = 0;
    const std::size_t len = std::strlen(v.str);
    if (len < 4 || len > 5 || v.str[len - 3] != ':' || std::sscanf(v.str, "%u:%u%c", &h, &m, &tail) != 2 || h > 23 ||
        m > 59)
        return false;
    // key "program_<day>_start" / "_end": attribute 0x20 + 8 * day + 2 / 3.
    unsigned day = 7;
    for (unsigned i = 0; i < 7; ++i)
        if (key.substr(8, 3) == kDays[i]) day = i;
    if (day == 7) return false;
    const std::uint16_t attr = static_cast<std::uint16_t>(0x0020 + 8 * day + (key.ends_with("_end") ? 3 : 2));
    const std::uint16_t minutes = static_cast<std::uint16_t>(h * 60 + m);
    out[0] = 0x10; out[1] = 0x00; out[2] = 0x02;
    out[3] = static_cast<std::uint8_t>(attr & 0xFF); out[4] = static_cast<std::uint8_t>(attr >> 8); out[5] = 0x21;
    out[6] = static_cast<std::uint8_t>(minutes & 0xFF); out[7] = static_cast<std::uint8_t>(minutes >> 8);
    n = 8;
    (void)self;
    return true;
}
#define HHMM(d, w) \
    TzConverter{ .key = "program_" d "_" w, .cluster = kAw, .cluster_id = 0xFC00, .command_id = 0x02, .fn = tz_hhmm, \
                 .user_config = nullptr, .endpoint = 10 }
constexpr TzConverter kTzTimes[] = {
    HHMM("mon", "start"), HHMM("mon", "end"), HHMM("tue", "start"), HHMM("tue", "end"), HHMM("wed", "start"),
    HHMM("wed", "end"), HHMM("thu", "start"), HHMM("thu", "end"), HHMM("fri", "start"), HHMM("fri", "end"),
    HHMM("sat", "start"), HHMM("sat", "end"), HHMM("sun", "start"), HHMM("sun", "end") };
#undef HHMM
constexpr g::ZclWriteLookup kOnOff[] = { {"ON", 1}, {"OFF", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kReset[] = { {"RESET", 1} };
#define LK(t) t, sizeof(t) / sizeof(t[0])
#define DAY_SPECS(d, n) \
    {"program_" d "_enabled", static_cast<std::uint16_t>(0x0020 + 8 * (n)), 0x10, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinary}, \
    {"program_" d "_interval_min", static_cast<std::uint16_t>(0x0024 + 8 * (n)), 0x21, 0, nullptr, 0, 0, 1, INT32_MIN, 1440}
constexpr g::ZclWriteSpec kAwSpecs[] = {
    {"spray_duration_ms", 0x0012, 0x21, 0, nullptr, 0, 0, 1, 300, 1000},
    {"auto_interval_min", 0x0001, 0x21, 0, nullptr, 0, 0, 1, INT32_MIN, 1440},
    {"timezone_hours", 0x0006, 0x29, 0, nullptr, 0, 0, 60, -720, 840},
    {"reset_counter", 0x000E, 0x10, 0, LK(kReset), ::zhc::generic::kZclWriteConst},   // z2m writes resetCounter: true
    DAY_SPECS("mon", 0), DAY_SPECS("tue", 1), DAY_SPECS("wed", 2), DAY_SPECS("thu", 3), DAY_SPECS("fri", 4),
    DAY_SPECS("sat", 5), DAY_SPECS("sun", 6),
};
#undef DAY_SPECS
#undef LK
#define W(i) g::zcl_write_tz(kAw, 0xFC00, &kAwSpecs[i], 10)
constexpr TzConverter kTzAw[] = {
    W(0), W(1), W(2), W(3), W(4), W(5), W(6), W(7), W(8), W(9), W(10), W(11), W(12), W(13), W(14), W(15), W(16), W(17) };
#undef W
static_assert(sizeof(kTzAw) / sizeof(kTzAw[0]) == sizeof(kAwSpecs) / sizeof(kAwSpecs[0]));
const FzConverter* const kFzAwList[] = { &kFzAirwick };
const TzConverter* const kTzAwList[] = {
    &kTzSpray, &kTzAw[0], &kTzAw[1], &kTzAw[2], &kTzAw[3], &kTzAw[4], &kTzAw[5], &kTzAw[6], &kTzAw[7], &kTzAw[8],
    &kTzAw[9], &kTzAw[10], &kTzAw[11], &kTzAw[12], &kTzAw[13], &kTzAw[14], &kTzAw[15], &kTzAw[16], &kTzAw[17],
    &kTzTimes[0], &kTzTimes[1], &kTzTimes[2], &kTzTimes[3], &kTzTimes[4], &kTzTimes[5], &kTzTimes[6], &kTzTimes[7],
    &kTzTimes[8], &kTzTimes[9], &kTzTimes[10], &kTzTimes[11], &kTzTimes[12], &kTzTimes[13] };
constexpr const char* kSpray[] = { "SPRAY" };
constexpr const char* kResetValues[] = { "RESET" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define CFG_NUM(key, unit, lo, hi) {key, ExposeType::Numeric, Access::StateSet, unit, nullptr, nullptr, 0, \
    ExposeCategory::Config, lo, hi, 1}
#define DAY(d) \
    {"program_" d "_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config}, \
    {"program_" d "_start", ExposeType::String, Access::StateSet, nullptr, "HH:MM", nullptr, 0, ExposeCategory::Config}, \
    {"program_" d "_end", ExposeType::String, Access::StateSet, nullptr, "HH:MM", nullptr, 0, ExposeCategory::Config}, \
    CFG_NUM("program_" d "_interval_min", "min", 1, 1440)
constexpr Expose kExpAw[] = {
    {"spray", ExposeType::Enum, Access::Set, nullptr,
     "One action triggers one spray. This control has no persistent state.", N(kSpray)},
    {"mode", ExposeType::Enum, Access::State, nullptr, nullptr, N(kModes)},
    {"schedule_info", ExposeType::String, Access::State, nullptr, "Built-in schedule; no editing required.", nullptr, 0},
    {"battery_v", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"spray_duration_ms", ExposeType::Numeric, Access::StateSet, "ms", nullptr, nullptr, 0, ExposeCategory::State,
     300, 1000, 10},
    CFG_NUM("auto_interval_min", "min", 1, 1440),
    DAY("mon"), DAY("tue"), DAY("wed"), DAY("thu"), DAY("fri"), DAY("sat"), DAY("sun"),
    {"timezone_hours", ExposeType::Numeric, Access::StateSet, "h", nullptr, nullptr, 0, ExposeCategory::Config, -12,
     14, 0},
    {"spray_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"reset_counter", ExposeType::Enum, Access::Set, nullptr, nullptr, N(kResetValues), ExposeCategory::Config},
    {"last_spray_reason", ExposeType::Enum, Access::State, nullptr, nullptr, N(kReasons), ExposeCategory::Diagnostic},
    {"last_spray_time", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"next_spray_time", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"time_valid", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
};
#undef DAY
#undef CFG_NUM
#undef N
// airwickMode / airwickTimeValid bind + report on endpoint 10; the m.numeric / m.enumLookup reports on every
// endpoint with the cluster (endpoint 0).
constexpr BindingSpec kBindAw[] = { {10, 0xFC00} };
constexpr ReportingSpec kRepAw[] = {
    {10, 0xFC00, 0x0000, 0x30, 0, 3600, 0, 0},
    {0, 0xFC00, 0x0011, 0x21, 30, 3600, 10, 0},
    {0, 0xFC00, 0x0007, 0x23, 0, 3600, 1, 0},
    {0, 0xFC00, 0x0008, 0x20, 0, 3600, 1, 0},
    {0, 0xFC00, 0x0009, 0xE2, 0, 3600, 1, 0},
    {0, 0xFC00, 0x000A, 0xE2, 0, 3600, 1, 0},
    {10, 0xFC00, 0x000B, 0x10, 0, 3600, 0, 0},
};
constexpr const char* kModelsAw[] = { "AirWick_nRF52840" };
}  // namespace

extern const PreparedDefinition kDef_Ramses_esp32c6{
    .zigbee_models=kModelsRamses, .zigbee_models_count=sizeof(kModelsRamses)/sizeof(kModelsRamses[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Ramses_esp32c6", .vendor="ELECRAM",
    .meta=nullptr, .exposes=nullptr, .exposes_count=0,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=nullptr, .from_zigbee_count=0,
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kStepsRamses, .config_steps_count=sizeof(kStepsRamses)/sizeof(kStepsRamses[0]),
};

extern const PreparedDefinition kDef_MD_GATE_ZB1{
    .zigbee_models=kModelsGate, .zigbee_models_count=sizeof(kModelsGate)/sizeof(kModelsGate[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MD-GATE-ZB1", .vendor="MakeDIY",
    .meta=nullptr, .exposes=kExpGate, .exposes_count=sizeof(kExpGate)/sizeof(kExpGate[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzGateList, .from_zigbee_count=sizeof(kFzGateList)/sizeof(kFzGateList[0]),
    .to_zigbee=kTzGateList, .to_zigbee_count=sizeof(kTzGateList)/sizeof(kTzGateList[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindGate, .bindings_count=sizeof(kBindGate)/sizeof(kBindGate[0]),
    .reports=kRepGate, .reports_count=sizeof(kRepGate)/sizeof(kRepGate[0]),
    .config_steps=kStepsGate, .config_steps_count=sizeof(kStepsGate)/sizeof(kStepsGate[0]),
};

extern const PreparedDefinition kDef_AirWick_nRF52840{
    .zigbee_models=kModelsAw, .zigbee_models_count=sizeof(kModelsAw)/sizeof(kModelsAw[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="AirWick_nRF52840", .vendor="Custom devices (DiY)",
    .meta=nullptr, .exposes=kExpAw, .exposes_count=sizeof(kExpAw)/sizeof(kExpAw[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzAwList, .from_zigbee_count=sizeof(kFzAwList)/sizeof(kFzAwList[0]),
    .to_zigbee=kTzAwList, .to_zigbee_count=sizeof(kTzAwList)/sizeof(kTzAwList[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindAw, .bindings_count=sizeof(kBindAw)/sizeof(kBindAw[0]),
    .reports=kRepAw, .reports_count=sizeof(kRepAw)/sizeof(kRepAw[0]),
    .power_source_override=0x03,
};

}  // namespace zhc::devices::custom_devices_diy
