// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Trust ZCTS-808 — hand-rewritten for parity (contact key).
// Wireless contact sensor. z2m fz.ias_contact → emits `contact` (bit 0
// — true == open, matching z2m).
// z2m-source: trust.ts #ZCTS-808.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::trust {
namespace {
static constexpr const auto& kFz_ZCTS_808 = ::zhc::shared_tables::kTbl_FzPtr_b7e655ec14be;

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_cca59b5adc54;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

constexpr FingerprintPair kFp_ZCTS_808[] = {
    {"CSW_ADUROLIGHT", "AduroSmart ERIA"},  // upstream adurosmart/81822 not ported
    {"CSW_ADUROLIGHT", "ERIA"},  // upstream adurosmart/81822 not ported
    {"CSW_ADUROLIGHT", "AduroSmart Eria"},  // upstream adurosmart/81822 not ported
    {"CSW_ADUROLIGHT", "Trust International B.V."},
    {"CSW_ADUROLIGHT", "ADUROLIGHT"},
};

extern const PreparedDefinition kDef_ZCTS_808{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZCTS-808", .vendor="Trust",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZCTS_808, .from_zigbee_count=sizeof(kFz_ZCTS_808)/sizeof(kFz_ZCTS_808[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_ZCTS_808, .fingerprints_count=sizeof(kFp_ZCTS_808)/sizeof(kFp_ZCTS_808[0]),
};

}  // namespace zhc::devices::trust
