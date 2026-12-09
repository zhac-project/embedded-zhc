// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Trust ZSDR-850 — hand-rewritten for parity (smoke key).
// Smoke detector. z2m fz.ias_smoke_alarm_1 → emits `smoke` (bit 0).
// z2m-source: trust.ts #ZSDR-850.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::trust {
namespace {
static constexpr const auto& kFz_ZSDR_850 = ::zhc::shared_tables::kTbl_FzPtr_79084e741f64;
constexpr const char* kModels_ZSDR_850[] = { "ZSDR-850" };

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_59e097def7eb;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

constexpr FingerprintPair kFp_ZSDR_850[] = { {"SmokeSensor-EM", "Trust"} };

extern const PreparedDefinition kDef_ZSDR_850{
    .zigbee_models=kModels_ZSDR_850, .zigbee_models_count=sizeof(kModels_ZSDR_850)/sizeof(kModels_ZSDR_850[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZSDR-850", .vendor="Trust",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZSDR_850, .from_zigbee_count=sizeof(kFz_ZSDR_850)/sizeof(kFz_ZSDR_850[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_ZSDR_850, .fingerprints_count=sizeof(kFp_ZSDR_850)/sizeof(kFp_ZSDR_850[0]),
};

}  // namespace zhc::devices::trust
