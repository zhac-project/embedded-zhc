// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Hilux DZ8 — hand-rewritten ColorTempLight bundle.
// Spot 7W
// z2m extend: m.light({colorTemp: {range: [153, 370]}, powerOnBehavior: false})
//   → on/off + level + colorTemp (mireds, CCT-only, no xy/hs color).
// The auto-generator collapses m.light() to on/off + brightness only,
// dropping the colorTemp axis — this file restores it.
// z2m-source: hilux.ts #DZ8.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::hilux {
namespace {
static constexpr const auto& kFz_DZ8 = ::zhc::shared_tables::kTbl_FzPtr_01ae9b24077f;
static constexpr const auto& kTz_DZ8 = ::zhc::shared_tables::kTbl_TzPtr_edf182ee8499;
constexpr const char* kModels_DZ8[] = { "Hilux DZ8" };

}  // namespace


// Hand-curated ColorTempLight surface (CCT-only, range [153, 370] mireds).
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_1a423f485eb7;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_DZ8{
    .zigbee_models=kModels_DZ8, .zigbee_models_count=sizeof(kModels_DZ8)/sizeof(kModels_DZ8[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DZ8", .vendor="Hilux",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_DZ8, .from_zigbee_count=sizeof(kFz_DZ8)/sizeof(kFz_DZ8[0]),
    .to_zigbee=kTz_DZ8, .to_zigbee_count=sizeof(kTz_DZ8)/sizeof(kTz_DZ8[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::hilux
