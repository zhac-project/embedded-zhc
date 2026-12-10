// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: SONOFF SNZB-04PR2 contact sensor (z2m sonoff.ts #SNZB-04PR2), hand-kept; SONOFF/MiBoxer parity round
// (2026-12-10). m.iasZoneAlarm({zoneType: "contact", zoneAttributes: ["alarm_1", "battery_low"]}): `contact` (= !bit 0)
// and `battery_low` from the status change notification and a zoneStatus report / read response, no `alarm`; `tamper`
// from the eWeLink attribute 0xFC11 0x2000 (m.binary, not the zone's bit); m.battery({voltage: true}) with the
// percentage reported {3600, 7200, 2} and the voltage only read (voltageReportingConfig false).
// z2m-source: sonoff.ts #SNZB-04PR2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
const FzConverter* const kFz_SNZB_04PR2[] = {
    &::zhc::generic::kFzIasZoneAlarmContact, &s::kFzEwTamper, &::zhc::generic::kFzBattery };

constexpr const char* kModels_SNZB_04PR2[] = { "SNZB-04PR2" };

constexpr Expose kAutoExposes[] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is opened or closed", nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr,
     "Indicates whether the battery of the device is almost empty", nullptr, 0, ExposeCategory::Diagnostic},
    {"tamper", ExposeType::Binary, Access::State, nullptr, "Tamper-proof status", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};

constexpr ReportingSpec kReports[] = { {1, 0x0001, 0x0021, 0x20, 3600, 7200, 2, 0} };
constexpr ConfigStep kReads[] = { s::kEwReadTamperStep, s::kEwReadPctStep, s::kEwReadVoltStep };
}  // namespace

// z2m: m.iasZoneAlarm without zoneStatusReporting configures nothing, ewelinkBattery() binds genPowerCfg only: no ssIasZone bind (task 7;
// the hub enrols a zone through its ZoneEnrollRequest answer, not through a bind).
constexpr BindingSpec kAutoBindings[] = { {1, 0x0001} };

extern const PreparedDefinition kDef_SNZB_04PR2{
    .zigbee_models=kModels_SNZB_04PR2, .zigbee_models_count=sizeof(kModels_SNZB_04PR2)/sizeof(kModels_SNZB_04PR2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-04PR2", .vendor="SONOFF",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_04PR2, .from_zigbee_count=sizeof(kFz_SNZB_04PR2)/sizeof(kFz_SNZB_04PR2[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kReads, .config_steps_count=sizeof(kReads)/sizeof(kReads[0]),
};

}  // namespace zhc::devices::sonoff
