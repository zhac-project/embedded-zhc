// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya C3007 pressure pad sensor, TS0203 `_TZ3000_pjb1ua0m` (W6-T7c2; was a neutered stub, the device fell
// to the bare TS0203).
// z2m: m.iasZoneAlarm({zoneType: "pressure", zoneAttributes: ["alarm_1", "battery_low"]}) + m.battery({voltage: true}).
// Configure as z2m's dump: bind genPowerCfg, report and read batteryPercentageRemaining {1 h, MAX, 10} (m.battery
// keeps voltage reporting off; W6-T7c2 fix round 1 m-1).
// z2m-source: tuya.ts #C3007
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// m.iasZoneAlarm: `pressure` (bit 0, not inverted) + battery_low (bit 3), no tamper, from the status change, a zoneStatus report and a
// read response.
constexpr ::zhc::generic::IasZoneAlarmCfg kIasCfg{ "pressure", nullptr, ::zhc::generic::kIasAlarm1 | ::zhc::generic::kIasBatteryLow, false };
constexpr FzConverter kFzIas = ::zhc::generic::ias_zone_alarm_fz(&kIasCfg);
const FzConverter* const kFz[] = {
    &kFzIas,
    &::zhc::generic::kFzBattery,
};
constexpr Expose kExposes[] = {
    {"pressure", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected pressure", nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates if the battery of this device is almost empty",
     nullptr, 0, ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};
constexpr const char* kModels[] = { "TS0203" };
constexpr const char* kManus[] = { "_TZ3000_pjb1ua0m" };
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0 },
};
}  // namespace

extern const PreparedDefinition kDefGen__TZ3000_pjb1ua0m{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="C3007", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_when_unknown=0x03,
};
}  // namespace zhc::devices::tuya
