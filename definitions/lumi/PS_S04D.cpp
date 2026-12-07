// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara PS-S04D presence sensor FP300.
// z2m-source: lumi.ts #PS-S04D (lumi.sensor_occupy.agl8)
// lumi_specific + lumiBattery (0x00F7 tags 23 voltage / 24 percentage), the hub
// answers the "leave" flag (lumiPreventLeave); m.temperature / m.humidity /
// m.illuminance on the standard clusters; on manuSpecificLumi: presence 0x0142
// (lumi_specific + fp1ePresence: 1 = true), pir_detection 0x014D, target_distance
// 0x015F, motion_sensitivity 0x010C, presence_detection_options 0x0199,
// absence_delay_timer 0x0197, pir_detection_interval 0x014F, the AI switches,
// spatial_learning / restart_device / track_target_distance, the sampling and
// reporting settings, fp300DetectionRange (0x019A: detection_range and its 24
// bands detection_range_<n>, z2m's detection_range_composite flattened) and the
// LED night switch and schedule. configure reads the settings and the 0x00F7
// struct and reports 0x0142 / 0x014D (z2m also binds manuSpecificLumi; no lumi
// def does).
// Not ported: identify (no genIdentify writer in the hub yet) and fp300BatteryPoll
// (a z2m-side poll of 0x00F7 when the device wakes).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
// z2m lumi_specific + lumiBattery({voltageAttribute: 0x17, percentageAttribute: 0x18}).
constexpr ::zhc::lumi::LumiHeartbeatOpts kHeartbeatOpts{
    .specific = true, .tag1_battery = false, .lb_volt_tag = 0x17, .lb_pct_tag = 0x18,
    .lb_curve = false, .min_mv = 0, .max_mv = 0,
};
constexpr FzConverter kFzHeartbeat = ::zhc::lumi::lumi_heartbeat_converter(&kHeartbeatOpts);
constexpr ::zhc::generic::ZclWriteLookup kOptionsLut[] = {{"both", 0}, {"mmwave", 1}, {"pir", 2}};
constexpr LumiSetting kDetectionOptions{0x0199, 0x20, LumiSettingKind::Enum, 1, 0, kOptionsLut,
                                        sizeof(kOptionsLut) / sizeof(kOptionsLut[0])};
constexpr LumiSetting kPirInterval{0x014F, 0x21, LumiSettingKind::Numeric};
constexpr LumiSetting kPirDetection{0x014D, 0x20, LumiSettingKind::Binary};
constexpr ::zhc::lumi::LumiStateRead kReadList[] = {
    {"presence", &::zhc::lumi::kLumiSettingPresence},
    {"pir_detection", &kPirDetection},
    {"target_distance", &::zhc::lumi::kLumiSettingTargetDistance},
};
constexpr ::zhc::lumi::LumiStateReads kReads{kReadList, sizeof(kReadList) / sizeof(kReadList[0])};
constexpr FzConverter kFzStates = ::zhc::lumi::lumi_setting_read_converter(&kReads);
constexpr TzConverter kTzDetectionOptions = ::zhc::lumi::lumi_setting_tz("presence_detection_options", &kDetectionOptions);
constexpr TzConverter kTzPirInterval = ::zhc::lumi::lumi_setting_tz("pir_detection_interval", &kPirInterval);
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &kFzHeartbeat,
    &::zhc::lumi::kFzLumiPreventLeave,
    &::zhc::lumi::kFzLumiSettings,      // led_disabled_night
    &kFzStates,                         // presence, pir_detection, target_distance + the LumiSetting writers
    &::zhc::lumi::kFzLumiFp300DetectionRange,
    &::zhc::lumi::kFzLumiLedNightTime,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzIlluminance,
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiMotionSensitivity,
    &kTzDetectionOptions,
    &kTzPirInterval,
    ZHC_LUMI_FP300_TZ,
    &::zhc::lumi::kTzLumiFp300DetectionRange,   // detection_range and detection_range_<n>: any key, keep it last
};
constexpr const char* kModels[] = { "lumi.sensor_occupy.agl8" };
constexpr const char* kDetectionOptionValues[] = {"both", "mmwave", "pir"};
// z2m's configure reads the settings and the 0x00F7 struct: firmware 0.0.0_6542 "does
// not push the 0x00F7 struct on its own".
constexpr std::uint8_t kReadSettings[] = {0x0C, 0x01, 0x42, 0x01, 0x4F, 0x01, 0x97, 0x01, 0x9A, 0x01};
constexpr std::uint8_t kReadHeartbeat[] = {0xF7, 0x00};
constexpr ConfigStep kConfigSteps[] = {
    {ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadSettings, sizeof(kReadSettings), 0, /*manu_code=*/0x115F},
    {ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadHeartbeat, sizeof(kReadHeartbeat), 0, /*manu_code=*/0x115F},
};
// "Configure reporting so presence (0x0142) and PIR detection (0x014d) update autonomously."
// m.illuminance / m.humidity / m.temperature: their default reporting {10 s, 1 h}.
constexpr ReportingSpec kReports[] = {
    {1, 0xFCC0, 0x0142, 0x20, 0, 3600, 1, 0x115F},
    {1, 0xFCC0, 0x014D, 0x20, 0, 3600, 1, 0x115F},
    {1, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0},     // illuminance, change 5
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0},   // humidity, 1 %
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},   // temperature, 1 °C
};
constexpr BindingSpec kBindings[] = {
    {1, 0x0402},  // msTemperatureMeasurement
    {1, 0x0405},  // msRelativeHumidity
    {1, 0x0400},  // msIlluminanceMeasurement
};
}
constexpr Expose kExposes[] = {
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"motion_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Presence Detection Sensitivity.",
     ::zhc::lumi::kLumiMotionSensitivityValues, std::size(::zhc::lumi::kLumiMotionSensitivityValues)},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"pir_detection", ExposeType::Binary, Access::State, nullptr,
     "Indicates whether the PIR sensor detects motion (in mmWave + PIR mode after mmWave presence detection PIR "
     "sensors gets turned off so this attribute might change to false although the presence is detected).",
     nullptr, 0},
    {"presence_detection_options", ExposeType::Enum, Access::StateSet, nullptr, "Presence detection sensor type",
     kDetectionOptionValues, std::size(kDetectionOptionValues)},
    {"absence_delay_timer", ExposeType::Numeric, Access::StateSet, "sec",
     "Value for delay before the device reports absence when no presence is detected", nullptr, 0,
     ExposeCategory::State, 1, 300, 1},
    {"pir_detection_interval", ExposeType::Numeric, Access::StateSet, "sec",
     "Higher detection frequency results in higher accuracy but lower battery life.", nullptr, 0,
     ExposeCategory::State, 2, 300, 1},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    ZHC_LUMI_FP1E_EXPOSES,
    ZHC_LUMI_FP300_EXPOSES,
    {"detection_range", ExposeType::Numeric, Access::StateSet, nullptr,
     "Specifies the range that is being detected. Requires mmWave radar mode. Press the on-device button to wake the "
     "device up and refresh its' settings.", nullptr, 0, ExposeCategory::State, 0, 16777215, 1},
    {"detection_range_0", ExposeType::Binary, Access::Set, nullptr, "0.00m - 0.25m", nullptr, 0},
    {"detection_range_1", ExposeType::Binary, Access::Set, nullptr, "0.25m - 0.50m", nullptr, 0},
    {"detection_range_2", ExposeType::Binary, Access::Set, nullptr, "0.50m - 0.75m", nullptr, 0},
    {"detection_range_3", ExposeType::Binary, Access::Set, nullptr, "0.75m - 1.00m", nullptr, 0},
    {"detection_range_4", ExposeType::Binary, Access::Set, nullptr, "1.00m - 1.25m", nullptr, 0},
    {"detection_range_5", ExposeType::Binary, Access::Set, nullptr, "1.25m - 1.50m", nullptr, 0},
    {"detection_range_6", ExposeType::Binary, Access::Set, nullptr, "1.50m - 1.75m", nullptr, 0},
    {"detection_range_7", ExposeType::Binary, Access::Set, nullptr, "1.75m - 2.00m", nullptr, 0},
    {"detection_range_8", ExposeType::Binary, Access::Set, nullptr, "2.00m - 2.25m", nullptr, 0},
    {"detection_range_9", ExposeType::Binary, Access::Set, nullptr, "2.25m - 2.50m", nullptr, 0},
    {"detection_range_10", ExposeType::Binary, Access::Set, nullptr, "2.50m - 2.75m", nullptr, 0},
    {"detection_range_11", ExposeType::Binary, Access::Set, nullptr, "2.75m - 3.00m", nullptr, 0},
    {"detection_range_12", ExposeType::Binary, Access::Set, nullptr, "3.00m - 3.25m", nullptr, 0},
    {"detection_range_13", ExposeType::Binary, Access::Set, nullptr, "3.25m - 3.50m", nullptr, 0},
    {"detection_range_14", ExposeType::Binary, Access::Set, nullptr, "3.50m - 3.75m", nullptr, 0},
    {"detection_range_15", ExposeType::Binary, Access::Set, nullptr, "3.75m - 4.00m", nullptr, 0},
    {"detection_range_16", ExposeType::Binary, Access::Set, nullptr, "4.00m - 4.25m", nullptr, 0},
    {"detection_range_17", ExposeType::Binary, Access::Set, nullptr, "4.25m - 4.50m", nullptr, 0},
    {"detection_range_18", ExposeType::Binary, Access::Set, nullptr, "4.50m - 4.75m", nullptr, 0},
    {"detection_range_19", ExposeType::Binary, Access::Set, nullptr, "4.75m - 5.00m", nullptr, 0},
    {"detection_range_20", ExposeType::Binary, Access::Set, nullptr, "5.00m - 5.25m", nullptr, 0},
    {"detection_range_21", ExposeType::Binary, Access::Set, nullptr, "5.25m - 5.50m", nullptr, 0},
    {"detection_range_22", ExposeType::Binary, Access::Set, nullptr, "5.50m - 5.75m", nullptr, 0},
    {"detection_range_23", ExposeType::Binary, Access::Set, nullptr, "5.75m - 6.00m", nullptr, 0},
};
extern const PreparedDefinition kDefPS_S04D{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="PS-S04D",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps = kConfigSteps,
    .config_steps_count = sizeof(kConfigSteps)/sizeof(kConfigSteps[0]),
};
}
