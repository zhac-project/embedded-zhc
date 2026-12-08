// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: eWeLink MG3-5RZ human presence radar (5.8 GHz), modelID CK-BL702-MWS-01(7016).
// z2m: m.occupancy({reporting: false}) + msOccupancySensing ultrasonic attributes as settings:
//   occupied_to_unoccupied_delay 0x0020 (u16, 60..65535), unoccupied_to_occupied_delay 0x0021
//   (u16), occupancy_sensitivity 0x0022 (u8 lookup low 1 / medium 2 / high 3).
// The same modelID carries Tuya/HOBEIAN radars under their manufacturer names (fingerprints, tuya
// registry); this definition takes it for every other manufacturer, as z2m's zigbeeModel does.
// Deferred: the configure read of msOccupancySensing.
// z2m-source: ewelink.ts #MG3-5RZ
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::ewelink {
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
constexpr g::ZclWriteSpec kO2uSpec{ "occupied_to_unoccupied_delay", 0x0020, 0x21, 0, nullptr, 0 };
constexpr g::ZclWriteSpec kU2oSpec{ "unoccupied_to_occupied_delay", 0x0021, 0x21, 0, nullptr, 0 };
constexpr g::ZclWriteSpec kSensSpec{ "occupancy_sensitivity", 0x0022, 0x20, 0, kSensitivity,
                                     sizeof(kSensitivity) / sizeof(kSensitivity[0]) };
constexpr TzConverter kTzO2u = g::zcl_write_tz("msOccupancySensing", 0x0406, &kO2uSpec);
constexpr TzConverter kTzU2o = g::zcl_write_tz("msOccupancySensing", 0x0406, &kU2oSpec);
constexpr TzConverter kTzSens = g::zcl_write_tz("msOccupancySensing", 0x0406, &kSensSpec);

const FzConverter* const kFz[] = { &g::kFzOccupancy, &kFzSettings };
const TzConverter* const kTz[] = { &kTzO2u, &kTzU2o, &kTzSens };
constexpr const char* kSensitivityValues[] = { "low", "medium", "high" };
constexpr Expose kExp[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"occupied_to_unoccupied_delay", ExposeType::Numeric, Access::StateSet, nullptr,
     "Ultrasonic occupied \xE2\x86\x92 unoccupied delay (seconds)", nullptr, 0, ExposeCategory::State, 60, 65535, 0},
    {"unoccupied_to_occupied_delay", ExposeType::Numeric, Access::StateSet, nullptr,
     "Ultrasonic unoccupied \xE2\x86\x92 occupied delay (seconds)", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
    {"occupancy_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Sensitivity of human presence detection",
     kSensitivityValues, sizeof(kSensitivityValues) / sizeof(kSensitivityValues[0])},
};
constexpr const char* kModels[] = { "CK-BL702-MWS-01(7016)" };
}  // namespace

extern const PreparedDefinition kDef_MG3_5RZ{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MG3-5RZ", .vendor="eWeLink",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::ewelink
