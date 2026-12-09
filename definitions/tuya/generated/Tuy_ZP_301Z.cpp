// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya ZP-301Z — auto-generated.
// PIR motion sensor light with night light function
// z2m-source: tuya.ts #ZP-301Z.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::tuya {
namespace {


constexpr const char* kModels_ZP_301Z[] = { "ZP-301Z" };
constexpr const char* kManus_ZP_301Z[] = { "_TZE284_d4h8j2n6", "B3876M9" };
}  // namespace

namespace {
static constexpr const auto& kFz_min_ZP_301Z_Tuy_ZP_301Z = ::zhc::shared_tables::kTbl_FzPtr_78b7cf9341b7;
static constexpr const auto& kExp_min_ZP_301Z_Tuy_ZP_301Z = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_ZP_301Z_Tuy_ZP_301Z = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}  // namespace
extern const PreparedDefinition kDef_ZP_301Z{
    .zigbee_models=kModels_ZP_301Z, .zigbee_models_count=sizeof(kModels_ZP_301Z)/sizeof(kModels_ZP_301Z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZP_301Z, .manufacturer_names_count=sizeof(kManus_ZP_301Z)/sizeof(kManus_ZP_301Z[0]),
    .model="ZP-301Z", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp_min_ZP_301Z_Tuy_ZP_301Z, .exposes_count=sizeof(kExp_min_ZP_301Z_Tuy_ZP_301Z)/sizeof(kExp_min_ZP_301Z_Tuy_ZP_301Z[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_ZP_301Z_Tuy_ZP_301Z, .from_zigbee_count=sizeof(kFz_min_ZP_301Z_Tuy_ZP_301Z)/sizeof(kFz_min_ZP_301Z_Tuy_ZP_301Z[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
