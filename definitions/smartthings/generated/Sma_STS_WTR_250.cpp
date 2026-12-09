// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Smartthings STS-WTR-250 — parity-extended 2026-04-28.
// Water leak sensor (2016 model).
// z2m-source: smartthings.ts #STS-WTR-250.
//
// z2m bundle: IAS water_leak (alarm_1, battery_low, tamper) + battery +
//   temperature.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::smartthings {
namespace {
static constexpr const auto& kFz_STS_WTR_250 = ::zhc::shared_tables::kTbl_FzPtr_67916bea1233;

constexpr const char* kModels_STS_WTR_250[] = { "moisturev4" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_be0b0d66e56c;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_bd67f3824e54;
}  // namespace

extern const PreparedDefinition kDef_STS_WTR_250{
    .zigbee_models=kModels_STS_WTR_250, .zigbee_models_count=sizeof(kModels_STS_WTR_250)/sizeof(kModels_STS_WTR_250[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="STS-WTR-250", .vendor="Smartthings",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_STS_WTR_250, .from_zigbee_count=sizeof(kFz_STS_WTR_250)/sizeof(kFz_STS_WTR_250[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::smartthings
