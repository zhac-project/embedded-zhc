// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Innr RCL 241 T round ceiling light 42cm, warm-to-cool white (z2m v26.92.0 parity).
// z2m-source: innr.ts #RCL 241 T (added v26.86.0)
// Upstream colorTemp range [153, 500] mireds.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::innr {
namespace {
static constexpr const auto& kFz_RCL_241_T = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_RCL_241_T = ::zhc::shared_tables::kTbl_TzPtr_301d5eb49ea3;
constexpr const char* kModels_RCL_241_T[] = { "RCL 241 T" };

static constexpr const auto& kExposes_RCL_241_T = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kBindings_RCL_241_T = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_RCL_241_T{
    .zigbee_models=kModels_RCL_241_T, .zigbee_models_count=sizeof(kModels_RCL_241_T)/sizeof(kModels_RCL_241_T[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="RCL 241 T", .vendor="Innr",
    .meta=nullptr, .exposes=kExposes_RCL_241_T, .exposes_count=sizeof(kExposes_RCL_241_T)/sizeof(kExposes_RCL_241_T[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_RCL_241_T, .from_zigbee_count=sizeof(kFz_RCL_241_T)/sizeof(kFz_RCL_241_T[0]),
    .to_zigbee=kTz_RCL_241_T, .to_zigbee_count=sizeof(kTz_RCL_241_T)/sizeof(kTz_RCL_241_T[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_RCL_241_T, .bindings_count=sizeof(kBindings_RCL_241_T)/sizeof(kBindings_RCL_241_T[0]),
};

}  // namespace zhc::devices::innr
