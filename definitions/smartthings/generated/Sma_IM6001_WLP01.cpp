// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Smartthings IM6001-WLP01 — parity-extended 2026-04-28.
// Water leak sensor (2018 model, manuf Samjin Co. Ltd.).
// z2m-source: smartthings.ts #IM6001-WLP01.
//
// z2m bundle: temperature + IAS water_leak (alarm_1 + alarm_1_report,
//   battery_low, tamper) + battery + voltage. Reports on
//   batteryPercentageRemaining instead of voltage; ZHC's `kFzBattery`
//   already handles both.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::smartthings {
namespace {
static constexpr const auto& kFz_IM6001_WLP01 = ::zhc::shared_tables::kTbl_FzPtr_67916bea1233;

constexpr const char* kModels_IM6001_WLP01[] = { "water" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_be0b0d66e56c;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_bd67f3824e54;
}  // namespace

extern const PreparedDefinition kDef_IM6001_WLP01{
    .zigbee_models=kModels_IM6001_WLP01, .zigbee_models_count=sizeof(kModels_IM6001_WLP01)/sizeof(kModels_IM6001_WLP01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IM6001-WLP01", .vendor="Smartthings",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IM6001_WLP01, .from_zigbee_count=sizeof(kFz_IM6001_WLP01)/sizeof(kFz_IM6001_WLP01[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::smartthings
