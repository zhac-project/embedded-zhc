// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Candeo C-ZB-LC20-Dim.
// Smart LED controller (dimmer mode)
// z2m-source: candeo.ts #C-ZB-LC20-Dim.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"


namespace zhc::devices::candeo {
namespace {
static constexpr const auto& kFz_C_ZB_LC20_Dim = ::zhc::shared_tables::kTbl_FzPtr_8aca8393350d;
static constexpr const auto& kTz_C_ZB_LC20_Dim = ::zhc::shared_tables::kTbl_TzPtr_e62c03b3e549;

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_975de886d507;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;

}  // namespace

constexpr FingerprintPair kFp_C_ZB_LC20_Dim[] = {
    {"C-ZB-LC20-Dim", "Candeo"},
    {"C-ZB-LC20v2-Dim", "Candeo"},
};

extern const PreparedDefinition kDef_C_ZB_LC20_Dim{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-LC20-Dim", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_LC20_Dim, .from_zigbee_count=sizeof(kFz_C_ZB_LC20_Dim)/sizeof(kFz_C_ZB_LC20_Dim[0]),
    .to_zigbee=kTz_C_ZB_LC20_Dim, .to_zigbee_count=sizeof(kTz_C_ZB_LC20_Dim)/sizeof(kTz_C_ZB_LC20_Dim[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_C_ZB_LC20_Dim, .fingerprints_count=sizeof(kFp_C_ZB_LC20_Dim)/sizeof(kFp_C_ZB_LC20_Dim[0]),
};

}  // namespace zhc::devices::candeo
