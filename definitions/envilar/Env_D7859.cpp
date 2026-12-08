// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Envilar 7859 — hand-rewritten for parity.
// ZigBee DIN Rail Smart Dimmer
// z2m-source: envilar.ts #7859.
//
// z2m bundle: m.light({configureReporting:true}), m.electricityMeter().
//   electricityMeter defaults to cluster:"both" + ac, decoding BOTH
//   seMetering 0x0702 (energy) AND haElectricalMeasurement 0x0B04
//   (power/voltage/current). The previous auto-port wired only
//   kFzMetering (0x0702) and exposed energy+power, dropping the 0x0B04
//   half (voltage + current). Restored kFzElectricalMeasurement, the
//   voltage/current exposes, and the 0x0B04 binding to match z2m.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::envilar {
namespace {
const FzConverter* const kFz_D7859[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_D7859[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_D7859[] = { "7859" };

constexpr ReportingSpec kMeterReports_Def_D7859[] = {
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ConfigStep kMeterSteps_Def_D7859[] = {
    ZHC_METER_READS_DEFAULT,
};
}  // namespace


constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
    ZHC_METER_BIND,
};

extern const PreparedDefinition kDef_D7859{
    .zigbee_models=kModels_D7859, .zigbee_models_count=sizeof(kModels_D7859)/sizeof(kModels_D7859[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="7859", .vendor="Envilar",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D7859, .from_zigbee_count=sizeof(kFz_D7859)/sizeof(kFz_D7859[0]),
    .to_zigbee=kTz_D7859, .to_zigbee_count=sizeof(kTz_D7859)/sizeof(kTz_D7859[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_D7859,
.reports_count=sizeof(kMeterReports_Def_D7859)/sizeof(kMeterReports_Def_D7859[0]),
.config_steps=kMeterSteps_Def_D7859,
.config_steps_count=sizeof(kMeterSteps_Def_D7859)/sizeof(kMeterSteps_Def_D7859[0]),
};

}  // namespace zhc::devices::envilar
