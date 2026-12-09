// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Neo NAS-AB06B2 — auto-generated.
// Outdoor solar alarm
// z2m-source: neo.ts #NAS-AB06B2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::neo {
namespace {


constexpr const char* kModels_NAS_AB06B2[] = { "TS0601" };
constexpr const char* kManus_NAS_AB06B2[] = { "_TZE200_nlrfgpny", "_TZE284_nlrfgpny", "_TZE204_nlrfgpny" };
}  // namespace


namespace {
static constexpr const auto& kFz_min_NAS_AB06B2 = ::zhc::shared_tables::kTbl_FzPtr_661ef024fe4a;
static constexpr const auto& kExp_min_NAS_AB06B2 = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_NAS_AB06B2 = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}
extern const PreparedDefinition kDef_NAS_AB06B2{
    .zigbee_models=kModels_NAS_AB06B2, .zigbee_models_count=sizeof(kModels_NAS_AB06B2)/sizeof(kModels_NAS_AB06B2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_NAS_AB06B2, .manufacturer_names_count=sizeof(kManus_NAS_AB06B2)/sizeof(kManus_NAS_AB06B2[0]),
    .model="NAS-AB06B2", .vendor="Neo",
    .meta=nullptr, .exposes=kExp_min_NAS_AB06B2, .exposes_count=sizeof(kExp_min_NAS_AB06B2)/sizeof(kExp_min_NAS_AB06B2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_NAS_AB06B2, .from_zigbee_count=sizeof(kFz_min_NAS_AB06B2)/sizeof(kFz_min_NAS_AB06B2[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBind_min_NAS_AB06B2,
    .bindings_count           = sizeof(kBind_min_NAS_AB06B2)/sizeof(kBind_min_NAS_AB06B2[0]),
};

}  // namespace zhc::devices::neo
