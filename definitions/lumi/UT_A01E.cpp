// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Aqara UT-A01E — Floor heating thermostat W500.
// z2m-source: lumi.ts #UT-A01E (lumi.airrtc.aeu001)
//
// z2m (no lumi_basic): m.electricityMeter({power: {divisor: 1}, energy: {divisor:
// 1000}, current / voltage: false}), m.thermostat (local temperature +
// calibration, occupied heating setpoint 5-40, system_mode off / heat, running_state,
// setpoint hold + duration, min / max heat setpoint limits), m.humidity, and on
// manuSpecificLumi: preset 0x0311 {home 1, away 2, sleep 3, vacation 5, evening 6,
// manual 8}, state 0x0310 {working 0, idle 2} (read only), sensor 0x0280 {internal 0,
// external 1, ntc 2}, window_detection 0x0273, power_outage_memory 0x0201
// (lumiPowerOutageMemory), child_lock 0x0277, hysteresis 0x030C (0.1 °C) and
// w500NtcSensor: ntc_r25 0x0315 (u32 kΩ, Ω after a power cycle), ntc_beta 0x0316 (the
// beta in a float's low 16 bits), ntc_sensor_type (from both).
// configure: bind hvacThermostat, haElectricalMeasurement, seMetering; report
// localTemp {MIN, 1 h, 0.1 °C}, systemMode / runningState {MIN, MAX, 0}, activePower
// {10 s, MAX, 5 W}, currentSummDelivered {10 s, MAX, 0.1 kWh}; read the calibration,
// hold duration and setpoint limits.
// ntc_sensor_type writes r25 then beta (two frames; custom takes ntc_r25 / ntc_beta from the message or the kept state, as z2m's meta.message / meta.state); deferred: identify.
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iterator>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/lumi/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::lumi {
namespace {

using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
using ::zhc::lumi::lumi_setting_tz;
using ::zhc::generic::ZclWriteLookup;

constexpr ZclWriteLookup kPresetLut[] = {
    {"home", 1}, {"away", 2}, {"sleep", 3}, {"vacation", 5}, {"evening", 6}, {"manual", 8}};
constexpr ZclWriteLookup kStateLut[] = {{"working", 0}, {"idle", 2}};
constexpr ZclWriteLookup kSensorLut[] = {{"internal", 0}, {"external", 1}, {"ntc", 2}};

constexpr LumiSetting kPreset{0x0311, 0x20, LumiSettingKind::Enum, 1, 0, kPresetLut, std::size(kPresetLut)};
constexpr LumiSetting kState{0x0310, 0x20, LumiSettingKind::Enum, 1, 0, kStateLut, std::size(kStateLut)};
constexpr LumiSetting kSensor{0x0280, 0x20, LumiSettingKind::Enum, 1, 0, kSensorLut, std::size(kSensorLut)};
constexpr LumiSetting kWindowDetection{0x0273, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kChildLock{0x0277, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kHysteresis{0x030C, 0x20, LumiSettingKind::Numeric, 1, 0, nullptr, 0, 10};

constexpr TzConverter kTzPreset = lumi_setting_tz("preset", &kPreset);
constexpr TzConverter kTzSensor = lumi_setting_tz("sensor", &kSensor);
constexpr TzConverter kTzWindowDetection = lumi_setting_tz("window_detection", &kWindowDetection);
constexpr TzConverter kTzChildLock = lumi_setting_tz("child_lock", &kChildLock);
constexpr TzConverter kTzHysteresis = lumi_setting_tz("hysteresis", &kHysteresis);

constexpr ::zhc::lumi::LumiStateRead kStateRows[] = {{"state", &kState}};
constexpr ::zhc::lumi::LumiStateReads kStates{kStateRows, std::size(kStateRows)};
constexpr FzConverter kFzStates = ::zhc::lumi::lumi_setting_read_converter(&kStates);

// m.electricityMeter with fixed divisors: power = activePower, energy = currentSummDelivered / 1000.
constexpr ::zhc::generic::ZclAttrRow kPowerRows[] = {{0x050B, "power"}};
constexpr ::zhc::generic::ZclAttrMap kPowerMap{kPowerRows, std::size(kPowerRows)};
constexpr FzConverter kFzPower = ::zhc::generic::zcl_attr_fz("haElectricalMeasurement", &kPowerMap);
constexpr ::zhc::generic::ZclAttrRow kEnergyRows[] = {{0x0000, "energy", 1000}};
constexpr ::zhc::generic::ZclAttrMap kEnergyMap{kEnergyRows, std::size(kEnergyRows)};
constexpr FzConverter kFzEnergy = ::zhc::generic::zcl_attr_fz("seMetering", &kEnergyMap);

// ── w500NtcSensor ───────────────────────────────────────────────────
constexpr const char* kNtcTypes[] = {"ntc_10k", "ntc_50k", "ntc_100k", "custom"};
constexpr double kNtcPresetR25[] = {10, 50, 100};
constexpr double kNtcPresetBeta = 3950;

// w500Ntc.sensorType: a preset when R25 is one and the beta unknown or 3950.
const char* ntc_type(bool has_r25, double r25, bool has_beta, double beta) {
    if (!has_r25 || (has_beta && beta != kNtcPresetBeta)) return kNtcTypes[3];
    for (std::size_t i = 0; i < std::size(kNtcPresetR25); ++i)
        if (r25 == kNtcPresetR25[i]) return kNtcTypes[i];
    return kNtcTypes[3];
}
bool state_number(RuntimeContext& ctx, const char* key, double& out) {
    char b[48];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, b, sizeof(b))) return false;
    char* end = nullptr;
    out = std::strtod(b, &end);
    return end != b;
}
bool fz_ntc(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* r = msg.payload.find("789");   // 0x0315
    const Value* b = msg.payload.find("790");   // 0x0316
    bool has_r25 = false, has_beta = false;
    double r25 = 0, beta = 0;
    if (r && r->type == ValueType::Uint) {
        r25 = r->u >= 1000 ? static_cast<double>(r->u) / 1000 : static_cast<double>(r->u);   // decodeR25
        Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(r25);
        out.put("ntc_r25", o);
        has_r25 = true;
    }
    if (b && b->type == ValueType::Float) {
        // decodeBeta: a whole number as is, else the float's low 16 bits.
        if (std::floor(b->f) == b->f) {
            beta = b->f;
        } else {
            std::uint32_t bits = 0;
            std::memcpy(&bits, &b->f, sizeof(bits));
            beta = static_cast<double>(bits & 0xFFFF);
        }
        Value o{}; o.type = ValueType::Uint; o.u = static_cast<std::uint64_t>(beta);
        out.put("ntc_beta", o);
        has_beta = true;
    }
    if (!has_r25 && !has_beta) return false;
    if (!has_r25) has_r25 = state_number(ctx, "ntc_r25", r25);
    if (!has_beta) has_beta = state_number(ctx, "ntc_beta", beta);
    Value t{}; t.type = ValueType::StringRef; t.str = ntc_type(has_r25, r25, has_beta, beta);
    return out.put("ntc_sensor_type", t);
}
constexpr FzConverter kFzNtc{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ntc },
    .user_config       = nullptr,
};

// ntc_r25: a whole number of kΩ, 1-999, as u32. ntc_beta: 1000-9999, sent as the
// float32 (not a whole number) closest to it whose low 16 bits are the beta
// (w500Ntc.encodeBeta).
bool whole_num(double d, std::uint32_t lo, std::uint32_t hi, std::uint32_t& out) {
    if (std::floor(d) != d || d < lo || d > hi) return false;
    out = static_cast<std::uint32_t>(d);
    return true;
}
bool whole(const Value& in, std::uint32_t lo, std::uint32_t hi, std::uint32_t& out) {
    double d = 0;
    if (in.type == ValueType::Uint)       d = static_cast<double>(in.u);
    else if (in.type == ValueType::Int)   d = static_cast<double>(in.i);
    else if (in.type == ValueType::Float) d = in.f;
    else return false;
    return whole_num(d, lo, hi, out);
}
bool ntc_frame(std::uint16_t attr, std::uint8_t type, std::uint32_t wire, std::span<std::uint8_t> out, std::size_t& out_size) {
    if (out.size() < 12) return false;
    const std::uint8_t f[] = {0x14, 0x5F, 0x11, 0x00, 0x02, std::uint8_t(attr), std::uint8_t(attr >> 8), type,
                              std::uint8_t(wire), std::uint8_t(wire >> 8), std::uint8_t(wire >> 16),
                              std::uint8_t(wire >> 24)};
    std::memcpy(out.data(), f, sizeof(f));
    out_size = sizeof(f);
    return true;
}
bool ntc_r25_frame(std::uint32_t r25, std::span<std::uint8_t> out, std::size_t& out_size) {
    return ntc_frame(0x0315, 0x23, r25, out, out_size);
}
bool ntc_beta_frame(std::uint32_t beta, std::span<std::uint8_t> out, std::size_t& out_size) {
    std::uint32_t wire = 0;
    double best = -1;
    for (std::uint32_t high = 0x3F80; high <= 0x47FF; ++high) {
        const std::uint32_t bits = (high << 16) | beta;
        float f = 0;
        std::memcpy(&f, &bits, sizeof(f));
        if (std::floor(f) == f) continue;
        const double dist = std::fabs(static_cast<double>(f) - beta);
        if (best < 0 || dist < best) { best = dist; wire = bits; }
    }
    return ntc_frame(0x0316, 0x39, wire, out, out_size);
}
bool tz_ntc(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
            std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    std::uint32_t v = 0;
    if (key == "ntc_r25") return whole(in, 1, 999, v) && ntc_r25_frame(v, out, out_size);
    return whole(in, 1000, 9999, v) && ntc_beta_frame(v, out, out_size);
}
// z2m w500NtcSensor ntc_sensor_type: a preset writes its R25 and a beta of 3950, `custom` the message's ntc_r25 / ntc_beta (else the kept ones: meta.message ?? meta.state;
// either one missing throws); r25 first, then beta. The sibling keys of the message are taken, so the sender does not write them again.
bool tz_ntc_type(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                 std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (in.type != ValueType::StringRef || !in.str) return false;
    int idx = -1;
    for (std::size_t i = 0; i < std::size(kNtcTypes); ++i)
        if (std::strcmp(in.str, kNtcTypes[i]) == 0) idx = static_cast<int>(i);
    if (idx < 0) return false;
    std::uint32_t r25 = 0, beta = 0;
    if (idx < 3) {
        r25 = static_cast<std::uint32_t>(kNtcPresetR25[idx]);
        beta = static_cast<std::uint32_t>(kNtcPresetBeta);
    } else {
        double d25 = 0, dbeta = 0;
        const Value* m25 = tz_take(ctx, "ntc_r25");
        const Value* mbeta = tz_take(ctx, "ntc_beta");
        const bool has25 = m25 ? whole(*m25, 1, 999, r25) : (state_number(ctx, "ntc_r25", d25) && whole_num(d25, 1, 999, r25));
        const bool hasbeta = mbeta ? whole(*mbeta, 1000, 9999, beta) : (state_number(ctx, "ntc_beta", dbeta) && whole_num(dbeta, 1000, 9999, beta));
        if (!has25 || !hasbeta) return false;
    }
    if (ctx.tz_frame == 0) {
        ctx.tz_frames_after = 1;
        return ntc_r25_frame(r25, out, out_size);
    }
    return ntc_beta_frame(beta, out, out_size);
}
constexpr TzConverter kTzNtcR25{
    .key = "ntc_r25", .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
    .fn = tz_ntc, .user_config = nullptr};
constexpr TzConverter kTzNtcBeta{
    .key = "ntc_beta", .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
    .fn = tz_ntc, .user_config = nullptr};
constexpr TzConverter kTzNtcType{
    .key = "ntc_sensor_type", .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
    .fn = tz_ntc_type, .user_config = nullptr};

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &kFzPower,
    &kFzEnergy,
    &::zhc::generic::kFzHumidity,
    &kFzStates,                          // state + the LumiSetting writers' read-back
    &::zhc::lumi::kFzLumiSettings,       // power_outage_memory read-back
    &kFzNtc,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostat,      // system_mode
    &::zhc::generic::kTzThermostatLocalTemperatureCalibration,
    &::zhc::generic::kTzThermostatTemperatureSetpointHold,
    &::zhc::generic::kTzThermostatTemperatureSetpointHoldDuration,
    &::zhc::generic::kTzMinHeatSetpointLimit,
    &::zhc::generic::kTzMaxHeatSetpointLimit,
    &kTzPreset, &kTzSensor, &kTzWindowDetection, &::zhc::lumi::kTzLumiPowerOutageMemory, &kTzChildLock,
    &kTzHysteresis, &kTzNtcR25, &kTzNtcBeta, &kTzNtcType,
};
constexpr const char* kModels[] = { "lumi.airrtc.aeu001" };
constexpr const char* kSystemModes[] = { "off", "heat" };
constexpr const char* kRunningStates[] = { "idle", "heat", "cool", "fan_only" };
constexpr const char* kPresets[] = { "home", "away", "sleep", "vacation", "evening", "manual" };
constexpr const char* kStatesV[] = { "working", "idle" };
constexpr const char* kSensors[] = { "internal", "external", "ntc" };

constexpr Expose kExposes[] = {
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device",
     nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the "
     "local temperature (-2.5 to 2.5)", nullptr, 0, ExposeCategory::Config},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 40},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kSystemModes,
     std::size(kSystemModes)},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunningStates,
     std::size(kRunningStates)},
    {"temperature_setpoint_hold", ExposeType::Binary, Access::StateSet, nullptr,
     "Prevent changes. `false` = run normally. `true` = prevent from making changes.", nullptr, 0},
    {"temperature_setpoint_hold_duration", ExposeType::Numeric, Access::StateSet, nullptr,
     "Period in minutes for which the setpoint hold will be active (65535 - forever)", nullptr, 0,
     ExposeCategory::State, 0, 65535},
    {"max_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Maximum Heating set point limit",
     nullptr, 0, ExposeCategory::Config, 5, 30},
    {"min_heat_setpoint_limit", ExposeType::Numeric, Access::StateSet, "°C", "Minimum Heating set point limit",
     nullptr, 0, ExposeCategory::Config, 5, 30},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Preset", kPresets, std::size(kPresets)},
    {"state", ExposeType::Enum, Access::State, nullptr, "State", kStatesV, std::size(kStatesV)},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Temperature sensor source", kSensors, std::size(kSensors)},
    {"ntc_sensor_type", ExposeType::Enum, Access::StateSet, nullptr, "NTC sensor type (k - kOhm), the presets use a beta of 3950. For other sensors set 'ntc_r25' and 'ntc_beta', the type then becomes custom", kNtcTypes,
     std::size(kNtcTypes)},
    {"ntc_r25", ExposeType::Numeric, Access::StateSet, "kΩ", "Resistance of the NTC sensor at 25 °C (R25)", nullptr, 0,
     ExposeCategory::Config, 1, 999, 1},
    {"ntc_beta", ExposeType::Numeric, Access::StateSet, "K", "Beta (B) value of the NTC sensor", nullptr, 0,
     ExposeCategory::Config, 1000, 9999, 1},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables window detection on the device",
     nullptr, 0},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     nullptr, 0},
    {"hysteresis", ExposeType::Numeric, Access::StateSet, "°C", "Hysteresis", nullptr, 0, ExposeCategory::State, 0, 3},
};

constexpr BindingSpec kBindings[] = {
    {1, 0x0201},   // hvacThermostat
    ZHC_METER_BIND,
};
constexpr ReportingSpec kReports[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0, kReportFlagOptional},     // localTemp
    {1, 0x0201, 0x001C, 0x30, 0, 65000, 0, 0, kReportFlagOptional},     // systemMode
    {1, 0x0201, 0x0029, 0x19, 0, 65000, 0, 0, kReportFlagOptional},     // runningState
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 5),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr std::uint8_t kReadThermostat[] = { 0x10, 0x00, 0x24, 0x00, 0x15, 0x00, 0x16, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadThermostat, sizeof(kReadThermostat), 0, 0 },
};

}  // namespace

extern const PreparedDefinition kDefUT_A01E{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="UT-A01E",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .bindings_optional_count=2,
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps,.config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::lumi
