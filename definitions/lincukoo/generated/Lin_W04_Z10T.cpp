// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Lincukoo W04-Z10T — auto-generated.
// Smart water leakage alarm sensor
// z2m-source: lincukoo.ts #W04-Z10T.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lincukoo {
namespace {


constexpr const char* kModels_W04_Z10T[] = { "TS0601" };
constexpr const char* kManus_W04_Z10T[] = { "_TZE284_vbgmewta", "_TZE284_iunyuzwe" };
}  // namespace

namespace {
static constexpr const auto& kFz_min_W04_Z10T = ::zhc::shared_tables::kTbl_FzPtr_661ef024fe4a;
static constexpr const auto& kExp_min_W04_Z10T = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_W04_Z10T = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}  // namespace

static constexpr const auto& kWhiteLabels_W04_Z10T = ::zhc::shared_tables::kTbl_WhiteLabel_b5a52adace9c;
extern const PreparedDefinition kDef_W04_Z10T{
    .zigbee_models=kModels_W04_Z10T, .zigbee_models_count=sizeof(kModels_W04_Z10T)/sizeof(kModels_W04_Z10T[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_W04_Z10T, .manufacturer_names_count=sizeof(kManus_W04_Z10T)/sizeof(kManus_W04_Z10T[0]),
    .model="W04-Z10T", .vendor="Lincukoo",
    .meta=nullptr, .exposes=kExp_min_W04_Z10T, .exposes_count=sizeof(kExp_min_W04_Z10T)/sizeof(kExp_min_W04_Z10T[0]),
    .white_labels=kWhiteLabels_W04_Z10T, .white_labels_count=sizeof(kWhiteLabels_W04_Z10T)/sizeof(kWhiteLabels_W04_Z10T[0]),
    .from_zigbee=kFz_min_W04_Z10T, .from_zigbee_count=sizeof(kFz_min_W04_Z10T)/sizeof(kFz_min_W04_Z10T[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::lincukoo
