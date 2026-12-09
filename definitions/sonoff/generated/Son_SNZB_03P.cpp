// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sonoff SNZB-03P — auto-generated.
// Zigbee PIR sensor
// z2m-source: sonoff.ts #SNZB-03P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sonoff {
namespace {


constexpr const char* kModels_SNZB_03P[] = { "SNZB-03P" };

}  // namespace


namespace {
static constexpr const auto& kFz_min_SNZB_03P = ::zhc::shared_tables::kTbl_FzPtr_661ef024fe4a;
static constexpr const auto& kExp_min_SNZB_03P = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_SNZB_03P = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}
extern const PreparedDefinition kDef_SNZB_03P{
    .zigbee_models=kModels_SNZB_03P, .zigbee_models_count=sizeof(kModels_SNZB_03P)/sizeof(kModels_SNZB_03P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-03P", .vendor="Sonoff",
    .meta=nullptr, .exposes=kExp_min_SNZB_03P, .exposes_count=sizeof(kExp_min_SNZB_03P)/sizeof(kExp_min_SNZB_03P[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_SNZB_03P, .from_zigbee_count=sizeof(kFz_min_SNZB_03P)/sizeof(kFz_min_SNZB_03P[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBind_min_SNZB_03P,
    .bindings_count           = sizeof(kBind_min_SNZB_03P)/sizeof(kBind_min_SNZB_03P[0]),
};

}  // namespace zhc::devices::sonoff
