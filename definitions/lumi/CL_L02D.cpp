// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara CL-L02D ceiling light T1M (lumi.light.acn032; acn031 is z2m's white
// label HCXDD12LM).
// z2m-source: lumi.ts #CL-L02D.
// m.deviceEndpoints {white: 1, rgb: 2}: lumiLight({colorTemp, endpointNames: [white]})
// and lumiLight({colorTemp, color xy, endpointNames: [rgb]}) — state / brightness /
// color_temp per endpoint, color_x_rgb / color_y_rgb, lumi_specific (0x00F7 heartbeat)
// — lumiPowerOnBehavior({on 0, previous 1, off 2}), lumiDimmingRangeMin / Max,
// lumiOnOffDuration / lumiOffOnDuration (genLevelCtrl on endpoint 1, s x 10),
// lumiT1MEffect (0x051F u32, write only), lumiRGBEffectSpeed (0x0520). The device's
// settings are unsuffixed (endpoint_skip_keys). configure reads the settings (one
// attribute per read, as z2m). m.forcePowerSource Mains.
// Not ported: identify, effect_colors / segment_colors (lists of RGB colours);
// lumi_bulb_interval (0xFF01) publishes z2m's unsuffixed, unexposed state, left out.
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
constexpr ::zhc::generic::ZclWriteLookup kEffectLut[] = {
    {"flow1", 0}, {"flow2", 1}, {"fading", 2}, {"hopping", 3}, {"breathing", 4}, {"rolling", 5}};
constexpr const char* kEffects[] = {"flow1", "flow2", "fading", "hopping", "breathing", "rolling"};
constexpr ::zhc::generic::ZclWriteSpec kEffectSpec{"effect", 0x051F, 0x23, 0x115F, kEffectLut,
                                                   sizeof(kEffectLut) / sizeof(kEffectLut[0])};
constexpr TzConverter kTzT1MEffect = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kEffectSpec);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,               // color_temp and x / y
    &::zhc::lumi::kFzLumiHeartbeat,
    &::zhc::lumi::kFzLumiSettings,           // power_on_behavior
    &::zhc::lumi::kFzLumiSettingRead,        // dimming range, effect_speed
    &::zhc::lumi::kFzLumiLightDurations,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::lumi::kTzLumiPowerOnBehaviorLight,
    &::zhc::lumi::kTzLumiDimmingRangeMin,
    &::zhc::lumi::kTzLumiDimmingRangeMax,
    &::zhc::lumi::kTzLumiOnOffDuration,
    &::zhc::lumi::kTzLumiOffOnDuration,
    &kTzT1MEffect,
    &::zhc::lumi::kTzLumiEffectSpeed,
};
constexpr const char* kModels[] = { "lumi.light.acn032", "lumi.light.acn031" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"white", 1}, {"rgb", 2} };
constexpr const char* kSkip[] = {
    "power_on_behavior", "dimming_range_minimum", "dimming_range_maximum", "on_off_duration", "off_on_duration",
    "effect_speed",
};
constexpr std::uint8_t kReadLumi[] = {0x15, 0x05, 0x16, 0x05, 0x1F, 0x05, 0x20, 0x05, 0x22, 0x05, 0x23, 0x05};
constexpr std::uint8_t kReadLevel[] = {0x12, 0x00, 0x13, 0x00};
constexpr ConfigStep kConfigSteps[] = {
    ::zhc::lumi::lumi_read_step(kReadLumi + 0),
    ::zhc::lumi::lumi_read_step(kReadLumi + 2),
    ::zhc::lumi::lumi_read_step(kReadLumi + 4),
    ::zhc::lumi::lumi_read_step(kReadLumi + 6),
    ::zhc::lumi::lumi_read_step(kReadLumi + 8),
    ::zhc::lumi::lumi_read_step(kReadLumi + 10),
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadLevel, sizeof(kReadLevel), 0, 0},
};
}

constexpr Expose kExposes[] = {
    {"state_white", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_white", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254},
    {"color_temp_white", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"state_rgb", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_rgb", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254},
    {"color_temp_rgb", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"color_x_rgb", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y_rgb", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorLightValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorLightValues),
     ExposeCategory::Config},
    ::zhc::lumi::kLumiExposeDimmingRangeMin,
    ::zhc::lumi::kLumiExposeDimmingRangeMax,
    ::zhc::lumi::kLumiExposeOnOffDuration,
    ::zhc::lumi::kLumiExposeOffOnDuration,
    {"effect", ExposeType::Enum, Access::Set, nullptr, "RGB dynamic effect type", kEffects, std::size(kEffects),
     ExposeCategory::Config},
    ::zhc::lumi::kLumiExposeEffectSpeed,
};

extern const PreparedDefinition kDefCL_L02D{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="CL-L02D",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=kConfigSteps,.config_steps_count=sizeof(kConfigSteps)/sizeof(kConfigSteps[0]),
    .endpoint_map=kEndpoints,.endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip,.endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .power_source_override = 0x01,   // m.forcePowerSource: Mains (single phase)
};
}
