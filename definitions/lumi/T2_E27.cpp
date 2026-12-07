// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara T2 RGB bulbs: T2_E27, white labels T2_GU10 / T2_E26.
// z2m-source: lumi.ts #T2_E27.
// lumiLight({colorTemp: true, color: true, colorTempRange: [111, 500]}) — on/off,
// brightness, color_temp, xy colour, lumi_bulb_interval (0xFF01; no lumi_basic),
// lumi_specific (0x00F7 heartbeat) — lumiPowerOnBehavior({off 0, on 1, reverse 2,
// restore 3}), lumiDimmingRangeMin / Max, lumiOffOnDuration / lumiOnOffDuration
// (genLevelCtrl, s x 10), lumiTransitionCurveCurvature (0x0528 float),
// lumiTransitionInitialBrightness (0x052C), lumiRGBEffect (0x051F u32 {off 0,
// breathing 1, candlelight 2, fading 3, flash 4}), lumiRGBEffectSpeed (0x0520 %).
// configure reads the settings (one attribute per read, as z2m).
// m.forcePowerSource Mains. Not ported: identify, effect_colors (a list of RGB colours).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
constexpr ::zhc::generic::ZclWriteLookup kEffectLut[] = {
    {"off", 0}, {"breathing", 1}, {"candlelight", 2}, {"fading", 3}, {"flash", 4}};
constexpr const char* kEffects[] = {"off", "breathing", "candlelight", "fading", "flash"};
constexpr ::zhc::lumi::LumiSetting kEffect{0x051F, 0x23, ::zhc::lumi::LumiSettingKind::Enum, 1, 0, kEffectLut,
                                           sizeof(kEffectLut) / sizeof(kEffectLut[0])};
constexpr TzConverter kTzRgbEffect = ::zhc::lumi::lumi_setting_tz("effect", &kEffect);
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // lumiLight: lumi_bulb_interval, no lumi_basic
    static constexpr std::array<const FzConverter*, 4> fz{{
        &::zhc::lumi::kFzLumiBulbInterval,
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettingRead,
        &::zhc::lumi::kFzLumiLightDurations,
    }};
    static constexpr std::array<const TzConverter*, 9> tz{{
        &::zhc::lumi::kTzLumiPowerOnBehaviorT2,
        &::zhc::lumi::kTzLumiDimmingRangeMin,
        &::zhc::lumi::kTzLumiDimmingRangeMax,
        &::zhc::lumi::kTzLumiOffOnDuration,
        &::zhc::lumi::kTzLumiOnOffDuration,
        &::zhc::lumi::kTzLumiTransitionCurveCurvature,
        &::zhc::lumi::kTzLumiTransitionInitialBrightness,
        &kTzRgbEffect,
        &::zhc::lumi::kTzLumiEffectSpeed,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<
    ::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=true,.color=true}, X>;
constexpr const char* kModels[] = { "lumi.light.agl001", "lumi.light.agl003", "lumi.light.agl005", "lumi.light.agl007" };
constexpr std::uint8_t kReadLumi[] = {0x15, 0x05, 0x16, 0x05, 0x1F, 0x05, 0x20, 0x05, 0x23, 0x05, 0x28, 0x05, 0x2C, 0x05};
constexpr std::uint8_t kReadLevel[] = {0x12, 0x00, 0x13, 0x00};
constexpr ConfigStep kConfigSteps[] = {
    ::zhc::lumi::lumi_read_step(kReadLumi + 0),
    ::zhc::lumi::lumi_read_step(kReadLumi + 2),
    ::zhc::lumi::lumi_read_step(kReadLumi + 4),
    ::zhc::lumi::lumi_read_step(kReadLumi + 6),
    ::zhc::lumi::lumi_read_step(kReadLumi + 8),
    ::zhc::lumi::lumi_read_step(kReadLumi + 10),
    ::zhc::lumi::lumi_read_step(kReadLumi + 12),
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadLevel, sizeof(kReadLevel), 0, 0},
};
}

constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 111, 500, 1},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorT2Values, std::size(::zhc::lumi::kLumiPowerOnBehaviorT2Values),
     ExposeCategory::Config},
    ::zhc::lumi::kLumiExposeDimmingRangeMin,
    ::zhc::lumi::kLumiExposeDimmingRangeMax,
    ::zhc::lumi::kLumiExposeOffOnDuration,
    ::zhc::lumi::kLumiExposeOnOffDuration,
    ::zhc::lumi::kLumiExposeTransitionCurveCurvature,
    ::zhc::lumi::kLumiExposeTransitionInitialBrightness,
    {"effect", ExposeType::Enum, Access::StateSet, nullptr, "RGB dynamic effect type", kEffects, std::size(kEffects)},
    ::zhc::lumi::kLumiExposeEffectSpeed,
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Aqara", "T2_GU10"}, {"Aqara", "T2_E26"},
};

extern const PreparedDefinition kDefT2_E27{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="T2_E27",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels,.white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .config_steps=kConfigSteps,.config_steps_count=sizeof(kConfigSteps)/sizeof(kConfigSteps[0]),
    .power_source_override = 0x01,   // m.forcePowerSource: Mains (single phase)
};
}
