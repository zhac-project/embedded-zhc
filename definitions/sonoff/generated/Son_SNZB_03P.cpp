// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SNZB-03P PIR sensor — hand-kept since the SONOFF/MiBoxer parity round (2026-12-10); the generated copy
// exposed a switch `state` and no occupancy.
// z2m: m.occupancy() (msOccupancySensing 0x0000 bit 0; bind, report {MIN, 1 h, 0} and read), m.numeric motion_timeout
// (0x0020 ultrasonicOToUDelay UINT16, 5..60, read at configure), m.enumLookup illumination (0xFC11 0x2001, dim 0 /
// bright 1, reported only) and ewelinkBattery().
// z2m-source: sonoff.ts #SNZB-03P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;
namespace s = ::zhc::sonoff;

constexpr g::ZclAttrRow kSettingsRows[] = { {0x0020, "motion_timeout"} };
constexpr g::ZclAttrMap kSettingsMap{ kSettingsRows, 1 };
constexpr FzConverter kFzSettings = g::zcl_attr_fz("msOccupancySensing", &kSettingsMap);
const FzConverter* const kFz_SNZB_03P[] = { &g::kFzOccupancy, &kFzSettings, &s::kFzEwIllumination, &g::kFzBattery };

// motion_timeout: UINT16 on 0x0406 0x0020, the exposed 5..60.
constexpr g::ZclWriteSpec kTimeoutSpec{ "motion_timeout", 0x0020, 0x21, 0, nullptr, 0, 0, 1, 5, 60 };
constexpr TzConverter kTzTimeout = g::zcl_write_tz("msOccupancySensing", 0x0406, &kTimeoutSpec);
const TzConverter* const kTz_SNZB_03P[] = { &kTzTimeout };

constexpr const char* kModels_SNZB_03P[] = { "SNZB-03P" };

constexpr Expose kAutoExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0},
    {"motion_timeout", ExposeType::Numeric, Access::StateSet, nullptr, "Occupied to unoccupied delay", nullptr, 0,
     ExposeCategory::State, 5, 60, 0},
    {"illumination", ExposeType::Enum, Access::State, nullptr, "Only updated when occupancy is detected", s::kEwIlluminationValues,
     sizeof(s::kEwIlluminationValues) / sizeof(s::kEwIlluminationValues[0])},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};

constexpr BindingSpec kBindings[] = { {1, 0x0406}, {1, 0x0001} };
// m.occupancy: occupancy (bitmap8) {MIN 0, 1_HOUR 3600, 0}; ewelinkBattery {3600, 7200, 2} / {3600, 7200, 100}.
constexpr ReportingSpec kReports[] = {
    {1, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0},
    {1, 0x0001, 0x0021, 0x20, 3600, 7200, 2, 0},
    {1, 0x0001, 0x0020, 0x20, 3600, 7200, 100, 0},
};
// The reads, in z2m's order: occupancy (with its reporting), motion_timeout (access ALL), then the battery pair.
constexpr std::uint8_t kReadOccupancy[] = { 0x00, 0x00, 0x20, 0x00 };
constexpr ConfigStep kReads[] = {
    { ConfigStepOp::Read, 1, 0x0406, 0, 0, kReadOccupancy, sizeof(kReadOccupancy), 0, 0 },
    s::kEwReadPctStep, s::kEwReadVoltStep,
};
}  // namespace

extern const PreparedDefinition kDef_SNZB_03P{
    .zigbee_models=kModels_SNZB_03P, .zigbee_models_count=sizeof(kModels_SNZB_03P)/sizeof(kModels_SNZB_03P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-03P", .vendor="SONOFF",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_03P, .from_zigbee_count=sizeof(kFz_SNZB_03P)/sizeof(kFz_SNZB_03P[0]),
    .to_zigbee=kTz_SNZB_03P, .to_zigbee_count=sizeof(kTz_SNZB_03P)/sizeof(kTz_SNZB_03P[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kReads, .config_steps_count=sizeof(kReads)/sizeof(kReads[0]),
};

}  // namespace zhc::devices::sonoff
