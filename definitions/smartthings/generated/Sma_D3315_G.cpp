// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Smartthings 3315-G — parity-extended 2026-04-28.
// Water sensor.
// z2m-source: smartthings.ts #3315-G.
//
// z2m bundle: temperature + IAS water_leak (alarm_1, battery_low, tamper)
//   + battery. Same payload as 3315-S; different zigbeeModel string.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::smartthings {
namespace {
static constexpr const auto& kFz_D3315_G = ::zhc::shared_tables::kTbl_FzPtr_67916bea1233;

constexpr const char* kModels_D3315_G[] = { "3315-G" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_be0b0d66e56c;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_bd67f3824e54;
}  // namespace

extern const PreparedDefinition kDef_D3315_G{
    .zigbee_models=kModels_D3315_G, .zigbee_models_count=sizeof(kModels_D3315_G)/sizeof(kModels_D3315_G[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3315-G", .vendor="Smartthings",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D3315_G, .from_zigbee_count=sizeof(kFz_D3315_G)/sizeof(kFz_D3315_G[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::smartthings
