// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Candeo C-ZB-SEDC — contact via IAS Zone alarm_1.
// Door contact sensor
// z2m-source: candeo.ts #C-ZB-SEDC.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"


namespace zhc::devices::candeo {
namespace {
static constexpr const auto& kFz_C_ZB_SEDC = ::zhc::shared_tables::kTbl_FzPtr_b7e655ec14be;

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_c333ed7b376e;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

}  // namespace

constexpr FingerprintPair kFp_C_ZB_SEDC[] = { {"C-ZB-SEDC", "Candeo"} };

extern const PreparedDefinition kDef_C_ZB_SEDC{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-SEDC", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_SEDC, .from_zigbee_count=sizeof(kFz_C_ZB_SEDC)/sizeof(kFz_C_ZB_SEDC[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_C_ZB_SEDC, .fingerprints_count=sizeof(kFp_C_ZB_SEDC)/sizeof(kFp_C_ZB_SEDC[0]),
};

}  // namespace zhc::devices::candeo
