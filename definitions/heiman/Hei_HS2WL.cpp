// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS2WL — hand-maintained parity override.
//
// Graduated from generated/Hei_HS2WL.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "water_leak". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_water_leak_alarm_1 (zoneStatus bit 0), so the typed kFzIasWaterLeakAlarm converter — which emits
// "water_leak" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Water leakage sensor
// z2m-source: heiman.ts #HS2WL.
// W6-T6b: z2m m.iasZoneAlarm(water_leak, alarm_1 only) + m.temperature() + m.battery({lowStatus}); configure as z2m.
// z2m-source: heiman.ts #HS2WL
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::heiman {
namespace {
const FzConverter* const kFz_HS2WL[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasWaterLeakAlarmOnly,
    &::zhc::generic::kFzTemperature,
};

constexpr const char* kModels_HS2WL[] = { "WaterSensor2-EF-3.0" };

}  // namespace


constexpr Expose kExposes_HS2WL[] = {
    {"water_leak", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected a water leak", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates if the battery of this device is almost empty", nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0001},
    {1, 0x0500},   // ssIasZone: kept until the hub's IAS enrolment is HW-verified (W6-T3 I-1 ruling; z2m binds genPowerCfg only)
    {1, 0x0402},
};
// z2m's order: the definition's battery reporting, m.temperature's, m.battery's (change 10).
constexpr ReportingSpec kRep[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0},
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0} };
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
constexpr std::uint8_t kReadTemp[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0402, 0x00, 0, kReadTemp, sizeof(kReadTemp), 0, 0x0000} };

extern const PreparedDefinition kDef_HS2WL{
    .zigbee_models=kModels_HS2WL, .zigbee_models_count=sizeof(kModels_HS2WL)/sizeof(kModels_HS2WL[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS2WL", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS2WL, .exposes_count=sizeof(kExposes_HS2WL)/sizeof(kExposes_HS2WL[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS2WL, .from_zigbee_count=sizeof(kFz_HS2WL)/sizeof(kFz_HS2WL[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::heiman
