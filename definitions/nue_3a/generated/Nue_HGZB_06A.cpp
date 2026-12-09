// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nue3a HGZB-06A — hand-rewritten 2026-04-28.
// Smart 7W E27 RGB+CCT light bulb.
// z2m-source: nue_3a.ts #HGZB-06A.
//
// z2m extend: m.light({colorTemp: {range: undefined}, color: true}).
// Adds colour (xy/hue/sat) + colour-temperature on top of on/off + level.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nue_3a {
namespace {
static constexpr const auto& kFz_HGZB_06A = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_HGZB_06A = ::zhc::shared_tables::kTbl_TzPtr_3e71f57af0b2;
constexpr const char* kModels_HGZB_06A[] = { "FNB56-ZCW25FB1.6", "FNB56-ZCW25FB2.1" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_HGZB_06A{
    .zigbee_models=kModels_HGZB_06A, .zigbee_models_count=sizeof(kModels_HGZB_06A)/sizeof(kModels_HGZB_06A[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HGZB-06A", .vendor="Nue3a",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HGZB_06A, .from_zigbee_count=sizeof(kFz_HGZB_06A)/sizeof(kFz_HGZB_06A[0]),
    .to_zigbee=kTz_HGZB_06A, .to_zigbee_count=sizeof(kTz_HGZB_06A)/sizeof(kTz_HGZB_06A[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::nue_3a
