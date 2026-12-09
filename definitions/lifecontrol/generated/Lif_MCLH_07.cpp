// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lifecontrol MCLH-07 — hand-rewritten (vendor parity sweep).
// Water leakage sensor.
// z2m-source: lifecontrol.ts #MCLH-07.
//
// Wire-level: ssIasZone status-change → "water_leak" + "tamper"
// + "battery_low" via the typed IAS converter (z2m m.iasZoneAlarm
// with zoneType:"water_leak"); battery via genPowerCfg.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lifecontrol {
namespace {
static constexpr const auto& kFz_MCLH_07 = ::zhc::shared_tables::kTbl_FzPtr_373c13b0beb6;

constexpr const char* kModels_MCLH_07[] = { "Leak_Sensor" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b0a336a20fb8;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

extern const PreparedDefinition kDef_MCLH_07{
    .zigbee_models=kModels_MCLH_07, .zigbee_models_count=sizeof(kModels_MCLH_07)/sizeof(kModels_MCLH_07[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MCLH-07", .vendor="Lifecontrol",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MCLH_07, .from_zigbee_count=sizeof(kFz_MCLH_07)/sizeof(kFz_MCLH_07[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::lifecontrol
