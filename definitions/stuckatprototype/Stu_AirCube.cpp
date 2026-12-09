// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: StuckAtPrototype AirCube air quality monitor.
// z2m: custom cluster aircubeAirQuality 0xFC01 (no manufacturer code): eco2 0x0000, voc (etvoc) 0x0001, aqi 0x0002,
//   all uint16 as reported, each reporting {10 s, 1 min, 50 / 10 / 5}; m.temperature / m.humidity reporting
//   {10 s, 1 min, 50 / 100}; brightness = genAnalogOutput presentValue (single float, %, read / write), reporting
//   {10 s, 1 min, 5}; whenClusterPresent msCO2 -> m.co2(), msIlluminanceMeasurement -> m.illuminance() (their
//   binds / reports optional here: the hub cannot tell at definition time whether the device has the cluster).
// brightness rounded to z2m's `precision: 0` (W6-T1). Deferred: identify (round class; the hub adds
//   generic::kTzIdentify from the descriptors); configure reads of reported attributes.
// z2m-source: stuckatprototype.ts #AirCube
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::stuckatprototype {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclAttrRow kAirRows[] = { {0x0000, "eco2"}, {0x0001, "voc"}, {0x0002, "aqi"} };
constexpr g::ZclAttrMap kAirMap{ kAirRows, sizeof(kAirRows) / sizeof(kAirRows[0]) };
constexpr FzConverter kFzAir = g::zcl_attr_fz("aircubeAirQuality", &kAirMap);
constexpr g::ZclAttrRow kBrightRows[] = { {0x0055, "brightness", 1, nullptr, 0, 0, 0} };   // z2m precision: 0
constexpr g::ZclAttrMap kBrightMap{ kBrightRows, 1 };
constexpr FzConverter kFzBright = g::zcl_attr_fz("genAnalogOutput", &kBrightMap);
constexpr g::ZclWriteSpec kBrightSpec{"brightness", 0x0055, 0x39, 0, nullptr, 0, ::zhc::generic::kZclWriteRound};
constexpr TzConverter kTzBright = g::zcl_write_tz("genAnalogOutput", 0x000D, &kBrightSpec);

const FzConverter* const kFz[] = {
    &g::kFzTemperature, &g::kFzHumidity, &kFzAir, &kFzBright, &g::kFzCO2, &g::kFzIlluminance };
const TzConverter* const kTz[] = { &kTzBright };
#define DEG "\xC2\xB0""C"
constexpr Expose kExp[] = {
    {"temperature", ExposeType::Numeric, Access::State, DEG, "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"eco2", ExposeType::Numeric, Access::State, "ppm", "Equivalent CO2 estimated from VOC (ENS16x)", nullptr, 0,
     ExposeCategory::State, 400, 8192, 0},
    {"voc", ExposeType::Numeric, Access::State, "ppb", "Equivalent total VOC (tVOC)", nullptr, 0,
     ExposeCategory::State, 0, 65535, 0},
    {"aqi", ExposeType::Numeric, Access::State, nullptr, "TVOC-derived VOC level (0-500)", nullptr, 0,
     ExposeCategory::State, 0, 500, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, "%", "LED brightness", nullptr, 0, ExposeCategory::State,
     0, 100, 1},
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
};
#undef DEG
// msCO2 / msIlluminanceMeasurement last: optional (whenClusterPresent).
constexpr BindingSpec kBind[] = { {0, 0x0402}, {0, 0x0405}, {0, 0xFC01}, {0, 0x000D}, {0, 0x040D}, {0, 0x0400} };
constexpr ReportingSpec kRep[] = {
    {0, 0x0402, 0x0000, 0x29, 10, 60, 50, 0},
    {0, 0x0405, 0x0000, 0x21, 10, 60, 100, 0},
    {0, 0xFC01, 0x0000, 0x21, 10, 60, 50, 0},
    {0, 0xFC01, 0x0001, 0x21, 10, 60, 10, 0},
    {0, 0xFC01, 0x0002, 0x21, 10, 60, 5, 0},
    {0, 0x000D, 0x0055, 0x39, 10, 60, 0x40A00000u /* 5.0f */, 0},
    {0, 0x040D, 0x0000, 0x39, 10, 3600, 0x3851B717u /* 0.00005f */, 0, kReportFlagOptional},
    {0, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0, kReportFlagOptional},
};
constexpr const char* kModels[] = { "AirCube" };
}  // namespace

extern const PreparedDefinition kDef_AirCube{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="AirCube", .vendor="StuckAtPrototype",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]), .bindings_optional_count=2,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::stuckatprototype
