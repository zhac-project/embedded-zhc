// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Shared Sunricher settings (header-only; z2m lib/sunricher.ts + devices/sunricher.ts).
//
// - external_switch_type: sunricher.extend.externalSwitchType — genBasic 0x8803 uint8, written with
//   manufacturer code 0x1224 (push_button 0, normal_on_off 1, three_way 2). z2m publishes "unknown"
//   for other values and also external_switch_type_numeric (not exposed): neither is ported.
// - dev_mode: m.enumLookup genBasic 0x0001 enum8 with manufacturer code 0x1224 (curtain 0 / light 1);
//   decoded only from frames carrying that code (plain genBasic 0x0001 is applicationVersion).
// - curtain_type: m.enumLookup closuresWindowCovering 0x1000 enum8 (normal 0 / venetian_blind 1).
// - The motion-sensor fixture settings of SR-ZG9032A-PIR / -MW: genBasic m.numeric / m.enumLookup rows
//   (the PIR writes them with manufacturer code 0x1224, the MW without). SUNRICHER_MOTION_WRITERS(manu)
//   stamps the writers of the rows both have; SUNRICHER_MOTION_TZ / SUNRICHER_MOTION_EXPOSES list them.
//
// Keys are device-wide: a definition with an endpoint_map lists them in its endpoint_skip_keys.

#include <cstdint>

#include "definitions/_generic/_shared.hpp"

namespace zhc::sunricher {

inline constexpr std::uint16_t kManufacturerCode = 0x1224;

// ── external_switch_type ──
inline constexpr ::zhc::generic::ZclWriteLookup kExternalSwitchTypes[] = {
    {"push_button", 0}, {"normal_on_off", 1}, {"three_way", 2} };
inline constexpr const char* kExternalSwitchTypeValues[] = { "push_button", "normal_on_off", "three_way" };
inline constexpr ::zhc::generic::ZclAttrRow kExternalSwitchTypeRows[] = {
    { 0x8803, "external_switch_type", 1, kExternalSwitchTypes,
      sizeof(kExternalSwitchTypes) / sizeof(kExternalSwitchTypes[0]) } };
inline constexpr ::zhc::generic::ZclAttrMap kExternalSwitchTypeMap{
    kExternalSwitchTypeRows, sizeof(kExternalSwitchTypeRows) / sizeof(kExternalSwitchTypeRows[0]) };
inline constexpr FzConverter kFzExternalSwitchType = ::zhc::generic::zcl_attr_fz("genBasic", &kExternalSwitchTypeMap);
inline constexpr ::zhc::generic::ZclWriteSpec kExternalSwitchTypeSpec{"external_switch_type", 0x8803, 0x20, kManufacturerCode, kExternalSwitchTypes, sizeof(kExternalSwitchTypes) / sizeof(kExternalSwitchTypes[0]), ::zhc::generic::kZclWriteParseInt};
inline constexpr TzConverter kTzExternalSwitchType =
    ::zhc::generic::zcl_write_tz("genBasic", 0x0000, &kExternalSwitchTypeSpec);
inline constexpr Expose kExternalSwitchTypeExpose{
    "external_switch_type", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kExternalSwitchTypeValues,
    sizeof(kExternalSwitchTypeValues) / sizeof(kExternalSwitchTypeValues[0]) };

// ── dev_mode ──
inline constexpr ::zhc::generic::ZclWriteLookup kDevModes[] = { {"curtain", 0}, {"light", 1} };
inline constexpr const char* kDevModeValues[] = { "curtain", "light" };
inline constexpr ::zhc::generic::ZclAttrRow kDevModeRows[] = {
    { 0x0001, "dev_mode", 1, kDevModes, sizeof(kDevModes) / sizeof(kDevModes[0]) } };
inline constexpr ::zhc::generic::ZclAttrMap kDevModeMap{
    kDevModeRows, sizeof(kDevModeRows) / sizeof(kDevModeRows[0]), kManufacturerCode };
inline constexpr FzConverter kFzDevMode = ::zhc::generic::zcl_attr_fz("genBasic", &kDevModeMap);
inline constexpr ::zhc::generic::ZclWriteSpec kDevModeSpec{
    "dev_mode", 0x0001, 0x30, kManufacturerCode, kDevModes, sizeof(kDevModes) / sizeof(kDevModes[0]) };
inline constexpr TzConverter kTzDevMode = ::zhc::generic::zcl_write_tz("genBasic", 0x0000, &kDevModeSpec);

// ── curtain_type ──
inline constexpr ::zhc::generic::ZclWriteLookup kCurtainTypes[] = { {"normal", 0}, {"venetian_blind", 1} };
inline constexpr const char* kCurtainTypeValues[] = { "normal", "venetian_blind" };
inline constexpr ::zhc::generic::ZclAttrRow kCurtainTypeRows[] = {
    { 0x1000, "curtain_type", 1, kCurtainTypes, sizeof(kCurtainTypes) / sizeof(kCurtainTypes[0]) } };
inline constexpr ::zhc::generic::ZclAttrMap kCurtainTypeMap{
    kCurtainTypeRows, sizeof(kCurtainTypeRows) / sizeof(kCurtainTypeRows[0]) };
inline constexpr FzConverter kFzCurtainType = ::zhc::generic::zcl_attr_fz("closuresWindowCovering", &kCurtainTypeMap);

// ── motion-sensor fixture settings (genBasic) ──
inline constexpr ::zhc::generic::ZclWriteLookup kBrightnessCurves[] = {
    {"linear", 0x00}, {"gamma_1_5", 0x0F}, {"gamma_1_8", 0x12} };
inline constexpr ::zhc::generic::ZclWriteLookup kDisabledEnabled[] = { {"disabled", 0}, {"enabled", 1} };
inline constexpr ::zhc::generic::ZclWriteLookup kAutoManual[] = { {"auto", 0}, {"manual", 1} };
inline constexpr ::zhc::generic::ZclWriteLookup kTouchlinkBroadcast[] = { {"do_not_send", 0}, {"send", 1} };
inline constexpr const char* kBrightnessCurveValues[] = { "linear", "gamma_1_5", "gamma_1_8" };
inline constexpr const char* kDisabledEnabledValues[] = { "disabled", "enabled" };
inline constexpr const char* kAutoManualValues[] = { "auto", "manual" };
inline constexpr const char* kTouchlinkBroadcastValues[] = { "do_not_send", "send" };
#define ZHC_SR_LOOKUP(a) a, sizeof(a) / sizeof(a[0])
// Rows of both the PIR and the MW.
inline constexpr ::zhc::generic::ZclAttrRow kMotionRows[] = {
    { 0x8806, "dimming_brightness_curve", 1, ZHC_SR_LOOKUP(kBrightnessCurves) },
    { 0x8903, "motion_sensor_lux_threshold" },
    { 0x8905, "motion_sensor_sensitivity" },
    { 0x890C, "brightness_module_enable", 1, ZHC_SR_LOOKUP(kDisabledEnabled) },
    { 0x8902, "light_on_time" },
    { 0x8908, "pwm_brightness_value" },
    { 0x8909, "pwm_output_percentage" },
    { 0x890A, "light_status_after_first_delay" },
    { 0x8901, "second_delay_time" },
    { 0x890B, "light_status_after_second_delay" },
    { 0x890D, "linearity_error_ratio_lux" },
    { 0x890E, "fixed_deviation_lux" },
};
inline constexpr ::zhc::generic::ZclAttrMap kMotionMap{ kMotionRows, sizeof(kMotionRows) / sizeof(kMotionRows[0]) };
inline constexpr FzConverter kFzMotionSettings = ::zhc::generic::zcl_attr_fz("genBasic", &kMotionMap);

// ── Pro remotes on 0xFF03 (W6-T7a, sunricher/_shared.cpp) ────────────
// z2m sunricher.ts: the raw 65283 frames of SR-ZG2836D5-Pro / SR-ZG9002K16-Pro / SR-ZG9002KR12-Pro (bytes[3] message
// type 1 press: bytes[6] 1 short_press / 2 double_press / 3 hold / 4 hold_released, button mask → action_buttons;
// type 3 rotation: clockwise / anti_clockwise (/ stop on the D5-Pro) _rotation + action_speed; anything else
// "unknown") and SR-ZG2856-Pro's sunricherRemote commandPress (same layout, k<n> buttons). action_buttons is
// published as JSON text (a list in z2m).
enum class ProRemote : std::uint8_t { D5Pro, K16Pro, KR12Pro, ZG2856Pro };
extern const ::zhc::FzConverter kFzProRemoteD5;
extern const ::zhc::FzConverter kFzProRemoteK16;
extern const ::zhc::FzConverter kFzProRemoteKR12;
extern const ::zhc::FzConverter kFzProRemote2856;

}  // namespace zhc::sunricher

// A genBasic writer `var` (numeric, or enum over `lookup`), manufacturer code `manu` (0 = none).
// Use inside a namespace.
#define SUNRICHER_WRITER_NUM(var, key, attr, type, manu) \
    constexpr ::zhc::generic::ZclWriteSpec var##Spec{ key, attr, type, manu, nullptr, 0 }; \
    constexpr TzConverter var = ::zhc::generic::zcl_write_tz("genBasic", 0x0000, &var##Spec);
#define SUNRICHER_WRITER_ENUM(var, key, attr, manu, lookup) \
    constexpr ::zhc::generic::ZclWriteSpec var##Spec{ key, attr, 0x20, manu, ZHC_SR_LOOKUP(lookup) }; \
    constexpr TzConverter var = ::zhc::generic::zcl_write_tz("genBasic", 0x0000, &var##Spec);
// The writers of kMotionRows.
#define SUNRICHER_MOTION_WRITERS(manu) \
    SUNRICHER_WRITER_ENUM(kTzCurve, "dimming_brightness_curve", 0x8806, manu, ::zhc::sunricher::kBrightnessCurves) \
    SUNRICHER_WRITER_NUM(kTzLuxThreshold, "motion_sensor_lux_threshold", 0x8903, 0x21, manu) \
    SUNRICHER_WRITER_NUM(kTzSensitivity, "motion_sensor_sensitivity", 0x8905, 0x20, manu) \
    SUNRICHER_WRITER_ENUM(kTzBrightnessModule, "brightness_module_enable", 0x890C, manu, \
                          ::zhc::sunricher::kDisabledEnabled) \
    SUNRICHER_WRITER_NUM(kTzLightOnTime, "light_on_time", 0x8902, 0x21, manu) \
    SUNRICHER_WRITER_NUM(kTzPwmBrightness, "pwm_brightness_value", 0x8908, 0x21, manu) \
    SUNRICHER_WRITER_NUM(kTzPwmOutput, "pwm_output_percentage", 0x8909, 0x20, manu) \
    SUNRICHER_WRITER_NUM(kTzStatusFirst, "light_status_after_first_delay", 0x890A, 0x20, manu) \
    SUNRICHER_WRITER_NUM(kTzSecondDelay, "second_delay_time", 0x8901, 0x21, manu) \
    SUNRICHER_WRITER_NUM(kTzStatusSecond, "light_status_after_second_delay", 0x890B, 0x20, manu) \
    SUNRICHER_WRITER_NUM(kTzLinearity, "linearity_error_ratio_lux", 0x890D, 0x21, manu) \
    SUNRICHER_WRITER_NUM(kTzFixedDeviation, "fixed_deviation_lux", 0x890E, 0x29, manu)
#define SUNRICHER_MOTION_TZ \
    &kTzCurve, &kTzLuxThreshold, &kTzSensitivity, &kTzBrightnessModule, &kTzLightOnTime, &kTzPwmBrightness, \
    &kTzPwmOutput, &kTzStatusFirst, &kTzSecondDelay, &kTzStatusSecond, &kTzLinearity, &kTzFixedDeviation
#define SUNRICHER_MOTION_SKIP \
    "dimming_brightness_curve", "motion_sensor_lux_threshold", "motion_sensor_sensitivity", \
    "brightness_module_enable", "light_on_time", "pwm_brightness_value", "pwm_output_percentage", \
    "light_status_after_first_delay", "second_delay_time", "light_status_after_second_delay", \
    "linearity_error_ratio_lux", "fixed_deviation_lux"
#define ZHC_SR_NUM(key, unit, desc, lo, hi) \
    {key, ExposeType::Numeric, Access::StateSet, unit, desc, nullptr, 0, ExposeCategory::Config, lo, hi, 0}
#define ZHC_SR_ENUM(key, desc, values) \
    {key, ExposeType::Enum, Access::StateSet, nullptr, desc, ZHC_SR_LOOKUP(values), ExposeCategory::Config}
#define SUNRICHER_MOTION_EXPOSES \
    ZHC_SR_ENUM("dimming_brightness_curve", "Dimming brightness curve. Options: linear, gamma 1.5, gamma 1.8.", \
                ::zhc::sunricher::kBrightnessCurveValues), \
    ZHC_SR_NUM("motion_sensor_lux_threshold", nullptr, "Daylight sensor lux threshold.", 0, 65535), \
    ZHC_SR_NUM("motion_sensor_sensitivity", nullptr, "Motion sensor sensitivity. 0 is highest, 15 is lowest.", 0, 15), \
    ZHC_SR_ENUM("brightness_module_enable", "Enable or disable the brightness module.", \
                ::zhc::sunricher::kDisabledEnabledValues), \
    ZHC_SR_NUM("light_on_time", "s", "Light on time (first delay).", 0, 65535), \
    ZHC_SR_NUM("pwm_brightness_value", "lux", "Brightness value for PWM output when motion is detected.", 0, 1000), \
    ZHC_SR_NUM("pwm_output_percentage", "%", "PWM output percentage when motion is detected.", 0, 254), \
    ZHC_SR_NUM("light_status_after_first_delay", "%", "Light status after the first delay expires.", 0, 254), \
    ZHC_SR_NUM("second_delay_time", "s", "Duration of the second delay after the first delay expires.", 0, 65535), \
    ZHC_SR_NUM("light_status_after_second_delay", "%", "Light status after the second delay expires.", 0, 254), \
    ZHC_SR_NUM("linearity_error_ratio_lux", nullptr, "Linearity error ratio coefficient for LUX measurement.", 100, \
               10000), \
    ZHC_SR_NUM("fixed_deviation_lux", nullptr, "Fixed deviation of LUX measurement.", -100, 100)
