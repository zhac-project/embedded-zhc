// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Orvibo SM20.
// Door or window contact switch
// z2m-source: orvibo.ts #SM20.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::orvibo {
namespace {
static constexpr const auto& kFz_SM20 = ::zhc::shared_tables::kTbl_FzPtr_b7e655ec14be;
constexpr const char* kModels_SM20[] = { "0e93fa9c36bb417a90ad5d8a184b683a" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_c333ed7b376e;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

extern const PreparedDefinition kDef_SM20{
    .zigbee_models=kModels_SM20, .zigbee_models_count=sizeof(kModels_SM20)/sizeof(kModels_SM20[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SM20", .vendor="Orvibo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SM20, .from_zigbee_count=sizeof(kFz_SM20)/sizeof(kFz_SM20[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::orvibo
