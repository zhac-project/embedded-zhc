// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS1MS_M — hand-maintained parity override.
//
// Graduated from generated/Hei_HS1MS_M.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "occupancy". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_occupancy_alarm_1 (zoneStatus bit 0), so the typed kFzIasMotionAlarm converter — which emits
// "occupancy" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Smart motion sensor
// z2m-source: heiman.ts #HS1MS-M.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
static constexpr const auto& kFz_HS1MS_M = ::zhc::shared_tables::kTbl_FzPtr_b8ff6e8190ae;

constexpr const char* kModels_HS1MS_M[] = { "PIR_TPV16" };

}  // namespace


static constexpr const auto& kExposes_HS1MS_M = ::zhc::shared_tables::kTbl_Expose_8159fc3f6d8e;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_46850176eeef;

extern const PreparedDefinition kDef_HS1MS_M{
    .zigbee_models=kModels_HS1MS_M, .zigbee_models_count=sizeof(kModels_HS1MS_M)/sizeof(kModels_HS1MS_M[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS1MS-M", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS1MS_M, .exposes_count=sizeof(kExposes_HS1MS_M)/sizeof(kExposes_HS1MS_M[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS1MS_M, .from_zigbee_count=sizeof(kFz_HS1MS_M)/sizeof(kFz_HS1MS_M[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::heiman
