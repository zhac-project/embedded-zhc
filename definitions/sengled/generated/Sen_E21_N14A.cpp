// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sengled E21-N14A — hand-rewritten 2026-04-28.
// Smart light bulb, dimmable 5000K, E26/A19
// z2m-source: sengled.ts #E21-N14A.
// Mapping: sengledLight() + electricityMeter(metering)
//          -> Light bundle + per-port FZ/binding for seMetering.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/sengled/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sengled {
namespace {

static constexpr const auto& kFz_E21_N14A = ::zhc::shared_tables::kTbl_FzPtr_05149f7a91dc;

constexpr const char* kModels_E21_N14A[] = { "E21-N14A" };

static constexpr const auto& kExposes_E21_N14A = ::zhc::shared_tables::kTbl_Expose_f1ef61192f87;

static constexpr const auto& kBindings_E21_N14A = ::zhc::shared_tables::kTbl_BindingSpec_4157b734894a;

static constexpr const auto& kMeterReports_Def_E21_N14A = ::zhc::shared_tables::kTbl_ReportingSpec_d65391931f54;
static constexpr const auto& kMeterSteps_Def_E21_N14A = ::zhc::shared_tables::kTbl_ConfigStep_e40be0b87493;
}  // namespace

extern const PreparedDefinition kDef_E21_N14A{
    .zigbee_models=kModels_E21_N14A, .zigbee_models_count=sizeof(kModels_E21_N14A)/sizeof(kModels_E21_N14A[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E21-N14A", .vendor="Sengled",
    .meta=nullptr, .exposes=kExposes_E21_N14A, .exposes_count=sizeof(kExposes_E21_N14A)/sizeof(kExposes_E21_N14A[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_E21_N14A, .from_zigbee_count=sizeof(kFz_E21_N14A)/sizeof(kFz_E21_N14A[0]),
    .to_zigbee=kTzSengledLight, .to_zigbee_count=kTzSengledLightCount,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_E21_N14A, .bindings_count=sizeof(kBindings_E21_N14A)/sizeof(kBindings_E21_N14A[0]),
    .bindings_optional_count=1,
    .reports=kMeterReports_Def_E21_N14A,
    .reports_count=sizeof(kMeterReports_Def_E21_N14A)/sizeof(kMeterReports_Def_E21_N14A[0]),
    .config_steps=kMeterSteps_Def_E21_N14A,
    .config_steps_count=sizeof(kMeterSteps_Def_E21_N14A)/sizeof(kMeterSteps_Def_E21_N14A[0]),
};

}  // namespace zhc::devices::sengled
