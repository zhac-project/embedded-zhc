// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0204 IAS gas sensor (non-DP).
// z2m-source: tuya.ts #TS0204 (fromZigbee [fz.ias_gas_alarm_1], exposes [e.gas(), e.tamper()], no configure): the
// status change notification publishes gas (bit 0), tamper (bit 2) and battery_low (bit 3). z2m has no battery converter,
// no battery expose and no genPowerCfg bind for it, so this definition has none either.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = { &::zhc::generic::kFzIasGasAlarm };
constexpr const char* kModels[] = { "TS0204" };
constexpr Expose kExposes[] = {
    {"gas", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
}

constexpr WhiteLabel kWhiteLabels_TS0204[] = {
    {"Tesla Smart","TSL-SEN-GAS"},
};
extern const PreparedDefinition kDefTS0204{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0204",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0204, .white_labels_count=sizeof(kWhiteLabels_TS0204)/sizeof(kWhiteLabels_TS0204[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
.bindings=nullptr,.bindings_count=0,
};
}
