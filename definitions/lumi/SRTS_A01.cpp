// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Aqara SRTS-A01 — Smart radiator thermostat E1.
// z2m-source: lumi.ts #SRTS-A01 (lumi.airrtc.agl001)
//
// z2m: lumi_trv + fz.thermostat + fz.battery, tz lumi_trv +
// tz.thermostat_occupied_heating_setpoint (0.5 °C steps); no lumi_basic.
// lumi_trv on manuSpecificLumi: 0x0271 system_mode {off 0, heat 1}, 0x0272 preset
// {manual 0, auto 1, away 2} (3 = setup mode: setup true), 0x0273 window_detection,
// 0x0274 valve_detection, 0x0275 valve_alarm {1 / 4 true, 0 false}, 0x0277 child_lock,
// 0x0279 away_preset_temperature (u32, 0.01 °C), 0x027A window_open, 0x027B
// calibrated, 0x027D schedule, 0x027E sensor {internal 0, external 1 / 2}, 0x040A
// battery; 0x0270 = 1 calibrates; the 0x00F7 heartbeat's 3 / 5 / 101-105
// (trv.decodeHeartbeat: lumi_model_tag). external_temperature_input: one 0xFFF2
// frame (Lumi header, the virtual sensor's id, 0x0055, the value x 100 as a
// big-endian float), only while sensor is external (the hub's kept state, z2m
// meta.state). configure reads 0x040A and genPowerCfg batteryVoltage.
// Deferred: schedule_settings (z2m's text schedule codec), the sensor write (two
// 0xFFF2 frames carrying the device's IEEE address and the time), identify.
#include <cmath>
#include <cstring>
#include <iterator>

#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::lumi {
namespace {

using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
using ::zhc::lumi::lumi_setting_tz;
using ::zhc::generic::ZclWriteLookup;

constexpr ZclWriteLookup kSystemModeLut[] = {{"off", 0}, {"heat", 1}};
constexpr ZclWriteLookup kPresetLut[] = {{"manual", 0}, {"auto", 1}, {"away", 2}};
constexpr ZclWriteLookup kSensorLut[] = {{"internal", 0}, {"external", 1}, {"external", 2}};

constexpr LumiSetting kSystemMode{0x0271, 0x20, LumiSettingKind::Enum, 1, 0, kSystemModeLut, std::size(kSystemModeLut)};
constexpr LumiSetting kPreset{0x0272, 0x20, LumiSettingKind::Enum, 1, 0, kPresetLut, std::size(kPresetLut)};
constexpr LumiSetting kWindowDetection{0x0273, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kValveDetection{0x0274, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kChildLock{0x0277, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kAwayPreset{0x0279, 0x23, LumiSettingKind::Numeric, 1, 0, nullptr, 0, 100};
constexpr LumiSetting kSchedule{0x027D, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kCalibrate{0x0270, 0x20, LumiSettingKind::Command};
constexpr LumiSetting kSetup{0x0272, 0x20, LumiSettingKind::Binary, 3, 0};
constexpr LumiSetting kCalibrated{0x027B, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kSensor{0x027E, 0x20, LumiSettingKind::Enum, 1, 0, kSensorLut, std::size(kSensorLut)};
constexpr LumiSetting kWindowOpen{0x027A, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kBattery{0x040A, 0x20, LumiSettingKind::Numeric};

constexpr TzConverter kTzSystemMode = lumi_setting_tz("system_mode", &kSystemMode);
constexpr TzConverter kTzPreset = lumi_setting_tz("preset", &kPreset);
constexpr TzConverter kTzWindowDetection = lumi_setting_tz("window_detection", &kWindowDetection);
constexpr TzConverter kTzValveDetection = lumi_setting_tz("valve_detection", &kValveDetection);
constexpr TzConverter kTzChildLock = lumi_setting_tz("child_lock", &kChildLock);
constexpr TzConverter kTzAwayPreset = lumi_setting_tz("away_preset_temperature", &kAwayPreset);
constexpr TzConverter kTzSchedule = lumi_setting_tz("schedule", &kSchedule);
constexpr TzConverter kTzCalibrate = lumi_setting_tz("calibrate", &kCalibrate);

constexpr ::zhc::lumi::LumiStateRead kStateRows[] = {
    {"setup", &kSetup}, {"calibrated", &kCalibrated}, {"sensor", &kSensor},
    {"window_open", &kWindowOpen}, {"battery", &kBattery}};
constexpr ::zhc::lumi::LumiStateReads kStates{kStateRows, std::size(kStateRows)};
constexpr FzConverter kFzStates = ::zhc::lumi::lumi_setting_read_converter(&kStates);

// 0x0275 valve_alarm: {1 true, 0 false, 4 true}.
bool fz_valve_alarm(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("629");
    if (!v || v->type != ValueType::Uint || (v->u != 0 && v->u != 1 && v->u != 4)) return false;
    Value o{}; o.type = ValueType::Bool; o.b = v->u != 0;
    return out.put("valve_alarm", o);
}
constexpr FzConverter kFzValveAlarm{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_valve_alarm },
    .user_config       = nullptr,
};

// lumi_trv external_temperature_input: 0xFFF2 octet string
// [lumiHeader(0x12, params, 0x05), params], params = [sensor id (8), 00 01 00 55,
// float32 BE of round(value x 100)]; z2m writes it only while sensor is external.
bool tz_external_temperature(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                             RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    static constexpr const char* kSensorStates[] = {"internal", "external"};
    if (ctx.state_index("sensor", kSensorStates, std::size(kSensorStates)) != 1) return false;
    double d = 0;
    if (in.type == ValueType::Float)     d = in.f;
    else if (in.type == ValueType::Int)  d = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint) d = static_cast<double>(in.u);
    else return false;
    if (!std::isfinite(d)) return false;
    const float t = static_cast<float>(std::round(d * 100));
    std::uint32_t bits = 0;
    std::memcpy(&bits, &t, sizeof(bits));
    const std::uint8_t params[] = {0x00, 0x15, 0x8D, 0x00, 0x01, 0x9D, 0x1B, 0x98, 0x00, 0x01, 0x00, 0x55,
                                   std::uint8_t(bits >> 24), std::uint8_t(bits >> 16), std::uint8_t(bits >> 8),
                                   std::uint8_t(bits)};
    std::uint8_t header[] = {0xAA, 0x71, std::uint8_t(sizeof(params) + 3), 0x44, 0x12, 0x00, 0x05, 0x41,
                             std::uint8_t(sizeof(params))};
    header[5] = static_cast<std::uint8_t>(512 - (header[0] + header[1] + header[2] + header[3] + header[4]));
    const std::size_t n = sizeof(header) + sizeof(params);
    if (out.size() < 9 + n) return false;
    const std::uint8_t zcl[] = {0x14, 0x5F, 0x11, 0x00, 0x02, 0xF2, 0xFF, 0x41, static_cast<std::uint8_t>(n)};
    std::memcpy(out.data(), zcl, sizeof(zcl));
    std::memcpy(out.data() + sizeof(zcl), header, sizeof(header));
    std::memcpy(out.data() + sizeof(zcl) + sizeof(header), params, sizeof(params));
    out_size = sizeof(zcl) + n;
    return true;
}
constexpr TzConverter kTzExternalTemperature{
    .key = "external_temperature_input", .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
    .fn = tz_external_temperature, .user_config = nullptr};

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::generic::kFzBattery,
    &kFzStates,
    &kFzValveAlarm,
    &::zhc::lumi::kFzLumiHeartbeat,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &kTzSystemMode, &kTzPreset, &kTzWindowDetection, &kTzValveDetection, &kTzChildLock, &kTzAwayPreset,
    &kTzSchedule, &kTzCalibrate, &kTzExternalTemperature,
};
constexpr const char* kModels[] = { "lumi.airrtc.agl001" };
constexpr const char* kSystemModes[] = { "off", "heat" };
constexpr const char* kPresets[] = { "manual", "away", "auto" };
constexpr const char* kSensors[] = { "internal", "external" };
constexpr const char* kCalibrateValues[] = { "calibrate" };

constexpr Expose kExposes[] = {
    {"setup", ExposeType::Binary, Access::State, nullptr, "Indicates if the device is in setup mode (E11)", nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 30},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C",
     "Current temperature measured by the internal or external sensor", nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kSystemModes,
     std::size(kSystemModes)},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kPresets,
     std::size(kPresets)},
    {"sensor", ExposeType::Enum, Access::State, nullptr, "Select temperature sensor to use", kSensors, std::size(kSensors)},
    {"external_temperature_input", ExposeType::Numeric, Access::StateSet, "°C",
     "Input for remote temperature sensor (when sensor is set to external)", nullptr, 0, ExposeCategory::State, 0, 55},
    {"calibrated", ExposeType::Binary, Access::State, nullptr,
     "Indicates if this valve is calibrated, use the calibrate option to calibrate", nullptr, 0},
    {"calibrate", ExposeType::Enum, Access::StateSet, nullptr, "Calibrates the valve", kCalibrateValues,
     std::size(kCalibrateValues), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables window detection on the device",
     nullptr, 0},
    {"window_open", ExposeType::Binary, Access::State, nullptr, "Indicates if window is open", nullptr, 0},
    {"valve_detection", ExposeType::Binary, Access::StateSet, nullptr, "Determines if temperature control abnormalities "
     "should be detected", nullptr, 0},
    {"valve_alarm", ExposeType::Binary, Access::State, nullptr,
     "Notifies of a temperature control abnormality if valve detection is enabled", nullptr, 0},
    {"away_preset_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Away preset temperature", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"schedule", ExposeType::Binary, Access::StateSet, nullptr, "When enabled, the device will change its state based "
     "on your schedule settings", nullptr, 0},
};

// z2m configure: read the battery (0x040A) and genPowerCfg batteryVoltage.
constexpr std::uint8_t kReadBattery[] = { 0x0A, 0x04 };
constexpr std::uint8_t kReadVoltage[] = { 0x20, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0, 0x115F },
    { ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadVoltage, sizeof(kReadVoltage), 0, 0 },
};

}  // namespace

extern const PreparedDefinition kDefSRTS_A01{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="SRTS-A01",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=kSteps,.config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::lumi
