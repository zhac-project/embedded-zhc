// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Trust ZPIR-8000 — hand-rewritten for parity (occupancy key).
// Motion sensor. z2m fz.ias_occupancy_alarm_2 → reads zoneStatus bit 1
// (kFzIasMotionAlarm2) and emits `occupancy` + `tamper` + `battery_low`.
// z2m-source: trust.ts #ZPIR-8000.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::trust {
namespace {
const FzConverter* const kFz_ZPIR_8000[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasMotionAlarm2,
};

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_9d769514aab4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

constexpr FingerprintPair kFp_ZPIR_8000[] = {
    {"VMS_ADUROLIGHT", "AduroSmart Eria"},  // upstream adurosmart/81823 not ported
    {"VMS_ADUROLIGHT", "AduroSmart ERIA"},  // upstream adurosmart/81915 not ported
    {"VMS_ADUROLIGHT", "ERIA"},  // upstream adurosmart/81915 not ported
    {"VMS_ADUROLIGHT", "Trust International B.V."},
};

extern const PreparedDefinition kDef_ZPIR_8000{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZPIR-8000", .vendor="Trust",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZPIR_8000, .from_zigbee_count=sizeof(kFz_ZPIR_8000)/sizeof(kFz_ZPIR_8000[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_ZPIR_8000, .fingerprints_count=sizeof(kFp_ZPIR_8000)/sizeof(kFp_ZPIR_8000[0]),
};

}  // namespace zhc::devices::trust
