// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya ZG-103V — auto-generated.
// Vibration sensor
// z2m-source: tuya.ts #ZG-103V.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::tuya {
namespace {


constexpr const char* kModels_ZG_103V[] = { "Excellux" };
constexpr const char* kManus_ZG_103V[] = { "VABRATE" };
}  // namespace

namespace {
static constexpr const auto& kFz_min_ZG_103V_Tuy_ZG_103V = ::zhc::shared_tables::kTbl_FzPtr_78b7cf9341b7;
static constexpr const auto& kExp_min_ZG_103V_Tuy_ZG_103V = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_ZG_103V_Tuy_ZG_103V = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}  // namespace
extern const PreparedDefinition kDef_ZG_103V{
    .zigbee_models=kModels_ZG_103V, .zigbee_models_count=sizeof(kModels_ZG_103V)/sizeof(kModels_ZG_103V[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZG_103V, .manufacturer_names_count=sizeof(kManus_ZG_103V)/sizeof(kManus_ZG_103V[0]),
    .model="ZG-103V", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp_min_ZG_103V_Tuy_ZG_103V, .exposes_count=sizeof(kExp_min_ZG_103V_Tuy_ZG_103V)/sizeof(kExp_min_ZG_103V_Tuy_ZG_103V[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_min_ZG_103V_Tuy_ZG_103V, .from_zigbee_count=sizeof(kFz_min_ZG_103V_Tuy_ZG_103V)/sizeof(kFz_min_ZG_103V_Tuy_ZG_103V[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
