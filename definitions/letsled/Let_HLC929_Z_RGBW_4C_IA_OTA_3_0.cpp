// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Letsled HLC929-Z-RGBW-4C-IA-OTA-3.0 — hand-rewritten ColorCTLight bundle.
// RGBW down light (color temp is inverted).
// z2m extend: m.light({colorTemp: {range: [153, 370]}, color: true})
//   → on/off + level + colorTemp + color (xy + hs).
// The auto-generator collapsed m.light() to on/off + brightness only,
// dropping the CT/color axes — this file restores them.
// z2m-source: letsled.ts #HLC929-Z-RGBW-4C-IA-OTA-3.0.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::letsled {
namespace {
static constexpr const auto& kFz_HLC929_Z_RGBW_4C_IA_OTA_3_0 = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_HLC929_Z_RGBW_4C_IA_OTA_3_0 = ::zhc::shared_tables::kTbl_TzPtr_ceeb50f41f95;

}  // namespace


// Hand-curated ColorCTLight surface (colorTemp range 153-370 mireds, color xy+hs).
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

constexpr FingerprintPair kFp_HLC929_Z_RGBW_4C_IA_OTA_3_0[] = { {"RGBW Down Light", "Letsleds China"} };

extern const PreparedDefinition kDef_HLC929_Z_RGBW_4C_IA_OTA_3_0{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HLC929-Z-RGBW-4C-IA-OTA-3.0", .vendor="Letsled",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HLC929_Z_RGBW_4C_IA_OTA_3_0, .from_zigbee_count=sizeof(kFz_HLC929_Z_RGBW_4C_IA_OTA_3_0)/sizeof(kFz_HLC929_Z_RGBW_4C_IA_OTA_3_0[0]),
    .to_zigbee=kTz_HLC929_Z_RGBW_4C_IA_OTA_3_0, .to_zigbee_count=sizeof(kTz_HLC929_Z_RGBW_4C_IA_OTA_3_0)/sizeof(kTz_HLC929_Z_RGBW_4C_IA_OTA_3_0[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_HLC929_Z_RGBW_4C_IA_OTA_3_0, .fingerprints_count=sizeof(kFp_HLC929_Z_RGBW_4C_IA_OTA_3_0)/sizeof(kFp_HLC929_Z_RGBW_4C_IA_OTA_3_0[0]),
};

}  // namespace zhc::devices::letsled
