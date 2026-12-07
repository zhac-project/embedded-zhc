// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara RTCGQ13LM high precision motion sensor.
// z2m-source: lumi.ts #RTCGQ13LM (lumi.motion.agl04)
// lumi_occupancy (msOccupancySensing), lumi_specific (0x00F7 heartbeat, tag 105
// motion_sensitivity; 0x0102 detection_interval and 0x010C motion_sensitivity read
// back), fz.battery, lumi_detection_interval and lumi_motion_sensitivity. The old
// detection_period / trigger_indicator exposes were 0x0102 under another name and an
// attribute z2m reads on RTCGQ14LM only.
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzOccupancy,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
    &::zhc::lumi::kFzLumiSettingRead,
    &::zhc::lumi::kFzLumiBatteryVoltage,
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiDetectionInterval,
    &::zhc::lumi::kTzLumiMotionSensitivity,
};
constexpr const char* kModels[] = { "lumi.motion.agl04" };
}
constexpr Expose kExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"motion_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr,
     ::zhc::lumi::kLumiMotionSensitivityValues, std::size(::zhc::lumi::kLumiMotionSensitivityValues)},
    {"detection_interval", ExposeType::Numeric, Access::StateSet, "s", "Time interval for detecting actions", nullptr,
     0, ExposeCategory::State, 2, 65535},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
extern const PreparedDefinition kDefRTCGQ13LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "RTCGQ13LM", .vendor = "Xiaomi",
    .meta = nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = kTz, .to_zigbee_count = sizeof(kTz)/sizeof(kTz[0]),
    .configure = nullptr, .on_event = nullptr,
    // z2m lumi_occupancy: the hub clears occupancy detection_interval (60) + 2 s after the last motion.
    .occupancy_timeout = 62,
};
}
