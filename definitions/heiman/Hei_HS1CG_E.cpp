// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS1CG_E — hand-maintained parity override.
//
// Graduated from generated/Hei_HS1CG_E.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "gas". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_gas_alarm_1 (zoneStatus bit 0), so the typed kFzIasGasAlarm converter — which emits
// "gas" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Combustible gas sensor
// z2m-source: heiman.ts #HS1CG-E.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
static constexpr const auto& kFz_HS1CG_E = ::zhc::shared_tables::kTbl_FzPtr_5525d2a0cc28;

constexpr const char* kModels_HS1CG_E[] = { "GASSensor-EM", "358e4e3e03c644709905034dae81433e" };

}  // namespace


static constexpr const auto& kExposes_HS1CG_E = ::zhc::shared_tables::kTbl_Expose_147895afdfdc;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_46850176eeef;


constexpr WhiteLabel kWhiteLabels_HS1CG_E[] = {
    {"Piri","HSIO18008"},
};
extern const PreparedDefinition kDef_HS1CG_E{
    .zigbee_models=kModels_HS1CG_E, .zigbee_models_count=sizeof(kModels_HS1CG_E)/sizeof(kModels_HS1CG_E[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS1CG-E", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS1CG_E, .exposes_count=sizeof(kExposes_HS1CG_E)/sizeof(kExposes_HS1CG_E[0]),
    .white_labels=kWhiteLabels_HS1CG_E, .white_labels_count=sizeof(kWhiteLabels_HS1CG_E)/sizeof(kWhiteLabels_HS1CG_E[0]),
    .from_zigbee=kFz_HS1CG_E, .from_zigbee_count=sizeof(kFz_HS1CG_E)/sizeof(kFz_HS1CG_E[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::heiman
