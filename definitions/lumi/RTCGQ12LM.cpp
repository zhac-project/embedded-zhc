// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara RTCGQ12LM motion sensor T1.
// z2m-source: lumi.ts #RTCGQ12LM (lumi.motion.agl02)
// lumi_occupancy_illuminance (0xFCC0 0x0112 → occupancy + illuminance),
// lumi_specific (0x00F7 heartbeat: battery, voltage, device temperature, outage
// count, tag 101 illuminance; 0x0102 detection_interval read back), fz.battery and
// lumi_detection_interval (0x0102 u8, s).
#include "definitions/lumi/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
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
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_81d8bb5dc14d;
constexpr const char* kModels[] = { "lumi.motion.agl02" };
}
static constexpr const auto& kExposes = ::zhc::shared_tables::kTbl_Expose_582110fa74ca;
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
