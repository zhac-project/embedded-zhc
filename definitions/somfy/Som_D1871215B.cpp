// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Somfy 1871215B — graduated 2026-06-10.
// Connected plug E type with power monitoring.
//
// PARITY FIX: z2m uses `m.electricityMeter()` with no args, which
// defaults to cluster:"both" + electricalMeasurementType:"ac" —
// i.e. seMetering (0x0702: energy) AND haElectricalMeasurement
// (0x0B04: power/voltage/current), fz=[fz.electrical_measurement,
// fz.metering]. The auto-port wired only kFzMetering (0x0702) and
// exposed just state/energy/power, dropping the 0x0B04 electrical
// half (voltage + current). Added kFzElectricalMeasurement, the
// voltage/current exposes, and the 0x0B04 binding. (No battery on
// this mains plug, so "voltage" is line voltage in V.)
// z2m-source: somfy.ts #1871215B.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::somfy {
namespace {
const FzConverter* const kFz_D1871215B[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_D1871215B[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_D1871215B[] = { "1871215B" };

constexpr ReportingSpec kMeterReports_Def_D1871215B[] = {
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ConfigStep kMeterSteps_Def_D1871215B[] = {
    ZHC_METER_READS_DEFAULT,
};
}  // namespace


// --- hand-edited exposes/bindings (electricityMeter cluster:"both") ---
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    ZHC_METER_BIND,
};
// --- end hand-edited block ---

extern const PreparedDefinition kDef_D1871215B{
    .zigbee_models=kModels_D1871215B, .zigbee_models_count=sizeof(kModels_D1871215B)/sizeof(kModels_D1871215B[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="1871215B", .vendor="Somfy",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D1871215B, .from_zigbee_count=sizeof(kFz_D1871215B)/sizeof(kFz_D1871215B[0]),
    .to_zigbee=kTz_D1871215B, .to_zigbee_count=sizeof(kTz_D1871215B)/sizeof(kTz_D1871215B[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_D1871215B,
.reports_count=sizeof(kMeterReports_Def_D1871215B)/sizeof(kMeterReports_Def_D1871215B[0]),
.config_steps=kMeterSteps_Def_D1871215B,
.config_steps_count=sizeof(kMeterSteps_Def_D1871215B)/sizeof(kMeterSteps_Def_D1871215B[0]),
};

}  // namespace zhc::devices::somfy
