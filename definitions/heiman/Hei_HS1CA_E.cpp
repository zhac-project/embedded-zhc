// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS1CA_E — hand-maintained parity override.
//
// Graduated from generated/Hei_HS1CA_E.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "carbon_monoxide". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_carbon_monoxide_alarm_1 (zoneStatus bit 0), so the typed kFzIasCoAlarm converter — which emits
// "carbon_monoxide" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Smart carbon monoxide sensor
// z2m-source: heiman.ts #HS1CA-E.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
static constexpr const auto& kFz_HS1CA_E = ::zhc::shared_tables::kTbl_FzPtr_7baa70ce26a9;

constexpr const char* kModels_HS1CA_E[] = { "COSensor-EM", "COSensor-N", "COSensor-EF-3.0" };

}  // namespace


static constexpr const auto& kExposes_HS1CA_E = ::zhc::shared_tables::kTbl_Expose_30fc90a58247;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

extern const PreparedDefinition kDef_HS1CA_E{
    .zigbee_models=kModels_HS1CA_E, .zigbee_models_count=sizeof(kModels_HS1CA_E)/sizeof(kModels_HS1CA_E[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS1CA-E", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS1CA_E, .exposes_count=sizeof(kExposes_HS1CA_E)/sizeof(kExposes_HS1CA_E[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS1CA_E, .from_zigbee_count=sizeof(kFz_HS1CA_E)/sizeof(kFz_HS1CA_E[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::heiman
