// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Candeo C204 (uses shared candeo switch_type).
// Zigbee micro smart dimmer
// z2m-source: candeo.ts #C204.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/candeo/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::candeo {
namespace {
const FzConverter* const kFz_C204[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::candeo::kFzExternalSwitchType,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzLevelConfig,
};
const TzConverter* const kTz_C204[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::candeo::kTzExternalSwitchType,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_70054f1755a2;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_56bd023a5fe2;

static constexpr const auto& kMeterReports_Def_C204 = ::zhc::shared_tables::kTbl_ReportingSpec_c69bb76fe51d;
static constexpr const auto& kMeterSteps_Def_C204 = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

constexpr FingerprintPair kFp_C204[] = { {"C204", "Candeo"} };

extern const PreparedDefinition kDef_C204{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C204", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C204, .from_zigbee_count=sizeof(kFz_C204)/sizeof(kFz_C204[0]),
    .to_zigbee=kTz_C204, .to_zigbee_count=sizeof(kTz_C204)/sizeof(kTz_C204[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .bindings_optional_count=2,
    .reports=kMeterReports_Def_C204,
    .reports_count=sizeof(kMeterReports_Def_C204)/sizeof(kMeterReports_Def_C204[0]),
    .config_steps=kMeterSteps_Def_C204,
    .config_steps_count=sizeof(kMeterSteps_Def_C204)/sizeof(kMeterSteps_Def_C204[0]),
    .fingerprints=kFp_C204, .fingerprints_count=sizeof(kFp_C204)/sizeof(kFp_C204[0]),
};

}  // namespace zhc::devices::candeo
