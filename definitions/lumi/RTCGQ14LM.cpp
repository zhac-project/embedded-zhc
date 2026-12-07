// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara RTCGQ14LM motion sensor P1.
// z2m-source: lumi.ts #RTCGQ14LM (lumi.motion.ac02)
// lumi_occupancy_illuminance (0xFCC0 0x0112 → occupancy + illuminance),
// lumi_specific (0x00F7 heartbeat, tags 101 illuminance, 105 detection_interval,
// 106 motion_sensitivity, 107 trigger_indicator; 0x0102 / 0x010C / 0x0152 read
// back), fz.battery, lumi_detection_interval, lumi_motion_sensitivity and
// lumi_trigger_indicator. msIlluminanceMeasurement reports stay ignored, as z2m
// does not read them here.
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzOccupancy,
    &::zhc::generic::kFzIgnoreIlluminanceReport,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
    &::zhc::lumi::kFzLumiOccupancyIlluminance,
    &::zhc::lumi::kFzLumiSettingRead,
    &::zhc::lumi::kFzLumiBatteryVoltage,
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiDetectionInterval,
    &::zhc::lumi::kTzLumiMotionSensitivity,
    &::zhc::lumi::kTzLumiTriggerIndicator,
};
constexpr const char* kModels[] = { "lumi.motion.ac02" };
}
constexpr Expose kExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"motion_sensitivity", ExposeType::Enum, Access::StateSet, nullptr,
     "Select motion sensitivity to use. Press pairing button right before changing this otherwise it will fail.",
     ::zhc::lumi::kLumiMotionSensitivityValues, std::size(::zhc::lumi::kLumiMotionSensitivityValues)},
    {"detection_interval", ExposeType::Numeric, Access::StateSet, "s",
     "Time interval between action detection. Press pairing button right before changing this otherwise it will fail.",
     nullptr, 0},
    {"trigger_indicator", ExposeType::Binary, Access::StateSet, nullptr,
     "When this option is enabled then blue LED will blink once when motion is detected. Press pairing button right "
     "before changing this otherwise it will fail.", nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
extern const PreparedDefinition kDefRTCGQ14LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "RTCGQ14LM", .vendor = "Xiaomi",
    .meta = nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = kTz, .to_zigbee_count = sizeof(kTz)/sizeof(kTz[0]),
    .configure = nullptr, .on_event = nullptr,
    // z2m lumi_occupancy_illuminance: the hub clears occupancy detection_interval (30) + 2 s after the last motion.
    .occupancy_timeout = 32,
};
}
