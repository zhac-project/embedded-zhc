// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0501B_dimmer_2 — auto-generated.
// Zigbee dimmer
// z2m-source: tuya.ts #TS0501B_dimmer_2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::tuya {
namespace {


constexpr const char* kModels_TS0501B_dimmer_2[] = { "TS0501B" };
constexpr const char* kManus_TS0501B_dimmer_2[] = { "_TZB210_g01ie5wu" };
}  // namespace

namespace {
static constexpr const auto& kFz_min_TS0501B_dimmer_2_Tuy_TS0501B_dimmer_2 = ::zhc::shared_tables::kTbl_FzPtr_78b7cf9341b7;
static constexpr const auto& kExp_min_TS0501B_dimmer_2_Tuy_TS0501B_dimmer_2 = ::zhc::shared_tables::kTbl_Expose_f80e9d1b66a4;
static constexpr const auto& kBind_min_TS0501B_dimmer_2_Tuy_TS0501B_dimmer_2 = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}  // namespace
static constexpr const auto& kTzW6_TS0501B_dimmer_2 = ::zhc::shared_tables::kTbl_TzPtr_7ac84b15e13d;

extern const PreparedDefinition kDef_TS0501B_dimmer_2{
    .zigbee_models=kModels_TS0501B_dimmer_2, .zigbee_models_count=sizeof(kModels_TS0501B_dimmer_2)/sizeof(kModels_TS0501B_dimmer_2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_TS0501B_dimmer_2, .manufacturer_names_count=sizeof(kManus_TS0501B_dimmer_2)/sizeof(kManus_TS0501B_dimmer_2[0]),
    .model="TS0501B_dimmer_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp_min_TS0501B_dimmer_2_Tuy_TS0501B_dimmer_2, .exposes_count=sizeof(kExp_min_TS0501B_dimmer_2_Tuy_TS0501B_dimmer_2)/sizeof(kExp_min_TS0501B_dimmer_2_Tuy_TS0501B_dimmer_2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_TS0501B_dimmer_2_Tuy_TS0501B_dimmer_2, .from_zigbee_count=sizeof(kFz_min_TS0501B_dimmer_2_Tuy_TS0501B_dimmer_2)/sizeof(kFz_min_TS0501B_dimmer_2_Tuy_TS0501B_dimmer_2[0]),
    .to_zigbee=kTzW6_TS0501B_dimmer_2, .to_zigbee_count=sizeof(kTzW6_TS0501B_dimmer_2)/sizeof(kTzW6_TS0501B_dimmer_2[0]),
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
