// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya IH012-RT01 — PIR motion sensor.
// z2m-source: tuya.ts #IH012-RT01
//   fz fzLocal.ZM35HQ_attr (sensitivity / keep_time) + battery + m.iasZoneAlarm(occupancy, alarm_1 + battery_low);
//   tz tzLocal.ZM35HQ_attr. configure: bind genPowerCfg; battery % + voltage {1 h, MAX, 0}, each read back.
// kFzIasZoneAlarmOccupancy = m.iasZoneAlarm([alarm_1, battery_low]): occupancy + battery_low (no tamper) from the status change,
// a zoneStatus report and a read response. kFzIasOccupancyAlarm1Report = the zoneStatus branch of fzLocal.ZM35HQ_attr
// (ias_occupancy_alarm_1_report): occupancy, tamper (unexposed) and battery_low on a report / read response only.
// Not ported: m.quirkCheckinInterval (pollControl check-in; the hub has no check-in handling).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/battery.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/zm35hq.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasZoneConfig,
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasZoneAlarmOccupancy,
    &::zhc::generic::kFzIasOccupancyAlarm1Report,   // fzLocal.ZM35HQ_attr's zoneStatus branch: adds `tamper` on reports / reads
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_0563d594bd9d;
constexpr const char* kEnum0[] = { "low", "medium", "high" };
constexpr const char* kEnum1[] = { "30", "60", "120" };
constexpr const char* kModels[] = { "TS0202" };
constexpr const char* kManus[] = {
    "_TZ3000_mcxw5ehu", "_TZ3000_6ygjfyll", "_TZ3040_6ygjfyll", "_TZ3000_msl6wxk9",
};
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Voltage of the battery in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "PIR sensor sensitivity", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"keep_time", ExposeType::Enum, Access::StateSet, nullptr, "PIR keep time in seconds", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0, ExposeCategory::State},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates whether the battery of the device is almost empty", nullptr, 0, ExposeCategory::Diagnostic},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_8df786d27378;
constexpr WhiteLabel kWhiteLabels[] = {
    {"Tuya", "ZMS-102"},
};
}  // namespace

extern const PreparedDefinition kDef_IH012_RT01{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="IH012-RT01", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::generic::kConfigReadBatteryPctVolt, .config_steps_count=::zhc::generic::kConfigReadBatteryPctVoltCount,
};
}  // namespace zhc::devices::tuya
