// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Lincukoo V04-Z10T — auto-generated.
// Smart vibration alarm sensor
// z2m-source: lincukoo.ts #V04-Z10T.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lincukoo {
namespace {


constexpr const char* kModels_V04_Z10T[] = { "TS0601" };
constexpr const char* kManus_V04_Z10T[] = { "_TZE284_aghfucwi", "_TZE284_2qx7sivb", "_TZE284_8sejxcue" };
}  // namespace

namespace {
static constexpr const auto& kFz_min_V04_Z10T = ::zhc::shared_tables::kTbl_FzPtr_661ef024fe4a;
static constexpr const auto& kExp_min_V04_Z10T = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_V04_Z10T = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}  // namespace

static constexpr const auto& kWhiteLabels_V04_Z10T = ::zhc::shared_tables::kTbl_WhiteLabel_60247c6dca4b;
extern const PreparedDefinition kDef_V04_Z10T{
    .zigbee_models=kModels_V04_Z10T, .zigbee_models_count=sizeof(kModels_V04_Z10T)/sizeof(kModels_V04_Z10T[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_V04_Z10T, .manufacturer_names_count=sizeof(kManus_V04_Z10T)/sizeof(kManus_V04_Z10T[0]),
    .model="V04-Z10T", .vendor="Lincukoo",
    .meta=nullptr, .exposes=kExp_min_V04_Z10T, .exposes_count=sizeof(kExp_min_V04_Z10T)/sizeof(kExp_min_V04_Z10T[0]),
    .white_labels=kWhiteLabels_V04_Z10T, .white_labels_count=sizeof(kWhiteLabels_V04_Z10T)/sizeof(kWhiteLabels_V04_Z10T[0]),
    .from_zigbee=kFz_min_V04_Z10T, .from_zigbee_count=sizeof(kFz_min_V04_Z10T)/sizeof(kFz_min_V04_Z10T[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::lincukoo
