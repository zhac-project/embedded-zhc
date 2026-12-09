// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Paulmann CCT-I tunable white controller with integrated motion sensor (z2m v26.92.0 parity).
// z2m-source: paulmann.ts #CCT-I (added v26.84.0)
// Upstream colorTemp range [153, 370] mireds.
// Fingerprint is modelID + manufacturerName -- the modelID "CCT-I" alone is
// not unique. The integrated motion sensor is NOT exposed upstream either.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::paulmann {
namespace {
static constexpr const auto& kFz_CCT_I = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_CCT_I = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_CCT_I[] = { "CCT-I" };
constexpr const char* kManus_CCT_I[] = { "Paulmann Licht GmbH" };

static constexpr const auto& kExposes_CCT_I = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kBindings_CCT_I = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_CCT_I{
    .zigbee_models=kModels_CCT_I, .zigbee_models_count=sizeof(kModels_CCT_I)/sizeof(kModels_CCT_I[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_CCT_I, .manufacturer_names_count=sizeof(kManus_CCT_I)/sizeof(kManus_CCT_I[0]),
    .model="CCT-I", .vendor="Paulmann",
    .meta=nullptr, .exposes=kExposes_CCT_I, .exposes_count=sizeof(kExposes_CCT_I)/sizeof(kExposes_CCT_I[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_CCT_I, .from_zigbee_count=sizeof(kFz_CCT_I)/sizeof(kFz_CCT_I[0]),
    .to_zigbee=kTz_CCT_I, .to_zigbee_count=sizeof(kTz_CCT_I)/sizeof(kTz_CCT_I[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_CCT_I, .bindings_count=sizeof(kBindings_CCT_I)/sizeof(kBindings_CCT_I[0]),
};

}  // namespace zhc::devices::paulmann
