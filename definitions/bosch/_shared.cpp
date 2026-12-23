// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared bosch converters.
//
// z2m-source: zigbee-herdsman-converters/src/lib/bosch.ts
//
// Bosch uses ZCL manufacturer-specific extensions on standard clusters
// (mostly hvacThermostat 0x0201 + hvacUserInterfaceCfg 0x0204) plus a
// few wholly custom clusters (boschEnergyDevice 0xFCA0,
// boschDoorWindowContactCluster 0xFCAD, boschWaterAlarm 0xFCAC,
// twinguardSmokeDetector 0xE000, …). Mfgcode = 0x1209
// (ROBERT_BOSCH_GMBH).
#include <algorithm>
#include <cstring>
#include <span>
#include <string_view>
#include "definitions/bosch/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <cmath>
#include <cstdio>

namespace zhc::devices::bosch {

// ── Light bundle (kept for ABI compatibility — see header) ──────────
const ::zhc::FzConverter* const kFzBoschLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
};
static_assert(kFzBoschLightCount == std::size(kFzBoschLight));
const ::zhc::TzConverter* const kTzBoschLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
};
static_assert(kTzBoschLightCount == std::size(kTzBoschLight));
const ::zhc::Expose kExposesBoschLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr,  nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr,  nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired",  nullptr, nullptr, 0 },
};
static_assert(kExposesBoschLightCount == std::size(kExposesBoschLight));
const ::zhc::BindingSpec kBindingsBoschLight[] = {
    { 1, 0x0006 }, { 1, 0x0008 }, { 1, 0x0300 },
};
static_assert(kBindingsBoschLightCount == std::size(kBindingsBoschLight));

// ── IAS battery sensor bundle ───────────────────────────────────────
const ::zhc::FzConverter* const kFzBoschIasBattery[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasZone,
};
static_assert(kFzBoschIasBatteryCount == std::size(kFzBoschIasBattery));
const ::zhc::Expose kExposesBoschIasBattery[] = {
    { "battery",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "voltage",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "battery_low", ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "alarm",       ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "tamper",      ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
};
static_assert(kExposesBoschIasBatteryCount == std::size(kExposesBoschIasBattery));
const ::zhc::BindingSpec kBindingsBoschIasBattery[] = {
    { 1, 0x0001 },  // genPowerCfg
    { 1, 0x0500 },  // ssIasZone
};
static_assert(kBindingsBoschIasBatteryCount == std::size(kBindingsBoschIasBattery));

// ── Typed IAS-zone sensor bundles ───────────────────────────────────
// The generic `kFzIasZone` above emits a bare `alarm` (zoneStatus bit 0).
// z2m's Bosch security sensors expose the *semantic* key for their zone
// type instead — `contact` (door/window), `occupancy` (motion) and
// `water_leak` (water alarm). Wire the zone-type-specific converters so
// the runtime emits the same key z2m does (bit 0 → semantic key, bit 2 →
// tamper, bit 3 → battery_low). genPowerCfg battery rides alongside.
// z2m-source: bosch.ts reportContactState / tamperAndOccupancyAlarm /
// waterAndTamperAlarm.

// Door/window contact (BSEN-C2 / BSEN-CV / BSEN-C2D) — zoneStatus bit 0
// → `contact`.
const ::zhc::FzConverter* const kFzBoschContact[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasContactAlarm,
};
static_assert(kFzBoschContactCount == std::size(kFzBoschContact));
const ::zhc::Expose kExposesBoschContact[] = {
    { "battery",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "voltage",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "battery_low", ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "contact",     ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "tamper",      ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
};
static_assert(kExposesBoschContactCount == std::size(kExposesBoschContact));

// Motion detector (BSEN-M / ISW-ZPR1-WP13 / RADION TriTech ZB) —
// zoneStatus bit 0 → `occupancy`.
const ::zhc::FzConverter* const kFzBoschMotion[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasMotionAlarm,
};
static_assert(kFzBoschMotionCount == std::size(kFzBoschMotion));
const ::zhc::Expose kExposesBoschMotion[] = {
    { "battery",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "voltage",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "battery_low", ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "occupancy",   ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "tamper",      ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
};
static_assert(kExposesBoschMotionCount == std::size(kExposesBoschMotion));

// Water alarm (BSEN-W / BSD-2, both `RBSH-WS`/`RBSH-SD` "Water alarm"
// in z2m) — zoneStatus bit 0 → `water_leak`.
const ::zhc::FzConverter* const kFzBoschWaterLeak[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasWaterLeakAlarm,
};
static_assert(kFzBoschWaterLeakCount == std::size(kFzBoschWaterLeak));
const ::zhc::Expose kExposesBoschWaterLeak[] = {
    { "battery",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "voltage",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "battery_low", ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "water_leak",  ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "tamper",      ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
};
static_assert(kExposesBoschWaterLeakCount == std::size(kExposesBoschWaterLeak));

// Smoke alarm (BSD-2, RBSH-SD-ZB-EU "Smoke alarm II") — zoneStatus bit 0
// → `smoke`. z2m's `smokeAlarmAndButtonPushes` rides the IAS zone state;
// the button-pushes + broadcast/test commands are manuSpec extras.
const ::zhc::FzConverter* const kFzBoschSmoke[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasSmokeAlarm,
};
static_assert(kFzBoschSmokeCount == std::size(kFzBoschSmoke));
const ::zhc::Expose kExposesBoschSmoke[] = {
    { "battery",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "voltage",     ::zhc::ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "battery_low", ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "smoke",       ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "tamper",      ::zhc::ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
};
static_assert(kExposesBoschSmokeCount == std::size(kExposesBoschSmoke));

// ── Smart-plug bundle ───────────────────────────────────────────────
const ::zhc::FzConverter* const kFzBoschPlug[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,   // m.electricityMeter cluster "both": activePower (W6-T3b)
    &::zhc::generic::kFzMetering,
    &kFzBoschAutoOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
static_assert(kFzBoschPlugCount == std::size(kFzBoschPlug));
const ::zhc::TzConverter* const kTzBoschPlug[] = {
    &::zhc::generic::kTzOnOff,
    &kTzBoschAutoOffEnabled,
    &kTzBoschAutoOffTime,
    &::zhc::generic::kTzPowerOnBehavior1,
};
static_assert(kTzBoschPlugCount == std::size(kTzBoschPlug));
const ::zhc::Expose kExposesBoschPlug[] = {
    { "state",   ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr,  nullptr, nullptr, 0 },
    { "energy",  ::zhc::ExposeType::Numeric, ::zhc::Access::State,    "kWh",    nullptr, nullptr, 0 },
    { "power",   ::zhc::ExposeType::Numeric, ::zhc::Access::State,    "W",      nullptr, nullptr, 0 },
    kExposeBoschAutoOffEnabled,
    kExposeBoschAutoOffTime,
    ::zhc::generic::kExposePowerOnBehavior,
};
static_assert(kExposesBoschPlugCount == std::size(kExposesBoschPlug));
const ::zhc::BindingSpec kBindingsBoschPlug[] = {
    { 1, 0x0006 },  // genOnOff
    { 1, 0xFCA0 },  // boschEnergyDevice (auto-off)
    { 0, 0x0B04 },  // haElectricalMeasurement, every endpoint with it (m.electricityMeter; optional rows, W6-T3b)
    { 0, 0x0702 },  // seMetering, as above
};
static_assert(kBindingsBoschPlugCount == std::size(kBindingsBoschPlug));

// ── twinguardSmokeDetector 0xE000 sensitivity (attr 0x4003 UINT16, mfg 0x1209) ──
namespace {
constexpr ::zhc::generic::ZclWriteSpec kSpecTwinguardSensitivity{"sensitivity", 0x4003, 0x21, 0x1209, nullptr, 0};
}  // namespace
extern const ::zhc::TzConverter kTzBoschTwinguardSensitivity{
    .key = "sensitivity", .cluster = "twinguardSmokeDetector", .cluster_id = 0xE000, .command_id = 0x02,
    .fn = &::zhc::generic::tz_zcl_write_attr, .user_config = &kSpecTwinguardSensitivity};

// ── Bosch thermostats BTH-RA / BTH-RM / BTH-RM230Z (lib/bosch.ts boschThermostatExtend, W6-T6a) ──
// The custom hvacThermostat / hvacUserInterfaceCfg attributes carry the 0x1209 code (ROBERT_BOSCH_GMBH) in z2m's
// custom clusters: decoded only from frames with it, written with it. keypadLockout (child_lock) is standard.
namespace {
namespace g = ::zhc::generic;
constexpr std::uint16_t kBoschMfg = 0x1209;
#define LK(t) t, static_cast<std::uint8_t>(sizeof(t) / sizeof(t[0]))
constexpr g::ZclWriteLookup kLkOperating[] = { {"schedule", 0}, {"manual", 1}, {"pause", 5} };
constexpr g::ZclWriteLookup kLkOnOff[] = { {"ON", 1}, {"OFF", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kLkValveType[] = { {"normally_closed", 0}, {"normally_open", 1} };
constexpr g::ZclWriteLookup kLkCableSensor[] = { {"not_used", 0x00}, {"cable_sensor_without_regulation", 0xB0},
                                                 {"cable_sensor_with_regulation", 0xB1} };
constexpr g::ZclWriteLookup kLkHeaterType[] = { {"underfloor_heating", 0}, {"radiator", 2}, {"central_heating", 1},
                                                {"manual_control", 3} };
constexpr g::ZclWriteLookup kLkAdapt[] = { {"none", 0}, {"ready_to_calibrate", 1}, {"calibration_in_progress", 2},
                                           {"error", 3}, {"success", 4} };
constexpr g::ZclWriteLookup kLkOrientation[] = { {"standard_arrangement", 0}, {"rotated_by_180_degrees", 1} };
constexpr g::ZclWriteLookup kLkDisplayed[] = { {"set_temperature", 0}, {"measured_temperature", 1} };
constexpr g::ZclWriteLookup kLkActivityLed[] = { {"off", 0}, {"auto", 1}, {"on", 2} };
constexpr g::ZclWriteLookup kLkLock[] = { {"LOCK", 1}, {"UNLOCK", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kLkHumidityLed[] = { {"ON", 7}, {"OFF", 6}, {"true", 7}, {"false", 6} };

constexpr g::ZclAttrRow kThermoRows[] = {
    {0x4007, "operating_mode", 1, LK(kLkOperating)},
    {0x4042, "window_detection", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x4043, "boost_heating", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x4040, "remote_temperature", 100},
    {0x4052, "cable_sensor_temperature", 100},
    {0x4060, "valve_type", 1, LK(kLkValveType)},
    {0x4062, "cable_sensor_mode", 1, LK(kLkCableSensor)},
    {0x4063, "heater_type", 1, LK(kLkHeaterType)},
    {0x4022, "valve_adapt_status", 1, LK(kLkAdapt)},
    {0x5010, "automatic_valve_adapt", 1, nullptr, 0, g::kZclAttrFlagBool},
};
constexpr g::ZclAttrMap kThermoMap{ kThermoRows, sizeof(kThermoRows) / sizeof(kThermoRows[0]), kBoschMfg };
constexpr g::ZclAttrRow kUiRows[] = {
    {0x403A, "display_switch_on_duration"},
    {0x400B, "display_orientation", 1, LK(kLkOrientation)},
    {0x4039, "displayed_temperature", 1, LK(kLkDisplayed)},
    {0x4033, "activity_led", 1, LK(kLkActivityLed)},
};
constexpr g::ZclAttrMap kUiMap{ kUiRows, sizeof(kUiRows) / sizeof(kUiRows[0]), kBoschMfg };

bool coded(const DecodedMessage& msg) { return msg.manufacturer_specific && msg.manufacturer_code == kBoschMfg; }
bool raw_of(const Value* v, std::int64_t& r) {
    if (!v) return false;
    if (v->type == ValueType::Uint) { r = static_cast<std::int64_t>(v->u); return true; }
    if (v->type == ValueType::Int) { r = v->i; return true; }
    return false;
}

// errorState (bitmap8): 0 → "ok", else the set bits as "E01 - E03 …". z2m's cluster types it BITMAP8, so only its
// 8 bits are read whatever type the frame carries; every append is clamped to the buffer.
bool fz_bosch_error_state(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::int64_t r = 0;
    if (!coded(msg) || !raw_of(msg.payload.find("20480"), r)) return false;
    const unsigned bits = static_cast<unsigned>(r) & 0xFFu;
    char t[48];   // "E01 - … - E08" = 45
    std::size_t n = 0;
    auto add = [&](const char* s) {
        const int w = std::snprintf(t + n, sizeof t - n, "%s%s", n ? " - " : "", s);
        if (w > 0) n = std::min(n + static_cast<std::size_t>(w), sizeof t - 1);
    };
    if (bits == 0) add("ok");
    for (int b = 0; b < 8; ++b) {
        if (!((bits >> b) & 1)) continue;
        char e[4];
        std::snprintf(e, sizeof e, "E%02d", b + 1);
        add(e);
    }
    const char* s = ctx.alloc_str(t, n);
    if (!s) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put("error_state", o);
}
// customHeatingDemand + customRunningState (BTH-RA): heatingDemand → pi_heating_demand, running_state heat when > 0.
bool fz_bosch_heating_demand(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::int64_t r = 0;
    if (!coded(msg) || !raw_of(msg.payload.find("16416"), r)) return false;
    Value p{}; p.type = ValueType::Uint; p.u = static_cast<std::uint64_t>(r);
    Value s{}; s.type = ValueType::StringRef; s.str = r > 0 ? "heat" : "idle";
    return out.put("pi_heating_demand", p) | out.put("running_state", s);
}
// humidityAlarmLed (BTH-RM230Z): ON only for 0x07.
bool fz_bosch_humidity_led(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::int64_t r = 0;
    if (!coded(msg) || !raw_of(msg.payload.find("16419"), r)) return false;
    Value o{}; o.type = ValueType::Bool; o.b = r == 7;
    return out.put("humidity_alarm_led", o);
}
// childLock (keypadLockout, standard: LOCK = 1) and displayBrightness (scale 0.1: raw × 10).
bool fz_bosch_ui(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    std::int64_t r = 0;
    if (raw_of(msg.payload.find("1"), r)) {
        Value o{}; o.type = ValueType::Bool; o.b = r == 1;
        any |= out.put("child_lock", o);
    }
    if (coded(msg) && raw_of(msg.payload.find("16443"), r)) {
        Value o{}; o.type = ValueType::Uint; o.u = static_cast<std::uint64_t>(r) * 10;
        any |= out.put("display_brightness", o);
    }
    return any;
}

constexpr FzConverter bosch_fz(const char* cluster, ::zhc::FromZigbeeFn fn) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = cluster,
        .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
        .fn = {.zcl_fn = fn}, .user_config = nullptr};
}

bool kept_is(RuntimeContext& ctx, const char* key, const char* want, bool& kept) {
    char b[48];
    kept = ctx.state_text && ctx.state_text(ctx.device_index, key, b, sizeof b);
    return kept && std::strcmp(b, want) == 0;
}

// boostHeating convertSet: ON refused while the kept system_mode is not heat or the kept heater_type is not
// radiator (z2m throws); then a plain write.
bool tz_bosch_boost(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                    RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& size) {
    const Value v = binary_input(in);
    const bool on = (v.type == ValueType::StringRef && v.str && std::strcmp(v.str, "ON") == 0) ||
                    (v.type == ValueType::Bool && v.b);
    if (on) {
        bool kept = false;
        if (!kept_is(ctx, "system_mode", "heat", kept) && kept) return false;
        if (!kept_is(ctx, "heater_type", "radiator", kept) && kept) return false;
    }
    return g::tz_zcl_write_attr(key, in, self, def, ctx, out, size);
}
// displayBrightness convertSet (m.numeric scale 0.1): Math.round(value × 0.1) into an ENUM8 (55 → 6).
bool tz_bosch_brightness(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                         RuntimeContext&, std::span<std::uint8_t> out, std::size_t& size) {
    double v = 0;
    if (in.type == ValueType::Float) v = in.f;
    else if (in.type == ValueType::Uint) v = static_cast<double>(in.u);
    else if (in.type == ValueType::Int) v = static_cast<double>(in.i);
    else return false;
    v = std::floor(v * 0.1 + 0.5);
    if (!(v >= 0 && v <= 255) || out.size() < 9) return false;
    const std::uint8_t f[] = {0x14, kBoschMfg & 0xFF, kBoschMfg >> 8, 0x00, 0x02, 0x3B, 0x40, 0x30, static_cast<std::uint8_t>(v)};
    std::memcpy(out.data(), f, sizeof f);
    size = sizeof f;
    return true;
}
// valveAdaptation convertSet (valve_adapt_process): calibrateValve 0x41 (code 0x1209) when the kept
// valve_adapt_status is ready_to_calibrate or error, refused otherwise (z2m throws).
bool tz_bosch_adapt(std::string_view, const Value&, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                    std::span<std::uint8_t> out, std::size_t& size) {
    bool kept = false;
    if (!kept_is(ctx, "valve_adapt_status", "ready_to_calibrate", kept) && !kept_is(ctx, "valve_adapt_status", "error", kept))
        return false;
    if (out.size() < 5) return false;
    const std::uint8_t f[] = {0x05, kBoschMfg & 0xFF, kBoschMfg >> 8, 0x00, 0x41};
    std::memcpy(out.data(), f, sizeof f);
    size = sizeof f;
    return true;
}

constexpr g::ZclWriteSpec kSpecs[] = {
    {"operating_mode", 0x4007, 0x30, kBoschMfg, LK(kLkOperating)},
    {"window_detection", 0x4042, 0x30, kBoschMfg, LK(kLkOnOff)},
    {"boost_heating", 0x4043, 0x30, kBoschMfg, LK(kLkOnOff)},
    {"remote_temperature", 0x4040, 0x29, kBoschMfg, nullptr, 0, 0, 100, -32768, 32767},
    {"valve_type", 0x4060, 0x30, kBoschMfg, LK(kLkValveType)},
    {"cable_sensor_mode", 0x4062, 0x30, kBoschMfg, LK(kLkCableSensor)},
    {"heater_type", 0x4063, 0x30, kBoschMfg, LK(kLkHeaterType)},
    {"pi_heating_demand", 0x4020, 0x30, kBoschMfg, nullptr, 0},
    {"humidity_alarm_led", 0x4023, 0x30, kBoschMfg, LK(kLkHumidityLed)},
    {"child_lock", 0x0001, 0x30, 0, LK(kLkLock)},
    {"display_switch_on_duration", 0x403A, 0x30, kBoschMfg, nullptr, 0},
    {"display_orientation", 0x400B, 0x20, kBoschMfg, LK(kLkOrientation)},
    {"displayed_temperature", 0x4039, 0x30, kBoschMfg, LK(kLkDisplayed)},
    {"activity_led", 0x4033, 0x30, kBoschMfg, LK(kLkActivityLed)},
};
#undef LK
constexpr const g::ZclWriteSpec& spec(const char* key) {
    for (const auto& s : kSpecs)
        if (std::string_view(s.key) == key) return s;
    return kSpecs[0];
}
constexpr TzConverter w(const char* key, std::uint16_t cl) {
    return g::type_range_write_tz(cl == 0x0204 ? "hvacUserInterfaceCfg" : "hvacThermostat", cl, &spec(key));
}
}  // namespace

extern const FzConverter kFzBoschThermostat = g::zcl_attr_fz("hvacThermostat", &kThermoMap);
extern const FzConverter kFzBoschErrorState = bosch_fz("hvacThermostat", fz_bosch_error_state);
extern const FzConverter kFzBoschHeatingDemand = bosch_fz("hvacThermostat", fz_bosch_heating_demand);
extern const FzConverter kFzBoschHumidityAlarmLed = bosch_fz("hvacThermostat", fz_bosch_humidity_led);
extern const FzConverter kFzBoschUiAttrs = g::zcl_attr_fz("hvacUserInterfaceCfg", &kUiMap);
extern const FzConverter kFzBoschUi = bosch_fz("hvacUserInterfaceCfg", fz_bosch_ui);
extern const TzConverter kTzBoschOperatingMode = w("operating_mode", 0x0201);
extern const TzConverter kTzBoschWindowDetection = w("window_detection", 0x0201);
extern const TzConverter kTzBoschBoostHeating{.key = "boost_heating", .cluster = "hvacThermostat", .cluster_id = 0x0201,
                                              .command_id = 0x02, .fn = tz_bosch_boost, .user_config = &spec("boost_heating")};
extern const TzConverter kTzBoschRemoteTemperature = w("remote_temperature", 0x0201);
extern const TzConverter kTzBoschValveType = w("valve_type", 0x0201);
extern const TzConverter kTzBoschCableSensorMode = w("cable_sensor_mode", 0x0201);
extern const TzConverter kTzBoschHeaterType = w("heater_type", 0x0201);
extern const TzConverter kTzBoschHeatingDemand = w("pi_heating_demand", 0x0201);
extern const TzConverter kTzBoschHumidityAlarmLed = w("humidity_alarm_led", 0x0201);
extern const TzConverter kTzBoschChildLock = w("child_lock", 0x0204);
extern const TzConverter kTzBoschDisplaySwitchOnDuration = w("display_switch_on_duration", 0x0204);
extern const TzConverter kTzBoschDisplayOrientation = w("display_orientation", 0x0204);
extern const TzConverter kTzBoschDisplayedTemperature = w("displayed_temperature", 0x0204);
extern const TzConverter kTzBoschActivityLed = w("activity_led", 0x0204);
extern const TzConverter kTzBoschDisplayBrightness{.key = "display_brightness", .cluster = "hvacUserInterfaceCfg",
                                                   .cluster_id = 0x0204, .command_id = 0x02, .fn = tz_bosch_brightness,
                                                   .user_config = nullptr};
extern const TzConverter kTzBoschValveAdaptProcess{.key = "valve_adapt_process", .cluster = "hvacThermostat",
                                                   .cluster_id = 0x0201, .command_id = 0x41, .fn = tz_bosch_adapt,
                                                   .user_config = nullptr};


// ── boschEnergyDevice auto-off ──────────────────────────────────────
// Decoded as a bool (the house binary shape, as 3RDP01072Z
// metering_only_mode); writes take ON / OFF or a bool. The time is minutes
// on the expose, seconds on the wire. cluster_names.hpp labels 0xFCA0 +
// 0x1209, so the cluster's attr 0 (deviceMode) no longer reaches kFzOnOff.
// Not ported: the configure-time reads, BMCT-RZ's hide-while-pulsed.
namespace {
constexpr ::zhc::generic::ZclWriteLookup kAutoOffWords[] = { {"OFF", 0}, {"ON", 1} };
constexpr ::zhc::generic::ZclAttrRow kAutoOffRows[] = {
    { 0x0006, "auto_off_enabled", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool },
    { 0x0007, "auto_off_time", 60 },
};
constexpr ::zhc::generic::ZclAttrMap kAutoOffMap{ kAutoOffRows, std::size(kAutoOffRows), 0x1209 };
constexpr ::zhc::generic::ZclWriteSpec kSpecAutoOffEnabled{
    "auto_off_enabled", 0x0006, 0x10, 0x1209, kAutoOffWords, std::size(kAutoOffWords) };
constexpr ::zhc::generic::ZclWriteSpec kSpecAutoOffTime{"auto_off_time", 0x0007, 0x21, 0x1209, nullptr, 0, ::zhc::generic::kZclWriteParseFloat, 60};
}  // namespace
extern const ::zhc::FzConverter kFzBoschAutoOff = ::zhc::generic::zcl_attr_fz("boschEnergyDevice", &kAutoOffMap);
extern const ::zhc::TzConverter kTzBoschAutoOffEnabled =
    ::zhc::generic::zcl_write_tz("boschEnergyDevice", 0xFCA0, &kSpecAutoOffEnabled);
extern const ::zhc::TzConverter kTzBoschAutoOffTime =
    ::zhc::generic::zcl_write_tz("boschEnergyDevice", 0xFCA0, &kSpecAutoOffTime);

}  // namespace zhc::devices::bosch
