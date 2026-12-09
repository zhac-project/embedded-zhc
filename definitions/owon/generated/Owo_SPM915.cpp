// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Owon SPM915 — auto-generated.
// Sleeping pad monitor
// z2m-source: owon.ts #SPM915.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::owon {
namespace {
// z2m: m.battery() + m.iasZoneAlarm({zoneType:"contact", attrs:[alarm_1, battery_low, tamper]}).
static constexpr const auto& kFz_SPM915 = ::zhc::shared_tables::kTbl_FzPtr_b7e655ec14be;

constexpr const char* kModels_SPM915[] = { "SPM915" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_cca59b5adc54;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;
// --- end auto-generated block ---

extern const PreparedDefinition kDef_SPM915{
    .zigbee_models=kModels_SPM915, .zigbee_models_count=sizeof(kModels_SPM915)/sizeof(kModels_SPM915[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SPM915", .vendor="Owon",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SPM915, .from_zigbee_count=sizeof(kFz_SPM915)/sizeof(kFz_SPM915[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::owon
