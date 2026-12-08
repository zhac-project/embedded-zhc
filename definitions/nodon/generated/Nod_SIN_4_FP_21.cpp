// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nodon SIN-4-FP-21 — hand-rewrite (added power_on_behavior).
// Pilot wire heating module (z2m declares `endpoint:(d)=>({default:1})`,
// which is just an alias map for ep1 — nothing extra to wire here).
//
// z2m-source: nodon.ts #SIN-4-FP-21.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::nodon {
namespace {
const FzConverter* const kFz_SIN_4_FP_21[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzMetering,
};
const TzConverter* const kTz_SIN_4_FP_21[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const char* kModels_SIN_4_FP_21[] = { "SIN-4-FP-21" };

constexpr ReportingSpec kMeterReports_Def_SIN_4_FP_21[] = {
    ZHC_METER_REPORT_SCALED(0x0702, 0x0400, 0x2A, 10, 65000, 5),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ConfigStep kMeterSteps_Def_SIN_4_FP_21[] = {
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
}  // namespace


// Hand-aligned to z2m exposes (pilot_wire_mode TODO).
constexpr Expose kAutoExposes[] = {
    {"state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"energy",            ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power",             ExposeType::Numeric, Access::State, "W",   nullptr, nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {0, 0x0702},
};
// --- end auto-generated block ---

extern const PreparedDefinition kDef_SIN_4_FP_21{
    .zigbee_models=kModels_SIN_4_FP_21, .zigbee_models_count=sizeof(kModels_SIN_4_FP_21)/sizeof(kModels_SIN_4_FP_21[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SIN-4-FP-21", .vendor="Nodon",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SIN_4_FP_21, .from_zigbee_count=sizeof(kFz_SIN_4_FP_21)/sizeof(kFz_SIN_4_FP_21[0]),
    .to_zigbee=kTz_SIN_4_FP_21, .to_zigbee_count=sizeof(kTz_SIN_4_FP_21)/sizeof(kTz_SIN_4_FP_21[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=1,
.reports=kMeterReports_Def_SIN_4_FP_21,
.reports_count=sizeof(kMeterReports_Def_SIN_4_FP_21)/sizeof(kMeterReports_Def_SIN_4_FP_21[0]),
.config_steps=kMeterSteps_Def_SIN_4_FP_21,
.config_steps_count=sizeof(kMeterSteps_Def_SIN_4_FP_21)/sizeof(kMeterSteps_Def_SIN_4_FP_21[0]),
};

}  // namespace zhc::devices::nodon
