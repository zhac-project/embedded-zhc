// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: VilleroyBoch C0040000 — hand-rewritten ColorTempLight (CCT).
// Zigbee home automation kit for mirror
// z2m extend: m.light({colorTemp: {range: [160, 450]}})
//   → on/off + brightness + colorTemp (mireds). No color (xy/hs) axis.
// The auto-generator collapses m.light() to on/off + brightness only,
// dropping the CT axis — this file restores it (lightingColorCtrl 0x0300).
// z2m-source: villeroy_boch.ts #C0040000.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::villeroy_boch {
namespace {
static constexpr const auto& kFz_C0040000 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_C0040000 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_C0040000[] = { "EC1300" };

}  // namespace


// Hand-curated ColorTempLight surface — CCT range [160, 450] mireds.
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_f2e6da85e385;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_C0040000{
    .zigbee_models=kModels_C0040000, .zigbee_models_count=sizeof(kModels_C0040000)/sizeof(kModels_C0040000[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C0040000", .vendor="VilleroyBoch",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C0040000, .from_zigbee_count=sizeof(kFz_C0040000)/sizeof(kFz_C0040000[0]),
    .to_zigbee=kTz_C0040000, .to_zigbee_count=sizeof(kTz_C0040000)/sizeof(kTz_C0040000[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::villeroy_boch
