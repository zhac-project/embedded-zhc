// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Orvibo ST20.
// Temperature & humidity sensor
// z2m-source: orvibo.ts #ST20.
// z2m configure binds humidity on endpoint 2; bindings are advisory — the
// runtime forwards them to the adapter. Reporting interval not declared.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::orvibo {
namespace {
static constexpr const auto& kFz_ST20 = ::zhc::shared_tables::kTbl_FzPtr_b1744f3b84a6;
constexpr const char* kModels_ST20[] = { "b467083cfc864f5e826459e5d8ea6079" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_66ac55520f66;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4f1b9239f9b2;

extern const PreparedDefinition kDef_ST20{
    .zigbee_models=kModels_ST20, .zigbee_models_count=sizeof(kModels_ST20)/sizeof(kModels_ST20[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ST20", .vendor="Orvibo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ST20, .from_zigbee_count=sizeof(kFz_ST20)/sizeof(kFz_ST20[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::orvibo
