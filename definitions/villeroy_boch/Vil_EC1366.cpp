// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Villeroy & Boch EC1366 My View mirror cabinet (z2m v26.92.0 parity).
// z2m-source: villeroy_boch.ts #EC1366 (added v26.78.0)
// Upstream colorTemp range [153, 500] mireds.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::villeroy_boch {
namespace {
static constexpr const auto& kFz_EC1366 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_EC1366 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_EC1366[] = { "EC1366" };

static constexpr const auto& kExposes_EC1366 = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kBindings_EC1366 = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_EC1366{
    .zigbee_models=kModels_EC1366, .zigbee_models_count=sizeof(kModels_EC1366)/sizeof(kModels_EC1366[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EC1366", .vendor="Villeroy & Boch",
    .meta=nullptr, .exposes=kExposes_EC1366, .exposes_count=sizeof(kExposes_EC1366)/sizeof(kExposes_EC1366[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EC1366, .from_zigbee_count=sizeof(kFz_EC1366)/sizeof(kFz_EC1366[0]),
    .to_zigbee=kTz_EC1366, .to_zigbee_count=sizeof(kTz_EC1366)/sizeof(kTz_EC1366[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_EC1366, .bindings_count=sizeof(kBindings_EC1366)/sizeof(kBindings_EC1366[0]),
};

}  // namespace zhc::devices::villeroy_boch
