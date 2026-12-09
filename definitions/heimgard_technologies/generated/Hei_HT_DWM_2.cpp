// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: HeimgardTechnologies HT-DWM-2 — Door sensor.
// IAS Zone contact alarm (semantic `contact` key) + battery (landed
// 2026-04-28s).
// z2m-source: heimgard_technologies.ts #HT-DWM-2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heimgard_technologies {
namespace {
static constexpr const auto& kFz_HT_DWM_2 = ::zhc::shared_tables::kTbl_FzPtr_b7e655ec14be;

constexpr const char* kModels_HT_DWM_2[] = { "HT-DWM-2" };

}  // namespace


// --- hand-curated exposes/bindings (z2m parity) ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_cca59b5adc54;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;
// --- end auto-generated block ---

extern const PreparedDefinition kDef_HT_DWM_2{
    .zigbee_models=kModels_HT_DWM_2, .zigbee_models_count=sizeof(kModels_HT_DWM_2)/sizeof(kModels_HT_DWM_2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HT-DWM-2", .vendor="HeimgardTechnologies",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HT_DWM_2, .from_zigbee_count=sizeof(kFz_HT_DWM_2)/sizeof(kFz_HT_DWM_2[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::heimgard_technologies
