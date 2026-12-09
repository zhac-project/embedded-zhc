// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ZNMS11LM door lock.
// z2m-source: lumi.ts #ZNMS11LM (lumi.lock.aq1).
// z2m: lumi_door_lock_report only (no lumi_basic): action / action_user /
// action_repeat from closuresDoorLock 0xFF10 / 0xFF11 / 0xFF01. z2m also exposes
// state / reverse, but its converter never publishes them for this model (only
// ZNMS12LM / ZNMS13LM's 0xFFF6 status does): left out.
#include <iterator>

#include "definitions/lumi/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_ff2ef457d4a4;
constexpr const char* kModels[] = { "lumi.lock.aq1", "lumi.lock.v1" };
constexpr Expose kExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiLockActions,
     std::size(::zhc::lumi::kLumiLockActions)},
};
}  // namespace

extern const PreparedDefinition kDefZNMS11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNMS11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
};
}  // namespace zhc::devices::lumi
