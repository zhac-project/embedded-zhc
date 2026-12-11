// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya ZS-SF00 — auto-generated.
// Soil fertility sensor
// z2m-source: tuya.ts #ZS-SF00.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::tuya {
namespace {


constexpr const char* kModels_ZS_SF00[] = { "Arteco" };
constexpr const char* kManus_ZS_SF00[] = { "A89G12C" };

}  // namespace

namespace {
static constexpr const auto& kFz_min_ZS_SF00_Tuy_ZS_SF00 = ::zhc::shared_tables::kTbl_FzPtr_78b7cf9341b7;
static constexpr const auto& kExp_min_ZS_SF00_Tuy_ZS_SF00 = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_ZS_SF00_Tuy_ZS_SF00 = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}  // namespace
extern const PreparedDefinition kDef_ZS_SF00{
    .zigbee_models=kModels_ZS_SF00, .zigbee_models_count=sizeof(kModels_ZS_SF00)/sizeof(kModels_ZS_SF00[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZS_SF00, .manufacturer_names_count=sizeof(kManus_ZS_SF00)/sizeof(kManus_ZS_SF00[0]),
    .model="ZS-SF00", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp_min_ZS_SF00_Tuy_ZS_SF00, .exposes_count=sizeof(kExp_min_ZS_SF00_Tuy_ZS_SF00)/sizeof(kExp_min_ZS_SF00_Tuy_ZS_SF00[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_ZS_SF00_Tuy_ZS_SF00, .from_zigbee_count=sizeof(kFz_min_ZS_SF00_Tuy_ZS_SF00)/sizeof(kFz_min_ZS_SF00_Tuy_ZS_SF00[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
