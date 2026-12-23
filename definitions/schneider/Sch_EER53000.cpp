// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Schneider EER53000 — Wiser radiator thermostat (VACT), zigbeeModel
// "EH-ZB-VACT". z2m-source: schneider_electric.ts #EER53000 (v26.139.0).
//
// GRADUATED from generated/ (hand-edited — do NOT let the generator clobber).
// Climate ships FLAT (project rule — no ExposeType::Climate).
//
// Read side: z2m fz.battery, fz.hvac_user_interface (keypad_lockout), fzLocal.wiser_smart_thermostat = fz.thermostat
// (occupied_heating_setpoint, local_temperature, local_temperature_calibration, ...) + the valve's manufacturer
// attributes, which it reports without the manufacturer code: window_open (0xE012, shared Schneider map), zone_mode
// (0xE010), pi_heating_demand from the valve position 0xE030 (only <= 100: larger values are calibration codes),
// valve_calibration_status (0xE031, and calibrate_valve back to idle); fzLocal.wiser_smart_setpoint_command_client
// (the valve's own wiserSmartSetSetpoint 0xE0 when it is turned by hand).
// Endpoint: the Wiser devices live on EP 11 (z2m device.getEndpoint(11)); binds and the default endpoint use EP 11.
//
// Write side (W6-H4): the valve listens only for a few seconds after it reports, so z2m queues every setting
// (wiserVactQueue, one entry per queue key, a newer one replacing the older in its place) and sends the queue when
// the valve reports hvacThermostat (wiserVactSendQueue in wiser_smart_thermostat). The converters here take the
// value, keep what z2m keeps (occupiedHeatingSetpoint, wiserSmartZoneMode on endpoint 11: saveClusterAttributeKeyValue,
// zhc::g_cluster_attr_store) and set ctx.tz_queue_key; the hub holds the setting and, on that report
// (DispatchResult::flush_queue), calls them again with ctx.tz_flush to build the frame from what is kept then:
//   occupied_heating_setpoint / zone_mode -> hvacThermostat 0xE0 wiserSmartSetSetpoint {operatingmode 0, zonemode
//     (kept, default 1), setpoint (kept: the last set or reported one; 20 °C, which z2m's configure keeps, when
//     none), reserved 0xFF}, manufacturer 0x105E, from the hub's endpoint 11, no default response;
//   calibrate_valve -> 0xE2 wiserSmartCalibrateValve (only for "calibrate"), likewise;
//   local_temperature_calibration -> write localTemperatureCalibration (int8, round(value × 10), herdsman's -25..25),
//     from endpoint 11; keypad_lockout -> write hvacUserInterfaceCfg keypadLockout (enum8 0..5), from endpoint 11;
//   open_window_detection -> write 0xE013 uint8 (4 when the value is JS-truthy, else 0) + 0xE014 uint16 600,
//     manufacturer 0x105E, from the hub's default endpoint.
// Configure binds genBasic, genPowerCfg, hvacThermostat of endpoint 11 to the hub's endpoint 11 ("VACT needs binding
// to endpoint 11 due to some hardcoding in the device"). The valve's own hvacThermostat reads are answered as z2m's
// wiserRtsInstallCustomReadResponse (W6-H4 fix 1, below).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/schneider/_shared.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <cmath>
#include <cstring>

namespace zhc::devices::schneider {
namespace {
constexpr std::uint8_t  kVactEp       = 11;       // z2m: device.getEndpoint(11)
constexpr std::uint16_t kSchneider    = 0x105E;   // Zcl.ManufacturerCode.SCHNEIDER_ELECTRIC
constexpr std::uint16_t kHeatSetpoint = 0x0012;   // occupiedHeatingSetpoint
constexpr std::uint16_t kZoneMode     = 0xE010;   // wiserSmartZoneMode

// z2m endpoint.getClusterAttributeValue("hvacThermostat", ...) on endpoint 11.
bool kept(const RuntimeContext& ctx, std::uint16_t attr, std::uint32_t& v) {
    return g_cluster_attr_store.get && g_cluster_attr_store.get(ctx.device_index, kVactEp, 0x0201, attr, &v);
}
void keep(const RuntimeContext& ctx, std::uint16_t attr, std::uint32_t v) {
    if (g_cluster_attr_store.save) g_cluster_attr_store.save(ctx.device_index, kVactEp, 0x0201, attr, v);
}

// utils.assertNumber: a number as JS has it (a Float as the decimal it was typed as).
bool js_number(const Value& in, double& d) {
    if (in.type == ValueType::Float) d = ::zhc::generic::float_as_decimal(in.f);
    else if (in.type == ValueType::Int) d = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint) d = static_cast<double>(in.u);
    else return false;
    return true;
}
// Number.prototype.toFixed(1): the magnitude rounded half up, the sign kept.
double to_fixed1(double x) { return std::copysign(std::floor(std::fabs(x) * 10 + 0.5) / 10, x); }
double js_round(double x) { return std::floor(x + 0.5); }   // Math.round

// The frame header: cluster command or global write, client to server, no default response, maybe a manufacturer.
std::size_t header(std::span<std::uint8_t> out, bool command, bool mfr, std::uint8_t cmd) {
    std::size_t n = 0;
    out[n++] = static_cast<std::uint8_t>((command ? 0x01 : 0x00) | (mfr ? 0x04 : 0x00) | 0x10);
    if (mfr) { out[n++] = kSchneider & 0xFF; out[n++] = kSchneider >> 8; }
    out[n++] = 0x00;   // TSN, numbered by the hub
    out[n++] = cmd;
    return n;
}

// tzLocal.wiser_vact_setpoint (keys occupied_heating_setpoint, zone_mode; queue key "setpoint"), through
// wiser_sed_occupied_heating_setpoint / wiser_sed_zone_mode for what they keep.
bool tz_vact_setpoint(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                      RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (!ctx.tz_flush) {
        if (key == "zone_mode") {
            // utils.getFromLookup(value, {manual: 1, schedule: 2, energy_saver: 3, holiday: 6}): the word as given,
            // lower case or upper case; a number or anything else is refused.
            static constexpr struct { const char* w; std::uint8_t v; } kModes[] = {
                {"manual", 1}, {"schedule", 2}, {"energy_saver", 3}, {"holiday", 6}};
            if (in.type != ValueType::StringRef || !in.str) return false;
            char lower[24];
            std::size_t i = 0;
            for (; in.str[i] && i + 1 < sizeof lower; ++i)
                lower[i] = static_cast<char>(in.str[i] >= 'A' && in.str[i] <= 'Z' ? in.str[i] + 32 : in.str[i]);
            lower[i] = '\0';
            if (in.str[i]) return false;
            int zone = -1;
            for (const auto& m : kModes) {
                // lookup[value], lookup[value.toLowerCase()], lookup[value.toUpperCase()] (no upper-case word: the
                // value itself or its lower case only).
                if (std::strcmp(in.str, m.w) == 0 || std::strcmp(lower, m.w) == 0) zone = m.v;
            }
            if (zone < 0) return false;
            keep(ctx, kZoneMode, static_cast<std::uint32_t>(zone));
        } else {
            double d = 0;
            if (!js_number(in, d) || !std::isfinite(d)) return false;
            // Number((Math.round(Number((value * 2).toFixed(1))) / 2).toFixed(1)) * 100
            const double sp = js_round(to_fixed1(d * 2)) / 2 * 100;
            if (std::fabs(sp) > 2147483647.0) return false;
            keep(ctx, kHeatSetpoint, static_cast<std::uint32_t>(static_cast<std::int32_t>(sp)));
        }
        ctx.tz_queue_key = "setpoint";
        return true;
    }
    std::uint32_t zone = 1, raw = 2000;
    kept(ctx, kZoneMode, zone);
    kept(ctx, kHeatSetpoint, raw);
    const auto sp = static_cast<std::int32_t>(raw);
    if (sp < -32768 || sp > 32767 || zone > 0xFF || out.size() < 10) return false;   // herdsman: INT16 / UINT8
    n = header(out, true, true, 0xE0);
    out[n++] = 0x00;                                   // operatingmode
    out[n++] = static_cast<std::uint8_t>(zone);        // zonemode
    out[n++] = static_cast<std::uint8_t>(sp & 0xFF);   // setpoint
    out[n++] = static_cast<std::uint8_t>((sp >> 8) & 0xFF);
    out[n++] = 0xFF;                                   // reserved
    return true;
}

// tzLocal.wiser_vact_calibrate_valve: the command only for "calibrate" (the hub's true: z2m's binary has it as the on
// word); any other value is queued too and sends nothing (it replaces a queued "calibrate").
bool tz_vact_calibrate(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                       RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (!ctx.tz_flush) { ctx.tz_queue_key = "calibrate_valve"; return true; }
    const bool on = in.type == ValueType::Bool ? in.b
                                               : in.type == ValueType::StringRef && in.str && !std::strcmp(in.str, "calibrate");
    if (!on || out.size() < 5) return false;
    n = header(out, true, true, 0xE2);
    (void)key;
    return true;
}

// tzLocal.wiser_vact_open_window_detection: {57363: value ? 4 : 0 (uint8), 57364: 600 (uint16)}.
bool tz_vact_open_window(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                         RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (!ctx.tz_flush) { ctx.tz_queue_key = "open_window_detection"; return true; }
    bool truthy = false;   // JS truthiness of the value
    switch (in.type) {
        case ValueType::Bool:      truthy = in.b; break;
        case ValueType::Uint:      truthy = in.u != 0; break;
        case ValueType::Int:       truthy = in.i != 0; break;
        case ValueType::Float:     truthy = in.f != 0 && !std::isnan(in.f); break;
        case ValueType::StringRef: truthy = in.str && in.str[0]; break;
        default: return false;
    }
    if (out.size() < 14) return false;
    n = header(out, false, true, 0x02);
    const std::uint8_t body[] = {0x13, 0xE0, 0x20, static_cast<std::uint8_t>(truthy ? 4 : 0), 0x14, 0xE0, 0x21, 0x58, 0x02};
    std::memcpy(out.data() + n, body, sizeof body);
    n += sizeof body;
    return true;
}

// tzLocal.wiser_sed_thermostat_local_temperature_calibration: localTemperatureCalibration = Math.round(value * 10),
// herdsman's -25..25 (refused when sent, as z2m's queued write fails).
bool tz_vact_calibration(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                         RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double d = 0;
    if (!js_number(in, d) || !std::isfinite(d)) return false;   // utils.assertNumber, at set time
    if (!ctx.tz_flush) { ctx.tz_queue_key = "local_temperature_calibration"; return true; }
    const double r = js_round(d * 10);
    if (r < -25 || r > 25 || out.size() < 7) return false;
    n = header(out, false, false, 0x02);
    out[n++] = 0x10; out[n++] = 0x00; out[n++] = 0x28;
    out[n++] = static_cast<std::uint8_t>(static_cast<std::int8_t>(r));
    return true;
}

// tzLocal.wiser_sed_thermostat_keypad_lockout: keypadLockout = getKey(keypadLockoutMode, value, value, Number) —
// the mode word's number, else the value as JS Number() has it (a word: 0); herdsman refuses above 5, Buffer below 0.
bool tz_vact_keypad(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (!ctx.tz_flush) { ctx.tz_queue_key = "keypad_lockout"; return true; }
    static constexpr const char* kModes[] = {"unlock", "lock1", "lock2", "lock3", "lock4", "lock5"};
    double v = -1;
    for (std::size_t i = 0; in.type == ValueType::StringRef && in.str && i < std::size(kModes); ++i)
        if (std::strcmp(in.str, kModes[i]) == 0) v = static_cast<double>(i);
    if (v < 0) {
        v = ::zhc::generic::js_coerce_decimal(in);
        if (std::isnan(v)) v = 0;
    }
    if (!(v >= 0 && v <= 5) || out.size() < 7) return false;
    n = header(out, false, false, 0x02);
    out[n++] = 0x01; out[n++] = 0x00; out[n++] = 0x30;
    out[n++] = static_cast<std::uint8_t>(v);   // a fraction truncated, as Buffer.writeUInt8
    return true;
}

constexpr TzConverter vact_tz(const char* key, std::uint16_t cluster, ToZigbeeFn fn, std::uint8_t src) {
    return TzConverter{.key = key, .cluster = cluster == 0x0204 ? "hvacUserInterfaceCfg" : "hvacThermostat",
                       .cluster_id = cluster, .command_id = 0x02, .fn = fn, .user_config = nullptr, .endpoint = 0,
                       .src_endpoint = src};
}
constexpr TzConverter kTzVactCalibration = vact_tz("local_temperature_calibration", 0x0201, tz_vact_calibration, kVactEp);
constexpr TzConverter kTzVactSetpoint    = vact_tz("occupied_heating_setpoint", 0x0201, tz_vact_setpoint, kVactEp);
constexpr TzConverter kTzVactZoneMode    = vact_tz("zone_mode", 0x0201, tz_vact_setpoint, kVactEp);
constexpr TzConverter kTzVactKeypad      = vact_tz("keypad_lockout", 0x0204, tz_vact_keypad, kVactEp);
constexpr TzConverter kTzVactCalibrate   = vact_tz("calibrate_valve", 0x0201, tz_vact_calibrate, kVactEp);
constexpr TzConverter kTzVactOpenWindow  = vact_tz("open_window_detection", 0x0201, tz_vact_open_window, 0);

// fzLocal.wiser_smart_thermostat, the EH-ZB-VACT part: keep the reported setpoint (herdsman keeps every reported
// attribute), send the queue, and the valve's manufacturer attributes.
bool fz_vact(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // What the custom read response answers with: setpoint, the setpoint limits, system mode (W6-H4 fix 1).
    static constexpr struct { const char* id; std::uint16_t attr; } kKeep[] = {
        {"18", kHeatSetpoint}, {"21", 0x0015}, {"22", 0x0016}, {"28", 0x001C}};
    for (const auto& k : kKeep)
        if (const Value* v = msg.payload.find(k.id); v && (v->type == ValueType::Int || v->type == ValueType::Uint))
            keep(ctx, k.attr, static_cast<std::uint32_t>(v->type == ValueType::Int ? v->i : static_cast<std::int64_t>(v->u)));
    ctx.flush_queue = true;
    bool any = false;
    if (const Value* v = msg.payload.find("57392"); v && v->type == ValueType::Uint && v->u <= 100)   // 0xE030
        any |= out.put("pi_heating_demand", *v);
    if (const Value* v = msg.payload.find("57360"); v && v->type == ValueType::Uint) {   // 0xE010
        const char* z = v->u == 1 ? "manual" : v->u == 2 ? "schedule" : v->u == 3 ? "energy_saver" : v->u == 6 ? "holiday" : nullptr;
        if (z) { Value s{}; s.type = ValueType::StringRef; s.str = z; any |= out.put("zone_mode", s); }
    }
    if (const Value* v = msg.payload.find("57393"); v && v->type == ValueType::Uint && v->u <= 5) {   // 0xE031
        static constexpr const char* kStatus[] = {"ongoing", "successful", "uncalibrated", "failed_e1", "failed_e2", "failed_e3"};
        Value s{}; s.type = ValueType::StringRef; s.str = kStatus[v->u];
        any |= out.put("valve_calibration_status", s);
        s.str = "idle";
        any |= out.put("calibrate_valve", s);
    }
    return any;
}
constexpr FzConverter kFzVact{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_vact },
    .user_config       = nullptr,
};

// wiserRtsInstallCustomReadResponse (z2m onEvent "start"): the valve reads hvacThermostat attributes of the hub.
// Answered from the hub's endpoint 11 with the request's TSN and manufacturer code (none when it had none), default
// response off: occupiedHeatingSetpoint (18), minHeatSetpointLimit (21), maxHeatSetpointLimit (22) as int16,
// systemMode (28) as enum8 -- each the value kept for the valve's endpoint 11 (reported, or set: herdsman keeps
// both, and configure keeps 2000, 700, 3000, 4: vact_configure); one not kept (before a configure) -> no answer --
// and 0xE010 (wiserSmartZoneMode, asked with or without a manufacturer code) as enum8, the kept zone mode or 1.
// 0xE010 comes first whatever the order asked (a JS object puts an integer key before the named ones); a name asked
// twice is answered once, in its first place. Any other attribute: no answer at all (customReadResponse returns
// false).
bool fz_vact_read(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    static constexpr struct { std::uint16_t attr; std::uint8_t type; } kNamed[] = {
        {kHeatSetpoint, 0x29}, {0x0015, 0x29}, {0x0016, 0x29}, {0x001C, 0x30}};
    if (!ctx.configure_cmd) return false;
    const auto& body = msg.raw_body;
    std::uint8_t named[std::size(kNamed)];
    std::size_t n_named = 0;
    bool zone = false;
    for (std::size_t i = 0; i + 1 < body.size(); i += 2) {
        const auto attr = static_cast<std::uint16_t>(body[i] | (body[i + 1] << 8));
        if (attr == kZoneMode) { zone = true; continue; }
        std::size_t k = 0;
        while (k < std::size(kNamed) && kNamed[k].attr != attr) ++k;
        if (k == std::size(kNamed)) return false;
        bool seen = false;
        for (std::size_t j = 0; j < n_named; ++j) seen |= named[j] == k;
        if (!seen) named[n_named++] = static_cast<std::uint8_t>(k);
    }
    if (!zone && !n_named) return false;
    std::uint8_t b[5 + std::size(kNamed) * 6];
    std::size_t n = 0;
    auto put = [&](std::uint16_t attr, std::uint8_t type, std::uint32_t v) {
        b[n++] = static_cast<std::uint8_t>(attr);
        b[n++] = static_cast<std::uint8_t>(attr >> 8);
        b[n++] = 0x00;   // SUCCESS
        b[n++] = type;
        b[n++] = static_cast<std::uint8_t>(v);
        if (type == 0x29) b[n++] = static_cast<std::uint8_t>(v >> 8);
    };
    std::uint32_t v = 0;
    if (zone) put(kZoneMode, 0x30, kept(ctx, kZoneMode, v) ? v : 1);
    for (std::size_t j = 0; j < n_named; ++j) {
        const auto& m = kNamed[named[j]];
        if (!kept(ctx, m.attr, v)) return false;   // z2m: typeof value === "number", else no answer at all
        put(m.attr, m.type, v);
    }
    return ctx.configure_cmd(ctx.device_index, msg.src_endpoint, 0x0201, 0x01, b, static_cast<std::uint8_t>(n),
                             kStepFlagProfileWide | kStepFlagServerToClient | kStepFlagDisableDefaultResponse |
                                 kStepFlagReplyTsn | kStepFlagSrcEndpoint11,
                             msg.manufacturer_specific ? msg.manufacturer_code : 0, msg.transaction_sequence);
}
constexpr FzConverter kFzVactRead{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = type_bit(MessageType::Read),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_vact_read },
    .user_config       = nullptr,
};

// fzLocal.wiser_smart_setpoint_command_client: the valve's own wiserSmartSetSetpoint (turned by hand) — keep and
// publish its setpoint.
bool fz_vact_setpoint_cmd(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.command_id != 0xE0 || msg.raw_body.size() < 4) return false;
    const auto sp = static_cast<std::int16_t>(msg.raw_body[2] | (msg.raw_body[3] << 8));
    keep(ctx, kHeatSetpoint, static_cast<std::uint32_t>(static_cast<std::int32_t>(sp)));
    Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(sp / 100.0);
    return out.put("occupied_heating_setpoint", v);
}
constexpr FzConverter kFzVactSetpointCmd{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0xE0,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_vact_setpoint_cmd },
    .user_config       = nullptr,
};

const FzConverter* const kFz_EER53000[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzHvacUserInterface,
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::schneider::kFzSchneiderThermostat,
    &kFzVact,
    &kFzVactSetpointCmd,
    &kFzVactRead,
};
const TzConverter* const kTz_EER53000[] = {
    &kTzVactCalibration, &kTzVactSetpoint, &kTzVactZoneMode, &kTzVactKeypad, &kTzVactCalibrate, &kTzVactOpenWindow,
};
constexpr const char* kModels_EER53000[] = { "EH-ZB-VACT" };

constexpr const char* kKeypad[]  = {"lock1", "unlock"};
constexpr const char* kCalib[]   = {"calibrate", "idle"};
constexpr const char* kStatus[]  = {"ongoing", "successful", "uncalibrated", "failed_e1", "failed_e2", "failed_e3"};
constexpr const char* kZone[]    = {"manual", "schedule", "energy_saver", "holiday"};
}  // namespace

// z2m's exposes, climate flat.
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"keypad_lockout", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", kKeypad, 2},
    {"calibrate_valve", ExposeType::Binary, Access::StateSet, nullptr, "Calibrates valve on next wakeup", kCalib, 2},
    {"valve_calibration_status", ExposeType::Enum, Access::State, nullptr, nullptr, kStatus, std::size(kStatus)},
    {"zone_mode", ExposeType::Enum, Access::StateSet, nullptr, "Icon shown on device displays", kZone, std::size(kZone)},
    {"open_window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Detect open window", nullptr, 0},
    {"window_open", ExposeType::Binary, Access::State, nullptr, "Open window detected by the valve", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 70, 300, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature",
     nullptr, 0, ExposeCategory::State, -50, 50, 1, 1},
    {"pi_heating_demand", ExposeType::Numeric, Access::State, "%", "Position of the valve (= demanded heat) where 0% is fully closed and 100% is fully open", nullptr, 0},
};

// z2m: reporting.bind(endpoint 11, coordinator endpoint 11, ["genBasic", "genPowerCfg", "hvacThermostat"]).
constexpr BindingSpec kBindings[] = { {11, 0x0000}, {11, 0x0001}, {11, 0x0201} };
// z2m: reporting.batteryVoltage {HOUR, MAX, 0} (+ read), thermostatTemperature / thermostatOccupiedHeatingSetpoint
// {0, HOUR, 10}, hvacUserInterfaceCfg keypadLockout {MINUTE, HOUR, 1}, all on endpoint 11 (W6-H4 fix 2). The read
// goes after the reporting rows (ZHAC runs every report before its steps; z2m reads right after batteryVoltage).
constexpr ReportingSpec kReports[] = {
    {11, 0x0001, 0x0020, 0x20, 3600, 65000, 0, 0},
    {11, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0},
    {11, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0},
    {11, 0x0204, 0x0001, 0x30, 60, 3600, 1, 0},
};
constexpr std::uint8_t kReadBattery[] = { 0x20, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 11, 0x0001, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0, 0x0000},
};
// z2m's configure keeps these on endpoint 11 (saveClusterAttributeKeyValue, every configure): the custom read
// response answers with them until the valve reports others. z2m keeps them before it binds, so a configure that
// fails later still has them: configure_first runs this before the binds (W6-H4 fix 3).
static void vact_configure(std::uint16_t, RuntimeContext& ctx) {
    keep(ctx, 0x0015, 700);
    keep(ctx, 0x0016, 3000);
    keep(ctx, kHeatSetpoint, 2000);
    keep(ctx, 0x001C, 4);
}

extern const PreparedDefinition kDef_EER53000{
    .zigbee_models=kModels_EER53000, .zigbee_models_count=sizeof(kModels_EER53000)/sizeof(kModels_EER53000[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EER53000", .vendor="Schneider",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EER53000, .from_zigbee_count=sizeof(kFz_EER53000)/sizeof(kFz_EER53000[0]),
    .to_zigbee=kTz_EER53000, .to_zigbee_count=sizeof(kTz_EER53000)/sizeof(kTz_EER53000[0]),
    .configure=&vact_configure, .on_event=nullptr,
.bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .default_endpoint=11,
    .bind_dst_endpoint=11,
    .configure_first=true,
};

}  // namespace zhc::devices::schneider
