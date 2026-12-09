// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Innr OSL 232 C LED strip (z2m v26.76.0 parity).
// z2m-source: innr.ts #OSL 232 C
// Outdoor Smart Spot White & Colour — m.light({colorTemp:{range:[50,1000]},
// color:{modes:["xy","hs"], enhancedHue:true}}): on/off + brightness +
// color_temp (mired) + color (xy + hs). Structure mirrors awox ColorCTLight.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::innr {
namespace {
static constexpr const auto& kFz_OSL_232_C = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_OSL_232_C = ::zhc::shared_tables::kTbl_TzPtr_ca63e20ae814;
constexpr const char* kModels_OSL_232_C[] = { "OSL 232 C" };

static constexpr const auto& kExposes_OSL_232_C = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kBindings_OSL_232_C = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_OSL_232_C{
    .zigbee_models=kModels_OSL_232_C, .zigbee_models_count=sizeof(kModels_OSL_232_C)/sizeof(kModels_OSL_232_C[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="OSL 232 C", .vendor="Innr",
    .meta=nullptr, .exposes=kExposes_OSL_232_C, .exposes_count=sizeof(kExposes_OSL_232_C)/sizeof(kExposes_OSL_232_C[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_OSL_232_C, .from_zigbee_count=sizeof(kFz_OSL_232_C)/sizeof(kFz_OSL_232_C[0]),
    .to_zigbee=kTz_OSL_232_C, .to_zigbee_count=sizeof(kTz_OSL_232_C)/sizeof(kTz_OSL_232_C[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_OSL_232_C, .bindings_count=sizeof(kBindings_OSL_232_C)/sizeof(kBindings_OSL_232_C[0]),
};

}  // namespace zhc::devices::innr
