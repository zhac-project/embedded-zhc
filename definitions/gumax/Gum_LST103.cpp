// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Gumax LST103 — hand-rewritten ColorCTLight bundle.
// Gumax lighting system.
// z2m extend: m.light({colorTemp: {range: [153, 370]},
//                      color: {modes: ["xy", "hs"], enhancedHue: true}})
//   → on/off + level + colorTemp + color (xy + hs, enhancedHue).
// The auto-generator collapses m.light() to on/off + brightness only,
// dropping the CT/color axes — this file restores them.
// z2m-source: gumax.ts #LST103.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::gumax {
namespace {
static constexpr const auto& kFz_LST103 = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_LST103 = ::zhc::shared_tables::kTbl_TzPtr_ca63e20ae814;
constexpr const char* kModels_LST103[] = { "LST103" };

}  // namespace


// Hand-curated ColorCTLight surface (xy + hs + colorTemp).
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_LST103{
    .zigbee_models=kModels_LST103, .zigbee_models_count=sizeof(kModels_LST103)/sizeof(kModels_LST103[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="LST103", .vendor="Gumax",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_LST103, .from_zigbee_count=sizeof(kFz_LST103)/sizeof(kFz_LST103[0]),
    .to_zigbee=kTz_LST103, .to_zigbee_count=sizeof(kTz_LST103)/sizeof(kTz_LST103[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::gumax
