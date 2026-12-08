// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m m.light() settings (modernExtend.ts light(): powerOnBehavior, colorTemp.startup, levelConfig,
// turnsOffAtBrightness1, and the meta omitOptionalLevelAndColorParams) as the rows and converters a
// light bundle adds. The decoders / writers behind the rows live in _shared.cpp:
//   power_on_behavior      kFzPowerOnBehavior1 + kTzPowerOnBehavior1 (genOnOff startUpOnOff 0x4003)
//   color_temp_startup     kFzColorTempStartup + kTzColorTempStartup (lightingColorCtrl 0x4010)
//   level_config features  kFzLevelConfig + kTzLevelConfig (genLevelCtrl; flat keys, published only when
//                          the definition exposes them)
// Kept out of _shared.hpp so a bundle edit does not rebuild every definition.
//
// z2m-source: modernExtend.ts light() / exposes.ts withLevelConfig, withColorTempStartup,
//             power_on_behavior; toZigbee.ts light_onoff_brightness (turnsOffAtBrightness1),
//             light_color / light_colortemp (optionalParams).

#include "definitions/_generic/_shared.hpp"

namespace zhc::generic {

// e.power_on_behavior(["off", "on", "toggle", "previous"]) (category config).
inline constexpr Expose kExposePowerOnBehavior{
    "power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
    "Controls the behavior when the device is powered on after power loss", kPowerOnBehaviorValues,
    sizeof(kPowerOnBehaviorValues) / sizeof(kPowerOnBehaviorValues[0]), ExposeCategory::Config};
// e.power_on_behavior() with its default values ["off", "previous", "on"]: the models whose z2m expose has no
// "toggle" — Tuya / Moes switches on genOnOff 0x8002 moesStartUpOnOff (kFz/kTzTuyaPowerOnBehavior) and the
// tz.power_on_behavior (0x4003) users that call e.power_on_behavior() without a list.
inline constexpr const char* kPowerOnBehavior3Values[] = {"off", "previous", "on"};
inline constexpr Expose kExposePowerOnBehavior3{
    "power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
    "Controls the behavior when the device is powered on after power loss", kPowerOnBehavior3Values,
    sizeof(kPowerOnBehavior3Values) / sizeof(kPowerOnBehavior3Values[0]), ExposeCategory::Config};
// withColorTempStartup(range): no range given = z2m's [150, 500] (the serializer's default for the name).
inline constexpr Expose kExposeColorTempStartup{
    "color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired",
    "Color temperature after cold power on of this light", nullptr, 0};
// withLevelConfig(features): one row per feature. z2m's presets on a numeric feature are the row's
// enum_values (the writer takes the word): on_level "previous", current_level_startup "minimum" /
// "previous", on/off_transition_time "disabled".
inline constexpr const char* kLevelPresetDisabled[] = {"disabled"};
inline constexpr const char* kLevelPresetPrevious[] = {"previous"};
inline constexpr const char* kLevelPresetsStartup[] = {"minimum", "previous"};
inline constexpr Expose kExposeOnOffTransitionTime{
    "on_off_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
    "Seconds taken to move to or from the target level when On or Off commands are received by an On/Off cluster",
    nullptr, 0};
inline constexpr Expose kExposeOnTransitionTime{
    "on_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
    "Seconds taken to move the current level from the minimum level to the maximum level when an On command is "
    "received", kLevelPresetDisabled, sizeof(kLevelPresetDisabled) / sizeof(kLevelPresetDisabled[0])};
inline constexpr Expose kExposeOffTransitionTime{
    "off_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
    "Seconds taken to move the current level from the maximum level to the minimum level when an Off command is "
    "received", kLevelPresetDisabled, sizeof(kLevelPresetDisabled) / sizeof(kLevelPresetDisabled[0])};
inline constexpr Expose kExposeExecuteIfOff{
    "execute_if_off", ExposeType::Binary, Access::StateSet, nullptr,
    "this setting can affect the \"on_level\", \"current_level_startup\" or \"brightness\" setting", nullptr, 0};
inline constexpr Expose kExposeOnLevel{
    "on_level", ExposeType::Numeric, Access::StateSet, nullptr,
    "Specifies the level that shall be applied, when an on/toggle command causes the light to turn on.",
    kLevelPresetPrevious, sizeof(kLevelPresetPrevious) / sizeof(kLevelPresetPrevious[0]),
    ExposeCategory::State, 1, 254};
inline constexpr Expose kExposeCurrentLevelStartup{
    "current_level_startup", ExposeType::Numeric, Access::StateSet, nullptr,
    "Defines the desired startup level for a device when it is supplied with power", kLevelPresetsStartup,
    sizeof(kLevelPresetsStartup) / sizeof(kLevelPresetsStartup[0]),
    ExposeCategory::State, 1, 254};

// kTzBrightness for z2m meta.turnsOffAtBrightness1 (philips.m.light, IKEA, Innr, Adeo, …): a light that
// switches off at level 1 gets 2 instead (toZigbee.ts light_onoff_brightness).
extern const TzConverter kTzBrightnessTurnsOffAt1;

// kTzBrightness / kTzColor / kTzColorTemp for z2m meta.omitOptionalLevelAndColorParams: the level and
// colour commands without the optionsMask / optionsOverride bytes the plain writers send (Paul Neuhaus,
// Ribag Air O, Schneider WDE002386). The on/off fade of a light with kTzBrightnessShort leaves them out
// too; with kTzBrightnessTurnsOffAt1 a restored level 1 goes out as 2.
extern const TzConverter kTzBrightnessShort;
extern const TzConverter kTzColorShort;
extern const TzConverter kTzColorTempShort;

// kTzColor for z2m meta.applyRedFix (xy 0.701 / 0.299 sent as 0.7006 / 0.2993), and kTzColorEnhancedHue
// (meta.supportsEnhancedHue: hs writes as enhancedMoveToHueAndSaturation, `hue` as enhancedMoveToHue)
// with it.
extern const TzConverter kTzColorRedFix;
extern const TzConverter kTzColorEnhancedHueRedFix;

// presets.light_color_options() (ikeaLight with colour or colour temperature): the composite's one feature
// flat, prefixed so it stays apart from level_config's execute_if_off (ruling W3 "color_options_execute_if_off").
// lightingColorCtrl options (0x000F, bitmap8) bit 0: z2m tz.light_color_options writes 1 / 0,
// fz.color_colortemp publishes (options & 1) > 0.
inline constexpr Expose kExposeColorOptionsExecuteIfOff{
    "color_options_execute_if_off", ExposeType::Binary, Access::StateSet, nullptr,
    "Controls whether color and color temperature can be set while light is off", nullptr, 0,
    ExposeCategory::Config};
inline constexpr ZclWriteSpec kColorOptionsExecuteIfOffSpec{"color_options_execute_if_off", 0x000F, 0x18, 0, nullptr, 0};
inline constexpr TzConverter kTzColorOptionsExecuteIfOff =
    zcl_write_tz("lightingColorCtrl", 0x0300, &kColorOptionsExecuteIfOffSpec);
inline constexpr ZclAttrRow kColorOptionsRows[] = {
    {0x000F, "color_options_execute_if_off", 1, nullptr, 0, kZclAttrFlagBool},
};
inline constexpr ZclAttrMap kColorOptionsMap{kColorOptionsRows, sizeof(kColorOptionsRows) / sizeof(kColorOptionsRows[0])};
inline constexpr FzConverter kFzColorOptions = zcl_attr_fz("lightingColorCtrl", &kColorOptionsMap);

// m.onOff({powerOnBehavior, configureReporting}) reads startUpOnOff (genOnOff 0x4003) at configure
// (modernExtend.ts onOff: setupAttributes(..., false) = read only; unsupported is not an error there).
inline constexpr std::uint8_t kReadStartUpOnOffAttr[] = {0x03, 0x40};
inline constexpr ConfigStep kConfigReadStartUpOnOff[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0, 0, kReadStartUpOnOffAttr, sizeof(kReadStartUpOnOffAttr), 0, 0},
};

// True when the definition writes `color_temp` through the generic colour-temperature writer
// (kTzColorTemp, kTzColorTempShort: any converter on that encoder), so color_temp_to_send gives what
// it sends. The hub asks this before mirroring a colour-temperature write into its shadow.
bool writes_generic_color_temp(const PreparedDefinition& def);

}  // namespace zhc::generic
