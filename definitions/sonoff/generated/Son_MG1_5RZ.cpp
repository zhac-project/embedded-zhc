// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF MG1_5RZ human presence radar (5.8 GHz) — hand-kept since the SONOFF/MiBoxer parity round (2026-12-10);
// the generated copy exposed a switch `state` with battery and voltage. Same shape as eWeLink MG3-5RZ.
// z2m: m.occupancy({reporting: false}) (occupancy from msOccupancySensing 0x0000; no bind, no report, no read) and the
// settings occupied_to_unoccupied_delay 0x0020 (UINT16, 60..65535), unoccupied_to_occupied_delay 0x0021 (UINT16,
// 0..65535) and occupancy_sensitivity 0x0022 (UINT8, low 1 / medium 2 / high 3), each read at configure.
// z2m-source: sonoff.ts #MG1_5RZ.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;

constexpr g::ZclWriteLookup kSensitivity[] = { {"low", 1}, {"medium", 2}, {"high", 3} };
constexpr g::ZclAttrRow kRows[] = {
    { 0x0020, "occupied_to_unoccupied_delay" },
    { 0x0021, "unoccupied_to_occupied_delay" },
    { 0x0022, "occupancy_sensitivity", 1, kSensitivity, sizeof(kSensitivity) / sizeof(kSensitivity[0]) },
};
constexpr g::ZclAttrMap kMap{ kRows, sizeof(kRows) / sizeof(kRows[0]) };
constexpr FzConverter kFzSettings = g::zcl_attr_fz("msOccupancySensing", &kMap);
const FzConverter* const kFz_MG1_5RZ[] = { &g::kFzOccupancy, &kFzSettings };

constexpr g::ZclWriteSpec kO2uSpec{ "occupied_to_unoccupied_delay", 0x0020, 0x21, 0, nullptr, 0, 0, 1, 60, 65535 };
constexpr g::ZclWriteSpec kU2oSpec{ "unoccupied_to_occupied_delay", 0x0021, 0x21, 0, nullptr, 0, 0, 1, 0, 65535 };
constexpr g::ZclWriteSpec kSensSpec{ "occupancy_sensitivity", 0x0022, 0x20, 0, kSensitivity,
                                     sizeof(kSensitivity) / sizeof(kSensitivity[0]) };
constexpr TzConverter kTzO2u = g::zcl_write_tz("msOccupancySensing", 0x0406, &kO2uSpec);
constexpr TzConverter kTzU2o = g::zcl_write_tz("msOccupancySensing", 0x0406, &kU2oSpec);
constexpr TzConverter kTzSens = g::zcl_write_tz("msOccupancySensing", 0x0406, &kSensSpec);
const TzConverter* const kTz_MG1_5RZ[] = { &kTzO2u, &kTzU2o, &kTzSens };

constexpr const char* kModels_MG1_5RZ[] = { "MG1_5RZ" };
constexpr const char* kSensitivityValues[] = { "low", "medium", "high" };

constexpr Expose kExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0},
    {"occupied_to_unoccupied_delay", ExposeType::Numeric, Access::StateSet, nullptr,
     "Ultrasonic occupied \xE2\x86\x92 unoccupied delay (seconds)", nullptr, 0, ExposeCategory::State, 60, 65535, 0},
    {"unoccupied_to_occupied_delay", ExposeType::Numeric, Access::StateSet, nullptr,
     "Ultrasonic unoccupied \xE2\x86\x92 occupied delay (seconds)", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
    {"occupancy_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Sensitivity of human presence detection",
     kSensitivityValues, sizeof(kSensitivityValues) / sizeof(kSensitivityValues[0])},
};

// z2m reads the three settings (access ALL); occupancy has no reporting and so no read.
constexpr std::uint8_t kReadSettings[] = { 0x20, 0x00, 0x21, 0x00, 0x22, 0x00 };
constexpr ConfigStep kReads[] = {
    { ConfigStepOp::Read, 1, 0x0406, 0, 0, kReadSettings, sizeof(kReadSettings), 0, 0 },
};
}  // namespace

extern const PreparedDefinition kDef_MG1_5RZ{
    .zigbee_models=kModels_MG1_5RZ, .zigbee_models_count=sizeof(kModels_MG1_5RZ)/sizeof(kModels_MG1_5RZ[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MG1_5RZ", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MG1_5RZ, .from_zigbee_count=sizeof(kFz_MG1_5RZ)/sizeof(kFz_MG1_5RZ[0]),
    .to_zigbee=kTz_MG1_5RZ, .to_zigbee_count=sizeof(kTz_MG1_5RZ)/sizeof(kTz_MG1_5RZ[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kReads, .config_steps_count=sizeof(kReads)/sizeof(kReads[0]),
};

}  // namespace zhc::devices::sonoff
