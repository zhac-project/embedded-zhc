// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Innr RCL 242 C round ceiling light 42cm, white and colour (z2m v26.92.0 parity).
// z2m-source: innr.ts #RCL 242 C (added v26.78.0)
// Upstream colorTemp range [153, 556] mireds.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::innr {
namespace {
static constexpr const auto& kFz_RCL_242_C = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_RCL_242_C = ::zhc::shared_tables::kTbl_TzPtr_ca63e20ae814;
constexpr const char* kModels_RCL_242_C[] = { "RCL 242 C" };

static constexpr const auto& kExposes_RCL_242_C = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kBindings_RCL_242_C = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_RCL_242_C{
    .zigbee_models=kModels_RCL_242_C, .zigbee_models_count=sizeof(kModels_RCL_242_C)/sizeof(kModels_RCL_242_C[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="RCL 242 C", .vendor="Innr",
    .meta=nullptr, .exposes=kExposes_RCL_242_C, .exposes_count=sizeof(kExposes_RCL_242_C)/sizeof(kExposes_RCL_242_C[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_RCL_242_C, .from_zigbee_count=sizeof(kFz_RCL_242_C)/sizeof(kFz_RCL_242_C[0]),
    .to_zigbee=kTz_RCL_242_C, .to_zigbee_count=sizeof(kTz_RCL_242_C)/sizeof(kTz_RCL_242_C[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_RCL_242_C, .bindings_count=sizeof(kBindings_RCL_242_C)/sizeof(kBindings_RCL_242_C[0]),
};

}  // namespace zhc::devices::innr
