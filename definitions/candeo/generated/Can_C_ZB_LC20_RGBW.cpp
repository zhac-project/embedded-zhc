// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Candeo C-ZB-LC20-RGBW.
// Smart LED controller (RGBW mode)
// z2m-source: candeo.ts #C-ZB-LC20-RGBW.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"


namespace zhc::devices::candeo {
namespace {
static constexpr const auto& kFz_C_ZB_LC20_RGBW = ::zhc::shared_tables::kTbl_FzPtr_648a09e2c9de;
static constexpr const auto& kTz_C_ZB_LC20_RGBW = ::zhc::shared_tables::kTbl_TzPtr_3c1c7c849c94;

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_6c8d478bccbc;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

constexpr FingerprintPair kFp_C_ZB_LC20_RGBW[] = {
    {"C-ZB-LC20-RGBW", "Candeo"},
    {"C-ZB-LC20v2-RGBW", "Candeo"},
};

extern const PreparedDefinition kDef_C_ZB_LC20_RGBW{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-LC20-RGBW", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_LC20_RGBW, .from_zigbee_count=sizeof(kFz_C_ZB_LC20_RGBW)/sizeof(kFz_C_ZB_LC20_RGBW[0]),
    .to_zigbee=kTz_C_ZB_LC20_RGBW, .to_zigbee_count=sizeof(kTz_C_ZB_LC20_RGBW)/sizeof(kTz_C_ZB_LC20_RGBW[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_C_ZB_LC20_RGBW, .fingerprints_count=sizeof(kFp_C_ZB_LC20_RGBW)/sizeof(kFp_C_ZB_LC20_RGBW[0]),
};

}  // namespace zhc::devices::candeo
