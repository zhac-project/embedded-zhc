// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Third Reality 3RMS26Z smart PIR sensor Gen2.
// z2m: m.forcePowerSource Battery; m.iasZoneAlarm({zoneType: "occupancy", zoneAttributes: ["alarm_1", "tamper"]});
//   m.battery() (binds genPowerCfg, reports batteryPercentageRemaining {1 h, MAX, 10}); m.illuminance() (binds
//   msIlluminanceMeasurement, reports measuredValue {10 s, 1 h, 5}); custom cluster 3rMotionV2SpecialCluster
//   0xFF01 (manufacturer code 0x1407): sensitivity 0x0000 (uint8, 1-5), coolDownTime 0x0001 (uint16, s, 0-3600)
//   -> cooldown, ledIndicator 0x0002 (uint8, ON 1 / OFF 0) -> led_indicator; all read / write, read at configure.
// Deferred: OTA.
// z2m-source: third_reality.ts #3RMS26Z
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"

namespace zhc::devices::third_reality {
namespace {
namespace g = ::zhc::generic;
constexpr std::uint16_t kCode = 0x1407;
constexpr g::IasZoneAlarmCfg kOccupancy{ "occupancy", "occupancy", g::kIasAlarm1 | g::kIasTamper, false };
constexpr FzConverter kFzOccupancy = g::ias_zone_alarm_fz(&kOccupancy);
constexpr g::ZclAttrRow kRows[] = {
    {0x0000, "sensitivity"}, {0x0001, "cooldown"}, {0x0002, "led_indicator", 1, nullptr, 0, g::kZclAttrFlagBool} };
constexpr g::ZclAttrMap kMap{ kRows, sizeof(kRows) / sizeof(kRows[0]), kCode };
constexpr FzConverter kFzSettings = g::zcl_attr_fz("3rMotionV2SpecialCluster", &kMap);
constexpr g::ZclWriteLookup kOnOff[] = { {"ON", 1}, {"OFF", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteSpec kSpecs[] = {
    {"sensitivity", 0x0000, 0x20, kCode, nullptr, 0, 0, 1, 1, 5},
    {"cooldown", 0x0001, 0x21, kCode, nullptr, 0, 0, 1, 0, 3600},
    {"led_indicator", 0x0002, 0x20, kCode, kOnOff, sizeof(kOnOff) / sizeof(kOnOff[0]), ::zhc::generic::kZclWriteBinary},
};
constexpr TzConverter kTzSettings[] = {
    g::zcl_write_tz("3rMotionV2SpecialCluster", 0xFF01, &kSpecs[0]),
    g::zcl_write_tz("3rMotionV2SpecialCluster", 0xFF01, &kSpecs[1]),
    g::zcl_write_tz("3rMotionV2SpecialCluster", 0xFF01, &kSpecs[2]),
};
const FzConverter* const kFz[] = { &kFzOccupancy, &g::kFzBattery, &g::kFzIlluminance, &kFzSettings };
const TzConverter* const kTz[] = { &kTzSettings[0], &kTzSettings[1], &kTzSettings[2] };
constexpr Expose kExp[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy",
     nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is tampered", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"sensitivity", ExposeType::Numeric, Access::StateSet, nullptr,
     "PIR sensor sensitivity level (1=lowest, 5=highest)", nullptr, 0, ExposeCategory::State, 1, 5, 0},
    {"cooldown", ExposeType::Numeric, Access::StateSet, "s", "Cooldown time between motion detections (seconds)",
     nullptr, 0, ExposeCategory::State, 0, 3600, 0},
    {"led_indicator", ExposeType::Binary, Access::StateSet, nullptr, "LED indicator on motion detection", nullptr, 0},
};
constexpr BindingSpec kBind[] = { {0, 0x0001}, {0, 0x0400} };
constexpr ReportingSpec kRep[] = {
    {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0}, {0, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0} };
constexpr std::uint8_t kReadSettings[] = { 0x00, 0x00, 0x01, 0x00, 0x02, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0xFF01, 0, 0, kReadSettings, sizeof(kReadSettings), 0, kCode} };
constexpr const char* kModels[] = { "3RMS26Z" };
}  // namespace

extern const PreparedDefinition kDef_D3RMS26Z{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3RMS26Z", .vendor="Third Reality",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_override=0x03,
};

}  // namespace zhc::devices::third_reality
