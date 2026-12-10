// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: sonoff SNZB-05P water sensor — z2m parity v26.92.0.
// GRADUATED from definitions/sonoff/generated/Son_SNZB_05P.cpp: z2m v26.92.0
// added m.forcePowerSource({powerSource: "Battery"}) because this sensor
// misreports Basic 0x0007. Otherwise a verbatim copy.
// Zigbee water sensor. m.iasZoneAlarm({zoneType:"water_leak", zoneAttributes:
// ["alarm_1","battery_low"]}) -> `water_leak`, not the generic `alarm` (v26.125.0
// window), from the status change notification AND a zoneStatus report / read response, with
// `battery_low` and no zone `tamper` (SONOFF/MiBoxer parity round, 2026-12-10).
// Besisglas WL01 (besisglas.ts, the "Zbeacon" SNZB-05P) is a z2m definition of its own; here such a unit
// resolves through the SNZB-05P zigbeeModel, as before (no Besisglas definition is ported).
// SONOFF + MiBoxer parity round, task 7: m.battery() with its defaults (percentage only, no voltage; reported {3600, 65000, 10} and
// read at configure), z2m binds no ssIasZone (m.iasZoneAlarm configures none; ZHAC keeps it as an optional bind, see kBindings_SNZB_05P), power source Battery (m.forcePowerSource).
// z2m-source: sonoff.ts #SNZB-05P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
const FzConverter* const kFz_SNZB_05P[] = { &s::kFzEwBatteryPct, &::zhc::generic::kFzIasZoneAlarmWaterLeak };

constexpr const char* kModels_SNZB_05P[] = { "SNZB-05P" };

constexpr Expose kExposes_SNZB_05P[] = {
    s::kEwBatteryExpose,
    {"water_leak", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected a water leak", nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates whether the battery of the device is almost empty", nullptr, 0,
     ExposeCategory::Diagnostic},
};
// z2m binds genPowerCfg only (m.battery); ZHAC also keeps ssIasZone {1, 0x0500} as the LAST, OPTIONAL bind (bindings_optional_count = 1)
// until the hub's IAS enrolment (C11) is hardware-verified: a deliberate deviation, a water-leak alarm must not depend on an
// unverified path. Drop it once the C11 release gate is ticked (zhac-tools/parity/sls_2026_12_07/END_OF_ROUND.md).
constexpr BindingSpec kBindings_SNZB_05P[] = { {1, 0x0001}, {1, 0x0500} };
constexpr ReportingSpec kReports_SNZB_05P[] = { {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0} };
constexpr ConfigStep kSteps_SNZB_05P[] = { s::kEwReadPctStep };

}  // namespace

extern const PreparedDefinition kDef_SNZB_05P{
    .zigbee_models=kModels_SNZB_05P, .zigbee_models_count=sizeof(kModels_SNZB_05P)/sizeof(kModels_SNZB_05P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-05P", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes_SNZB_05P, .exposes_count=sizeof(kExposes_SNZB_05P)/sizeof(kExposes_SNZB_05P[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_05P, .from_zigbee_count=sizeof(kFz_SNZB_05P)/sizeof(kFz_SNZB_05P[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SNZB_05P, .bindings_count=sizeof(kBindings_SNZB_05P)/sizeof(kBindings_SNZB_05P[0]),
    .bindings_optional_count=1,
    .reports=kReports_SNZB_05P, .reports_count=sizeof(kReports_SNZB_05P)/sizeof(kReports_SNZB_05P[0]),
    .config_steps=kSteps_SNZB_05P, .config_steps_count=sizeof(kSteps_SNZB_05P)/sizeof(kSteps_SNZB_05P[0]),
    .power_source_override=3,   // ZCL Basic 0x0007 = Battery (m.forcePowerSource)
};

}  // namespace zhc::devices::sonoff
