// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Candeo C-ZB-RD1.
// Zigbee rotary dimmer
// z2m-source: candeo.ts #C-ZB-RD1.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"


namespace zhc::devices::candeo {
namespace {
static constexpr const auto& kFz_C_ZB_RD1 = ::zhc::shared_tables::kTbl_FzPtr_e9d9dab04a22;
static constexpr const auto& kTz_C_ZB_RD1 = ::zhc::shared_tables::kTbl_TzPtr_e62c03b3e549;

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b1f32d7c8e62;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_56bd023a5fe2;

static constexpr const auto& kMeterReports_Def_C_ZB_RD1 = ::zhc::shared_tables::kTbl_ReportingSpec_804b074c73e0;
static constexpr const auto& kMeterSteps_Def_C_ZB_RD1 = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

constexpr FingerprintPair kFp_C_ZB_RD1[] = { {"C-ZB-RD1", "Candeo"} };

extern const PreparedDefinition kDef_C_ZB_RD1{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-RD1", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_RD1, .from_zigbee_count=sizeof(kFz_C_ZB_RD1)/sizeof(kFz_C_ZB_RD1[0]),
    .to_zigbee=kTz_C_ZB_RD1, .to_zigbee_count=sizeof(kTz_C_ZB_RD1)/sizeof(kTz_C_ZB_RD1[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .bindings_optional_count=2,
    .reports=kMeterReports_Def_C_ZB_RD1,
    .reports_count=sizeof(kMeterReports_Def_C_ZB_RD1)/sizeof(kMeterReports_Def_C_ZB_RD1[0]),
    .config_steps=kMeterSteps_Def_C_ZB_RD1,
    .config_steps_count=sizeof(kMeterSteps_Def_C_ZB_RD1)/sizeof(kMeterSteps_Def_C_ZB_RD1[0]),
    .fingerprints=kFp_C_ZB_RD1, .fingerprints_count=sizeof(kFp_C_ZB_RD1)/sizeof(kFp_C_ZB_RD1[0]),
};

}  // namespace zhc::devices::candeo
