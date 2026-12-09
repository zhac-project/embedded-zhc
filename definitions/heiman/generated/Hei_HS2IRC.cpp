// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Heiman HS2IRC — auto-generated.
// Smart IR Control
// z2m-source: heiman.ts #HS2IRC.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {



}  // namespace


namespace {
static constexpr const auto& kFz_min_HS2IRC = ::zhc::shared_tables::kTbl_FzPtr_661ef024fe4a;
static constexpr const auto& kExp_min_HS2IRC = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_HS2IRC = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}
constexpr FingerprintPair kFp_HS2IRC[] = { {"IRControl2-EF-3.0", "HEIMAN"} };

extern const PreparedDefinition kDef_HS2IRC{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS2IRC", .vendor="Heiman",
    .meta=nullptr, .exposes=kExp_min_HS2IRC, .exposes_count=sizeof(kExp_min_HS2IRC)/sizeof(kExp_min_HS2IRC[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_HS2IRC, .from_zigbee_count=sizeof(kFz_min_HS2IRC)/sizeof(kFz_min_HS2IRC[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBind_min_HS2IRC,
    .bindings_count           = sizeof(kBind_min_HS2IRC)/sizeof(kBind_min_HS2IRC[0]),
    .fingerprints=kFp_HS2IRC, .fingerprints_count=sizeof(kFp_HS2IRC)/sizeof(kFp_HS2IRC[0]),
};

}  // namespace zhc::devices::heiman
