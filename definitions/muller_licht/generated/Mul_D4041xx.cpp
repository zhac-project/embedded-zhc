// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: MullerLicht 4041xx — auto-generated.
// tint Nolia desk lamp (black)
// z2m-source: muller_licht.ts #4041xx.
#include "definitions/_generic/_shared.hpp"
#include "definitions/muller_licht/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::muller_licht {
namespace {



}  // namespace

constexpr FingerprintPair kFp_D4041xx[] = { {"Desk lamp", "MLI"} };

// W3-T2: kTzMullerLichtColorCTLight with this model's z2m m.light() meta / settings (enhancedHue).
static constexpr const auto& kTzMullerLichtColorCTLight_D4041xx = ::zhc::shared_tables::kTbl_TzPtr_ca63e20ae814;
extern const PreparedDefinition kDef_D4041xx{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4041xx", .vendor="MullerLicht",
    .meta=nullptr, .exposes=kExposesMullerLichtColorCTLight, .exposes_count=kExposesMullerLichtColorCTLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzMullerLichtColorCTLight, .from_zigbee_count=kFzMullerLichtColorCTLightCount,
    .to_zigbee=kTzMullerLichtColorCTLight_D4041xx, .to_zigbee_count=sizeof(kTzMullerLichtColorCTLight_D4041xx) / sizeof(kTzMullerLichtColorCTLight_D4041xx[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsMullerLichtColorCTLight,
    .bindings_count           = kBindingsMullerLichtColorCTLightCount,
    .fingerprints=kFp_D4041xx, .fingerprints_count=sizeof(kFp_D4041xx)/sizeof(kFp_D4041xx[0]),
};

}  // namespace zhc::devices::muller_licht
