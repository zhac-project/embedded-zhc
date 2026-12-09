// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS1VS_EF — hand-maintained parity override.
//
// Graduated from generated/Hei_HS1VS_EF.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "vibration". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_vibration_alarm_1 (zoneStatus bit 0), so the typed kFzIasVibrationAlarm converter — which emits
// "vibration" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Vibration sensor
// z2m-source: heiman.ts #HS1VS-EF.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
static constexpr const auto& kFz_HS1VS_EF = ::zhc::shared_tables::kTbl_FzPtr_59bc599be030;


}  // namespace


static constexpr const auto& kExposes_HS1VS_EF = ::zhc::shared_tables::kTbl_Expose_ae741f404dc2;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

constexpr FingerprintPair kFp_HS1VS_EF[] = { {"Vibration-EF_3.0", "HEIMAN"}, {"Vibration-EF-3.0", "HEIMAN"} };

extern const PreparedDefinition kDef_HS1VS_EF{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS1VS-EF", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS1VS_EF, .exposes_count=sizeof(kExposes_HS1VS_EF)/sizeof(kExposes_HS1VS_EF[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS1VS_EF, .from_zigbee_count=sizeof(kFz_HS1VS_EF)/sizeof(kFz_HS1VS_EF[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_HS1VS_EF, .fingerprints_count=sizeof(kFp_HS1VS_EF)/sizeof(kFp_HS1VS_EF[0]),
};

}  // namespace zhc::devices::heiman
