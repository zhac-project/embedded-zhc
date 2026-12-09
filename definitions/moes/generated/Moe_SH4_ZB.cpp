// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Moes SH4-ZB — auto-generated.
// Thermostatic radiator valve
// z2m-source: moes.ts #SH4-ZB.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::moes {
namespace {


constexpr const char* kModels_SH4_ZB[] = { "TS0601" };
constexpr const char* kManus_SH4_ZB[] = { "_TZE200_fhn3negr" };
}  // namespace

namespace {
static constexpr const auto& kFz_min_SH4_ZB = ::zhc::shared_tables::kTbl_FzPtr_661ef024fe4a;
static constexpr const auto& kExp_min_SH4_ZB = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_SH4_ZB = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}  // namespace
extern const PreparedDefinition kDef_SH4_ZB{
    .zigbee_models=kModels_SH4_ZB, .zigbee_models_count=sizeof(kModels_SH4_ZB)/sizeof(kModels_SH4_ZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_SH4_ZB, .manufacturer_names_count=sizeof(kManus_SH4_ZB)/sizeof(kManus_SH4_ZB[0]),
    .model="SH4-ZB", .vendor="Moes",
    .meta=nullptr, .exposes=kExp_min_SH4_ZB, .exposes_count=sizeof(kExp_min_SH4_ZB)/sizeof(kExp_min_SH4_ZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_SH4_ZB, .from_zigbee_count=sizeof(kFz_min_SH4_ZB)/sizeof(kFz_min_SH4_ZB[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::moes
