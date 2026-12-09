// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adeo IST-CDZFB2AS007NA-MZN-02 — hand-rewritten for parity.
// ENKI LEXMAN E27 LED Edison white filament 806 lumen
// z2m-source: adeo.ts #IST-CDZFB2AS007NA-MZN-02.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adeo {
namespace {
static constexpr const auto& kFz_IST_CDZFB2AS007NA_MZN_02 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_IST_CDZFB2AS007NA_MZN_02 = ::zhc::shared_tables::kTbl_TzPtr_301d5eb49ea3;
constexpr const char* kModels_IST_CDZFB2AS007NA_MZN_02[] = { "ZBEK-7" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_IST_CDZFB2AS007NA_MZN_02{
    .zigbee_models=kModels_IST_CDZFB2AS007NA_MZN_02, .zigbee_models_count=sizeof(kModels_IST_CDZFB2AS007NA_MZN_02)/sizeof(kModels_IST_CDZFB2AS007NA_MZN_02[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IST-CDZFB2AS007NA-MZN-02", .vendor="Adeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IST_CDZFB2AS007NA_MZN_02, .from_zigbee_count=sizeof(kFz_IST_CDZFB2AS007NA_MZN_02)/sizeof(kFz_IST_CDZFB2AS007NA_MZN_02[0]),
    .to_zigbee=kTz_IST_CDZFB2AS007NA_MZN_02, .to_zigbee_count=sizeof(kTz_IST_CDZFB2AS007NA_MZN_02)/sizeof(kTz_IST_CDZFB2AS007NA_MZN_02[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::adeo
