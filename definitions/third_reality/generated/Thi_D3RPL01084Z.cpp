// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: ThirdReality 3RPL01084Z — auto-generated.
// Multi-function smart presence sensor R3
// W6-T7b3: the z2m definition — m.occupancy, m.illuminance, the 3r60gRadarSpecialCluster settings (0x042E, code
// 0x1407: TVOC 0x0000 uint32, calibration 0xF001 enum Reset = 1, presence distance 0xF002 1..6, TVOC alert threshold
// 0xF003 3000..50000 / enable 0xF007, motion / presence sensitivity 0xF004 / 0xF005 0..20, hold time 0xF006 1..4;
// writes refused outside herdsman's attribute min / max) and m.light({color: {modes: ["xy"], enhancedHue: true},
// colorTemp: {range: [154, 500]}}) — colour flattened as color_x / color_y as every ZHAC colour light; configure as
// z2m (occupancy / illuminance bind + reporting, the reads, m.light's colour reads).
// z2m-source: third_reality.ts #3RPL01084Z.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::third_reality {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclWriteLookup kReset[] = { {"Reset", 1} };
constexpr const char* kResetWords[] = { "Reset" };
constexpr g::ZclAttrRow kRadarRows[] = {
    {0x0000, "total_volatile_organic_compounds"},
    {0xF001, "tvoc_sensor_calibration", 1, kReset, sizeof(kReset) / sizeof(kReset[0])},
    {0xF002, "presence_sensor_sensitivity"}, {0xF003, "tvoc_alert_threshold"},
    {0xF007, "tvoc_alert_enable", 1, nullptr, 0, static_cast<std::uint8_t>(g::kZclAttrFlagBool | g::kZclAttrFlagBoolExact)},
    {0xF004, "motion_detect_sensitivity_level"}, {0xF005, "presence_detect_sensitivity_level"},
    {0xF006, "presence_hold_time_level"} };
constexpr g::ZclAttrMap kRadarMap{kRadarRows, sizeof(kRadarRows) / sizeof(kRadarRows[0]), 0};
constexpr FzConverter kFzRadar = g::zcl_attr_fz("3r60gRadarSpecialCluster", &kRadarMap);
constexpr g::ZclWriteSpec kSpecCal{"tvoc_sensor_calibration", 0xF001, 0x20, 0x1407, kReset, sizeof(kReset) / sizeof(kReset[0]), 0, 1, 1, 1};
constexpr TzConverter kTzCal = g::type_range_write_tz("3r60gRadarSpecialCluster", 0x042E, &kSpecCal);
constexpr g::ZclWriteSpec kSpecDist{"presence_sensor_sensitivity", 0xF002, 0x20, 0x1407, nullptr, 0, 0, 1, 1, 6};
constexpr TzConverter kTzDist = g::type_range_write_tz("3r60gRadarSpecialCluster", 0x042E, &kSpecDist);
constexpr g::ZclWriteSpec kSpecThr{"tvoc_alert_threshold", 0xF003, 0x21, 0x1407, nullptr, 0, 0, 1, 3000, 50000};
constexpr TzConverter kTzThr = g::type_range_write_tz("3r60gRadarSpecialCluster", 0x042E, &kSpecThr);
constexpr g::ZclWriteLookup kOnOff[] = { {"ON", 1}, {"OFF", 0} };
constexpr g::ZclWriteSpec kSpecEn{"tvoc_alert_enable", 0xF007, 0x20, 0x1407, kOnOff, sizeof(kOnOff) / sizeof(kOnOff[0])};
constexpr TzConverter kTzEn = g::binary_write_tz("3r60gRadarSpecialCluster", 0x042E, &kSpecEn);
constexpr g::ZclWriteSpec kSpecMot{"motion_detect_sensitivity_level", 0xF004, 0x20, 0x1407, nullptr, 0, 0, 1, 0, 20};
constexpr TzConverter kTzMot = g::type_range_write_tz("3r60gRadarSpecialCluster", 0x042E, &kSpecMot);
constexpr g::ZclWriteSpec kSpecPres{"presence_detect_sensitivity_level", 0xF005, 0x20, 0x1407, nullptr, 0, 0, 1, 0, 20};
constexpr TzConverter kTzPres = g::type_range_write_tz("3r60gRadarSpecialCluster", 0x042E, &kSpecPres);
constexpr g::ZclWriteSpec kSpecHold{"presence_hold_time_level", 0xF006, 0x20, 0x1407, nullptr, 0, 0, 1, 1, 4};
constexpr TzConverter kTzHold = g::type_range_write_tz("3r60gRadarSpecialCluster", 0x042E, &kSpecHold);
constexpr const char* kEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };

const FzConverter* const kFz_D3RPL01084Z[] = {
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzIlluminance,
    &kFzRadar,
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzPowerOnBehavior1,
};
const TzConverter* const kTz_D3RPL01084Z[] = {
    &kTzCal, &kTzDist, &kTzThr, &kTzEn, &kTzMot, &kTzPres, &kTzHold,
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzEffectColorLoop,
    &::zhc::generic::kTzPowerOnBehavior1,
};

constexpr const char* kModels_D3RPL01084Z[] = { "3RPL01084Z" };

constexpr Expose kExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0},
    {"total_volatile_organic_compounds", ExposeType::Numeric, Access::State, "ppb", "Measured TVOC value", nullptr, 0},
    {"tvoc_sensor_calibration", ExposeType::Enum, Access::StateSet, nullptr, "TVOC sensor calibration", kResetWords,
     sizeof(kResetWords) / sizeof(kResetWords[0])},
    {"presence_sensor_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Presence sensor detect distance level",
     nullptr, 0, ExposeCategory::State, 1, 6, 0},
    {"tvoc_alert_threshold", ExposeType::Numeric, Access::StateSet, "ppb", "TVOC alert threshold", nullptr, 0,
     ExposeCategory::State, 3000, 50000, 0},
    {"tvoc_alert_enable", ExposeType::Binary, Access::StateSet, nullptr, "TVOC alert enable", nullptr, 0},
    {"motion_detect_sensitivity_level", ExposeType::Numeric, Access::StateSet, "level", "Set motion detect sensitivity level",
     nullptr, 0, ExposeCategory::State, 0, 20, 0},
    {"presence_detect_sensitivity_level", ExposeType::Numeric, Access::StateSet, "level", "Set Presence detect sensitivity level",
     nullptr, 0, ExposeCategory::State, 0, 20, 0},
    {"presence_hold_time_level", ExposeType::Numeric, Access::StateSet, "level", "Set Presence hold time level", nullptr, 0,
     ExposeCategory::State, 1, 4, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0,
     ExposeCategory::State, 0, 254, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature of this light", nullptr, 0,
     ExposeCategory::State, 154, 500, 0},
    ::zhc::generic::kExposeColorTempStartup,
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)",
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])},
    ::zhc::generic::kExposePowerOnBehavior,
};

static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_1bc9d7178d82;
constexpr ReportingSpec kRep[] = {
    {1, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0x0000},
    {1, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00 };
constexpr std::uint8_t kReadRadar[] = { 0x00, 0x00, 0x01, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x04, 0xF0, 0x05, 0xF0, 0x06, 0xF0, 0x07, 0xF0 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0406, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0400, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x042E, 0x00, 0, kReadRadar, sizeof(kReadRadar), 0, 0x1407},
    g::kConfigReadLightColor[0], g::kConfigReadLightColor[1],
};

}  // namespace

extern const PreparedDefinition kDef_D3RPL01084Z{
    .zigbee_models=kModels_D3RPL01084Z, .zigbee_models_count=sizeof(kModels_D3RPL01084Z)/sizeof(kModels_D3RPL01084Z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3RPL01084Z", .vendor="ThirdReality",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D3RPL01084Z, .from_zigbee_count=sizeof(kFz_D3RPL01084Z)/sizeof(kFz_D3RPL01084Z[0]),
    .to_zigbee=kTz_D3RPL01084Z, .to_zigbee_count=sizeof(kTz_D3RPL01084Z)/sizeof(kTz_D3RPL01084Z[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::third_reality
