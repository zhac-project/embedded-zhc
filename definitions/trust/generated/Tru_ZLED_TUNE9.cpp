// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Trust ZLED-TUNE9 — hand-rewritten for parity (CT axis).
// Smart tunable LED bulb (m.light({colorTemp})).
// z2m-source: trust.ts #ZLED-TUNE9.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::trust {
namespace {
static constexpr const auto& kFz_ZLED_TUNE9 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_ZLED_TUNE9 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_ZLED_TUNE9[] = { "ZLL-ColorTempera", "ZLL-ColorTemperature" };

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

constexpr FingerprintPair kFp_ZLED_TUNE9[] = { {"ZLL-ColorTempera", "Trust International B.V."} };

extern const PreparedDefinition kDef_ZLED_TUNE9{
    .zigbee_models=kModels_ZLED_TUNE9, .zigbee_models_count=sizeof(kModels_ZLED_TUNE9)/sizeof(kModels_ZLED_TUNE9[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZLED-TUNE9", .vendor="Trust",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZLED_TUNE9, .from_zigbee_count=sizeof(kFz_ZLED_TUNE9)/sizeof(kFz_ZLED_TUNE9[0]),
    .to_zigbee=kTz_ZLED_TUNE9, .to_zigbee_count=sizeof(kTz_ZLED_TUNE9)/sizeof(kTz_ZLED_TUNE9[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_ZLED_TUNE9, .fingerprints_count=sizeof(kFp_ZLED_TUNE9)/sizeof(kFp_ZLED_TUNE9[0]),
};

}  // namespace zhc::devices::trust
