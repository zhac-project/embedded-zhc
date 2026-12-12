// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0901 "Battery powered light" (zigbeeModel TS0901), hand-ported. It was a generated stub with one `action` row (a genOnOff
// command from the device), no writers.
// z2m-source: tuya.ts #TS0901 (tuya.ts:26090) = m.battery() + m.light():
//   state, brightness 0..254, effect (the six identify effects), power_on_behavior {off, on, toggle, previous} (genOnOff startUpOnOff 0x4003),
//   brightness_move / brightness_step; no `action`, no binds or reporting for the light part.
//   m.battery() (modernExtend.ts:393-520): the expose `battery` only (no voltage), fz genPowerCfg, bind genPowerCfg, report
//   batteryPercentageRemaining {1 h, MAX, 10}, read of it. The definition declares it, so the hub supplement (zhc_adapter_fallback.cpp
//   base_handles_cluster: a bind, a decoder or an expose named battery / voltage) leaves genPowerCfg alone and adds no `voltage`.
//   The power source "Battery" when unknown: `power_source_when_unknown` 0x03 (Task 34; the battery extend comes first, so m.light()'s
//   "Mains (single phase)" never finds it unknown).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::generic::kFzPowerOnBehavior1, &::zhc::generic::kFzBattery,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzBrightnessMove, &::zhc::generic::kTzBrightnessStep,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightEffect,
    ::zhc::generic::kExposePowerOnBehavior,
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
constexpr const char* kModels[] = { "TS0901" };
// m.battery(): bind genPowerCfg, batteryPercentageRemaining {3600, 65000, 10} (the tables of the other m.battery() definitions), then the read
// setupAttributes does after the report.
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
constexpr std::uint8_t kReadBattery[] = {0x21, 0x00};
constexpr ConfigStep kReads[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kReadBattery, sizeof(kReadBattery), 0},
};
}  // namespace

extern const PreparedDefinition kDefGen_TS0901{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0901",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kReads,.config_steps_count=sizeof(kReads)/sizeof(kReads[0]),
    .power_source_when_unknown=0x03,
};
}
