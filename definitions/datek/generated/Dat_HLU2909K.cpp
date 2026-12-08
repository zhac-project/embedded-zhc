// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Datek HLU2909K — hand-upgraded for full z2m parity.
// APEX smart plug 16A — on/off + electrical_measurement + temperature
//                       + power_on_behavior write.
// z2m-source: datek.ts #HLU2909K.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::datek {
namespace {
const FzConverter* const kFz_HLU2909K[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_HLU2909K[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_HLU2909K[] = { "PoP" };

constexpr ReportingSpec kMeterReports_Def_HLU2909K[] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 5, 3600, 1),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000),
};
constexpr ConfigStep kMeterSteps_Def_HLU2909K[] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
};
}  // namespace


// --- hand-curated exposes/bindings (z2m parity) ---
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},  // genOnOff
    {1, 0x0402},  // msTemperatureMeasurement
    {0, 0x0B04},
};
// --- end hand-curated block ---

extern const PreparedDefinition kDef_HLU2909K{
    .zigbee_models=kModels_HLU2909K, .zigbee_models_count=sizeof(kModels_HLU2909K)/sizeof(kModels_HLU2909K[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HLU2909K", .vendor="Datek",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HLU2909K, .from_zigbee_count=sizeof(kFz_HLU2909K)/sizeof(kFz_HLU2909K[0]),
    .to_zigbee=kTz_HLU2909K, .to_zigbee_count=sizeof(kTz_HLU2909K)/sizeof(kTz_HLU2909K[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=1,
.reports=kMeterReports_Def_HLU2909K,
.reports_count=sizeof(kMeterReports_Def_HLU2909K)/sizeof(kMeterReports_Def_HLU2909K[0]),
.config_steps=kMeterSteps_Def_HLU2909K,
.config_steps_count=sizeof(kMeterSteps_Def_HLU2909K)/sizeof(kMeterSteps_Def_HLU2909K[0]),
};

}  // namespace zhc::devices::datek
