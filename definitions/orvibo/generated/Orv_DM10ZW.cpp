// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Orvibo DM10ZW.
// 0-10v dimmer
// z2m-source: orvibo.ts #DM10ZW.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::orvibo {
namespace {
static constexpr const auto& kFz_DM10ZW = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_DM10ZW = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_DM10ZW[] = { "cb7ce9fe2cb147e69c5ea700b39b3d5b" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_83d50bf16232;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_DM10ZW{
    .zigbee_models=kModels_DM10ZW, .zigbee_models_count=sizeof(kModels_DM10ZW)/sizeof(kModels_DM10ZW[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DM10ZW", .vendor="Orvibo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_DM10ZW, .from_zigbee_count=sizeof(kFz_DM10ZW)/sizeof(kFz_DM10ZW[0]),
    .to_zigbee=kTz_DM10ZW, .to_zigbee_count=sizeof(kTz_DM10ZW)/sizeof(kTz_DM10ZW[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::orvibo
