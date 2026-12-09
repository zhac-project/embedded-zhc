// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nous E9 — auto-generated.
// Household combustible gas detector
// z2m-source: nous.ts #E9.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nous {
namespace {


constexpr const char* kModels_E9[] = { "TS0601" };
constexpr const char* kManus_E9[] = { "_TZE204_qvxrkeif" };
}  // namespace


namespace {
static constexpr const auto& kFz_min_E9 = ::zhc::shared_tables::kTbl_FzPtr_661ef024fe4a;
static constexpr const auto& kExp_min_E9 = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_E9 = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}
extern const PreparedDefinition kDef_E9{
    .zigbee_models=kModels_E9, .zigbee_models_count=sizeof(kModels_E9)/sizeof(kModels_E9[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_E9, .manufacturer_names_count=sizeof(kManus_E9)/sizeof(kManus_E9[0]),
    .model="E9", .vendor="Nous",
    .meta=nullptr, .exposes=kExp_min_E9, .exposes_count=sizeof(kExp_min_E9)/sizeof(kExp_min_E9[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_E9, .from_zigbee_count=sizeof(kFz_min_E9)/sizeof(kFz_min_E9[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBind_min_E9,
    .bindings_count           = sizeof(kBind_min_E9)/sizeof(kBind_min_E9[0]),
};

}  // namespace zhc::devices::nous
