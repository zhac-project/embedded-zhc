// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Essentielb EB-GU10-MR16-RGBW — hand-rewritten colour light.
// GU10 MR16 RGBW light bulb
// z2m extend: m.light({colorTemp: {range: [153, 370]}, color: true})
//   -> on/off + level + colorTemp + color. The auto-generator
//   collapsed m.light() to on/off + brightness only, dropping the
//   CT + color axes; this file restores kFzColorTemperature +
//   kFzColor (and their TZ) + the colour exposes + 0x0300 binding.
// z2m-source: essentialb.ts #EB-GU10-MR16-RGBW.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::essentialb {
namespace {
static constexpr const auto& kFz_EB_GU10_MR16_RGBW = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_EB_GU10_MR16_RGBW = ::zhc::shared_tables::kTbl_TzPtr_ceeb50f41f95;
constexpr const char* kModels_EB_GU10_MR16_RGBW[] = { "EB-GU10-MR16-RGBW" };

}  // namespace


// Hand-curated colour-light surface.
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_EB_GU10_MR16_RGBW{
    .zigbee_models=kModels_EB_GU10_MR16_RGBW, .zigbee_models_count=sizeof(kModels_EB_GU10_MR16_RGBW)/sizeof(kModels_EB_GU10_MR16_RGBW[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EB-GU10-MR16-RGBW", .vendor="Essentialb",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EB_GU10_MR16_RGBW, .from_zigbee_count=sizeof(kFz_EB_GU10_MR16_RGBW)/sizeof(kFz_EB_GU10_MR16_RGBW[0]),
    .to_zigbee=kTz_EB_GU10_MR16_RGBW, .to_zigbee_count=sizeof(kTz_EB_GU10_MR16_RGBW)/sizeof(kTz_EB_GU10_MR16_RGBW[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::essentialb
