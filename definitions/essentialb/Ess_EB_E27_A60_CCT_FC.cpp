// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Essentielb EB-E27-A60-CCT-FC — hand-rewritten colour light.
// E27 A60 CCT filament clear light bulb
// z2m extend: m.light({colorTemp: {range: [153, 454]}})
//   -> on/off + level + colorTemp. The auto-generator collapsed
//   m.light() to on/off + brightness only, dropping the CT axis;
//   this file restores kFzColorTemperature (+ kTzColorTemp) + the
//   color_temp expose + 0x0300 binding.
// z2m-source: essentialb.ts #EB-E27-A60-CCT-FC.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::essentialb {
namespace {
static constexpr const auto& kFz_EB_E27_A60_CCT_FC = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_EB_E27_A60_CCT_FC = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_EB_E27_A60_CCT_FC[] = { "EB-E27-A60-CCT-FC" };

}  // namespace


// Hand-curated colour-light surface.
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_EB_E27_A60_CCT_FC{
    .zigbee_models=kModels_EB_E27_A60_CCT_FC, .zigbee_models_count=sizeof(kModels_EB_E27_A60_CCT_FC)/sizeof(kModels_EB_E27_A60_CCT_FC[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EB-E27-A60-CCT-FC", .vendor="Essentialb",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EB_E27_A60_CCT_FC, .from_zigbee_count=sizeof(kFz_EB_E27_A60_CCT_FC)/sizeof(kFz_EB_E27_A60_CCT_FC[0]),
    .to_zigbee=kTz_EB_E27_A60_CCT_FC, .to_zigbee_count=sizeof(kTz_EB_E27_A60_CCT_FC)/sizeof(kTz_EB_E27_A60_CCT_FC[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::essentialb
