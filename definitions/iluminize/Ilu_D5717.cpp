// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Iluminize 5717 — DIN-rail smart dimmer with energy metering.
//
// z2m: m.light(...) + m.electricityMeter(). m.electricityMeter() defaults to
// cluster:"both" ⇒ fromZigbee=[fz.electrical_measurement, fz.metering],
// exposing power+voltage+current (haElectricalMeasurement 0x0B04) AND energy
// (seMetering 0x0702). The auto-gen port wired only kFzMetering (0x0702) and
// exposed energy+power, DROPPING the entire haElectricalMeasurement half —
// current and voltage never decoded. Graduated to add kFzElectricalMeasurement
// + the current/voltage exposes + the 0x0B04 binding.
// NB: sunricher.extend.externalSwitchType()/minimumPWM() are manuSpecific
// sunricher config attributes with no generic converter — deferred (INFRA).
// z2m-source: iluminize.ts #5717 + lib/modernExtend.ts electricityMeter
//             (cluster:"both") + converters/fromZigbee.ts electrical_measurement.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sunricher/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::iluminize {
namespace {
// W6-T4b: z2m settings (external_switch_type) — attribute writes / reports as z2m's converters.
constexpr const char* kW6b_5717_0_v[] = {"push_button", "normal_on_off", "three_way"};
const FzConverter* const kFz_D5717[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzMetering,                // seMetering 0x0702 → energy (+power)
    &::zhc::generic::kFzElectricalMeasurement,   // haElectricalMeasurement 0x0B04 → power/voltage/current
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::sunricher::kFzExternalSwitchType,
};
const TzConverter* const kTz_D5717[] = {
    &::zhc::sunricher::kTzExternalSwitchType,
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_D5717[] = { "5717" };

constexpr Expose kExposes_D5717[] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy",     ExposeType::Numeric, Access::State,    "kWh", nullptr, nullptr, 0},
    {"power",      ExposeType::Numeric, Access::State,    "W",   nullptr, nullptr, 0},
    {"voltage",    ExposeType::Numeric, Access::State,    "V",   nullptr, nullptr, 0},
    {"current",    ExposeType::Numeric, Access::State,    "A",   nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"external_switch_type", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kW6b_5717_0_v, sizeof(kW6b_5717_0_v) / sizeof(kW6b_5717_0_v[0]), ExposeCategory::Config},
};

static constexpr const auto& kBindings_D5717 = ::zhc::shared_tables::kTbl_BindingSpec_56bd023a5fe2;

static constexpr const auto& kMeterReports_Def_D5717 = ::zhc::shared_tables::kTbl_ReportingSpec_759ab596c7a2;
static constexpr const auto& kMeterSteps_Def_D5717 = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

extern const PreparedDefinition kDef_D5717{
    .zigbee_models=kModels_D5717, .zigbee_models_count=sizeof(kModels_D5717)/sizeof(kModels_D5717[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="5717", .vendor="Iluminize",
    .meta=nullptr, .exposes=kExposes_D5717, .exposes_count=sizeof(kExposes_D5717)/sizeof(kExposes_D5717[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D5717, .from_zigbee_count=sizeof(kFz_D5717)/sizeof(kFz_D5717[0]),
    .to_zigbee=kTz_D5717, .to_zigbee_count=sizeof(kTz_D5717)/sizeof(kTz_D5717[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D5717, .bindings_count=sizeof(kBindings_D5717)/sizeof(kBindings_D5717[0]),
    .bindings_optional_count=2,
    .reports=kMeterReports_Def_D5717,
    .reports_count=sizeof(kMeterReports_Def_D5717)/sizeof(kMeterReports_Def_D5717[0]),
    .config_steps=kMeterSteps_Def_D5717,
    .config_steps_count=sizeof(kMeterSteps_Def_D5717)/sizeof(kMeterSteps_Def_D5717[0]),
};

}  // namespace zhc::devices::iluminize
