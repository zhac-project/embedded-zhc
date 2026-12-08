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
// withColorTempStartup(range): no range given = z2m's [150, 500] (the serializer's default for the name).
inline constexpr Expose kExposeColorTempStartup{
    "color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired",
    "Color temperature after cold power on of this light", nullptr, 0};
// withLevelConfig(features): one row per feature.
inline constexpr Expose kExposeOnOffTransitionTime{
    "on_off_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
    "Seconds taken to move to or from the target level when On or Off commands are received by an On/Off cluster",
    nullptr, 0};
inline constexpr Expose kExposeOnTransitionTime{
    "on_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
    "Seconds taken to move the current level from the minimum level to the maximum level when an On command is "
    "received", nullptr, 0};
inline constexpr Expose kExposeOffTransitionTime{
    "off_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
    "Seconds taken to move the current level from the maximum level to the minimum level when an Off command is "
    "received", nullptr, 0};
inline constexpr Expose kExposeExecuteIfOff{
    "execute_if_off", ExposeType::Binary, Access::StateSet, nullptr,
    "this setting can affect the \"on_level\", \"current_level_startup\" or \"brightness\" setting", nullptr, 0};
inline constexpr Expose kExposeOnLevel{
    "on_level", ExposeType::Numeric, Access::StateSet, nullptr,
    "Specifies the level that shall be applied, when an on/toggle command causes the light to turn on.", nullptr, 0,
    ExposeCategory::State, 1, 254};
inline constexpr Expose kExposeCurrentLevelStartup{
    "current_level_startup", ExposeType::Numeric, Access::StateSet, nullptr,
    "Defines the desired startup level for a device when it is supplied with power", nullptr, 0,
    ExposeCategory::State, 1, 254};

// kTzBrightness for z2m meta.turnsOffAtBrightness1 (philips.m.light, IKEA, Innr, Adeo, …): a light that
// switches off at level 1 gets 2 instead (toZigbee.ts light_onoff_brightness).
extern const TzConverter kTzBrightnessTurnsOffAt1;

// kTzColor / kTzColorTemp for z2m meta.omitOptionalLevelAndColorParams: the colour commands without the
// optionsMask / optionsOverride bytes the plain writers send (Paul Neuhaus, Ribag Air O, Schneider WDE002386).
extern const TzConverter kTzColorShort;
extern const TzConverter kTzColorTempShort;

// True when the definition writes `color_temp` through the generic colour-temperature writer
// (kTzColorTemp, kTzColorTempShort: any converter on that encoder), so color_temp_to_send gives what
// it sends. The hub asks this before mirroring a colour-temperature write into its shadow.
bool writes_generic_color_temp(const PreparedDefinition& def);

}  // namespace zhc::generic
