// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nodon SIN-4-1-20 — hand-rewrite (added manuSpec writes).
// Multifunction relay switch.
//
// z2m: `m.onOff() + nodonModernExtend.impulseMode() +
//       nodonModernExtend.switchTypeOnOff()`.
// The two NodOn extends are manuSpec writes on `genOnOff` (manu 0x128B):
//   attr 0x0001 u16  → impulse_mode_configuration (ms)
//   attr 0x1001 enum → switch_type {bistable,monostable,auto_detect}
//
// z2m-source: nodon.ts #SIN-4-1-20.
#include "definitions/_generic/_shared.hpp"
#include "definitions/nodon/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nodon {
namespace {
static constexpr const auto& kFz_SIN_4_1_20 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
const TzConverter* const kTz_SIN_4_1_20[] = {
    &::zhc::generic::kTzOnOff,
    &kTzNodonImpulseMode,
    &kTzNodonSwitchTypeOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_SIN_4_1_20[] = { "SIN-4-1-20" };

}  // namespace


// Hand-aligned to z2m exposes.
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_29efbca96758;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
// --- end auto-generated block ---

extern const PreparedDefinition kDef_SIN_4_1_20{
    .zigbee_models=kModels_SIN_4_1_20, .zigbee_models_count=sizeof(kModels_SIN_4_1_20)/sizeof(kModels_SIN_4_1_20[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SIN-4-1-20", .vendor="Nodon",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SIN_4_1_20, .from_zigbee_count=sizeof(kFz_SIN_4_1_20)/sizeof(kFz_SIN_4_1_20[0]),
    .to_zigbee=kTz_SIN_4_1_20, .to_zigbee_count=sizeof(kTz_SIN_4_1_20)/sizeof(kTz_SIN_4_1_20[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::nodon
