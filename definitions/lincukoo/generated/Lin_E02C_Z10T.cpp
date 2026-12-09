// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Lincukoo E02C-Z10T — auto-generated.
// Smart air quality monitor (CO2)
// z2m-source: lincukoo.ts #E02C-Z10T.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lincukoo {
namespace {


constexpr const char* kModels_E02C_Z10T[] = { "TS0601" };
constexpr const char* kManus_E02C_Z10T[] = { "_TZE204_hyt4iucb" };
}  // namespace

namespace {
static constexpr const auto& kFz_min_E02C_Z10T = ::zhc::shared_tables::kTbl_FzPtr_661ef024fe4a;
static constexpr const auto& kExp_min_E02C_Z10T = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_E02C_Z10T = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}  // namespace
extern const PreparedDefinition kDef_E02C_Z10T{
    .zigbee_models=kModels_E02C_Z10T, .zigbee_models_count=sizeof(kModels_E02C_Z10T)/sizeof(kModels_E02C_Z10T[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_E02C_Z10T, .manufacturer_names_count=sizeof(kManus_E02C_Z10T)/sizeof(kManus_E02C_Z10T[0]),
    .model="E02C-Z10T", .vendor="Lincukoo",
    .meta=nullptr, .exposes=kExp_min_E02C_Z10T, .exposes_count=sizeof(kExp_min_E02C_Z10T)/sizeof(kExp_min_E02C_Z10T[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_E02C_Z10T, .from_zigbee_count=sizeof(kFz_min_E02C_Z10T)/sizeof(kFz_min_E02C_Z10T[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::lincukoo
