// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: SlackyDiy TS011F_plug-SlD — auto-generated.
// Plug with power monitoring
// z2m-source: slacky_diy.ts #TS011F_plug-SlD.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::slacky_diy {
namespace {
constexpr ::zhc::generic::MeterPin kMeterPinRows_TS011F_plug_SlD[] = { {0x0605, 1, 1, 0}, {0x0603, 1, 100, 0}, {0x0401, 1, 100, 0}, {0x0601, 1, 100, 0}, {0x0302, 1, 100, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_TS011F_plug_SlD{kMeterPinRows_TS011F_plug_SlD, sizeof(kMeterPinRows_TS011F_plug_SlD) / sizeof(kMeterPinRows_TS011F_plug_SlD[0])};
constexpr FzConverter kFzMeteringPinned_TS011F_plug_SlD = ::zhc::generic::metering_fz(&kMeterPins_TS011F_plug_SlD);
constexpr FzConverter kFzElectricalPinned_TS011F_plug_SlD = ::zhc::generic::electrical_measurement_fz(&kMeterPins_TS011F_plug_SlD);
const FzConverter* const kFz_TS011F_plug_SlD[] = {
    &::zhc::generic::kFzOnOff,
    &kFzMeteringPinned_TS011F_plug_SlD,
    &kFzElectricalPinned_TS011F_plug_SlD,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_TS011F_plug_SlD[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_TS011F_plug_SlD[] = { "TS011F-SlD" };

constexpr ReportingSpec kMeterReports_Def_TS011F_plug_SlD[] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 5),
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 65000, 5),
    ZHC_METER_REPORT(0x0B04, 0x0300, 0x21, 10, 65000, 100),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 65000, 500),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 10),
};
}  // namespace


// z2m wires m.onOff({powerOnBehavior}) + m.electricityMeter() (seMetering 0x0702 +
// haElectricalMeasurement 0x0B04). The custom 0xFXXX seMetering attrs (key_lock/led_ctrl/
// switch_current_max/switch_power_max/switch_time_reload/switch_protect_ctrl/switch_auto_restart)
// require manuf-specific decoders we do not have. Standard energy/power/voltage/current cover the
// wire-monitoring surface.
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    ZHC_METER_BIND,
};
// --- end auto-generated block ---

extern const PreparedDefinition kDef_TS011F_plug_SlD{
    .zigbee_models=kModels_TS011F_plug_SlD, .zigbee_models_count=sizeof(kModels_TS011F_plug_SlD)/sizeof(kModels_TS011F_plug_SlD[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TS011F_plug-SlD", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TS011F_plug_SlD, .from_zigbee_count=sizeof(kFz_TS011F_plug_SlD)/sizeof(kFz_TS011F_plug_SlD[0]),
    .to_zigbee=kTz_TS011F_plug_SlD, .to_zigbee_count=sizeof(kTz_TS011F_plug_SlD)/sizeof(kTz_TS011F_plug_SlD[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_TS011F_plug_SlD,
.reports_count=sizeof(kMeterReports_Def_TS011F_plug_SlD)/sizeof(kMeterReports_Def_TS011F_plug_SlD[0]),
};

}  // namespace zhc::devices::slacky_diy
