// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara GDSD12LM track light V1 (z2m v26.115.1 window), white label
// GDGSD13LM (12-head grille light). z2m m.light({colorTemp: [166, 370]}) +
// m.electricityMeter() + m.identify(); m.light configures no reporting.
// m.light also gives color_temp_startup (lightingColorCtrl 0x4010), the identify
// effects (genIdentify triggerEffect) and power_on_behavior (genOnOff 0x4003).
// Deferred: identify (no genIdentify writer).
// z2m-source: lumi.ts #GDSD12LM.
#include <iterator>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kEffects[] = { "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect" };
constexpr const char* kPobOpts[] = { "off", "on", "toggle", "previous" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 166, 370, 1},
    {"color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired",
     "Color temperature after cold power on of this light", nullptr, 0, ExposeCategory::State, 166, 370, 1},
    {"effect", ExposeType::Enum, Access::Set, nullptr,
     "Triggers an effect on the light (e.g. make light blink for a few seconds)", kEffects, std::size(kEffects)},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss", kPobOpts, std::size(kPobOpts),
     ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr const char* kM[] = { "lumi.light.acn037" };
constexpr WhiteLabel kWL[] = { {"Aqara", "GDGSD13LM"} };
constexpr BindingSpec kBind[] = {
    ZHC_METER_BIND,
};
constexpr ReportingSpec kMeterReports_DefGDSD12LM[] = {
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ConfigStep kMeterSteps_DefGDSD12LM[] = {
    ZHC_METER_READS_DEFAULT,
};
}  // namespace

extern const PreparedDefinition kDefGDSD12LM{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GDSD12LM", .vendor="Aqara",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL, .white_labels_count=sizeof(kWL)/sizeof(kWL[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=2,
    .reports=kMeterReports_DefGDSD12LM,
    .reports_count=sizeof(kMeterReports_DefGDSD12LM)/sizeof(kMeterReports_DefGDSD12LM[0]),
    .config_steps=kMeterSteps_DefGDSD12LM,
    .config_steps_count=sizeof(kMeterSteps_DefGDSD12LM)/sizeof(kMeterSteps_DefGDSD12LM[0]),
};

}  // namespace zhc::devices::lumi
