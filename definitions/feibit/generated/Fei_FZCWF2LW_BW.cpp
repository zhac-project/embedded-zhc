// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Feibit FZCWF2LW-BW — hand-rewritten ColorCTLight bundle.
// Smart LED Retrofit Light.
// z2m extend: m.identify(), m.light({colorTemp: {range: [153, 370]},
//                                    color: {modes: ["xy", "hs"], enhancedHue: true}})
//   → on/off + level + colorTemp + color (xy + hs).
// The auto-generator collapses m.light() to on/off + brightness only,
// dropping the CT/color axes — this file restores them.
// z2m-source: feibit.ts #FZCWF2LW-BW.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::feibit {
namespace {
static constexpr const auto& kFz_FZCWF2LW_BW = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_FZCWF2LW_BW = ::zhc::shared_tables::kTbl_TzPtr_ca63e20ae814;
constexpr const char* kModels_FZCWF2LW_BW[] = { "FZT56-ZCW2LBW1.2" };

}  // namespace


// Hand-curated ColorCTLight surface (m.identify() adds 0x0003 binding).
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_1555377bc773;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_FZCWF2LW_BW{
    .zigbee_models=kModels_FZCWF2LW_BW, .zigbee_models_count=sizeof(kModels_FZCWF2LW_BW)/sizeof(kModels_FZCWF2LW_BW[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FZCWF2LW-BW", .vendor="Feibit",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_FZCWF2LW_BW, .from_zigbee_count=sizeof(kFz_FZCWF2LW_BW)/sizeof(kFz_FZCWF2LW_BW[0]),
    .to_zigbee=kTz_FZCWF2LW_BW, .to_zigbee_count=sizeof(kTz_FZCWF2LW_BW)/sizeof(kTz_FZCWF2LW_BW[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::feibit
