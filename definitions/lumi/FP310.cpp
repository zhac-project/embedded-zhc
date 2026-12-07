// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara FP310 presence sensor.
// z2m-source: lumi.ts #FP310 (lumi.sensor_occupy.acn1)
// m.temperature / m.humidity / m.illuminance on the standard clusters; the 0xFCC0
// 0x00F7 heartbeat (lumi_specific + lumiBattery on tag 0x17, 2850-3000 mV) gives
// battery, voltage and the outage count, and the hub answers the "leave" flag
// (lumiPreventLeave). On manuSpecificLumi: presence 0x0142 (fp1ePresence, 1 =
// true; bound, reported and read at configure, z2m v26.125.0), target_distance
// 0x015F, presence_sensitivity 0x010C, absence_delay_timer 0x0197, the AI switches,
// spatial_learning / restart_device / track_target_distance, the sampling and
// reporting settings, fp310DetectionRange (0x019A, 0.25 m per zone) and the LED
// night switch and schedule.
// Not ported: identify (no genIdentify writer in the hub yet).
// NOTE: `occupancy` populates only if the device mirrors presence onto
// standard msOccupancySensing.
#include "definitions/lumi/_shared.hpp"
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::lumi {
namespace {
// z2m lumi_specific + lumiBattery({voltageToPercentage: {min: 2850, max: 3000},
// voltageAttribute: 0x0017}).
constexpr ::zhc::lumi::LumiHeartbeatOpts kHeartbeatOpts{
    .specific = true, .tag1_battery = false, .lb_volt_tag = 0x17, .lb_pct_tag = 1,
    .lb_curve = true, .min_mv = 2850, .max_mv = 3000,
};
constexpr FzConverter kFzHeartbeat = ::zhc::lumi::lumi_heartbeat_converter(&kHeartbeatOpts);
constexpr ::zhc::lumi::LumiStateRead kReadList[] = {
    {"presence", &::zhc::lumi::kLumiSettingPresence},
    {"target_distance", &::zhc::lumi::kLumiSettingTargetDistance},
};
constexpr ::zhc::lumi::LumiStateReads kReads{kReadList, sizeof(kReadList) / sizeof(kReadList[0])};
constexpr FzConverter kFzStates = ::zhc::lumi::lumi_setting_read_converter(&kReads);
constexpr TzConverter kTzPresenceSensitivity =
    ::zhc::lumi::lumi_setting_tz("presence_sensitivity", &::zhc::lumi::kLumiSettingMotionSensitivity);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzIlluminance,
    &::zhc::generic::kFzOccupancy,
    &kFzHeartbeat,
    &::zhc::lumi::kFzLumiPreventLeave,
    &::zhc::lumi::kFzLumiSettings,      // led_disabled_night
    &kFzStates,                         // presence, target_distance + the LumiSetting writers
    &::zhc::lumi::kFzLumiFp310DetectionRange,
    &::zhc::lumi::kFzLumiLedNightTime,
};
const TzConverter* const kTz[] = {
    &kTzPresenceSensitivity,
    ZHC_LUMI_FP300_TZ,
    &::zhc::lumi::kTzLumiFp310DetectionRange,
};
constexpr const char* kModels[] = { "lumi.sensor_occupy.acn1" };
}  // namespace

constexpr Expose kAutoExposes[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity",    ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"occupancy",   ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"battery",     ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0},
    {"voltage",     ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"presence_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Presence Detection Sensitivity",
     ::zhc::lumi::kLumiMotionSensitivityValues, std::size(::zhc::lumi::kLumiMotionSensitivityValues)},
    {"absence_delay_timer", ExposeType::Numeric, Access::StateSet, "sec",
     "Value for delay before the device reports absence when no presence is detected", nullptr, 0,
     ExposeCategory::State, 10, 300, 5},
    ZHC_LUMI_FP1E_EXPOSES,
    ZHC_LUMI_FP300_EXPOSES,
    {"detection_range", ExposeType::Numeric, Access::StateSet, "m",
     "Specifies the range that is being detected. Press the on-device button to wake the device up and refresh "
     "it's settings.", nullptr, 0, ExposeCategory::State, 0, 6},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0402},  // msTemperatureMeasurement
    {1, 0x0405},  // msRelativeHumidity
    {1, 0x0400},  // msIlluminanceMeasurement
};
// z2m v26.125.0 (#13384): report 0x0142 so presence keeps updating after idle,
// and read it at configure. z2m also binds manuSpecificLumi; no lumi def here
// does (3b74e93): the device reports 0xFCC0 to the coordinator unbound.
constexpr ReportingSpec kReports[] = {
    {1, 0xFCC0, 0x0142, 0x20, 0, 3600, 1, 0x115F},
};
constexpr std::uint8_t kReadPresence[] = { 0x42, 0x01 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadPresence, sizeof(kReadPresence), 0, 0x115F },
};

extern const PreparedDefinition kDefFP310{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model="FP310",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};
}  // namespace zhc::devices::lumi
