// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Light Solutions 42-050 — LED driver CCT.
// New upstream in z2m v26.100.0.
// z2m-source: lightsolutions.ts #42-050.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lightsolutions {
namespace {
static constexpr const auto& kFz_42_050 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_42_050 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;

constexpr const char* kModels_42_050[] = { "42-050" };

constexpr Expose kExposes_42_050[] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0,
     ExposeCategory::State, 160, 450, 1},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};

static constexpr const auto& kBindings_42_050 = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
}  // namespace

extern const PreparedDefinition kDef_42_050{
    .zigbee_models=kModels_42_050, .zigbee_models_count=sizeof(kModels_42_050)/sizeof(kModels_42_050[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="42-050", .vendor="Light Solutions",
    .meta=nullptr,
    .exposes=kExposes_42_050, .exposes_count=sizeof(kExposes_42_050)/sizeof(kExposes_42_050[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_42_050, .from_zigbee_count=sizeof(kFz_42_050)/sizeof(kFz_42_050[0]),
    .to_zigbee=kTz_42_050, .to_zigbee_count=sizeof(kTz_42_050)/sizeof(kTz_42_050[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_42_050, .bindings_count=sizeof(kBindings_42_050)/sizeof(kBindings_42_050[0]),
};

}  // namespace zhc::devices::lightsolutions
