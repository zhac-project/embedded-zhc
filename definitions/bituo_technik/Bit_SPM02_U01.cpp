// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: uses shared bituo_technik converters (full metering/electrical channel decode).
// Tier 1: BituoTechnik SPM02-U01 — auto-generated.
// Smart energy monitor for 3P+N system
// z2m-source: bituo_technik.ts #SPM02-U01.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/bituo_technik/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::bituo_technik {
namespace {
const FzConverter* const kFz_SPM02_U01[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::bituo_technik::kFzBituoMeteringExtras,
    &::zhc::bituo_technik::kFzBituoElectricalMeasurementExtras,
};
static constexpr const auto& kTz_SPM02_U01 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_SPM02_U01[] = { "SPM02X001", "SPM02X", "SPM02-3Z3" };

static constexpr const auto& kMeterSteps_Def_SPM02_U01 = ::zhc::shared_tables::kTbl_ConfigStep_fb476ac695be;
}  // namespace


// Hand-extended 2026-04-28: 3P+N exposes per z2m TS extend
// (m.electricityMeter threePhase + producedEnergy + acFrequency + powerFactor)
// Full channel set now decoded by kFzBituoMeteringExtras +
// kFzBituoElectricalMeasurementExtras (wired below): produced_energy,
// ac_frequency, power_factor, power_reactive/power_apparent, total_power*,
// per-phase b/c voltage/current/power.
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_fcb71e7e67f9;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e26977f24cbc;
// --- end auto-generated block ---


constexpr WhiteLabel kWhiteLabels_SPM02_U01[] = {
    {"Zemismart","SPM02-3Z3"},
};
extern const PreparedDefinition kDef_SPM02_U01{
    .zigbee_models=kModels_SPM02_U01, .zigbee_models_count=sizeof(kModels_SPM02_U01)/sizeof(kModels_SPM02_U01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SPM02-U01", .vendor="BituoTechnik",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_SPM02_U01, .white_labels_count=sizeof(kWhiteLabels_SPM02_U01)/sizeof(kWhiteLabels_SPM02_U01[0]),
    .from_zigbee=kFz_SPM02_U01, .from_zigbee_count=sizeof(kFz_SPM02_U01)/sizeof(kFz_SPM02_U01[0]),
    .to_zigbee=kTz_SPM02_U01, .to_zigbee_count=sizeof(kTz_SPM02_U01)/sizeof(kTz_SPM02_U01[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.config_steps=kMeterSteps_Def_SPM02_U01,
.config_steps_count=sizeof(kMeterSteps_Def_SPM02_U01)/sizeof(kMeterSteps_Def_SPM02_U01[0]),
};

}  // namespace zhc::devices::bituo_technik
