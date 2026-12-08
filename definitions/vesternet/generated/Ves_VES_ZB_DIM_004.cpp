// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Vesternet VES-ZB-DIM-004 — hand-curated.
// Zigbee dimmer (m.light + m.electricityMeter — voltage/current covered
// by haElectricalMeasurement on top of seMetering).
// z2m-source: vesternet.ts #VES-ZB-DIM-004.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::vesternet {
namespace {
const FzConverter* const kFz_VES_ZB_DIM_004[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzLevelConfig,
};
const TzConverter* const kTz_VES_ZB_DIM_004[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};
constexpr const char* kModels_VES_ZB_DIM_004[] = { "HK-SL-DIM-A" };

constexpr ReportingSpec kMeterReports_Def_VES_ZB_DIM_004[] = {
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ConfigStep kMeterSteps_Def_VES_ZB_DIM_004[] = {
    ZHC_METER_READS_DEFAULT,
};
}  // namespace


// --- hand-curated exposes / bindings ---
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeOnOffTransitionTime,
    ::zhc::generic::kExposeExecuteIfOff,
    ::zhc::generic::kExposeOnLevel,
    ::zhc::generic::kExposeCurrentLevelStartup,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
    ZHC_METER_BIND,
};
// --- end ---


constexpr WhiteLabel kWhiteLabels_VES_ZB_DIM_004[] = {
    {"Sunricher","SR-ZG9040A"},
};
extern const PreparedDefinition kDef_VES_ZB_DIM_004{
    .zigbee_models=kModels_VES_ZB_DIM_004, .zigbee_models_count=sizeof(kModels_VES_ZB_DIM_004)/sizeof(kModels_VES_ZB_DIM_004[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="VES-ZB-DIM-004", .vendor="Vesternet",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_VES_ZB_DIM_004, .white_labels_count=sizeof(kWhiteLabels_VES_ZB_DIM_004)/sizeof(kWhiteLabels_VES_ZB_DIM_004[0]),
    .from_zigbee=kFz_VES_ZB_DIM_004, .from_zigbee_count=sizeof(kFz_VES_ZB_DIM_004)/sizeof(kFz_VES_ZB_DIM_004[0]),
    .to_zigbee=kTz_VES_ZB_DIM_004, .to_zigbee_count=sizeof(kTz_VES_ZB_DIM_004)/sizeof(kTz_VES_ZB_DIM_004[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_VES_ZB_DIM_004,
.reports_count=sizeof(kMeterReports_Def_VES_ZB_DIM_004)/sizeof(kMeterReports_Def_VES_ZB_DIM_004[0]),
.config_steps=kMeterSteps_Def_VES_ZB_DIM_004,
.config_steps_count=sizeof(kMeterSteps_Def_VES_ZB_DIM_004)/sizeof(kMeterSteps_Def_VES_ZB_DIM_004[0]),
};

}  // namespace zhc::devices::vesternet
