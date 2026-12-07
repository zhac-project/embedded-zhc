// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara RTCGQ12LM motion sensor T1.
// z2m-source: lumi.ts #RTCGQ12LM (lumi.motion.agl02)
// lumi_occupancy_illuminance (0xFCC0 0x0112 → occupancy + illuminance),
// lumi_specific (0x00F7 heartbeat: battery, voltage, device temperature, outage
// count, tag 101 illuminance; 0x0102 detection_interval read back), fz.battery and
// lumi_detection_interval (0x0102 u8, s).
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzOccupancy,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
    &::zhc::lumi::kFzLumiOccupancyIlluminance,
    &::zhc::lumi::kFzLumiSettingRead,
    &::zhc::lumi::kFzLumiBatteryVoltage,
};
const TzConverter* const kTz[] = { &::zhc::lumi::kTzLumiDetectionInterval };
constexpr const char* kModels[] = { "lumi.motion.agl02" };
}
constexpr Expose kExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"detection_interval", ExposeType::Numeric, Access::StateSet, "s", "Time interval for detecting actions", nullptr,
     0, ExposeCategory::State, 2, 65535},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
extern const PreparedDefinition kDefRTCGQ12LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "RTCGQ12LM", .vendor = "Xiaomi",
    .meta = nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = kTz, .to_zigbee_count = sizeof(kTz)/sizeof(kTz[0]),
    .configure = nullptr, .on_event = nullptr,
    // z2m lumi_occupancy_illuminance: the hub clears occupancy detection_interval (60) + 2 s after the last motion.
    .occupancy_timeout = 62,
};
}
