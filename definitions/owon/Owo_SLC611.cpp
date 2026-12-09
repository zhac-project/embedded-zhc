// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: OWON SLC611 smart switch with power metering.
// New upstream in z2m v26.100.0.
//
// z2m: `m.onOff() + m.electricityMeter({...}) + m.forcePowerSource(...)`.
//
// The metering configuration is unusual and worth spelling out: z2m routes
// POWER through the metering cluster (0x0702) with divisor 1 / multiplier 1,
// while voltage (divisor 10) and current (divisor 1000) come off electrical
// measurement (0x0B04). Both clusters are bound and both generic converters
// wired; the generic decoders read each cluster's own divisor/multiplier
// attributes off the device, so the values land correctly without a
// per-device scale table.
//
// `forcePowerSource: "Mains (single phase)"` — the device misreports its
// power source in genBasic, which would otherwise make the UI show it as
// battery powered. Carried as the power_source_override field rather than an
// expose.
//
// z2m-source: owon.ts #SLC611.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::owon {
namespace {

// z2m saves power {divisor 1, multiplier 1} on seMetering, then the energy property reads the device's pair, which
// replaces it in herdsman's cache (controller.ts:1111): seMetering scales by the device's pair (W6-T3b fix 1).
constexpr ::zhc::generic::MeterPin kMeterPinRows_SLC611[] = { {0x0603, 1, 1000, 0}, {0x0601, 1, 10, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_SLC611{kMeterPinRows_SLC611, sizeof(kMeterPinRows_SLC611) / sizeof(kMeterPinRows_SLC611[0])};
constexpr FzConverter kFzMeteringPinned_SLC611 = ::zhc::generic::metering_fz(&kMeterPins_SLC611);
constexpr FzConverter kFzElectricalPinned_SLC611 = ::zhc::generic::electrical_measurement_fz(&kMeterPins_SLC611);
const FzConverter* const kFz_SLC611[] = {
    &::zhc::generic::kFzOnOff,
    &kFzMeteringPinned_SLC611,
    &kFzElectricalPinned_SLC611,
    &::zhc::generic::kFzPowerOnBehavior1,
};
static constexpr const auto& kTz_SLC611 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;

constexpr const char* kModels_SLC611[] = { "SLC611" };

constexpr Expose kExposes_SLC611[] = {
    {"state",        ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power",        ExposeType::Numeric, Access::State,    "W",   nullptr, nullptr, 0},
    {"energy",       ExposeType::Numeric, Access::State,    "kWh", nullptr, nullptr, 0},
    {"voltage",      ExposeType::Numeric, Access::State,    "V",   nullptr, nullptr, 0},
    {"current",      ExposeType::Numeric, Access::State,    "A",   nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State,    "%",   nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};

static constexpr const auto& kBindings_SLC611 = ::zhc::shared_tables::kTbl_BindingSpec_746d9436dcef;

constexpr ReportingSpec kMeterReports_Def_SLC611[] = {
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT(0x0B04, 0x0510, 0x28, 10, 65000, 10),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT(0x0702, 0x0400, 0x2A, 10, 65000, 0),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
static constexpr const auto& kMeterSteps_Def_SLC611 = ::zhc::shared_tables::kTbl_ConfigStep_e40be0b87493;
}  // namespace

extern const PreparedDefinition kDef_SLC611{
    .zigbee_models=kModels_SLC611, .zigbee_models_count=sizeof(kModels_SLC611)/sizeof(kModels_SLC611[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SLC611", .vendor="OWON",
    .meta=nullptr,
    .exposes=kExposes_SLC611, .exposes_count=sizeof(kExposes_SLC611)/sizeof(kExposes_SLC611[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SLC611, .from_zigbee_count=sizeof(kFz_SLC611)/sizeof(kFz_SLC611[0]),
    .to_zigbee=kTz_SLC611, .to_zigbee_count=sizeof(kTz_SLC611)/sizeof(kTz_SLC611[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SLC611, .bindings_count=sizeof(kBindings_SLC611)/sizeof(kBindings_SLC611[0]),
    .bindings_optional_count=2,
    .reports=kMeterReports_Def_SLC611,
    .reports_count=sizeof(kMeterReports_Def_SLC611)/sizeof(kMeterReports_Def_SLC611[0]),
    .config_steps=kMeterSteps_Def_SLC611,
    .config_steps_count=sizeof(kMeterSteps_Def_SLC611)/sizeof(kMeterSteps_Def_SLC611[0]),
    .power_source_override = 0x01,   // ZCL Basic 0x0007 = Mains (single phase)
};

}  // namespace zhc::devices::owon
