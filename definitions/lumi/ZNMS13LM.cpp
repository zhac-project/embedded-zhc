// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ZNMS13LM door lock S2 Pro.
// z2m-source: lumi.ts #ZNMS13LM (lumi.lock.acn03).
// z2m: lumi_door_lock_report only (no lumi_basic): 0xFFF6 status → action / state /
// reverse ("UNLOCK" / "LOCK"), open / failed / bell / users / language → action.
// lumi.lock.acn01 is not a z2m model; kept as it was.
#include <iterator>

#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = { &::zhc::lumi::kFzLumiDoorLockReport };
constexpr const char* kModels[] = { "lumi.lock.acn01", "lumi.lock.acn03" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"reverse", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiLockActions,
     std::size(::zhc::lumi::kLumiLockActions)},
};
}  // namespace

extern const PreparedDefinition kDefZNMS13LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNMS13LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
};
}  // namespace zhc::devices::lumi
