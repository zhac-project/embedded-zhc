// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adeo PEZ1-042-1020-C1D1 — hand-rewritten for parity.
// ENKI LEXMAN Gdansk
// z2m-source: adeo.ts #PEZ1-042-1020-C1D1.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adeo {
namespace {
static constexpr const auto& kFz_PEZ1_042_1020_C1D1 = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_PEZ1_042_1020_C1D1 = ::zhc::shared_tables::kTbl_TzPtr_61728e5837e4;
constexpr const char* kModels_PEZ1_042_1020_C1D1[] = { "ZBEK-28" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_PEZ1_042_1020_C1D1{
    .zigbee_models=kModels_PEZ1_042_1020_C1D1, .zigbee_models_count=sizeof(kModels_PEZ1_042_1020_C1D1)/sizeof(kModels_PEZ1_042_1020_C1D1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="PEZ1-042-1020-C1D1", .vendor="Adeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_PEZ1_042_1020_C1D1, .from_zigbee_count=sizeof(kFz_PEZ1_042_1020_C1D1)/sizeof(kFz_PEZ1_042_1020_C1D1[0]),
    .to_zigbee=kTz_PEZ1_042_1020_C1D1, .to_zigbee_count=sizeof(kTz_PEZ1_042_1020_C1D1)/sizeof(kTz_PEZ1_042_1020_C1D1[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::adeo
