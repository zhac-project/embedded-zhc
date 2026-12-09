// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Candeo C202.1.
// Zigbee LED smart dimmer switch
// z2m-source: candeo.ts #C202.1.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"


namespace zhc::devices::candeo {
namespace {
static constexpr const auto& kFz_C202_1 = ::zhc::shared_tables::kTbl_FzPtr_88b2b36a52a5;
static constexpr const auto& kTz_C202_1 = ::zhc::shared_tables::kTbl_TzPtr_bf935a93a904;
constexpr const char* kModels_C202_1[] = { "HK-DIM-A", "Candeo Zigbee Dimmer", "HK_DIM_A" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_a34bfa628862;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;

}  // namespace

constexpr FingerprintPair kFp_C202_1[] = { {"Dimmer-Switch-ZB3.0", "Candeo"}, {"HK_DIM_A", "Shyugj"} };

extern const PreparedDefinition kDef_C202_1{
    .zigbee_models=kModels_C202_1, .zigbee_models_count=sizeof(kModels_C202_1)/sizeof(kModels_C202_1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C202.1", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C202_1, .from_zigbee_count=sizeof(kFz_C202_1)/sizeof(kFz_C202_1[0]),
    .to_zigbee=kTz_C202_1, .to_zigbee_count=sizeof(kTz_C202_1)/sizeof(kTz_C202_1[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_C202_1, .fingerprints_count=sizeof(kFp_C202_1)/sizeof(kFp_C202_1[0]),
};

}  // namespace zhc::devices::candeo
