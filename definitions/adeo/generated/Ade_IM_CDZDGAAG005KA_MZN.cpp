// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adeo IM-CDZDGAAG005KA-MZN — hand-rewritten for parity.
// ENKI LEXMAN GU-10 LED white
// z2m-source: adeo.ts #IM-CDZDGAAG005KA-MZN.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adeo {
namespace {
static constexpr const auto& kFz_IM_CDZDGAAG005KA_MZN = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_IM_CDZDGAAG005KA_MZN = ::zhc::shared_tables::kTbl_TzPtr_301d5eb49ea3;
constexpr const char* kModels_IM_CDZDGAAG005KA_MZN[] = { "ZBEK-11" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b83d0f050be3;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_IM_CDZDGAAG005KA_MZN{
    .zigbee_models=kModels_IM_CDZDGAAG005KA_MZN, .zigbee_models_count=sizeof(kModels_IM_CDZDGAAG005KA_MZN)/sizeof(kModels_IM_CDZDGAAG005KA_MZN[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IM-CDZDGAAG005KA-MZN", .vendor="Adeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IM_CDZDGAAG005KA_MZN, .from_zigbee_count=sizeof(kFz_IM_CDZDGAAG005KA_MZN)/sizeof(kFz_IM_CDZDGAAG005KA_MZN[0]),
    .to_zigbee=kTz_IM_CDZDGAAG005KA_MZN, .to_zigbee_count=sizeof(kTz_IM_CDZDGAAG005KA_MZN)/sizeof(kTz_IM_CDZDGAAG005KA_MZN[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::adeo
