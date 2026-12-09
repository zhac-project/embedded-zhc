// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Orvibo ST30.
// Temperature & humidity sensor
// z2m-source: orvibo.ts #ST30.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::orvibo {
namespace {
static constexpr const auto& kFz_ST30 = ::zhc::shared_tables::kTbl_FzPtr_b1744f3b84a6;
constexpr const char* kModels_ST30[] = { "898ca74409a740b28d5841661e72268d", "50938c4c3c0b4049923cd5afbc151bde" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_66ac55520f66;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_3b0ecc408c8a;

extern const PreparedDefinition kDef_ST30{
    .zigbee_models=kModels_ST30, .zigbee_models_count=sizeof(kModels_ST30)/sizeof(kModels_ST30[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ST30", .vendor="Orvibo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ST30, .from_zigbee_count=sizeof(kFz_ST30)/sizeof(kFz_ST30[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::orvibo
