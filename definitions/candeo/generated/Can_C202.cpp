// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Candeo C202.
// Smart rotary dimmer
// z2m-source: candeo.ts #C202.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"


namespace zhc::devices::candeo {
namespace {
static constexpr const auto& kFz_C202 = ::zhc::shared_tables::kTbl_FzPtr_8aca8393350d;
static constexpr const auto& kTz_C202 = ::zhc::shared_tables::kTbl_TzPtr_e62c03b3e549;
constexpr const char* kModels_C202[] = { "C202" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_fec5d6b253af;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;

}  // namespace

extern const PreparedDefinition kDef_C202{
    .zigbee_models=kModels_C202, .zigbee_models_count=sizeof(kModels_C202)/sizeof(kModels_C202[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C202", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C202, .from_zigbee_count=sizeof(kFz_C202)/sizeof(kFz_C202[0]),
    .to_zigbee=kTz_C202, .to_zigbee_count=sizeof(kTz_C202)/sizeof(kTz_C202[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::candeo
