// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Candeo C-ZB-LC20-CCT.
// Smart LED controller (CCT mode)
// z2m-source: candeo.ts #C-ZB-LC20-CCT.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"


namespace zhc::devices::candeo {
namespace {
static constexpr const auto& kFz_C_ZB_LC20_CCT = ::zhc::shared_tables::kTbl_FzPtr_9690f8645499;
static constexpr const auto& kTz_C_ZB_LC20_CCT = ::zhc::shared_tables::kTbl_TzPtr_6cd4a81a5555;

constexpr Expose kAutoExposes[] = {
    {"state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp",        ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposeCurrentLevelStartup,
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

constexpr FingerprintPair kFp_C_ZB_LC20_CCT[] = {
    {"C-ZB-LC20-CCT", "Candeo"},
    {"C-ZB-LC20v2-CCT", "Candeo"},
};

extern const PreparedDefinition kDef_C_ZB_LC20_CCT{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-LC20-CCT", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_LC20_CCT, .from_zigbee_count=sizeof(kFz_C_ZB_LC20_CCT)/sizeof(kFz_C_ZB_LC20_CCT[0]),
    .to_zigbee=kTz_C_ZB_LC20_CCT, .to_zigbee_count=sizeof(kTz_C_ZB_LC20_CCT)/sizeof(kTz_C_ZB_LC20_CCT[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_C_ZB_LC20_CCT, .fingerprints_count=sizeof(kFp_C_ZB_LC20_CCT)/sizeof(kFp_C_ZB_LC20_CCT[0]),
};

}  // namespace zhc::devices::candeo
