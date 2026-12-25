// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Aqara MCCGQ12LM door/window sensor (E1).
// z2m-source: lumi.ts #MCCGQ12LM (lumi.magnet.acn001).

#include "definitions/lumi/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiContact,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
};
constexpr const char* kModels[] = { "lumi.magnet.agl02" };
}

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_99183dc29594;


extern const PreparedDefinition kDefMCCGQ12LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "MCCGQ12LM", .vendor = "Xiaomi",
    .meta = nullptr,
    .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = nullptr, .to_zigbee_count = 0,
    .configure = nullptr, .on_event = nullptr,
};
}
