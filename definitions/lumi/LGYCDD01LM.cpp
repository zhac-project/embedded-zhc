// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara LGYCDD01LM LED strip T1 (white label RLS-K01D).
// z2m-source: lumi.ts #LGYCDD01LM.
// lumiLight({colorTemp: true, color: {modes: ["xy"]}, colorTempRange: [153, 370]}) —
// on/off, brightness, color_temp, xy colour, lumi_bulb_interval (0xFF01; no
// lumi_basic), lumi_specific (0x00F7 heartbeat) — lumiPowerOnBehavior({on 0,
// previous 1, off 2}), lumiDimmingRangeMin / Max, lumiOnOffDuration /
// lumiOffOnDuration (genLevelCtrl, s x 10), length (0x051B, m x 5), audio (0x051C),
// audio_sensitivity (0x051E), audio_effect (0x051D u32), lumiRGBEffect (0x051F u32),
// lumiRGBEffectSpeed (0x0520). configure reads the settings, one attribute per read as
// z2m. m.forcePowerSource Mains.
// Not ported: identify, effect_segments (z2m sizes its bit mask from the strip length in
// the device's stored state, which a stateless converter cannot read), effect_colors /
// segment_colors (lists of RGB colours).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
using ::zhc::generic::ZclWriteLookup;
constexpr ZclWriteLookup kAudioSensitivityLut[] = {{"low", 0}, {"high", 2}};
constexpr ZclWriteLookup kAudioEffectLut[] = {{"random", 0}, {"blink", 1}, {"rainbow", 2}, {"wave", 3}};
constexpr ZclWriteLookup kEffectLut[] = {{"breathing", 0}, {"rainbow1", 1}, {"chasing", 2}, {"flash", 3},
                                         {"hopping", 4},   {"rainbow2", 5}, {"flicker", 6}, {"dash", 7}};
constexpr const char* kAudioSensitivities[] = {"low", "high"};
constexpr const char* kAudioEffects[] = {"random", "blink", "rainbow", "wave"};
constexpr const char* kEffects[] = {"breathing", "rainbow1", "chasing", "flash", "hopping", "rainbow2", "flicker", "dash"};
constexpr LumiSetting kLength{0x051B, 0x20, LumiSettingKind::Numeric, 1, 0, nullptr, 0, 5};
constexpr LumiSetting kAudio{0x051C, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kAudioSensitivity{0x051E, 0x20, LumiSettingKind::Enum, 1, 0, kAudioSensitivityLut,
                                        sizeof(kAudioSensitivityLut) / sizeof(kAudioSensitivityLut[0])};
constexpr LumiSetting kAudioEffect{0x051D, 0x23, LumiSettingKind::Enum, 1, 0, kAudioEffectLut,
                                   sizeof(kAudioEffectLut) / sizeof(kAudioEffectLut[0])};
constexpr LumiSetting kEffect{0x051F, 0x23, LumiSettingKind::Enum, 1, 0, kEffectLut,
                              sizeof(kEffectLut) / sizeof(kEffectLut[0])};
constexpr TzConverter kTzLength = ::zhc::lumi::lumi_setting_tz("length", &kLength);
constexpr TzConverter kTzAudio = ::zhc::lumi::lumi_setting_tz("audio", &kAudio);
constexpr TzConverter kTzAudioSensitivity = ::zhc::lumi::lumi_setting_tz("audio_sensitivity", &kAudioSensitivity);
constexpr TzConverter kTzAudioEffect = ::zhc::lumi::lumi_setting_tz("audio_effect", &kAudioEffect);
constexpr TzConverter kTzRgbEffect = ::zhc::lumi::lumi_setting_tz("effect", &kEffect);
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // lumiLight: lumi_bulb_interval, no lumi_basic
    static constexpr std::array<const FzConverter*, 5> fz{{
        &::zhc::lumi::kFzLumiBulbInterval,
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettings,      // power_on_behavior
        &::zhc::lumi::kFzLumiSettingRead,   // the LumiSetting writers below
        &::zhc::lumi::kFzLumiLightDurations,
    }};
    static constexpr std::array<const TzConverter*, 11> tz{{
        &::zhc::lumi::kTzLumiPowerOnBehaviorLight,
        &::zhc::lumi::kTzLumiDimmingRangeMin,
        &::zhc::lumi::kTzLumiDimmingRangeMax,
        &::zhc::lumi::kTzLumiOnOffDuration,
        &::zhc::lumi::kTzLumiOffOnDuration,
        &kTzLength,
        &kTzAudio,
        &kTzAudioSensitivity,
        &kTzAudioEffect,
        &kTzRgbEffect,
        &::zhc::lumi::kTzLumiEffectSpeed,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<
    ::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=true,.color=true}, X>;
constexpr const char* kModels[] = { "lumi.light.acn132" };
constexpr std::uint8_t kReadLumi[] = {0x15, 0x05, 0x16, 0x05, 0x17, 0x05, 0x1B, 0x05, 0x1C, 0x05, 0x1D, 0x05,
                                      0x1E, 0x05, 0x1F, 0x05, 0x20, 0x05, 0x23, 0x05, 0x27, 0x05, 0x30, 0x05};
constexpr std::uint8_t kReadLevel[] = {0x12, 0x00, 0x13, 0x00};
constexpr ConfigStep kConfigSteps[] = {
    ::zhc::lumi::lumi_read_step(kReadLumi + 0),
    ::zhc::lumi::lumi_read_step(kReadLumi + 2),
    ::zhc::lumi::lumi_read_step(kReadLumi + 4),
    ::zhc::lumi::lumi_read_step(kReadLumi + 6),
    ::zhc::lumi::lumi_read_step(kReadLumi + 8),
    ::zhc::lumi::lumi_read_step(kReadLumi + 10),
    ::zhc::lumi::lumi_read_step(kReadLumi + 12),
    ::zhc::lumi::lumi_read_step(kReadLumi + 14),
    ::zhc::lumi::lumi_read_step(kReadLumi + 16),
    ::zhc::lumi::lumi_read_step(kReadLumi + 18),
    ::zhc::lumi::lumi_read_step(kReadLumi + 20),
    ::zhc::lumi::lumi_read_step(kReadLumi + 22),
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadLevel, sizeof(kReadLevel), 0, 0},
};
}

constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorLightValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorLightValues),
     ExposeCategory::Config},
    ::zhc::lumi::kLumiExposeDimmingRangeMin,
    ::zhc::lumi::kLumiExposeDimmingRangeMax,
    ::zhc::lumi::kLumiExposeOnOffDuration,
    ::zhc::lumi::kLumiExposeOffOnDuration,
    {"length", ExposeType::Numeric, Access::StateSet, "m", "LED strip length (5 x 20cm segments per meter)", nullptr, 0,
     ExposeCategory::Config, 1, 10},
    {"audio", ExposeType::Binary, Access::StateSet, nullptr, "Audio sync mode", nullptr, 0},
    {"audio_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Audio sync sensitivity", kAudioSensitivities,
     std::size(kAudioSensitivities)},
    {"audio_effect", ExposeType::Enum, Access::StateSet, nullptr, "Audio effect", kAudioEffects, std::size(kAudioEffects)},
    {"effect", ExposeType::Enum, Access::StateSet, nullptr, "RGB dynamic effect type", kEffects, std::size(kEffects)},
    ::zhc::lumi::kLumiExposeEffectSpeed,
};
constexpr WhiteLabel kWhiteLabels_LGYCDD01LM[] = {
    {"Aqara","RLS-K01D"},
};

extern const PreparedDefinition kDefLGYCDD01LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="LGYCDD01LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_LGYCDD01LM, .white_labels_count=sizeof(kWhiteLabels_LGYCDD01LM)/sizeof(kWhiteLabels_LGYCDD01LM[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .config_steps=kConfigSteps,.config_steps_count=sizeof(kConfigSteps)/sizeof(kConfigSteps[0]),
    .power_source_override = 0x01,   // m.forcePowerSource: Mains (single phase)
};
}
