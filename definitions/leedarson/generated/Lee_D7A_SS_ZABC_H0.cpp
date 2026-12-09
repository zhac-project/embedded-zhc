// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Leedarson 7A-SS-ZABC-H0 — hand-rewritten 2026-04-29.
// 4-in-1 Sensor (motion + temperature + humidity + illuminance)
// z2m-source: leedarson.ts #7A-SS-ZABC-H0.
// Mapping: fromZigbee=[fz.battery, fz.ias_occupancy_alarm_1, fz.temperature,
//                       fz.humidity, fz.ignore_occupancy_report]
//          + extend=[m.illuminance()].
//          fz.ias_occupancy_alarm_1 -> kFzIasMotionAlarm (zoneStatus bit 0).
//          fz.ignore_occupancy_report is a noise filter — no expose / fz wired.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::leedarson {
namespace {
static constexpr const auto& kFz_D7A_SS_ZABC_H0 = ::zhc::shared_tables::kTbl_FzPtr_b14bb8124d95;

constexpr const char* kModels_D7A_SS_ZABC_H0[] = { "ZB-SMART-PIRTH-V1" };

static constexpr const auto& kExposes_D7A_SS_ZABC_H0 = ::zhc::shared_tables::kTbl_Expose_f8c9417fd804;

static constexpr const auto& kBindings_D7A_SS_ZABC_H0 = ::zhc::shared_tables::kTbl_BindingSpec_df4c3890d4dd;
}  // namespace

extern const PreparedDefinition kDef_D7A_SS_ZABC_H0{
    .zigbee_models=kModels_D7A_SS_ZABC_H0, .zigbee_models_count=sizeof(kModels_D7A_SS_ZABC_H0)/sizeof(kModels_D7A_SS_ZABC_H0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="7A-SS-ZABC-H0", .vendor="Leedarson",
    .meta=nullptr, .exposes=kExposes_D7A_SS_ZABC_H0, .exposes_count=sizeof(kExposes_D7A_SS_ZABC_H0)/sizeof(kExposes_D7A_SS_ZABC_H0[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D7A_SS_ZABC_H0, .from_zigbee_count=sizeof(kFz_D7A_SS_ZABC_H0)/sizeof(kFz_D7A_SS_ZABC_H0[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D7A_SS_ZABC_H0, .bindings_count=sizeof(kBindings_D7A_SS_ZABC_H0)/sizeof(kBindings_D7A_SS_ZABC_H0[0]),
};

}  // namespace zhc::devices::leedarson
