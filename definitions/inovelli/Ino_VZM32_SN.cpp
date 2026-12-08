// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Inovelli VZM32-SN — uses shared inovelli converters.
// mmWave Zigbee Dimmer
// z2m-source: inovelli.ts #VZM32-SN.
// Graduated from generated/ to wire the scene/button-tap `action`
// decoder (z2m `supportsButtonTaps: true`): manuSpec raw frame on
// endpoint 2 → action `<button>_<click>`.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/inovelli/_shared.hpp"

namespace zhc::devices::inovelli {
namespace {
constexpr ::zhc::generic::MeterPin kMeterPinRows_VZM32_SN[] = { {0x0302, 1, 1000, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_VZM32_SN{kMeterPinRows_VZM32_SN, sizeof(kMeterPinRows_VZM32_SN) / sizeof(kMeterPinRows_VZM32_SN[0])};
constexpr FzConverter kFzMeteringPinned_VZM32_SN = ::zhc::generic::metering_fz(&kMeterPins_VZM32_SN);
constexpr FzConverter kFzElectricalPinned_VZM32_SN = ::zhc::generic::electrical_measurement_fz(&kMeterPins_VZM32_SN);   // cluster "both" (W6-T3b)
const FzConverter* const kFz_VZM32_SN[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &kFzElectricalPinned_VZM32_SN,
    &kFzMeteringPinned_VZM32_SN,
    &::zhc::generic::kFzIlluminance,
    &::zhc::generic::kFzIgnoreOccupancyReport,
    &kFzInovelliSceneAction,  // z2m supportsButtonTaps → action <button>_<click>
};
const TzConverter* const kTz_VZM32_SN[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    // Inovelli manuSpec writeable parameters (cluster 0xFC31, mfg 0x122f).
    &kTzInoDimmingSpeedUpRemote,
    &kTzInoDimmingSpeedUpLocal,
    &kTzInoRampRateOffToOnRemote,
    &kTzInoRampRateOffToOnLocal,
    &kTzInoDimmingSpeedDownRemote,
    &kTzInoDimmingSpeedDownLocal,
    &kTzInoRampRateOnToOffRemote,
    &kTzInoRampRateOnToOffLocal,
    &kTzInoInvertSwitch,
    &kTzInoAutoTimerOff,
    &kTzInoDefaultLevelLocal,
    &kTzInoDefaultLevelRemote,
    &kTzInoStateAfterPowerRestored,
    &kTzInoMinimumLevel,
    &kTzInoMaximumLevel,
    &kTzInoOutputMode,
    &kTzInoSmartBulbMode,
};
constexpr const char* kModels_VZM32_SN[] = { "VZM32-SN" };

constexpr ReportingSpec kMeterReports_Def_VZM32_SN[] = {
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ConfigStep kMeterSteps_Def_VZM32_SN[] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
};
}  // namespace


constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    // z2m e.action(BUTTON_TAP_SEQUENCES) — scene/button taps.
    {"action", ExposeType::Enum, Access::State, nullptr, "<button>_<click>", nullptr, 0},
    // Inovelli COMMON_DIMMER + COMMON_DIMMER_ON_OFF parameter exposes.
    {"dimmingSpeedUpRemote",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmingSpeedUpLocal",     ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"rampRateOffToOnRemote",   ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"rampRateOffToOnLocal",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmingSpeedDownRemote",  ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmingSpeedDownLocal",   ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"rampRateOnToOffRemote",   ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"rampRateOnToOffLocal",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"invertSwitch",            ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"autoTimerOff",            ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0},
    {"defaultLevelLocal",       ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"defaultLevelRemote",      ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"stateAfterPowerRestored", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"minimumLevel",            ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"maximumLevel",            ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"outputMode",              ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"smartBulbMode",           ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0400},  // illuminance
    {1, 0xFC31},  // manuSpecificInovelli — for parameter writes/reports.
    {1, 0xFC32},  // manuSpecificInovelliMMWave — TODO mmWave runtime.
    ZHC_METER_BIND,
};

extern const PreparedDefinition kDef_VZM32_SN{
    .zigbee_models=kModels_VZM32_SN, .zigbee_models_count=sizeof(kModels_VZM32_SN)/sizeof(kModels_VZM32_SN[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="VZM32-SN", .vendor="Inovelli",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_VZM32_SN, .from_zigbee_count=sizeof(kFz_VZM32_SN)/sizeof(kFz_VZM32_SN[0]),
    .to_zigbee=kTz_VZM32_SN, .to_zigbee_count=sizeof(kTz_VZM32_SN)/sizeof(kTz_VZM32_SN[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_VZM32_SN,
.reports_count=sizeof(kMeterReports_Def_VZM32_SN)/sizeof(kMeterReports_Def_VZM32_SN[0]),
.config_steps=kMeterSteps_Def_VZM32_SN,
.config_steps_count=sizeof(kMeterSteps_Def_VZM32_SN)/sizeof(kMeterSteps_Def_VZM32_SN[0]),
};

}  // namespace zhc::devices::inovelli
