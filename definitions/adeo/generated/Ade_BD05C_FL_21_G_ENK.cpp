// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adeo BD05C-FL-21-G-ENK — hand-rewritten for parity.
// ENKI LEXMAN RGBCCT lamp
// z2m-source: adeo.ts #BD05C-FL-21-G-ENK.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adeo {
namespace {
static constexpr const auto& kFz_BD05C_FL_21_G_ENK = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_BD05C_FL_21_G_ENK = ::zhc::shared_tables::kTbl_TzPtr_61728e5837e4;
constexpr const char* kModels_BD05C_FL_21_G_ENK[] = { "ZBEK-22" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_BD05C_FL_21_G_ENK{
    .zigbee_models=kModels_BD05C_FL_21_G_ENK, .zigbee_models_count=sizeof(kModels_BD05C_FL_21_G_ENK)/sizeof(kModels_BD05C_FL_21_G_ENK[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="BD05C-FL-21-G-ENK", .vendor="Adeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_BD05C_FL_21_G_ENK, .from_zigbee_count=sizeof(kFz_BD05C_FL_21_G_ENK)/sizeof(kFz_BD05C_FL_21_G_ENK[0]),
    .to_zigbee=kTz_BD05C_FL_21_G_ENK, .to_zigbee_count=sizeof(kTz_BD05C_FL_21_G_ENK)/sizeof(kTz_BD05C_FL_21_G_ENK[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::adeo
