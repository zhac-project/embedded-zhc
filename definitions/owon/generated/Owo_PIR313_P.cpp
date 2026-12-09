// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Owon PIR313-P — auto-generated.
// Motion sensor
// z2m-source: owon.ts #PIR313-P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::owon {
namespace {
// z2m: m.battery() + m.iasZoneAlarm({zoneType:"occupancy", attrs:[alarm_1, battery_low, tamper]}).
static constexpr const auto& kFz_PIR313_P = ::zhc::shared_tables::kTbl_FzPtr_8f68c5d7b9da;

constexpr const char* kModels_PIR313_P[] = { "PIR313-P" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_9d769514aab4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;
// --- end auto-generated block ---

extern const PreparedDefinition kDef_PIR313_P{
    .zigbee_models=kModels_PIR313_P, .zigbee_models_count=sizeof(kModels_PIR313_P)/sizeof(kModels_PIR313_P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="PIR313-P", .vendor="Owon",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_PIR313_P, .from_zigbee_count=sizeof(kFz_PIR313_P)/sizeof(kFz_PIR313_P[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::owon
