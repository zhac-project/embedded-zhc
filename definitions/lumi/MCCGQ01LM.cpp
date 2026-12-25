// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara MCCGQ01LM door/window contact sensor.
//
// Pairs `fz_lumi_basic` (battery/voltage TLV) with `fz_lumi_contact`
// (inverted genOnOff attr 0x0000). Reports `contact: true` when the
// magnet is near the sensor (closed).
//
// z2m-source: zigbee-herdsman-converters/src/devices/lumi.ts
//             #MCCGQ01LM.

#include "definitions/lumi/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lumi {

namespace {

static constexpr const auto& kFzList = ::zhc::shared_tables::kTbl_FzPtr_d38c747c00fd;

constexpr const char* kZigbeeModels[] = { "lumi.sensor_magnet" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_99183dc29594;


extern const PreparedDefinition kDefMCCGQ01LM{
    .zigbee_models=kZigbeeModels,.zigbee_models_count=sizeof(kZigbeeModels)/sizeof(kZigbeeModels[0]),
    .model               = "MCCGQ01LM",
    .vendor              = "Xiaomi",
    .meta                = nullptr,
    .exposes=kAutoExposes,
    .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels        = nullptr,
    .white_labels_count  = 0,
    .from_zigbee         = kFzList,
    .from_zigbee_count   = sizeof(kFzList) / sizeof(kFzList[0]),
    .to_zigbee           = nullptr,
    .to_zigbee_count     = 0,
    .configure           = nullptr,
    .on_event            = nullptr,
};

}  // namespace zhc::devices::lumi
