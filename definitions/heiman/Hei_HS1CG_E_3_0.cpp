// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS1CG_E_3_0 — hand-maintained parity override.
//
// Graduated from generated/Hei_HS1CG_E_3_0.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "gas". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_gas_alarm_2 (zoneStatus bit 1), so the typed kFzIasGasAlarm2 converter — which emits
// "gas" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Combustible gas sensor
// z2m-source: heiman.ts #HS1CG-E_3.0.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
static constexpr const auto& kFz_HS1CG_E_3_0 = ::zhc::shared_tables::kTbl_FzPtr_df16618d131c;

constexpr const char* kModels_HS1CG_E_3_0[] = { "GASSensor-EFR-3.0", "GASSensor-EF-3.0" };

}  // namespace


static constexpr const auto& kExposes_HS1CG_E_3_0 = ::zhc::shared_tables::kTbl_Expose_147895afdfdc;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_46850176eeef;

extern const PreparedDefinition kDef_HS1CG_E_3_0{
    .zigbee_models=kModels_HS1CG_E_3_0, .zigbee_models_count=sizeof(kModels_HS1CG_E_3_0)/sizeof(kModels_HS1CG_E_3_0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS1CG-E_3.0", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS1CG_E_3_0, .exposes_count=sizeof(kExposes_HS1CG_E_3_0)/sizeof(kExposes_HS1CG_E_3_0[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS1CG_E_3_0, .from_zigbee_count=sizeof(kFz_HS1CG_E_3_0)/sizeof(kFz_HS1CG_E_3_0[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::heiman
