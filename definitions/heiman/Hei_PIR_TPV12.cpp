// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman PIR_TPV12 — hand-maintained parity override.
//
// Graduated from generated/Hei_PIR_TPV12.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "occupancy". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_occupancy_alarm_1 (zoneStatus bit 0), so the typed kFzIasMotionAlarm converter — which emits
// "occupancy" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Motion sensor
// z2m-source: heiman.ts #PIR_TPV12.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
static constexpr const auto& kFz_PIR_TPV12 = ::zhc::shared_tables::kTbl_FzPtr_8f68c5d7b9da;

constexpr const char* kModels_PIR_TPV12[] = { "PIR_TPV12" };

}  // namespace


static constexpr const auto& kExposes_PIR_TPV12 = ::zhc::shared_tables::kTbl_Expose_9d769514aab4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

extern const PreparedDefinition kDef_PIR_TPV12{
    .zigbee_models=kModels_PIR_TPV12, .zigbee_models_count=sizeof(kModels_PIR_TPV12)/sizeof(kModels_PIR_TPV12[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="PIR_TPV12", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_PIR_TPV12, .exposes_count=sizeof(kExposes_PIR_TPV12)/sizeof(kExposes_PIR_TPV12[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_PIR_TPV12, .from_zigbee_count=sizeof(kFz_PIR_TPV12)/sizeof(kFz_PIR_TPV12[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::heiman
