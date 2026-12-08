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
// Not ported in this task, with the reason:
//   - temporary_mode_mode / _duration / _target_temperature: a change is up to three writes (multi-frame);
//   - remote_temperature_linkage / remote_setpoint_temperature (0x601E) and open_window_detected (0x6030):
//     ZCL array attributes, which the library's decoder does not parse;
//   - the weekly schedule (scheduleGroup command 0x13, three groups, per-day text), bluetooth_pairing and the
//     temperature control history (request / multi-packet response) — command protocols left for a follow-up;
//   - identify, OTA.
// TRV-ZBL (z2m sonoff.ts #TRV-ZBL) shares these converters; see its block below kRep.
// z2m-source: sonoff.ts #TRV-ZBT #TRV-ZBL
#include <cstdio>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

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

constexpr g::ZclWriteSpec kSpecs[] = {
    {"screen_direction", 0x0021, 0x20, 0, LK(kScreen)},
    {"child_lock", 0x0000, 0x10, 0, LK(kLock)},
    {"open_window", 0x6000, 0x10, 0, LK(kOnOff)},
    {"frost_protection_temperature", 0x6002, 0x29, 0, nullptr, 0, 0, 100},
    {"temperature_sensor_select", 0x600E, 0x20, 0, LK(kSensor)},
    {"external_temperature_input", 0x600D, 0x29, 0, nullptr, 0, 0, 100},
    {"heating_valve_position", 0x600B, 0x20, 0, nullptr, 0},
    {"idle_valve_position", 0x600C, 0x20, 0, nullptr, 0},
    {"temperature_accuracy", 0x6011, 0x29, 0, nullptr, 0, 0, 100},
    {"smart_temperature_control", 0x6013, 0x30, 0, LK(kSmart)},
    {"low_battery_valve_state", 0x601C, 0x20, 0, LK(kLowBattery)},
    {"valve_travel_calibration", 0x6036, 0x10, 0, LK(kCalibrate)},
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
const TzConverter* const kTz[] = {
    &g::kTzThermostat, &g::kTzThermostatOccupiedHeatingSetpoint, &g::kTzThermostatLocalTemperatureCalibration,
    &kTzCustom[0], &kTzCustom[1], &kTzCustom[2], &kTzCustom[3], &kTzCustom[4], &kTzCustom[5], &kTzCustom[6],
    &kTzCustom[7], &kTzCustom[8], &kTzCustom[9], &kTzCustom[10], &kTzCustom[11] };
const FzConverter* const kFz[] = { &g::kFzThermostatZ2m, &g::kFzBattery, &kFzFaultStatus, &kFzCustom, &kFzCustomFlags };

constexpr const char* kModes[] = { "off", "auto", "heat" };
constexpr const char* kRunning[] = { "idle", "heat" };
constexpr const char* kScreenValues[] = { "0", "90", "180", "270" };
constexpr const char* kSensorValues[] = { "local_temperature", "remote_temperature", "remote_source_offline" };
constexpr const char* kLowBatteryValues[] = { "close", "open_30" };
constexpr const char* kCalibrateValues[] = { "calibrate" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define DEG "\xC2\xB0""C"
#define DIAG(key, unit) {key, ExposeType::Numeric, Access::State, unit, nullptr, nullptr, 0, ExposeCategory::Diagnostic}
constexpr Expose kExp[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, DEG, "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 30, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, DEG, "Current temperature measured on the device", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, DEG,
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -10, 10, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the thermostat", N(kModes)},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", N(kRunning)},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"fault_status", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"screen_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kScreenValues), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"open_window", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"frost_protection_temperature", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0,
     ExposeCategory::Config, 5, 15, 0},
    {"temperature_sensor_select", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kSensorValues),
     ExposeCategory::Config},
    {"external_temperature_input", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0,
     ExposeCategory::Config, 0, 100, 0},
    DIAG("idle_steps", nullptr), DIAG("closing_steps", nullptr), DIAG("valve_opening_limit_voltage", "mV"),
    DIAG("valve_closing_limit_voltage", "mV"), DIAG("valve_motor_running_voltage", "mV"),
    {"heating_valve_position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config,
     0, 100, 1},
    {"idle_valve_position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config,
     0, 100, 1},
    {"temperature_accuracy", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0, ExposeCategory::Config,
     -1, 0, 0},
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
};
constexpr const char* kOrientationValues[] = { "standard", "flipped" };
constexpr Expose kExpZbl[] = {
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, DEG, "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 30, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, DEG, "Current temperature measured on the device", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, DEG,
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -10, 10, 0},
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
     ExposeCategory::Config, 5, 15, 0},
    {"temperature_sensor_select", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kSensorValues),
     ExposeCategory::Config},
    {"external_temperature_input", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0,
     ExposeCategory::Config, 0, 100, 0},
    DIAG("idle_steps", nullptr), DIAG("closing_steps", nullptr), DIAG("valve_opening_limit_voltage", "mV"),
    DIAG("valve_closing_limit_voltage", "mV"), DIAG("valve_motor_running_voltage", "mV"),
    {"heating_valve_position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config,
     0, 100, 1},
    {"idle_valve_position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config,
     0, 100, 1},
    {"temperature_accuracy", ExposeType::Numeric, Access::StateSet, DEG, nullptr, nullptr, 0, ExposeCategory::Config,
     -1, 0, 0},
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
};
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
#define READ(cl, ids) {ConfigStepOp::Read, 1, cl, 0, 0, ids, sizeof(ids), 0, 0}
constexpr ConfigStep kSteps[] = {
    READ(0x0201, kReadThermostat), READ(0xFC11, kReadCustomA), READ(0xFC11, kReadCustomB), READ(0xFC11, kReadCustomC) };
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
const FzConverter* const kFzZbl[] = {
    &g::kFzThermostatZ2m, &g::kFzBattery, &kFzFaultStatus, &kFzCustom, &kFzCustomFlags, &kFzOrientation };
const TzConverter* const kTzZbl[] = {
    &g::kTzThermostat, &g::kTzThermostatOccupiedHeatingSetpoint, &g::kTzThermostatLocalTemperatureCalibration,
    &kTzOrientation, &kTzCustom[1], &kTzCustom[2], &kTzCustom[3], &kTzCustom[4], &kTzCustom[5], &kTzCustom[6],
    &kTzCustom[7], &kTzCustom[8], &kTzCustom[9], &kTzCustom[10], &kTzCustom[11] };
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
};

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
};

}  // namespace zhc::devices::sonoff
