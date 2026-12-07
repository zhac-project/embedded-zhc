// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Aqara WT-A03E — Radiator thermostat W600.
// z2m-source: lumi.ts #WT-A03E (lumi.airrtc.aeu005)
//
// Ported (no lumi_basic in z2m):
//   * w600Thermostat's stateless part: fz.thermostat on endpoint 1 (local
//     temperature, calibration -5..5, occupied heating setpoint 5-30, hold duration),
//     tempSetpointHold as override_active, endpoint 2's localTemp as
//     local_temperature_internal; preset 0x0311 {home 1, away 2, sleep 3, vacation 5,
//     wind_down 6, none 255}; running_state from the valve position (> 0 heat, 0 idle).
//   * w600Heartbeat (0x00F7): battery tag 0x18, voltage tag 0x17, tag 0x9C's status
//     byte 4 (0x0D / 0x0E window open, 0x10 valve alarm, 0x00 neither).
//   * calibrate 0x0270, calibrated 0x027B {not_ready, ready, error, in_progress},
//     temperature_control_abnormal_notification 0x0274, display_flip 0x0330,
//     window_detection 0x0273, child_lock 0x0277, anti_freeze_temperature 0x0279
//     (u32, 0.01 °C), w600ValvePosition 0x0360 (float %).
//   * configure: bind hvacThermostat, report localTemp / occupiedHeatingSetpoint
//     {MIN, 1 h, 0.1 °C}; read 0x0271 / 0x027D / 0x0311 and the hold.
// The setpoint and preset writes are z2m's first write only: z2m also switches
// heating on first when it is off, and sets the hold (tempSetpointHold = 1) while the
// schedule runs — it decides from the device state and its own timers.
// Deferred (the W600 extends keep device state and timers or write several
// frames): system_mode (derived from 0x0271 heating + 0x027D schedule, written as up
// to three frames), schedule, sensor / external_temperature_input /
// external_temperature_problem (0xFFF2 sensor binding), preset_*_temperature (0x0317
// table), weekly_schedule_* / save_schedule / clear_schedule / schedule_upload_status
// (an OTA-image upload), customTimeResponse, identify.
#include <cmath>
#include <cstring>
#include <iterator>

#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"

namespace zhc::devices::lumi {
namespace {

using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
using ::zhc::lumi::lumi_setting_tz;
using ::zhc::generic::ZclWriteLookup;

constexpr ZclWriteLookup kPresetLut[] = {{"home", 1}, {"away", 2}, {"sleep", 3}, {"vacation", 5}, {"wind_down", 6}};
constexpr ZclWriteLookup kPresetNoneLut[] = {{"none", 255}};
constexpr ZclWriteLookup kCalibratedLut[] = {{"not_ready", 0}, {"ready", 1}, {"error", 2}, {"in_progress", 3}};

constexpr LumiSetting kPreset{0x0311, 0x20, LumiSettingKind::Enum, 1, 0, kPresetLut, std::size(kPresetLut)};
constexpr LumiSetting kPresetNone{0x0311, 0x20, LumiSettingKind::Enum, 1, 0, kPresetNoneLut, std::size(kPresetNoneLut)};
constexpr LumiSetting kCalibrate{0x0270, 0x20, LumiSettingKind::Command};
constexpr LumiSetting kCalibrated{0x027B, 0x20, LumiSettingKind::Enum, 1, 0, kCalibratedLut, std::size(kCalibratedLut)};
constexpr LumiSetting kAbnormal{0x0274, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kDisplayFlip{0x0330, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kWindowDetection{0x0273, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kChildLock{0x0277, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kAntiFreeze{0x0279, 0x23, LumiSettingKind::Numeric, 1, 0, nullptr, 0, 100};

constexpr TzConverter kTzPreset = lumi_setting_tz("preset", &kPreset);
constexpr TzConverter kTzCalibrate = lumi_setting_tz("calibrate", &kCalibrate);
constexpr TzConverter kTzAbnormal = lumi_setting_tz("temperature_control_abnormal_notification", &kAbnormal);
constexpr TzConverter kTzDisplayFlip = lumi_setting_tz("display_flip", &kDisplayFlip);
constexpr TzConverter kTzWindowDetection = lumi_setting_tz("window_detection", &kWindowDetection);
constexpr TzConverter kTzChildLock = lumi_setting_tz("child_lock", &kChildLock);
constexpr TzConverter kTzAntiFreeze = lumi_setting_tz("anti_freeze_temperature", &kAntiFreeze);

constexpr ::zhc::lumi::LumiStateRead kStateRows[] = {{"preset", &kPresetNone}, {"calibrated", &kCalibrated}};
constexpr ::zhc::lumi::LumiStateReads kStates{kStateRows, std::size(kStateRows)};
constexpr FzConverter kFzStates = ::zhc::lumi::lumi_setting_read_converter(&kStates);

constexpr FzConverter lumi_fz(FromZigbeeFn fn) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "manuSpecificLumi",
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fn },
        .user_config       = nullptr,
    };
}

// w600Thermostat's fz.thermostat: endpoint 2 is the internal sensor; the hold is override_active.
bool fz_w600_thermostat(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                   RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> t{};
    if (!::zhc::generic::fz_thermostat_z2m(msg, self, def, ctx, t)) return false;
    bool any = false;
    for (std::uint8_t i = 0; i < t.count; ++i) {
        const char* key = t.items[i].key;
        if (msg.src_endpoint == 2) {
            if (std::strcmp(key, "local_temperature") == 0) any |= out.put("local_temperature_internal", t.items[i].value);
            continue;
        }
        if (std::strcmp(key, "temperature_setpoint_hold") == 0) key = "override_active";
        any |= out.put(key, t.items[i].value);
    }
    return any;
}
constexpr FzConverter kFzW600Thermostat{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_w600_thermostat },
    .user_config       = nullptr,
};

// w600ValvePosition (0x0360 float, precision 2) and the running state it gives.
bool fz_valve(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("864");
    if (!v || v->type != ValueType::Float || !(v->f == v->f)) return false;
    Value p{}; p.type = ValueType::Float; p.f = std::round(v->f * 100.0f) / 100.0f;
    out.put("position", p);
    if (v->f < 0) return true;
    Value r{}; r.type = ValueType::StringRef; r.str = v->f > 0 ? "heat" : "idle";
    return out.put("running_state", r);
}
constexpr FzConverter kFzValve = lumi_fz(fz_valve);

// w600Heartbeat: 0x00F7 records [tag, type, value]; 0x17 voltage, 0x18 battery, 0x9C status buffer.
bool fz_heartbeat(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* raw = msg.payload.find("247");
    if (!raw || raw->type != ValueType::BytesRef) return false;
    const auto b = raw->bytes;
    bool any = false;
    std::size_t i = 0;
    while (i + 2 <= b.size()) {
        const std::uint8_t tag = b[i], type = b[i + 1];
        i += 2;
        std::size_t len = 0;
        switch (type) {
            case 0x10: case 0x20: case 0x30: case 0x28: len = 1; break;
            case 0x21: case 0x31: case 0x29: len = 2; break;
            case 0x23: len = 4; break;
            case 0x41:
                if (i + 1 > b.size()) return any;
                len = b[i];
                ++i;
                break;
            default: return any;   // z2m stops at a type it does not know
        }
        if (i + len > b.size()) return any;
        std::uint32_t u = 0;
        for (std::size_t k = 0; k < len && type != 0x41; ++k) u |= std::uint32_t(b[i + k]) << (8 * k);
        if (tag == 0x18 && type != 0x41) {
            Value o{}; o.type = ValueType::Uint; o.u = u > 100 ? 100 : u;
            any |= out.put("battery", o);
        } else if (tag == 0x17 && type != 0x41 && u > 0) {
            Value o{}; o.type = ValueType::Uint; o.u = u;
            any |= out.put("voltage", o);
        } else if (tag == 0x9C && type == 0x41 && len >= 8) {
            const std::uint8_t s = b[i + 4];
            Value o{}; o.type = ValueType::Bool;
            if (s == 0x00 || s == 0x0D || s == 0x0E) { o.b = s != 0x00; any |= out.put("window_open", o); }
            if (s == 0x00 || s == 0x0D || s == 0x0E || s == 0x10) { o.b = s == 0x10; any |= out.put("valve_alarm", o); }
        }
        i += len;
    }
    return any;
}
constexpr FzConverter kFzHeartbeat = lumi_fz(fz_heartbeat);

const FzConverter* const kFz[] = {
    &kFzW600Thermostat,
    &kFzStates,     // preset none, calibrated + the LumiSetting writers' read-back
    &kFzValve,
    &kFzHeartbeat,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibration,
    &::zhc::generic::kTzThermostatTemperatureSetpointHoldDuration,
    &kTzPreset, &kTzCalibrate, &kTzAbnormal, &kTzDisplayFlip, &kTzWindowDetection, &kTzChildLock, &kTzAntiFreeze,
};
constexpr const char* kModels[] = { "lumi.airrtc.aeu005" };
constexpr const char* kRunningStates[] = { "idle", "heat" };
constexpr const char* kPresets[] = { "home", "away", "sleep", "vacation", "wind_down", "none" };
constexpr const char* kCalibrateValues[] = { "start" };
constexpr const char* kCalibratedValues[] = { "not_ready", "ready", "error", "in_progress" };

constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Battery percentage", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"valve_alarm", ExposeType::Binary, Access::State, nullptr,
     "Indicates whether temperature control abnormal notification has reported an active alert", nullptr, 0},
    {"window_open", ExposeType::Binary, Access::State, nullptr,
     "Indicates whether open window detection has reported an open window", nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature used by the thermostat",
     nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C",
     "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::Config, -5, 5},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 30},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunningStates,
     std::size(kRunningStates)},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Selected preset scene", kPresets, std::size(kPresets)},
    {"temperature_setpoint_hold_duration", ExposeType::Numeric, Access::StateSet, "min",
     "Duration in minutes for the current manual override. 0 means until next schedule event, 65535 means "
     "indefinitely.", nullptr, 0, ExposeCategory::Config, 0, 65535},
    {"override_active", ExposeType::Binary, Access::State, nullptr, "Temporary manual override active", nullptr, 0},
    {"local_temperature_internal", ExposeType::Numeric, Access::State, "°C",
     "Temperature measured by the thermostat's internal sensor", nullptr, 0, ExposeCategory::Diagnostic},
    {"calibrate", ExposeType::Enum, Access::Set, nullptr, "Start valve calibration", kCalibrateValues,
     std::size(kCalibrateValues), ExposeCategory::Config},
    {"calibrated", ExposeType::Enum, Access::State, nullptr, "Valve calibration state", kCalibratedValues,
     std::size(kCalibratedValues)},
    {"temperature_control_abnormal_notification", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable or disable reporting of abnormal temperature control status", nullptr, 0, ExposeCategory::Config},
    {"display_flip", ExposeType::Binary, Access::StateSet, nullptr, "Flip the display orientation", nullptr, 0,
     ExposeCategory::Config},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable or disable open window detection", nullptr, 0, ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Lock or unlock the physical controls on the device",
     nullptr, 0, ExposeCategory::Config},
    {"anti_freeze_temperature", ExposeType::Numeric, Access::StateSet, "°C",
     "Minimum temperature limit for frost protection", nullptr, 0, ExposeCategory::Config, 5, 15},
    {"position", ExposeType::Numeric, Access::State, "%", "Position of the valve, 100% is fully open", nullptr, 0,
     ExposeCategory::State, 0, 100},
};

constexpr BindingSpec kBindings[] = {
    {1, 0x0201},   // hvacThermostat
};
constexpr ReportingSpec kReports[] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0, kReportFlagOptional},   // localTemp
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0, kReportFlagOptional},   // occupiedHeatingSetpoint
};
constexpr std::uint8_t kReadLumi[] = { 0x71, 0x02, 0x7D, 0x02, 0x11, 0x03 };
constexpr std::uint8_t kReadThermostat[] = { 0x23, 0x00, 0x10, 0x00, 0x24, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadLumi, sizeof(kReadLumi), 0, 0x115F },
    { ConfigStepOp::Read, 1, 0x0201, 0x00, 0, kReadThermostat, sizeof(kReadThermostat), 0, 0 },
};

}  // namespace

extern const PreparedDefinition kDefWT_A03E{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="WT-A03E",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps,.config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::lumi
