// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Rademacher RDM-35274001 — graduated from generated/ for a parity fix.
// addZ white + colour E27 LED
// z2m extend: m.light({colorTemp: {range: [153, 555]},
//                      color: {modes: ["xy", "hs"], enhancedHue: true}})
//   → on/off + level + colorTemp + color (xy + hs).
// The auto-generator collapsed m.light() to on/off + brightness only,
// dropping the colour-temperature and colour axes — this file restores them
// (kFzColorTemperature emits color_temp; kFzColor emits color_x/color_y/hue/
// saturation) and adds the lightingColorCtrl (0x0300) binding.
// z2m-source: rademacher.ts #RDM-35274001.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::rademacher {
namespace {
static constexpr const auto& kFz_RDM_35274001 = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_RDM_35274001 = ::zhc::shared_tables::kTbl_TzPtr_ca63e20ae814;
constexpr const char* kModels_RDM_35274001[] = { "RDM-35274001" };

}  // namespace


// --- hand-curated ColorCTLight surface (was on/off + brightness only) ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_RDM_35274001{
    .zigbee_models=kModels_RDM_35274001, .zigbee_models_count=sizeof(kModels_RDM_35274001)/sizeof(kModels_RDM_35274001[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="RDM-35274001", .vendor="Rademacher",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_RDM_35274001, .from_zigbee_count=sizeof(kFz_RDM_35274001)/sizeof(kFz_RDM_35274001[0]),
    .to_zigbee=kTz_RDM_35274001, .to_zigbee_count=sizeof(kTz_RDM_35274001)/sizeof(kTz_RDM_35274001[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::rademacher
