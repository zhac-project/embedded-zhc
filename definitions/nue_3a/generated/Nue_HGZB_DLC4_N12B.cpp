// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a HGZB-DLC4-N12B — hand-rewritten 2026-04-28.
// RGB+CCT LED downlight.
// z2m-source: nue_3a.ts #HGZB-DLC4-N12B.
//
// z2m extend: m.light({colorTemp: {range: undefined}, color: true}).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nue_3a {
namespace {
static constexpr const auto& kFz_HGZB_DLC4_N12B = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_HGZB_DLC4_N12B = ::zhc::shared_tables::kTbl_TzPtr_3e71f57af0b2;
constexpr const char* kModels_HGZB_DLC4_N12B[] = { "NUET56-DL27LX1.2" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_HGZB_DLC4_N12B{
    .zigbee_models=kModels_HGZB_DLC4_N12B, .zigbee_models_count=sizeof(kModels_HGZB_DLC4_N12B)/sizeof(kModels_HGZB_DLC4_N12B[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HGZB-DLC4-N12B", .vendor="Nue3a",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HGZB_DLC4_N12B, .from_zigbee_count=sizeof(kFz_HGZB_DLC4_N12B)/sizeof(kFz_HGZB_DLC4_N12B[0]),
    .to_zigbee=kTz_HGZB_DLC4_N12B, .to_zigbee_count=sizeof(kTz_HGZB_DLC4_N12B)/sizeof(kTz_HGZB_DLC4_N12B[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::nue_3a
