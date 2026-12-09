// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Pushok POK012 — 20 dBm Zigbee router with battery backup.
// z2m-source: pushok.ts #POK012. The TS definition does NOT bind the IAS
// zone cluster; previous auto-emit added a spurious kFzIasZone — removed.
// W6-T7b2: battery_state decodes (genMultistateInput presentValue lookup; it was exposed with no decoder) and
// m.iasZoneAlarm({zoneType: "generic", zoneAttributes: ["ac_status", "battery_defect"]}) -> ac_status (bit 7) /
// battery_defect (bit 9) from zoneStatus (command, report, read; no bind, as z2m).
// z2m-source: pushok.ts #POK012
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::pushok {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclWriteLookup kBatteryStateLut[] = { {"missing", 0}, {"charging", 1}, {"full", 2}, {"discharging", 3} };
constexpr const char* kBatteryStates[] = { "missing", "charging", "full", "discharging" };
constexpr g::ZclAttrRow kBatteryStateRows[] = {
    {0x0055, "battery_state", 1, kBatteryStateLut, sizeof(kBatteryStateLut) / sizeof(kBatteryStateLut[0])} };
constexpr g::ZclAttrMap kBatteryStateMap{ kBatteryStateRows, sizeof(kBatteryStateRows) / sizeof(kBatteryStateRows[0]) };
constexpr FzConverter kFzBatteryState = g::zcl_attr_fz("genMultistateInput", &kBatteryStateMap);
constexpr g::IasZoneAlarmCfg kIas{ nullptr, nullptr, 0x0080 | 0x0200, false };   // ac_status, battery_defect
constexpr FzConverter kFzIas = g::ias_zone_alarm_fz(&kIas);
const FzConverter* const kFz_POK012[] = {
    &::zhc::generic::kFzBattery,
    &kFzBatteryState,
    &kFzIas,
};

constexpr const char* kModels_POK012[] = { "POK012" };

}  // namespace


// --- hand-authored exposes block (z2m: battery, battery_state) ---
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
    // m.enumLookup battery_state — genMultistateInput presentValue, STATE_GET.
    {"battery_state", ExposeType::Enum, Access::State, nullptr,
        "Battery state", kBatteryStates, sizeof(kBatteryStates) / sizeof(kBatteryStates[0]), ExposeCategory::Diagnostic},
    {"ac_status", ExposeType::Binary, Access::State, nullptr, "Is there a fault caused by the AC power supply", nullptr, 0},
    {"battery_defect", ExposeType::Binary, Access::State, nullptr, "Indicates whether the battery is defective", nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
// --- end hand-authored block ---

extern const PreparedDefinition kDef_POK012{
    .zigbee_models=kModels_POK012, .zigbee_models_count=sizeof(kModels_POK012)/sizeof(kModels_POK012[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="POK012", .vendor="Pushok",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_POK012, .from_zigbee_count=sizeof(kFz_POK012)/sizeof(kFz_POK012[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::pushok
