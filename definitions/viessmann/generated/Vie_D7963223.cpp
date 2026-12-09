// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Viessmann 7963223 — hand-rewired 2026-04-28q.
// ViCare climate sensor: temperature + humidity + battery.
// z2m-source: viessmann.ts #7963223.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::viessmann {
namespace {
static constexpr const auto& kFz_D7963223 = ::zhc::shared_tables::kTbl_FzPtr_b1744f3b84a6;

constexpr const char* kModels_D7963223[] = { "7963223" };

}  // namespace


// --- hand-curated exposes/bindings (z2m parity) ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_150a59b44e8a;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_3b0ecc408c8a;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_D7963223{
    .zigbee_models=kModels_D7963223, .zigbee_models_count=sizeof(kModels_D7963223)/sizeof(kModels_D7963223[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="7963223", .vendor="Viessmann",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D7963223, .from_zigbee_count=sizeof(kFz_D7963223)/sizeof(kFz_D7963223[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::viessmann
