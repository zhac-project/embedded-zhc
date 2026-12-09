// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Namron 4512795 Simplify thermostat (white label 4512796, black).
// z2m: m.thermostat (local_temperature reported {30, 3600, 10}, local_temperature_calibration -10..10 step 0.5,
//   occupied_heating_setpoint 5..40 step 0.5 reported {MIN, 3600, 10}, system_mode off / heat, running_state
//   idle / heat not reported) decoded by the library's fz.thermostat (it runs after fzSimplifyThermostat in z2m,
//   so its values are the ones kept; fzSimplifyThermostat's local temperature is the same number);
//   simplifyThermostatSystemMode: system_mode = genOnOff onOff (heat / off), written as on / off commands;
//   m.onOff (state; bind + onOff {0, MAX, 1}); m.humidity and m.electricityMeter without reporting (the
//   divisors read at configure); preset = hvacThermostat systemMode (manual / home / away / sleep / holiday,
//   reported {MIN, 3600, 0}); fault 0x8006 (bitmap, one value per error); child_lock = keypadLockout; and the
//   Simplify attributes on hvacThermostat (switches, enums, temperatures × 10 or × 100, numbers) — every one
//   read at configure as z2m's extends do. Only hvacThermostat and genOnOff are bound (the device's binding
//   table holds two entries).
// Clock sync (W6-T7c3, ctx.wall_clock): fzSimplifyThermostat answers 0x800A == 1 by writing the local Unix time
//   (edgeLocalTime: seconds since 1970 in local time) to 0x800B (UINT32), then 0x800A = false; nothing without the
//   hub's clock. Deferred: identify; OTA.
// z2m-source: namron.ts #4512795
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/wall_clock.hpp"

namespace zhc::devices::namron {
namespace {
namespace g = ::zhc::generic;

constexpr g::ZclWriteLookup kSensorType[] = { {"namron", 0}, {"other_brand", 1}, {"manual", 2}, {"no_sensor", 255} };
constexpr const char* kSensorTypeValues[] = { "namron", "other_brand", "manual", "no_sensor" };
constexpr g::ZclWriteLookup kSensorBrand[] = { {"ctm_47k", 0}, {"elko_10k", 1}, {"heatit_10k", 2}, {"micromatic_12k", 3}, {"sg_12k", 4}, {"schneider_10k", 5} };
constexpr const char* kSensorBrandValues[] = { "ctm_47k", "elko_10k", "heatit_10k", "micromatic_12k", "sg_12k", "schneider_10k" };
constexpr g::ZclWriteLookup kSensorResistance[] = { {"6.8k", 0}, {"10k", 1}, {"12k", 2}, {"15k", 3}, {"22k", 4}, {"33k", 5}, {"47k", 6}, {"100k", 7} };
constexpr const char* kSensorResistanceValues[] = { "6.8k", "10k", "12k", "15k", "22k", "33k", "47k", "100k" };
constexpr g::ZclWriteLookup kFault[] = { {"none", 0}, {"zigbee_error", 2}, {"bluetooth_error", 4}, {"internal_sensor_error", 8}, {"floor_sensor_error", 16}, {"external_sensor_error", 32}, {"overheat", 64}, {"overload", 128} };
constexpr const char* kFaultValues[] = { "none", "zigbee_error", "bluetooth_error", "internal_sensor_error", "floor_sensor_error", "external_sensor_error", "overheat", "overload" };
constexpr g::ZclWriteLookup kPreset[] = { {"manual", 0}, {"home", 1}, {"away", 2}, {"sleep", 3}, {"holiday", 4} };
constexpr const char* kPresetValues[] = { "manual", "home", "away", "sleep", "holiday" };
constexpr g::ZclWriteLookup kWorkDays[] = { {"5+2", 0}, {"6+1", 1}, {"7+0", 2}, {"0+7", 3} };
constexpr const char* kWorkDaysValues[] = { "5+2", "6+1", "7+0", "0+7" };
constexpr g::ZclWriteLookup kSensorMode[] = { {"air", 0}, {"floor", 1}, {"external", 2} };
constexpr const char* kSensorModeValues[] = { "air", "floor", "external" };
constexpr g::ZclWriteLookup kScheduleSnooze[] = { {"none", 0}, {"3h", 1}, {"6h", 2}, {"12h", 3}, {"day", 4}, {"week", 5} };
constexpr const char* kScheduleSnoozeValues[] = { "none", "3h", "6h", "12h", "day", "week" };
constexpr g::ZclWriteLookup kControlMode[] = { {"thermostat", 0}, {"power_regulator", 1} };
constexpr const char* kControlModeValues[] = { "thermostat", "power_regulator" };
constexpr g::ZclWriteLookup kTheme[] = { {"dark", 0}, {"light", 1} };
constexpr const char* kThemeValues[] = { "dark", "light" };
constexpr g::ZclWriteLookup kFloorProtectionType[] = { {"none", 0}, {"wood", 1}, {"stone", 2}, {"custom", 3}, {"no_floor_sensor", 4} };
constexpr const char* kFloorProtectionTypeValues[] = { "none", "wood", "stone", "custom", "no_floor_sensor" };
constexpr g::ZclWriteLookup kLock[] = { {"LOCK", 1}, {"UNLOCK", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kOnOff[] = { {"ON", 1}, {"OFF", 0} };
#define LK(t) t, sizeof(t) / sizeof(t[0])
constexpr g::ZclAttrRow kSimplifyRows[] = {
    {0x001C, "preset", 1, LK(kPreset)},
    {0x8006, "fault", 1, LK(kFault)},
    {0x803E, "system_lock", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x8000, "window_open_check", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x8002, "window_open", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x8001, "frost_protection", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x8022, "auto_time", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x8035, "adaptive_function", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x803D, "idle_screen", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x803F, "schedule", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x8003, "work_days", 1, LK(kWorkDays)},
    {0x8004, "sensor_mode", 1, LK(kSensorMode)},
    {0x8040, "schedule_snooze", 1, LK(kScheduleSnooze)},
    {0x8041, "control_mode", 1, LK(kControlMode)},
    {0x8044, "theme", 1, LK(kTheme)},
    {0x8046, "floor_protection_type", 1, LK(kFloorProtectionType)},
    {0x8037, "floor_sensor_type", 1, LK(kSensorType)},
    {0x8038, "external_sensor_type", 1, LK(kSensorType)},
    {0x805C, "floor_sensor_brand", 1, LK(kSensorBrand)},
    {0x805D, "external_sensor_brand", 1, LK(kSensorBrand)},
    {0x805E, "floor_sensor_resistance", 1, LK(kSensorResistance)},
    {0x805F, "external_sensor_resistance", 1, LK(kSensorResistance)},
    {0x8039, "home_temperature", 10},
    {0x8036, "away_temperature", 10},
    {0x803B, "sleep_temperature", 10},
    {0x8013, "holiday_temperature", 100},
    {0x803C, "floor_temperature_limit", 10},
    {0x8045, "hysteresis", 10},
    {0x0005, "temperature_lower_limit", 100},
    {0x0004, "temperature_upper_limit", 100},
    {0x802B, "frost_protection_temperature", 10},
    {0x8005, "active_backlight"},
    {0x8034, "idle_backlight"},
    {0x8029, "screen_on_time"},
    {0x8007, "regulator_cycle"},
    {0x801D, "regulator_percentage"},
    {0x803A, "curing_time"},
};
constexpr g::ZclAttrMap kSimplifyMap{ kSimplifyRows, sizeof(kSimplifyRows) / sizeof(kSimplifyRows[0]) };
constexpr FzConverter kFzSimplify = g::zcl_attr_fz("hvacThermostat", &kSimplifyMap);
constexpr g::ZclAttrRow kLockRows[] = { {0x0001, "child_lock", 1, nullptr, 0, g::kZclAttrFlagBool} };
constexpr g::ZclAttrMap kLockMap{ kLockRows, sizeof(kLockRows) / sizeof(kLockRows[0]) };
constexpr FzConverter kFzChildLock = g::zcl_attr_fz("hvacUserInterfaceCfg", &kLockMap);

// simplifyThermostatSystemMode: genOnOff onOff -> system_mode heat / off; written as genOnOff on / off.
bool fz_system_mode(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v || (v->type != ValueType::Bool && v->type != ValueType::Uint)) return false;
    const bool on = v->type == ValueType::Bool ? v->b : v->u != 0;
    Value o{}; o.type = ValueType::StringRef; o.str = on ? "heat" : "off";
    return out.put("system_mode", o);
}
constexpr FzConverter kFzSystemMode{
    .family = FrameFamily::Zcl, .cluster = "genOnOff",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_system_mode }, .user_config = nullptr };
bool tz_system_mode(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (input.type != ValueType::StringRef || !input.str || out.size() < 3) return false;
    const bool heat = std::strcmp(input.str, "heat") == 0;
    if (!heat && std::strcmp(input.str, "off") != 0) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = heat ? 0x01 : 0x00;
    out_size = 3;
    return true;
}
constexpr TzConverter kTzSystemMode{
    .key = "system_mode", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x01, .fn = tz_system_mode,
    .user_config = nullptr };

constexpr g::ZclWriteSpec kSpecPreset{ "preset", 0x001C, 0x30, 0, LK(kPreset), 0, 1 };
constexpr g::ZclWriteSpec kSpecSystemLock{"system_lock", 0x803E, 0x30, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinary, 1 | ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kSpecWindowOpenCheck{"window_open_check", 0x8000, 0x10, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinary, 1 | ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kSpecFrostProtection{"frost_protection", 0x8001, 0x10, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinary, 1 | ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kSpecAutoTime{"auto_time", 0x8022, 0x10, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinary, 1 | ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kSpecAdaptiveFunction{"adaptive_function", 0x8035, 0x10, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinary, 1 | ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kSpecIdleScreen{"idle_screen", 0x803D, 0x10, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinary, 1 | ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kSpecSchedule{"schedule", 0x803F, 0x10, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinary, 1 | ::zhc::generic::kZclWriteBinary};
constexpr g::ZclWriteSpec kSpecWorkDays{ "work_days", 0x8003, 0x30, 0, LK(kWorkDays), 0, 1 };
constexpr g::ZclWriteSpec kSpecSensorMode{ "sensor_mode", 0x8004, 0x30, 0, LK(kSensorMode), 0, 1 };
constexpr g::ZclWriteSpec kSpecScheduleSnooze{ "schedule_snooze", 0x8040, 0x30, 0, LK(kScheduleSnooze), 0, 1 };
constexpr g::ZclWriteSpec kSpecControlMode{ "control_mode", 0x8041, 0x30, 0, LK(kControlMode), 0, 1 };
constexpr g::ZclWriteSpec kSpecTheme{ "theme", 0x8044, 0x30, 0, LK(kTheme), 0, 1 };
constexpr g::ZclWriteSpec kSpecFloorProtectionType{ "floor_protection_type", 0x8046, 0x30, 0, LK(kFloorProtectionType), 0, 1 };
constexpr g::ZclWriteSpec kSpecFloorSensorType{ "floor_sensor_type", 0x8037, 0x30, 0, LK(kSensorType), 0, 1 };
constexpr g::ZclWriteSpec kSpecExternalSensorType{ "external_sensor_type", 0x8038, 0x30, 0, LK(kSensorType), 0, 1 };
constexpr g::ZclWriteSpec kSpecFloorSensorBrand{ "floor_sensor_brand", 0x805C, 0x30, 0, LK(kSensorBrand), 0, 1 };
constexpr g::ZclWriteSpec kSpecExternalSensorBrand{ "external_sensor_brand", 0x805D, 0x30, 0, LK(kSensorBrand), 0, 1 };
constexpr g::ZclWriteSpec kSpecFloorSensorResistance{ "floor_sensor_resistance", 0x805E, 0x30, 0, LK(kSensorResistance), 0, 1 };
constexpr g::ZclWriteSpec kSpecExternalSensorResistance{ "external_sensor_resistance", 0x805F, 0x30, 0, LK(kSensorResistance), 0, 1 };
constexpr g::ZclWriteSpec kSpecHomeTemperature{ "home_temperature", 0x8039, 0x29, 0, nullptr, 0, 0, 10 };
constexpr g::ZclWriteSpec kSpecAwayTemperature{ "away_temperature", 0x8036, 0x29, 0, nullptr, 0, 0, 10 };
constexpr g::ZclWriteSpec kSpecSleepTemperature{ "sleep_temperature", 0x803B, 0x29, 0, nullptr, 0, 0, 10 };
constexpr g::ZclWriteSpec kSpecHolidayTemperature{ "holiday_temperature", 0x8013, 0x29, 0, nullptr, 0, 0, 100 };
constexpr g::ZclWriteSpec kSpecFloorTemperatureLimit{ "floor_temperature_limit", 0x803C, 0x29, 0, nullptr, 0, 0, 10 };
constexpr g::ZclWriteSpec kSpecHysteresis{ "hysteresis", 0x8045, 0x29, 0, nullptr, 0, 0, 10 };
constexpr g::ZclWriteSpec kSpecTemperatureLowerLimit{ "temperature_lower_limit", 0x0005, 0x29, 0, nullptr, 0, 0, 100 };
constexpr g::ZclWriteSpec kSpecTemperatureUpperLimit{ "temperature_upper_limit", 0x0004, 0x29, 0, nullptr, 0, 0, 100 };
constexpr g::ZclWriteSpec kSpecFrostProtectionTemperature{ "frost_protection_temperature", 0x802B, 0x20, 0, nullptr, 0, 0, 10 };
constexpr g::ZclWriteSpec kSpecActiveBacklight{ "active_backlight", 0x8005, 0x20, 0, nullptr, 0, 0, 1 };
constexpr g::ZclWriteSpec kSpecIdleBacklight{ "idle_backlight", 0x8034, 0x29, 0, nullptr, 0, 0, 1 };
constexpr g::ZclWriteSpec kSpecScreenOnTime{ "screen_on_time", 0x8029, 0x30, 0, nullptr, 0, 0, 1 };
constexpr g::ZclWriteSpec kSpecRegulatorCycle{ "regulator_cycle", 0x8007, 0x20, 0, nullptr, 0, 0, 1 };
constexpr g::ZclWriteSpec kSpecRegulatorPercentage{ "regulator_percentage", 0x801D, 0x29, 0, nullptr, 0, 0, 1 };
constexpr g::ZclWriteSpec kSpecCuringTime{ "curing_time", 0x803A, 0x29, 0, nullptr, 0, 0, 1 };
constexpr g::ZclWriteSpec kSpecChildLock{"child_lock", 0x0001, 0x30, 0, LK(kLock), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzSimplify[] = {
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecPreset),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecSystemLock),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecWindowOpenCheck),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecFrostProtection),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecAutoTime),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecAdaptiveFunction),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecIdleScreen),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecSchedule),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecWorkDays),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecSensorMode),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecScheduleSnooze),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecControlMode),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecTheme),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecFloorProtectionType),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecFloorSensorType),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecExternalSensorType),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecFloorSensorBrand),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecExternalSensorBrand),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecFloorSensorResistance),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecExternalSensorResistance),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecHomeTemperature),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecAwayTemperature),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecSleepTemperature),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecHolidayTemperature),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecFloorTemperatureLimit),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecHysteresis),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecTemperatureLowerLimit),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecTemperatureUpperLimit),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecFrostProtectionTemperature),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecActiveBacklight),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecIdleBacklight),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecScreenOnTime),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecRegulatorCycle),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecRegulatorPercentage),
    g::zcl_write_tz("hvacThermostat", 0x0201, &kSpecCuringTime),
};
constexpr TzConverter kTzChildLock = g::zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpecChildLock);
const TzConverter* const kTz[] = {
    &kTzSystemMode, &g::kTzOnOff, &g::kTzThermostatOccupiedHeatingSetpoint,
    &g::kTzThermostatLocalTemperatureCalibrationPm10, &kTzChildLock,
    &kTzSimplify[0], &kTzSimplify[1], &kTzSimplify[2], &kTzSimplify[3], &kTzSimplify[4], &kTzSimplify[5], &kTzSimplify[6], &kTzSimplify[7], &kTzSimplify[8], &kTzSimplify[9], &kTzSimplify[10], &kTzSimplify[11], &kTzSimplify[12], &kTzSimplify[13], &kTzSimplify[14], &kTzSimplify[15], &kTzSimplify[16], &kTzSimplify[17], &kTzSimplify[18], &kTzSimplify[19], &kTzSimplify[20], &kTzSimplify[21], &kTzSimplify[22], &kTzSimplify[23], &kTzSimplify[24], &kTzSimplify[25], &kTzSimplify[26], &kTzSimplify[27], &kTzSimplify[28], &kTzSimplify[29], &kTzSimplify[30], &kTzSimplify[31], &kTzSimplify[32], &kTzSimplify[33], &kTzSimplify[34] };
static_assert(sizeof(kTz) / sizeof(kTz[0]) == 5 + sizeof(kTzSimplify) / sizeof(kTzSimplify[0]));
// fzSimplifyThermostat: the device asks for the time with 0x800A = 1.
bool fz_clock_request(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    const Value* v = msg.payload.find("32778");   // 0x800A
    if (!v || !((v->type == ValueType::Bool && v->b) || (v->type == ValueType::Uint && v->u == 1))) return false;
    TimeAttrs t{};
    if (!ctx.configure_write || !ctx.wall_clock || !ctx.wall_clock(t)) return false;
    const auto local = static_cast<std::uint32_t>(std::int64_t(t.local_time) + g::kUnixAt2000);
    const std::uint8_t time[] = { std::uint8_t(local), std::uint8_t(local >> 8), std::uint8_t(local >> 16),
                                  std::uint8_t(local >> 24) };
    static constexpr std::uint8_t kClear[] = { 0x00 };
    return ctx.configure_write(ctx.device_index, msg.src_endpoint, 0x0201, 0x800B, 0x23, time, sizeof(time), 0) &&
           ctx.configure_write(ctx.device_index, msg.src_endpoint, 0x0201, 0x800A, 0x10, kClear, sizeof(kClear), 0);
}
constexpr FzConverter kFzClockRequest{
    .family = FrameFamily::Zcl, .cluster = "hvacThermostat",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_clock_request }, .user_config = nullptr };
const FzConverter* const kFz[] = {
    &g::kFzThermostatZ2m, &g::kFzOnOff, &kFzSystemMode, &g::kFzHumidity, &g::kFzElectricalMeasurement, &g::kFzMetering,
    &kFzSimplify, &kFzChildLock, &kFzClockRequest };
constexpr const char* kSystemModes[] = { "off", "heat" };
constexpr const char* kRunningStates[] = { "idle", "heat" };
constexpr const char* kOnOffValues[] = { "ON", "OFF" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define DEG "\xC2\xB0""C"
constexpr Expose kExp[] = {
    {"local_temperature", ExposeType::Numeric, Access::State, DEG, "Current temperature measured on the device", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, DEG,
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -10, 10, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, DEG, "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 40, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", N(kSystemModes)},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", N(kRunningStates)},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Preset", N(kPresetValues)},
    {"fault", ExposeType::Enum, Access::State, nullptr, "Error shown on the display (ERR1-ERR7)", N(kFaultValues),
     ExposeCategory::Diagnostic},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Locks all buttons on the thermostat", nullptr, 0},
    {"system_lock", ExposeType::Binary, Access::StateSet, nullptr, "Locks access to the settings menu, the setpoint can still be changed", nullptr, 0, ExposeCategory::Config},
    {"window_open_check", ExposeType::Binary, Access::StateSet, nullptr, "Enable open window detection", nullptr, 0, ExposeCategory::Config},
    {"window_open", ExposeType::Binary, Access::State, nullptr, "Open window detected", nullptr, 0, ExposeCategory::Diagnostic},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, "Enable frost protection", nullptr, 0, ExposeCategory::Config},
    {"auto_time", ExposeType::Binary, Access::StateSet, nullptr, "Automatically set time", nullptr, 0, ExposeCategory::Config},
    {"adaptive_function", ExposeType::Binary, Access::StateSet, nullptr, "Adaptive heating", nullptr, 0, ExposeCategory::Config},
    {"idle_screen", ExposeType::Binary, Access::StateSet, nullptr, "Show idle screen", nullptr, 0, ExposeCategory::Config},
    {"schedule", ExposeType::Binary, Access::StateSet, nullptr, "Enable week schedule", nullptr, 0, ExposeCategory::Config},
    {"work_days", ExposeType::Enum, Access::StateSet, nullptr, "Work days used by the week schedule", N(kWorkDaysValues), ExposeCategory::Config},
    {"sensor_mode", ExposeType::Enum, Access::StateSet, nullptr, "Temperature sensor used for regulation", N(kSensorModeValues), ExposeCategory::Config},
    {"schedule_snooze", ExposeType::Enum, Access::StateSet, nullptr, "Temporarily pause the week schedule", N(kScheduleSnoozeValues), ExposeCategory::Config},
    {"control_mode", ExposeType::Enum, Access::StateSet, nullptr, "Thermostat or power regulator mode", N(kControlModeValues), ExposeCategory::Config},
    {"theme", ExposeType::Enum, Access::StateSet, nullptr, "Display theme", N(kThemeValues), ExposeCategory::Config},
    {"floor_protection_type", ExposeType::Enum, Access::StateSet, nullptr, "Floor type, determines the floor temperature limit", N(kFloorProtectionTypeValues), ExposeCategory::Config},
    {"floor_sensor_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of floor sensor", N(kSensorTypeValues), ExposeCategory::Config},
    {"external_sensor_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of external sensor", N(kSensorTypeValues), ExposeCategory::Config},
    {"floor_sensor_brand", ExposeType::Enum, Access::StateSet, nullptr, "Floor sensor brand (sensor type other_brand)", N(kSensorBrandValues), ExposeCategory::Config},
    {"external_sensor_brand", ExposeType::Enum, Access::StateSet, nullptr, "External sensor brand (sensor type other_brand)", N(kSensorBrandValues), ExposeCategory::Config},
    {"floor_sensor_resistance", ExposeType::Enum, Access::StateSet, nullptr, "Floor sensor resistance (sensor type manual)", N(kSensorResistanceValues), ExposeCategory::Config},
    {"external_sensor_resistance", ExposeType::Enum, Access::StateSet, nullptr, "External sensor resistance (sensor type manual)", N(kSensorResistanceValues), ExposeCategory::Config},
    {"home_temperature", ExposeType::Numeric, Access::StateSet, DEG, "Setpoint in home mode", nullptr, 0, ExposeCategory::Config, 5, 40, 0},
    {"away_temperature", ExposeType::Numeric, Access::StateSet, DEG, "Setpoint in away mode", nullptr, 0, ExposeCategory::Config, 5, 40, 0},
    {"sleep_temperature", ExposeType::Numeric, Access::StateSet, DEG, "Setpoint in sleep mode", nullptr, 0, ExposeCategory::Config, 5, 40, 0},
    {"holiday_temperature", ExposeType::Numeric, Access::StateSet, DEG, "Setpoint in holiday mode", nullptr, 0, ExposeCategory::Config, 5, 40, 0},
    {"floor_temperature_limit", ExposeType::Numeric, Access::StateSet, DEG, "Maximum floor temperature (custom floor protection type)", nullptr, 0, ExposeCategory::Config, 25, 40, 0},
    {"hysteresis", ExposeType::Numeric, Access::StateSet, DEG, "Hysteresis", nullptr, 0, ExposeCategory::Config, 0, 5, 0},
    {"temperature_lower_limit", ExposeType::Numeric, Access::StateSet, DEG, "Lowest setpoint that can be selected", nullptr, 0, ExposeCategory::Config, 5, 40, 0},
    {"temperature_upper_limit", ExposeType::Numeric, Access::StateSet, DEG, "Highest setpoint that can be selected", nullptr, 0, ExposeCategory::Config, 5, 40, 0},
    {"frost_protection_temperature", ExposeType::Numeric, Access::StateSet, DEG, "Frost protection setpoint", nullptr, 0, ExposeCategory::Config, 5, 10, 0},
    {"active_backlight", ExposeType::Numeric, Access::StateSet, "%", "Display brightness when active", nullptr, 0, ExposeCategory::Config, 10, 100, 1},
    {"idle_backlight", ExposeType::Numeric, Access::StateSet, "%", "Display brightness when idle", nullptr, 0, ExposeCategory::Config, 10, 100, 1},
    {"screen_on_time", ExposeType::Numeric, Access::StateSet, "s", "Screen timeout, 0 = always on", nullptr, 0, ExposeCategory::Config, 0, 60, 1},
    {"regulator_cycle", ExposeType::Numeric, Access::StateSet, "min", "Power regulator cycle duration", nullptr, 0, ExposeCategory::Config, 1, 30, 1},
    {"regulator_percentage", ExposeType::Numeric, Access::StateSet, "%", "Heating level in power regulator mode", nullptr, 0, ExposeCategory::Config, 10, 100, 10},
    {"curing_time", ExposeType::Numeric, Access::StateSet, "days", "Floor curing, heating is blocked while curing", nullptr, 0, ExposeCategory::Config, 0, 40, 1},
};
#undef N
#undef DEG
#undef LK
constexpr std::uint8_t kRead0[] = { 0x00, 0x00, 0x10, 0x00, 0x12, 0x00, 0x29, 0x00, 0x1C, 0x00, 0x06, 0x80, 0x3E, 0x80, 0x00, 0x80 };
constexpr std::uint8_t kRead1[] = { 0x02, 0x80, 0x01, 0x80, 0x22, 0x80, 0x35, 0x80, 0x3D, 0x80, 0x3F, 0x80, 0x03, 0x80, 0x04, 0x80 };
constexpr std::uint8_t kRead2[] = { 0x40, 0x80, 0x41, 0x80, 0x44, 0x80, 0x46, 0x80, 0x37, 0x80, 0x38, 0x80, 0x5C, 0x80, 0x5D, 0x80 };
constexpr std::uint8_t kRead3[] = { 0x5E, 0x80, 0x5F, 0x80, 0x39, 0x80, 0x36, 0x80, 0x3B, 0x80, 0x13, 0x80, 0x3C, 0x80, 0x45, 0x80 };
constexpr std::uint8_t kRead4[] = { 0x05, 0x00, 0x04, 0x00, 0x2B, 0x80, 0x05, 0x80, 0x34, 0x80, 0x29, 0x80, 0x07, 0x80, 0x1D, 0x80 };
constexpr std::uint8_t kRead5[] = { 0x3A, 0x80 };
constexpr std::uint8_t kReadAttr0[] = { 0x00, 0x00 };
constexpr std::uint8_t kReadLock[] = { 0x01, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kRead0, sizeof(kRead0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kRead1, sizeof(kRead1), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kRead2, sizeof(kRead2), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kRead3, sizeof(kRead3), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kRead4, sizeof(kRead4), 0, 0},
    {ConfigStepOp::Read, 1, 0x0201, 0, 0, kRead5, sizeof(kRead5), 0, 0},
    {ConfigStepOp::Read, 1, 0x0006, 0, 0, kReadAttr0, sizeof(kReadAttr0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0405, 0, 0, kReadAttr0, sizeof(kReadAttr0), 0, 0},
    {ConfigStepOp::Read, 1, 0x0204, 0, 0, kReadLock, sizeof(kReadLock), 0, 0},
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ_EP(1, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr BindingSpec kBind[] = { {0, 0x0201}, {0, 0x0006} ,
};
constexpr ReportingSpec kRep[] = {
    {0, 0x0201, 0x0000, 0x29, 30, 3600, 10, 0},   // localTemp
    {0, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0},    // occupiedHeatingSetpoint
    {0, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},     // systemMode (preset)
    {0, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr const char* kModels[] = { "4512795", "4512796" };
constexpr WhiteLabel kWhiteLabels[] = { {"Namron", "4512796"} };
}  // namespace

extern const PreparedDefinition kDef_4512795{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4512795", .vendor="Namron",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::namron
