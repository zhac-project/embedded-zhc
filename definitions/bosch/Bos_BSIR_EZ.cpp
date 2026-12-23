// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Bosch BSIR-EZ — Outdoor siren (RBSH-OS-ZB-EU).
// Was mis-classed as a Light (state/brightness/color_temp) and decoded
// nothing the device sends. genPowerCfg battery (with battery_low) +
// ssIasZone as z2m's `iasZoneStatus`: bit 0 → `external_trigger` (the
// TRIGGER_IN connector), bit 1 → `power_outage`, bit 2 → tamper.
// Gaps vs z2m (INFRA, deferred): the siren command/config surface
// (alarm_control / alarm_mode / siren_volume / siren_duration / light_*)
// rides Bosch's custom alarmControl command on ssIasZone (mfgcode 0x1209)
// + solar/power-source attrs — no generic converter exists. See
// docs/BOSCH_PARITY.md.
// z2m-source: bosch.ts #BSIR-EZ.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/bosch/_shared.hpp"

namespace zhc::devices::bosch {
namespace {
namespace g = ::zhc::generic;
constexpr g::IasZoneAlarmCfg kIas{"external_trigger", "power_outage",
                                  g::kIasAlarm1 | g::kIasAlarm2 | g::kIasTamper, false};
constexpr FzConverter kFzIas = g::ias_zone_alarm_fz(&kIas);
const FzConverter* const kFz_BSIR_EZ[] = { &g::kFzBattery, &kFzIas };
constexpr Expose kExposes_BSIR_EZ[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"external_trigger", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"power_outage", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
// batteryWithPercentageAndLowStatus({percentageReportingConfig: {min: "MIN", max: "MAX", change: 1}}): battery, and
// battery_low from batteryAlarmState (the zone status does not carry it).
constexpr ReportingSpec kReports_BSIR_EZ[] = {
    {1, 0x0001, 0x0021, 0x20, 0, 65000, 1, 0},
    {1, 0x0001, 0x003E, 0x1B, 0, 65000, 0, 0},
};
constexpr const char* kModels_BSIR_EZ[] = { "RBSH-OS-ZB-EU" };

}  // namespace

extern const PreparedDefinition kDef_BSIR_EZ{
    .zigbee_models=kModels_BSIR_EZ, .zigbee_models_count=sizeof(kModels_BSIR_EZ)/sizeof(kModels_BSIR_EZ[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="BSIR-EZ", .vendor="Bosch",
    .meta=nullptr, .exposes=kExposes_BSIR_EZ, .exposes_count=sizeof(kExposes_BSIR_EZ)/sizeof(kExposes_BSIR_EZ[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_BSIR_EZ, .from_zigbee_count=sizeof(kFz_BSIR_EZ)/sizeof(kFz_BSIR_EZ[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsBoschIasBattery,
    .bindings_count           = kBindingsBoschIasBatteryCount,
    .reports=kReports_BSIR_EZ, .reports_count=sizeof(kReports_BSIR_EZ)/sizeof(kReports_BSIR_EZ[0]),
};

}  // namespace zhc::devices::bosch
