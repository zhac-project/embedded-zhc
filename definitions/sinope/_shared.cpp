// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Shared Sinope (mfgcode 0x119C, "Sinope") manuSpecific runtime.
// z2m-source: zigbee-herdsman-converters/src/devices/sinope.ts
//             (no separate lib/sinope.ts — sinopeExtend lives inline).
// W6-T6a2: fzLocal.sinope / fzLocal.thermostat / tzLocal ported from v26.139.0 (attribute ids of its
// manuSpecificSinope custom cluster; the earlier ids 0x000A / 0x0050 / 0x0070 / 0x0080 / 0x0102 were not z2m's).

#include "definitions/sinope/_shared.hpp"
#include "definitions/_generic/_shared.hpp"   // ZclWriteSpec / tz_zcl_write_attr

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "zhc/runtime/dispatch.hpp"
#include "zhc/zcl/foundation.hpp"

namespace zhc::sinope {

namespace {

constexpr std::uint16_t kSinopeMfgCode = 0x119C;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;

// Emit helpers (pattern-matches lumi).
void emit_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out,
               const char* key, const char* label) {
    Value o{}; o.type = ValueType::StringRef; o.str = label;
    out.put(key, o);
}
void emit_uint(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out,
                const char* key, std::uint64_t u) {
    Value o{}; o.type = ValueType::Uint; o.u = u;
    out.put(key, o);
}
void emit_float(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, double d) {
    Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(d);
    out.put(key, o);
}
void emit_bool(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value o{}; o.type = ValueType::Bool; o.b = b;
    out.put(key, o);
}

// Look up an attribute by id-as-string (lumi convention).
const Value* attr(const DecodedMessage& msg, std::uint16_t id) {
    char buf[8];
    std::snprintf(buf, sizeof(buf), "%u", static_cast<unsigned>(id));
    return msg.payload.find(buf);
}
// The attribute as a number (signed attributes decode as Int).
bool num(const DecodedMessage& msg, std::uint16_t id, double& d) {
    const Value* v = attr(msg, id);
    if (!v) return false;
    if (v->type == ValueType::Uint) d = static_cast<double>(v->u);
    else if (v->type == ValueType::Int) d = static_cast<double>(v->i);
    else if (v->type == ValueType::Float) d = v->f;
    else if (v->type == ValueType::Bool) d = v->b ? 1.0 : 0.0;
    else return false;
    return true;
}

struct Label { std::int32_t raw; const char* label; };
template <std::size_t N>
const char* label_of(const Label (&t)[N], double raw) {
    for (const Label& l : t) if (static_cast<double>(l.raw) == raw) return l.label;
    return nullptr;   // z2m getFromLookup throws: the key is not published
}
template <std::size_t N>
void emit_lookup(const DecodedMessage& msg, std::uint16_t id, const Label (&t)[N], const char* key,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double d = 0;
    if (!num(msg, id, d)) return;
    if (const char* l = label_of(t, d)) emit_str(out, key, l);
}
void emit_div(const DecodedMessage& msg, std::uint16_t id, double div, const char* key,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double d = 0;
    if (num(msg, id, d)) emit_float(out, key, d / div);
}

constexpr Label kOffOn[] = {{0, "off"}, {1, "on"}};
constexpr Label kSecondScreen[] = {{0, "auto"}, {1, "setpoint"}, {2, "outdoor temp"}};
constexpr Label kFloorControl[] = {{1, "ambiant"}, {2, "floor"}};
constexpr Label kFloorSensor[] = {{0, "10k"}, {1, "12k"}};
constexpr Label kTimeFormat[] = {{0, "24h"}, {1, "12h"}};
constexpr Label kKeypad[] = {{0, "unlock"}, {1, "lock"}};
constexpr Label kAction[] = {{1, "up_clickdown"}, {2, "up_single"}, {3, "up_hold"}, {4, "up_double"},
                             {17, "down_clickdown"}, {18, "down_single"}, {19, "down_hold"}, {20, "down_double"}};
constexpr Label kOccupancy[] = {{0, "unoccupied"}, {1, "occupied"}};
constexpr Label kCycle[] = {{15, "15_sec"}, {300, "5_min"}, {600, "10_min"}, {900, "15_min"}, {1200, "20_min"},
                            {1800, "30_min"}, {65535, "off"}};
constexpr Label kBacklight[] = {{0, "on_demand"}, {1, "sensing"}, {2, "off"}};
constexpr Label kBacklightAlt[] = {{0, "on_demand"}, {1, "off"}, {2, "sensing"}};
constexpr Label kCtrlSeq[] = {{0, "cooling_only"}, {1, "cooling_with_reheat"}, {2, "heating_only"},
                              {3, "heating_with_reheat"}, {4, "cooling_and_heating_4-pipes"},
                              {5, "cooling_and_heating_4-pipes_with_reheat"}};
constexpr Label kSystemModes[] = {{0, "off"}, {1, "auto"}, {3, "cool"}, {4, "heat"}, {5, "emergency_heating"},
                                  {6, "precooling"}, {7, "fan_only"}, {8, "dry"}, {9, "sleep"}};

// ambiant_max / floor_min / floor_max: raw / 100, -32768 → "off".
void emit_limit(const DecodedMessage& msg, std::uint16_t id, const char* key, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double d = 0;
    if (!num(msg, id, d)) return;
    if (d == -32768.0) emit_str(out, key, "off");
    else emit_float(out, key, d / 100.0);
}

}  // namespace

// ── fz_sinope_manu_specific (cluster 0xFF01) = fzLocal.sinope ──────

bool fz_sinope_manu_specific(const DecodedMessage& msg,
                              const FzConverter&,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double d = 0;
    emit_lookup(msg, 0x0115, kOffOn, "gfci_status", out);
    emit_lookup(msg, 0x010C, kOffOn, "floor_limit_status", out);
    emit_lookup(msg, 0x0012, kSecondScreen, "second_display_mode", out);
    if (num(msg, 0x0011, d)) {
        emit_uint(out, "outdoor_temperature_timeout", static_cast<std::uint64_t>(d));
        emit_bool(out, "enable_outdoor_temperature", d != 12.0);   // z2m: 12 → OFF, else ON
    }
    emit_div(msg, 0x0010, 100.0, "thermostat_outdoor_temperature", out);
    if (num(msg, 0x0020, d)) emit_uint(out, "current_time_to_display", static_cast<std::uint64_t>(d));
    emit_lookup(msg, 0x0105, kFloorControl, "floor_control_mode", out);
    emit_limit(msg, 0x0108, "ambiant_max_heat_setpoint", out);
    emit_limit(msg, 0x0109, "floor_min_heat_setpoint", out);
    emit_limit(msg, 0x010A, "floor_max_heat_setpoint", out);
    emit_lookup(msg, 0x010B, kFloorSensor, "floor_temperature_sensor", out);
    emit_div(msg, 0x0107, 100.0, "floor_temperature", out);
    emit_div(msg, 0x010D, 100.0, "room_temperature", out);
    emit_lookup(msg, 0x0114, kTimeFormat, "time_format", out);
    if (num(msg, 0x0119, d)) emit_uint(out, "connected_load", static_cast<std::uint64_t>(d));
    if (num(msg, 0x0118, d)) {
        if (d == 65535.0) emit_str(out, "aux_connected_load", "disabled");
        else emit_uint(out, "aux_connected_load", static_cast<std::uint64_t>(d));
    }
    if (num(msg, 0x0128, d)) emit_bool(out, "pump_protection", d == 1.0);
    if (num(msg, 0x00A0, d)) emit_uint(out, "timer_seconds", static_cast<std::uint64_t>(d));
    if (num(msg, 0x0052, d)) emit_uint(out, "led_intensity_on", static_cast<std::uint64_t>(d));
    if (num(msg, 0x0053, d)) emit_uint(out, "led_intensity_off", static_cast<std::uint64_t>(d));
    if (num(msg, 0x0055, d)) emit_uint(out, "minimum_brightness", static_cast<std::uint64_t>(d));
    emit_lookup(msg, 0x0054, kAction, "action", out);
    emit_lookup(msg, 0x0002, kKeypad, "keypad_lockout", out);
    if (num(msg, 0x0076, d)) emit_uint(out, "low_water_temp_protection", static_cast<std::uint64_t>(d));
    emit_div(msg, 0x0071, 10.0, "eco_mode", out);
    return true;   // z2m's converter takes every manuSpecificSinope report
}

extern const FzConverter kFzSinopeManu{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificSinope",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_sinope_manu_specific },
    .user_config       = nullptr,
};

// ── fzLocal.thermostat (cluster 0x0201) ────────────────────────────

namespace {
bool fz_sinope_thermostat(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                          RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    emit_lookup(msg, 0x0400, kOccupancy, "thermostat_occupancy", out);
    emit_lookup(msg, 0x0401, kCycle, "main_cycle_output", out);
    if (self.user_config) emit_lookup(msg, 0x0402, kBacklightAlt, "backlight_auto_dim", out);
    else emit_lookup(msg, 0x0402, kBacklight, "backlight_auto_dim", out);
    emit_lookup(msg, 0x0404, kCycle, "aux_cycle_output", out);
    emit_div(msg, 0x0000, 100.0, "local_temperature", out);
    emit_div(msg, 0x0010, 10.0, "local_temperature_calibration", out);
    emit_div(msg, 0x0001, 100.0, "outdoor_temperature", out);
    emit_div(msg, 0x0012, 100.0, "occupied_heating_setpoint", out);
    emit_div(msg, 0x0014, 100.0, "unoccupied_heating_setpoint", out);
    emit_div(msg, 0x0011, 100.0, "occupied_cooling_setpoint", out);
    emit_div(msg, 0x0013, 100.0, "unoccupied_cooling_setpoint", out);
    emit_lookup(msg, 0x001B, kCtrlSeq, "control_sequence_of_operation", out);
    emit_lookup(msg, 0x001C, kSystemModes, "system_mode", out);
    double d = 0;
    if (num(msg, 0x0008, d)) {
        emit_uint(out, "pi_heating_demand", static_cast<std::uint64_t>(d));
        emit_str(out, "running_state", d >= 10.0 ? "heat" : "idle");
    }
    emit_div(msg, 0x0015, 100.0, "min_heat_setpoint_limit", out);
    emit_div(msg, 0x0016, 100.0, "max_heat_setpoint_limit", out);
    emit_div(msg, 0x0003, 100.0, "abs_min_heat_setpoint_limit", out);
    emit_div(msg, 0x0004, 100.0, "abs_max_heat_setpoint_limit", out);
    return true;
}
constexpr bool kAltBacklight = true;
constexpr FzConverter thermostat_fz(const void* cfg) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "hvacThermostat",
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fz_sinope_thermostat },
        .user_config       = cfg,
    };
}
}  // namespace

extern const FzConverter kFzSinopeThermostat = thermostat_fz(nullptr);
extern const FzConverter kFzSinopeThermostatAltBacklight = thermostat_fz(&kAltBacklight);
ZHC_FZ_IGNORE(kFzSinopeIgnoreTemperature, "msTemperatureMeasurement");

// ── tzLocal writers ─────────────────────────────────────────────────

namespace {

constexpr ZclWriteLookup kLookupKeypadLockout[] = {{"unlock", 0}, {"lock", 1}};
constexpr ZclWriteLookup kLookupTimeFormat[] = {{"24h", 0}, {"12h", 1}};
constexpr ZclWriteLookup kLookupSecondDisplayMode[] = {{"auto", 0}, {"setpoint", 1}, {"outdoor temp", 2}};
constexpr ZclWriteLookup kLookupOccupancy[] = {{"unoccupied", 0}, {"occupied", 1}};
constexpr ZclWriteLookup kLookupBacklight[] = {{"on_demand", 0}, {"sensing", 1}, {"off", 2}};
constexpr ZclWriteLookup kLookupBacklightAlt[] = {{"on_demand", 0}, {"off", 1}, {"sensing", 2}};
constexpr ZclWriteLookup kLookupFloorControlMode[] = {{"ambiant", 1}, {"floor", 2}};
constexpr ZclWriteLookup kLookupFloorSensor[] = {{"10k", 0}, {"12k", 1}};
constexpr ZclWriteLookup kLookupMainCycle[] = {{"15_sec", 15}, {"5_min", 300}, {"10_min", 600}, {"15_min", 900},
                                               {"20_min", 1200}, {"30_min", 1800}};
constexpr ZclWriteLookup kLookupAuxCycle[] = {{"off", 65535}, {"15_sec", 15}, {"5_min", 300}, {"10_min", 600},
                                              {"15_min", 900}, {"20_min", 1200}, {"30_min", 1800}};
#define ZHC_N(a) static_cast<std::uint8_t>(sizeof(a) / sizeof(a[0]))

constexpr ZclWriteSpec kSpecKeypadLockout{"keypad_lockout", 0x0002, 0x30, kSinopeMfgCode, kLookupKeypadLockout, ZHC_N(kLookupKeypadLockout)};
constexpr ZclWriteSpec kSpecTimeFormat{"time_format", 0x0114, 0x30, kSinopeMfgCode, kLookupTimeFormat, ZHC_N(kLookupTimeFormat)};
constexpr ZclWriteSpec kSpecSecondDisplayMode{"second_display_mode", 0x0012, 0x30, kSinopeMfgCode, kLookupSecondDisplayMode, ZHC_N(kLookupSecondDisplayMode)};
constexpr ZclWriteSpec kSpecOutdoorTemperature{"thermostat_outdoor_temperature", 0x0010, 0x29, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecOutdoorTempTimeout{"outdoor_temperature_timeout", 0x0011, 0x21, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecEnableOutdoor{"enable_outdoor_temperature", 0x0011, 0x21, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecConnectedLoad{"connected_load", 0x0119, 0x21, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecAuxConnectedLoad{"aux_connected_load", 0x0118, 0x21, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecEcoMode{"eco_mode", 0x0071, 0x28, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecFloorControlMode{"floor_control_mode", 0x0105, 0x30, kSinopeMfgCode, kLookupFloorControlMode, ZHC_N(kLookupFloorControlMode)};
constexpr ZclWriteSpec kSpecAmbiantMax{"ambiant_max_heat_setpoint", 0x0108, 0x29, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecFloorMin{"floor_min_heat_setpoint", 0x0109, 0x29, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecFloorMax{"floor_max_heat_setpoint", 0x010A, 0x29, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecFloorSensor{"floor_temperature_sensor", 0x010B, 0x30, kSinopeMfgCode, kLookupFloorSensor, ZHC_N(kLookupFloorSensor)};
constexpr ZclWriteSpec kSpecPumpProtection{"pump_protection", 0x0128, 0x20, kSinopeMfgCode, nullptr, 0};
constexpr ZclWriteSpec kSpecLowWaterTemp{"low_water_temp_protection", 0x0076, 0x20, kSinopeMfgCode, nullptr, 0};
// hvacThermostat (0x0201) attributes the custom cluster gives the Sinope code
constexpr ZclWriteSpec kSpecOccupancy{"thermostat_occupancy", 0x0400, 0x30, kSinopeMfgCode, kLookupOccupancy, ZHC_N(kLookupOccupancy)};
constexpr ZclWriteSpec kSpecMainCycleOutput{"main_cycle_output", 0x0401, 0x21, kSinopeMfgCode, kLookupMainCycle, ZHC_N(kLookupMainCycle)};
constexpr ZclWriteSpec kSpecBacklightAutoDim{"backlight_auto_dim", 0x0402, 0x30, kSinopeMfgCode, kLookupBacklight, ZHC_N(kLookupBacklight)};
constexpr ZclWriteSpec kSpecBacklightAutoDimAlt{"backlight_auto_dim", 0x0402, 0x30, kSinopeMfgCode, kLookupBacklightAlt, ZHC_N(kLookupBacklightAlt)};
constexpr ZclWriteSpec kSpecAuxCycleOutput{"aux_cycle_output", 0x0404, 0x21, kSinopeMfgCode, kLookupAuxCycle, ZHC_N(kLookupAuxCycle)};
#undef ZHC_N

// One attribute written with the wire integer `raw` (the spec's id / type / code).
bool write_raw(const ZclWriteSpec& s, std::string_view key, std::int64_t raw, const TzConverter& self,
               const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    Value v{}; v.type = ValueType::Int; v.i = raw;
    TzConverter c = self;
    c.user_config = &s;
    return ::zhc::generic::tz_zcl_write_attr(key, v, c, def, ctx, out, n);
}
// The number given; a decimal is taken as the decimal it was typed as (a float holds ~7 digits), so `v * 100`
// below is the double z2m computes.
bool number(const Value& in, double& d) {
    if (in.type == ValueType::Uint) d = static_cast<double>(in.u);
    else if (in.type == ValueType::Int) d = static_cast<double>(in.i);
    else if (in.type == ValueType::Float) {
        char b[32];
        std::snprintf(b, sizeof b, "%.7g", static_cast<double>(in.f));
        d = std::strtod(b, nullptr);
    } else return false;
    return std::isfinite(d);
}
// herdsman writes a fractional number cut toward zero (Buffer write of `v * 100`); outside the type it throws.
bool in_type(double d, std::uint8_t type) {
    switch (type) {
        case 0x20: return d >= 0 && d <= 255;
        case 0x21: return d >= 0 && d <= 65535;
        case 0x28: return d >= -128 && d <= 127;
        case 0x29: return d >= -32768 && d <= 32767;
        default: return false;
    }
}
bool write_number(const ZclWriteSpec& s, std::string_view key, double d, const TzConverter& self,
                  const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    d = std::trunc(d);
    if (!in_type(d, s.attr_type)) return false;
    return write_raw(s, key, static_cast<std::int64_t>(d), self, def, ctx, out, n);
}
bool iequal(std::string_view a, const char* b) {
    std::size_t i = 0;
    for (; i < a.size() && b[i]; ++i) {
        char ca = a[i], cb = b[i];
        if (ca >= 'A' && ca <= 'Z') ca = static_cast<char>(ca - 'A' + 'a');
        if (cb >= 'A' && cb <= 'Z') cb = static_cast<char>(cb - 'A' + 'a');
        if (ca != cb) return false;
    }
    return i == a.size() && b[i] == '\0';
}
// "ON" / "OFF" (any case) or a Bool; -1 for anything else.
int on_off(const Value& in) {
    if (in.type == ValueType::Bool) return in.b ? 1 : 0;
    if (in.type != ValueType::StringRef || !in.str) return -1;
    if (iequal(in.str, "on")) return 1;
    if (iequal(in.str, "off")) return 0;
    return -1;
}

// tzLocal.thermostat_outdoor_temperature: -99.5..99.5 → value * 100; z2m sends nothing outside.
bool tz_outdoor_temperature(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                            RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double d = 0;
    if (!number(in, d) || !(d >= -99.5 && d <= 99.5)) return false;
    return write_number(kSpecOutdoorTemperature, key, d * 100, self, def, ctx, out, n);
}
// tzLocal.outdoor_temperature_timeout: 30..64800 only.
bool tz_outdoor_timeout(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                        RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double d = 0;
    if (!number(in, d) || !(d >= 30 && d <= 64800)) return false;
    return write_number(kSpecOutdoorTempTimeout, key, d, self, def, ctx, out, n);
}
// tzLocal.enable_outdoor_temperature: on → timeout 10800, off → 12 (any case).
bool tz_enable_outdoor(std::string_view, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                       RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const int o = on_off(in);
    if (o < 0) return false;
    return write_raw(kSpecEnableOutdoor, "enable_outdoor_temperature", o ? 10800 : 12, self, def, ctx, out, n);
}
// tzLocal.eco_mode: value * 10 (int8; z2m's preset "disabled" -12.8 → -128).
bool tz_eco_mode(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                 RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double d = 0;
    if (!number(in, d)) return false;
    return write_number(kSpecEcoMode, key, d * 10, self, def, ctx, out, n);
}
// connected_load / aux_connected_load / low_water_temp_protection: the number as given.
bool tz_plain(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
              RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double d = 0;
    const auto* s = static_cast<const ZclWriteSpec*>(self.user_config);
    if (!s || !number(in, d)) return false;
    return write_number(*s, key, d, self, def, ctx, out, n);
}
// ambiant_max / floor_min / floor_max: [lo, hi] → value * 100, or "off" → -32768.
struct LimitSpec { const ZclWriteSpec* spec; double lo; double hi; };
constexpr LimitSpec kAmbiantMax{&kSpecAmbiantMax, 5, 36};
constexpr LimitSpec kFloorMin{&kSpecFloorMin, 5, 34};
constexpr LimitSpec kFloorMax{&kSpecFloorMax, 7, 36};
bool tz_limit(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
              RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* l = static_cast<const LimitSpec*>(self.user_config);
    if (!l) return false;
    if (in.type == ValueType::StringRef && in.str && std::strcmp(in.str, "off") == 0)
        return write_raw(*l->spec, key, -32768, self, def, ctx, out, n);
    double d = 0;
    if (!number(in, d) || !(d >= l->lo && d <= l->hi)) return false;
    return write_number(*l->spec, key, d * 100, self, def, ctx, out, n);
}
// tzLocal.pump_protection: on → 1, off → 255 (any case).
bool tz_pump_protection(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                        RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const int o = on_off(in);
    if (o < 0) return false;
    return write_raw(kSpecPumpProtection, key, o ? 1 : 255, self, def, ctx, out, n);
}

}  // namespace

#define ZHC_SINOPE_TZ(var, spec_ref, key_str, cluster_str, cluster_hex, fn_) \
    extern const TzConverter var{                                       \
        .key         = key_str,                                         \
        .cluster     = cluster_str,                                     \
        .cluster_id  = cluster_hex,                                     \
        .command_id  = 0x02,                                            \
        .fn          = fn_,                                             \
        .user_config = &spec_ref,                                       \
    };
#define ZHC_W ::zhc::generic::tz_zcl_write_attr

// manuSpecificSinope (0xFF01)
ZHC_SINOPE_TZ(kTzSinopeKeypadLockout,        kSpecKeypadLockout,        "keypad_lockout",                "manuSpecificSinope", 0xFF01, ZHC_W)
ZHC_SINOPE_TZ(kTzSinopeTimeFormat,           kSpecTimeFormat,           "time_format",                   "manuSpecificSinope", 0xFF01, ZHC_W)
ZHC_SINOPE_TZ(kTzSinopeSecondDisplayMode,    kSpecSecondDisplayMode,    "second_display_mode",           "manuSpecificSinope", 0xFF01, ZHC_W)
ZHC_SINOPE_TZ(kTzSinopeOutdoorTemperature,   kSpecOutdoorTemperature,   "thermostat_outdoor_temperature","manuSpecificSinope", 0xFF01, tz_outdoor_temperature)
ZHC_SINOPE_TZ(kTzSinopeOutdoorTempTimeout,   kSpecOutdoorTempTimeout,   "outdoor_temperature_timeout",   "manuSpecificSinope", 0xFF01, tz_outdoor_timeout)
ZHC_SINOPE_TZ(kTzSinopeEnableOutdoorTemperature, kSpecEnableOutdoor,    "enable_outdoor_temperature",    "manuSpecificSinope", 0xFF01, tz_enable_outdoor)
ZHC_SINOPE_TZ(kTzSinopeConnectedLoad,        kSpecConnectedLoad,        "connected_load",                "manuSpecificSinope", 0xFF01, tz_plain)
ZHC_SINOPE_TZ(kTzSinopeAuxConnectedLoad,     kSpecAuxConnectedLoad,     "aux_connected_load",            "manuSpecificSinope", 0xFF01, tz_plain)
ZHC_SINOPE_TZ(kTzSinopeLowWaterTempProtection, kSpecLowWaterTemp,       "low_water_temp_protection",     "manuSpecificSinope", 0xFF01, tz_plain)
ZHC_SINOPE_TZ(kTzSinopeEcoMode,              kSpecEcoMode,              "eco_mode",                      "manuSpecificSinope", 0xFF01, tz_eco_mode)
ZHC_SINOPE_TZ(kTzSinopeFloorControlMode,     kSpecFloorControlMode,     "floor_control_mode",            "manuSpecificSinope", 0xFF01, ZHC_W)
ZHC_SINOPE_TZ(kTzSinopeAmbiantMaxHeatSetpoint, kAmbiantMax,             "ambiant_max_heat_setpoint",     "manuSpecificSinope", 0xFF01, tz_limit)
ZHC_SINOPE_TZ(kTzSinopeFloorMinHeatSetpoint, kFloorMin,                 "floor_min_heat_setpoint",       "manuSpecificSinope", 0xFF01, tz_limit)
ZHC_SINOPE_TZ(kTzSinopeFloorMaxHeatSetpoint, kFloorMax,                 "floor_max_heat_setpoint",       "manuSpecificSinope", 0xFF01, tz_limit)
ZHC_SINOPE_TZ(kTzSinopeFloorTemperatureSensor, kSpecFloorSensor,        "floor_temperature_sensor",      "manuSpecificSinope", 0xFF01, ZHC_W)
ZHC_SINOPE_TZ(kTzSinopePumpProtection,       kSpecPumpProtection,       "pump_protection",               "manuSpecificSinope", 0xFF01, tz_pump_protection)

// hvacThermostat (0x0201)
ZHC_SINOPE_TZ(kTzSinopeOccupancy,            kSpecOccupancy,            "thermostat_occupancy",          "hvacThermostat",     0x0201, ZHC_W)
ZHC_SINOPE_TZ(kTzSinopeMainCycleOutput,      kSpecMainCycleOutput,      "main_cycle_output",             "hvacThermostat",     0x0201, ZHC_W)
ZHC_SINOPE_TZ(kTzSinopeBacklightAutoDim,     kSpecBacklightAutoDim,     "backlight_auto_dim",            "hvacThermostat",     0x0201, ZHC_W)
ZHC_SINOPE_TZ(kTzSinopeBacklightAutoDimAlt,  kSpecBacklightAutoDimAlt,  "backlight_auto_dim",            "hvacThermostat",     0x0201, ZHC_W)
ZHC_SINOPE_TZ(kTzSinopeAuxCycleOutput,       kSpecAuxCycleOutput,       "aux_cycle_output",              "hvacThermostat",     0x0201, ZHC_W)

#undef ZHC_W
#undef ZHC_SINOPE_TZ

// ── TH1300ZB / TH1400ZB floor / room temperature refresh ───────────

namespace {
// floorTemperature / roomTemperature (0xFF01 0x0107 / 0x010D) cannot be
// reported, so a localTemp report triggers a read of both (z2m
// fzLocal.thermostat on TH1300ZB / TH1400ZB). Publishes nothing itself.
bool fz_sinope_floor_room_refresh(const DecodedMessage& msg, const FzConverter&,
                                  const PreparedDefinition&, RuntimeContext& ctx,
                                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    if (!msg.payload.find("0") || !ctx.configure_read) return false;
    ctx.configure_read(ctx.device_index, msg.src_endpoint ? msg.src_endpoint : 1, 0xFF01,
                       kSinopeFloorRoomAttrs, 2, 0x119C);
    return false;
}
}  // namespace

extern const FzConverter kFzSinopeFloorRoomRefresh{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = type_bit(MessageType::AttributeReport),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_sinope_floor_room_refresh },
    .user_config       = nullptr,
};
// ── Sinopé water-valve (VA42xx) position / state ──────────────────────
//
// z2m-source: converters/fromZigbee.ts cover_position_via_brightness /
//             cover_state_via_onoff, converters/toZigbee.ts
//             cover_via_brightness.

namespace {

// genLevelCtrl currentLevel (0-255) → position percent (0-100), rounded.
int level_to_position(std::uint64_t level) {
    if (level > 255) level = 255;
    // mapNumberRange(level, 0, 255, 0, 100) with round-to-nearest.
    return static_cast<int>((level * 100 + 127) / 255);
}

bool fz_sinope_valve_position(const DecodedMessage& msg,
                               const FzConverter&,
                               const PreparedDefinition&,
                               RuntimeContext&,
                               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");  // attr 0x0000 currentLevel
    if (!v || v->type != ValueType::Uint) return false;
    const int position = level_to_position(v->u);
    emit_uint(out, "position", static_cast<std::uint64_t>(position));
    emit_str(out, "state", position > 0 ? "OPEN" : "CLOSE");
    return true;
}

bool fz_sinope_valve_state(const DecodedMessage& msg,
                            const FzConverter&,
                            const PreparedDefinition&,
                            RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");  // attr 0x0000 onOff
    if (!v) return false;
    bool on;
    if (v->type == ValueType::Bool)      on = v->b;
    else if (v->type == ValueType::Uint) on = v->u != 0;
    else return false;
    emit_str(out, "state", on ? "OPEN" : "CLOSE");
    return true;
}

}  // namespace

extern const FzConverter kFzSinopeValvePosition{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_sinope_valve_position },
    .user_config       = nullptr,
};

extern const FzConverter kFzSinopeValveState{
    .family            = FrameFamily::Zcl,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_sinope_valve_state },
    .user_config       = nullptr,
};

namespace {

// Case-insensitive equality for short ASCII command words.
bool ieq(std::string_view a, const char* b) {
    std::size_t i = 0;
    for (; i < a.size() && b[i]; ++i) {
        char ca = a[i], cb = b[i];
        if (ca >= 'A' && ca <= 'Z') ca = static_cast<char>(ca - 'A' + 'a');
        if (cb >= 'A' && cb <= 'Z') cb = static_cast<char>(cb - 'A' + 'a');
        if (ca != cb) return false;
    }
    return i == a.size() && b[i] == '\0';
}

// Write valve `position` (0-100) or `state` (open|close|stop) through
// genLevelCtrl. Mirrors z2m `tz.cover_via_brightness` (key ["position",
// "state"]): numeric / open / close → moveToLevelWithOnOff (cmd 0x04)
// with level mapped 0-100 → 0-255 (open=255, close=0); stop → genLevelCtrl
// stop (cmd 0x03). Wildcard key — the fn decides which keys it honours.
bool tz_sinope_valve_position(std::string_view key, const Value& input,
                               const TzConverter&,
                               const PreparedDefinition&, RuntimeContext&,
                               std::span<std::uint8_t> out_frame,
                               std::size_t& out_size) {
    out_size = 0;

    bool is_stop = false;
    std::uint64_t pct = 0;

    if (key == "position") {
        if (input.type == ValueType::Uint)      pct = input.u;
        else if (input.type == ValueType::Int)  pct = input.i < 0 ? 0
                                                      : static_cast<std::uint64_t>(input.i);
        else return false;
    } else if (key == "state") {
        if (input.type != ValueType::StringRef || !input.str) return false;
        const std::string_view s{input.str};
        if      (ieq(s, "open"))  pct = 100;
        else if (ieq(s, "close")) pct = 0;
        else if (ieq(s, "stop"))  is_stop = true;
        else return false;
    } else {
        return false;
    }

    if (is_stop) {
        if (out_frame.size() < 3) return false;
        out_frame[0] = 0x11;  // fc: client→server, disable default rsp
        out_frame[1] = 0x00;  // TSN — adapter patches
        out_frame[2] = 0x03;  // genLevelCtrl stop
        out_size = 3;
        return true;
    }

    if (pct > 100) pct = 100;
    if (out_frame.size() < 6) return false;
    const std::uint8_t level = static_cast<std::uint8_t>((pct * 255 + 50) / 100);
    out_frame[0] = 0x11;     // fc: client→server, disable default rsp
    out_frame[1] = 0x00;     // TSN — adapter patches
    out_frame[2] = 0x04;     // moveToLevelWithOnOff
    out_frame[3] = level;
    out_frame[4] = 0x00;     // transition time LSB
    out_frame[5] = 0x00;     // transition time MSB
    out_size = 6;
    return true;
}

}  // namespace

extern const TzConverter kTzSinopeValvePosition{
    .key         = nullptr,  // claims "position" + "state" (open|close|stop)
    .cluster     = "genLevelCtrl",
    .cluster_id  = 0x0008,
    .command_id  = 0x04,     // moveToLevelWithOnOff (stop path writes 0x03 in-frame)
    .fn          = tz_sinope_valve_position,
    .user_config = nullptr,
};

// ── Sinopé tank-level monitor (LM4110ZB) ──────────────────────────────
//
// z2m-source: sinope.ts fzLocal.tank_level. genAnalogInput presentValue
// (attr 0x0055) is a dial angle; map to 0-100 % via the fixed gauge
// calibration. presentValue == -1 → empty (0 %).

namespace {

bool fz_sinope_tank_level(const DecodedMessage& msg,
                           const FzConverter&,
                           const PreparedDefinition&,
                           RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");  // attr 0x0055 presentValue
    if (!v) return false;
    double x;
    if (v->type == ValueType::Float)     x = static_cast<double>(v->f);
    else if (v->type == ValueType::Int)  x = static_cast<double>(v->i);
    else if (v->type == ValueType::Uint) x = static_cast<double>(v->u);
    else return false;

    double pct;
    if (x == -1.0) {
        pct = 0.0;
    } else {
        constexpr double xMin = 110.0, xMax = 406.0, delta = 46.0;
        if (delta <= x && x <= 70.0) x = delta;
        if (0.0 <= x && x <= delta)  x = x + 360.0;
        const double y = (x - xMin) / (xMax - xMin);
        constexpr double lowerLimit = 10.0, upperLimit = 80.0;
        pct = y * (upperLimit - lowerLimit) + lowerLimit;
    }
    Value o{}; o.type = ValueType::Float;
    o.f = static_cast<float>(pct);
    out.put("tank_level", o);
    return true;
}

}  // namespace

extern const FzConverter kFzSinopeTankLevel{
    .family            = FrameFamily::Zcl,
    .cluster           = "genAnalogInput",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_sinope_tank_level },
    .user_config       = nullptr,
};

// ── led_intensity_on / _off (W6-T4b fix round 1) ──────────────────────
namespace {
constexpr ::zhc::generic::ZclWriteSpec kSpecLedIntensityOn{"led_intensity_on", 0x0052, 0x20, 0x119C};
constexpr ::zhc::generic::ZclWriteSpec kSpecLedIntensityOff{"led_intensity_off", 0x0053, 0x20, 0x119C};
// z2m: `if (value >= 0 && value <= 100)` before the write; anything else is not sent.
bool tz_led_intensity(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                      RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double v = 0;
    if (in.type == ValueType::Uint) v = static_cast<double>(in.u);
    else if (in.type == ValueType::Int) v = static_cast<double>(in.i);
    else if (in.type == ValueType::Float) v = in.f;
    else return false;
    if (!(v >= 0.0 && v <= 100.0)) return false;
    return ::zhc::generic::tz_zcl_write_attr(key, in, self, def, ctx, out, n);
}
}  // namespace
extern const TzConverter kTzSinopeLedIntensityOn{.key = "led_intensity_on", .cluster = "manuSpecificSinope",
    .cluster_id = 0xFF01, .command_id = 0x02, .fn = tz_led_intensity, .user_config = &kSpecLedIntensityOn};
extern const TzConverter kTzSinopeLedIntensityOff{.key = "led_intensity_off", .cluster = "manuSpecificSinope",
    .cluster_id = 0xFF01, .command_id = 0x02, .fn = tz_led_intensity, .user_config = &kSpecLedIntensityOff};

}  // namespace zhc::sinope
