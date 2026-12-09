// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS8DS_EFA — hand-maintained parity override.
//
// Graduated from generated/Hei_HS8DS_EFA.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "contact". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_contact_alarm_1 (zoneStatus bit 0), so the typed kFzIasContactAlarm converter — which emits
// "contact" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Door sensor
// z2m-source: heiman.ts #HS8DS-EFA.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
static constexpr const auto& kFz_HS8DS_EFA = ::zhc::shared_tables::kTbl_FzPtr_b7e655ec14be;

constexpr const char* kModels_HS8DS_EFA[] = { "HS8DS-EF2-3.0" };

}  // namespace


static constexpr const auto& kExposes_HS8DS_EFA = ::zhc::shared_tables::kTbl_Expose_cca59b5adc54;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

extern const PreparedDefinition kDef_HS8DS_EFA{
    .zigbee_models=kModels_HS8DS_EFA, .zigbee_models_count=sizeof(kModels_HS8DS_EFA)/sizeof(kModels_HS8DS_EFA[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS8DS-EFA", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS8DS_EFA, .exposes_count=sizeof(kExposes_HS8DS_EFA)/sizeof(kExposes_HS8DS_EFA[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS8DS_EFA, .from_zigbee_count=sizeof(kFz_HS8DS_EFA)/sizeof(kFz_HS8DS_EFA[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::heiman
