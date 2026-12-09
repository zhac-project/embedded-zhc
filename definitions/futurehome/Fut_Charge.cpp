// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Futurehome Charge EV charger.
// z2m: haApplianceControl (0x001B) attributes with the Futurehome code 0x133D — status 0xEF09 (plugged_out 0 /
//   off 1 / plugged_in_charging 2 / plugged_in_paused 3 / plugged_in 4 / stopped 5), auto_charge 0xEF0C,
//   energyMeterStart 0xEF03 / energyMeterNow 0xEF04 (Wh -> energy_meter_start / _now kWh), session start / end
//   0xEF01 / 0xEF02 -> session_energy (now - start, 3 decimals) and charging_duration (end - start), each from the
//   frame or the last value kept (z2m meta.state); is_charging (status 2) / is_plug_connected (status != 0);
//   charging_start / _stop / _pause = executionOfCommand 1 / 2 / 3; setpoint_charging_current = genAnalogOutput
//   presentValue, charging_current_limit = maxPresentValue (code 0x133D); plug_locked_permanently =
//   closuresDoorLock operatingMode (LOCK 2 / UNLOCK 0), plug_lock_state = lockState (1 -> true, 2 -> false),
//   `state` UNLOCK = unlockDoor (empty PIN); power = totalActivePower (as reported); m.electricityMeter three-phase
//   (energy pinned 1 / 1000, voltage / current per phase). Configure binds + reports as z2m.
//   chargerSessionTimings (W6-T7c3, ctx.wall_clock): charging_start / _end_datetime and connected_start / _end_datetime
//   stamped with the hub's local time (toLocalISOString) when is_charging / is_plug_connected change against the kept
//   values; z2m's null for the end stamp of a new session is left out (the library publishes no null); nothing
//   without the hub's clock.
// Deferred, with the reason: the signalState refresh z2m sends after a charging command (a second frame, its failure
//   ignored) is not sent.
// z2m-source: futurehome.ts #Charge
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/wall_clock.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::futurehome {
namespace {
namespace g = ::zhc::generic;
constexpr std::uint16_t kCode = 0x133D;

#define LK(t) t, sizeof(t) / sizeof(t[0])
constexpr g::ZclWriteLookup kStatus[] = {
    {"plugged_out", 0}, {"off", 1}, {"plugged_in_charging", 2}, {"plugged_in_paused", 3}, {"plugged_in", 4},
    {"stopped", 5} };
constexpr g::ZclWriteLookup kOnOff[] = { {"ON", 1}, {"OFF", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kLockMode[] = { {"LOCK", 2}, {"UNLOCK", 0}, {"true", 2}, {"false", 0} };
constexpr g::ZclAttrRow kApplianceRows[] = {
    {0xEF09, "status", 1, LK(kStatus)},
    {0xEF0C, "auto_charge", 1, nullptr, 0, g::kZclAttrFlagBool},
};
constexpr g::ZclAttrMap kApplianceMap{ kApplianceRows, sizeof(kApplianceRows) / sizeof(kApplianceRows[0]) };
constexpr FzConverter kFzAppliance = g::zcl_attr_fz("haApplianceControl", &kApplianceMap);

// A number from the frame (as reported) or, failing that, the value the hub kept for `key`.
bool number_or_kept(const Value* v, RuntimeContext& ctx, const char* key, double& out) {
    if (v && v->type == ValueType::Uint) { out = static_cast<double>(v->u); return true; }
    char buf[32] = {};
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, buf, sizeof(buf)) || !buf[0]) return false;
    char* end = nullptr;
    out = std::strtod(buf, &end);
    return end != buf;
}
void put_f(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, double v) {
    Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(v); out.put(key, o);
}
// futurehomeExtend.sessionEnergyDuration + chargerSessionTimings (status flags).
bool fz_session(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* status = msg.payload.find("61193");   // 0xEF09
    bool any = false;
    if (status && status->type == ValueType::Uint) {
        const bool charging = status->u == 2, plugged = status->u != 0;
        // chargerSessionTimings: (meta.state.is_charging ?? false) against the new status, stamped with now.
        const auto kept = [&](const char* key) {
            char b[8] = {};
            return ctx.state_text && ctx.state_text(ctx.device_index, key, b, sizeof(b)) &&
                   (!std::strcmp(b, "true") || !std::strcmp(b, "1") || !std::strcmp(b, "ON"));
        };
        const bool was_charging = kept("is_charging"), was_plugged = kept("is_plug_connected");
        static char now[32];   // .bss
        if ((charging != was_charging || plugged != was_plugged) && g::local_iso_now(ctx, now, sizeof(now))) {
            Value t{}; t.type = ValueType::StringRef; t.str = now;
            // A start clears the previous end (z2m publishes null; the library's "none" text is "", as
            // rain_delay_end_datetime; W6-T7c3 review M5).
            Value none{}; none.type = ValueType::StringRef; none.str = "";
            if (charging && !was_charging) { out.put("charging_start_datetime", t); out.put("charging_end_datetime", none); }
            if (!charging && was_charging) out.put("charging_end_datetime", t);
            if (plugged && !was_plugged) { out.put("connected_start_datetime", t); out.put("connected_end_datetime", none); }
            if (!plugged && was_plugged) out.put("connected_end_datetime", t);
        }
        Value b{}; b.type = ValueType::Bool;
        b.b = charging; out.put("is_charging", b);
        b.b = plugged; out.put("is_plug_connected", b);
        any = true;
    }
    const Value* vs = msg.payload.find("61187");   // 0xEF03 energyMeterStart (Wh)
    const Value* vn = msg.payload.find("61188");   // 0xEF04 energyMeterNow
    const Value* ts = msg.payload.find("61185");   // 0xEF01 chargingSessionStartTime
    const Value* te = msg.payload.find("61186");   // 0xEF02 chargingSessionEndTime
    if (!vs && !vn && !ts && !te) return any;
    double start = 0, now = 0, t0 = 0, t1 = 0;
    const bool has_start = vs && vs->type == ValueType::Uint ? (start = static_cast<double>(vs->u) / 1000.0, true)
                                                             : number_or_kept(nullptr, ctx, "energy_meter_start", start);
    const bool has_now = vn && vn->type == ValueType::Uint ? (now = static_cast<double>(vn->u) / 1000.0, true)
                                                           : number_or_kept(nullptr, ctx, "energy_meter_now", now);
    const bool has_t0 = number_or_kept(ts, ctx, "charging_session_start_time", t0);
    const bool has_t1 = number_or_kept(te, ctx, "charing_session_end_time", t1);   // z2m's key, typo included
    if (has_start) put_f(out, "energy_meter_start", start);
    if (has_now) put_f(out, "energy_meter_now", now);
    if (has_t0) put_f(out, "charging_session_start_time", t0);
    if (has_t1) put_f(out, "charing_session_end_time", t1);
    if (has_start && has_now) put_f(out, "session_energy", std::round((now - start) * 1000.0) / 1000.0);
    if (has_t0 && has_t1) put_f(out, "charging_duration", t1 - t0);
    return true;
}
constexpr FzConverter kFzSession{
    .family = FrameFamily::Zcl, .cluster = "haApplianceControl",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_session }, .user_config = nullptr };

constexpr g::ZclAttrRow kAnalogRows[] = { {0x0055, "setpoint_charging_current"}, {0x0041, "charging_current_limit"} };
constexpr g::ZclAttrMap kAnalogMap{ kAnalogRows, sizeof(kAnalogRows) / sizeof(kAnalogRows[0]) };
constexpr FzConverter kFzAnalog = g::zcl_attr_fz("genAnalogOutput", &kAnalogMap);
// closuresDoorLock: operatingMode 2 -> LOCK (true), lockState 1 -> true, 2 -> false.
bool fz_lock(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* m = msg.payload.find("37"); m && m->type == ValueType::Uint && (m->u == 0 || m->u == 2)) {
        Value b{}; b.type = ValueType::Bool; b.b = m->u == 2; any |= out.put("plug_locked_permanently", b);
    }
    if (const Value* l = msg.payload.find("0"); l && l->type == ValueType::Uint && (l->u == 1 || l->u == 2)) {
        Value b{}; b.type = ValueType::Bool; b.b = l->u == 1; any |= out.put("plug_lock_state", b);
    }
    return any;
}
constexpr FzConverter kFzLock{
    .family = FrameFamily::Zcl, .cluster = "closuresDoorLock",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_lock }, .user_config = nullptr };
// m.numeric power: totalActivePower as reported.
constexpr g::ZclAttrRow kPowerRows[] = { {0x0304, "power"} };
constexpr g::ZclAttrMap kPowerMap{ kPowerRows, sizeof(kPowerRows) / sizeof(kPowerRows[0]) };
constexpr FzConverter kFzPower = g::zcl_attr_fz("haElectricalMeasurement", &kPowerMap);
constexpr g::MeterPin kEnergyPin[] = { {0x0302, 1, 1000, 0} };
constexpr g::MeterPins kPins{ kEnergyPin, sizeof(kEnergyPin) / sizeof(kEnergyPin[0]) };
constexpr FzConverter kFzMetering = g::metering_fz(&kPins);

bool tz_charging(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                 RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    std::uint8_t id = 0;
    const char* want = nullptr;
    if (key == "charging_start") { id = 1; want = "start"; }
    else if (key == "charging_stop") { id = 2; want = "stop"; }
    else if (key == "charging_pause") { id = 3; want = "pause"; }
    if (!id || input.type != ValueType::StringRef || !input.str || std::strcmp(input.str, want) != 0 || out.size() < 4)
        return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = 0x00; out[3] = id;   // executionOfCommand {commandId}
    out_size = 4;
    return true;
}
bool tz_unlock(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
               std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (input.type != ValueType::StringRef || !input.str || out.size() < 4) return false;
    char up[8] = {};
    for (std::size_t i = 0; i < sizeof(up) - 1 && input.str[i]; ++i) up[i] = static_cast<char>(std::toupper(input.str[i]));
    if (std::strcmp(up, "UNLOCK") != 0) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = 0x01; out[3] = 0x00;   // unlockDoor, empty PIN code
    out_size = 4;
    return true;
}
constexpr TzConverter kTzStart{ .key = "charging_start", .cluster = "haApplianceControl", .cluster_id = 0x001B,
                                .command_id = 0x00, .fn = tz_charging, .user_config = nullptr };
constexpr TzConverter kTzStop{ .key = "charging_stop", .cluster = "haApplianceControl", .cluster_id = 0x001B,
                               .command_id = 0x00, .fn = tz_charging, .user_config = nullptr };
constexpr TzConverter kTzPause{ .key = "charging_pause", .cluster = "haApplianceControl", .cluster_id = 0x001B,
                                .command_id = 0x00, .fn = tz_charging, .user_config = nullptr };
constexpr TzConverter kTzUnlock{ .key = "state", .cluster = "closuresDoorLock", .cluster_id = 0x0101,
                                 .command_id = 0x01, .fn = tz_unlock, .user_config = nullptr };
constexpr g::ZclWriteSpec kAutoChargeSpec{"auto_charge", 0xEF0C, 0x20, kCode, LK(kOnOff), ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kSetpointSpec{ "setpoint_charging_current", 0x0055, 0x39, kCode, nullptr, 0 };
constexpr g::ZclWriteSpec kLimitSpec{ "charging_current_limit", 0x0041, 0x39, kCode, nullptr, 0 };
constexpr g::ZclWriteSpec kLockModeSpec{"plug_locked_permanently", 0x0025, 0x30, kCode, LK(kLockMode), ::zhc::generic::kZclWriteBinary};
#undef LK
constexpr TzConverter kTzAutoCharge = g::zcl_write_tz("haApplianceControl", 0x001B, &kAutoChargeSpec);
constexpr TzConverter kTzSetpoint = g::zcl_write_tz("genAnalogOutput", 0x000D, &kSetpointSpec);
constexpr TzConverter kTzLimit = g::zcl_write_tz("genAnalogOutput", 0x000D, &kLimitSpec);
constexpr TzConverter kTzLockMode = g::zcl_write_tz("closuresDoorLock", 0x0101, &kLockModeSpec);

const FzConverter* const kFz[] = {
    &kFzAppliance, &kFzSession, &kFzAnalog, &kFzLock, &kFzPower, &g::kFzElectricalMeasurement, &kFzMetering };
const TzConverter* const kTz[] = {
    &kTzStart, &kTzStop, &kTzPause, &kTzUnlock, &kTzAutoCharge, &kTzSetpoint, &kTzLimit, &kTzLockMode };
constexpr const char* kStatusValues[] = {
    "plugged_out", "off", "plugged_in_charging", "plugged_in_paused", "plugged_in", "stopped" };
constexpr const char* kStart[] = { "start" };
constexpr const char* kStopV[] = { "stop" };
constexpr const char* kPauseV[] = { "pause" };
constexpr const char* kUnlockV[] = { "UNLOCK" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define NUM(key, acc, unit) {key, ExposeType::Numeric, Access::acc, unit, nullptr, nullptr, 0}
constexpr Expose kExp[] = {
    {"status", ExposeType::Enum, Access::State, nullptr, nullptr, N(kStatusValues)},
    {"charging_start", ExposeType::Enum, Access::Set, nullptr, "Start charging", N(kStart)},
    {"charging_stop", ExposeType::Enum, Access::Set, nullptr, "Stop charging", N(kStopV)},
    {"charging_pause", ExposeType::Enum, Access::Set, nullptr, "Pause charging", N(kPauseV)},
    {"setpoint_charging_current", ExposeType::Numeric, Access::StateSet, "A", nullptr, nullptr, 0,
     ExposeCategory::State, 6, 32, 1},
    {"auto_charge", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"plug_locked_permanently", ExposeType::Binary, Access::StateSet, nullptr, "Plug locked when not charging",
     nullptr, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, "Force plug to unlock", N(kUnlockV)},
    {"charging_current_limit", ExposeType::Numeric, Access::StateSet, "A", nullptr, nullptr, 0,
     ExposeCategory::Config, 6, 32, 1},
    NUM("session_energy", State, "kWh"), NUM("energy_meter_start", State, "kWh"), NUM("energy_meter_now", State, "kWh"),
    NUM("charging_duration", State, "s"), NUM("power", State, "W"), NUM("voltage", State, "V"),
    NUM("current", State, "A"), NUM("energy", State, "kWh"), NUM("voltage_phase_b", State, "V"),
    NUM("voltage_phase_c", State, "V"), NUM("current_phase_b", State, "A"), NUM("current_phase_c", State, "A"),
    {"is_charging", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"is_plug_connected", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"charging_start_datetime", ExposeType::String, Access::State, nullptr, "Date and time when charging started.",
     nullptr, 0},
    {"charging_end_datetime", ExposeType::String, Access::State, nullptr, "Date and time when charging ended.", nullptr,
     0},
    {"connected_start_datetime", ExposeType::String, Access::State, nullptr,
     "Date and time when the plug was connected.", nullptr, 0},
    {"connected_end_datetime", ExposeType::String, Access::State, nullptr,
     "Date and time when the plug was disconnected.", nullptr, 0},
    {"plug_lock_state", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
#undef N
#undef NUM
constexpr BindingSpec kBind[] = { {0, 0x001B}, {0, 0x000D}, {0, 0x0B04}, {0, 0x0702} };
constexpr ReportingSpec kRep[] = {
    {0, 0x001B, 0xEF09, 0x20, 5, 3600, 1, kCode},    // status
    {0, 0x001B, 0xEF03, 0x23, 60, 3600, 1, kCode},   // energyMeterStart
    {0, 0x001B, 0xEF04, 0x23, 5, 3600, 1, kCode},    // energyMeterNow
    {0, 0x001B, 0xEF01, 0x23, 60, 3600, 1, kCode},   // chargingSessionStartTime
    {0, 0x001B, 0xEF02, 0x23, 5, 3600, 1, kCode},    // chargingSessionEndTime
    {0, 0x000D, 0x0055, 0x39, 10, 3600, 0x3F800000u /* 1.0f */, 0},   // presentValue
    {0, 0x0B04, 0x0304, 0x2B, 5, 3600, 1, 0},        // totalActivePower
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),   // rmsCurrent A / B / C 0.05 A
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0908, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0A08, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 60, 65000, 1),          // rmsVoltage A / B / C: forced {1 min, change 1}
    ZHC_METER_REPORT(0x0B04, 0x0905, 0x21, 60, 65000, 1),
    ZHC_METER_REPORT(0x0B04, 0x0A05, 0x21, 60, 65000, 1),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 60, 65000, 1),          // currentSummDelivered: forced {1 min, change 1}
};
constexpr std::uint8_t kReadCurrentVoltage[] = { 0x03, 0x06, 0x02, 0x06, 0x01, 0x06, 0x00, 0x06 };
constexpr ConfigStep kSteps[] = {
    ZHC_METER_READ(0x0B04, kReadCurrentVoltage) };
constexpr const char* kModels[] = { "Charge" };
}  // namespace

extern const PreparedDefinition kDef_Charge{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Charge", .vendor="Futurehome",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=2,   // the meter rows
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::futurehome
