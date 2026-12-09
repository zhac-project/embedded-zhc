// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara RTCGQ15LM motion sensor E1.
// z2m-source: lumi.ts #RTCGQ15LM (lumi.motion.acn001)
// lumi_occupancy_illuminance (0xFCC0 0x0112 → occupancy + illuminance),
// lumi_specific (0x00F7 heartbeat, tags 100 occupancy and 101 illuminance; 0x0102
// read back), fz.battery and lumi_detection_interval. z2m gives this model no
// motion_sensitivity / trigger_indicator (the old exposes had no writer).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_3fb586cdc53e;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_81d8bb5dc14d;
constexpr const char* kModels[] = { "lumi.motion.acn001" };
}
static constexpr const auto& kExposes = ::zhc::shared_tables::kTbl_Expose_582110fa74ca;
extern const PreparedDefinition kDefRTCGQ15LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "RTCGQ15LM", .vendor = "Xiaomi",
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
