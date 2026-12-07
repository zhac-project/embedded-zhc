// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara SSWQDYH02 Spotlight V1 (z2m v26.92.0 parity, added v26.81.0).
// z2m-source: lumi.ts #SSWQDYH02 (lumi.light.acn036)
//
// z2m: lumiLight({colorTemp: true, colorTempRange: [166, 370], powerOutageMemory:
// "enum", levelConfig: {features: [on_transition_time, off_transition_time,
// on_level]}}) — on/off, brightness, color_temp, lumi_bulb_interval (0xFF01, no
// lumi_basic), lumi_specific (0x00F7 heartbeat), power_on_behavior (0xFCC0 0x0517
// {on 0, previous 1, off 2}) and the level_config features as flat keys (W3
// ruling) — plus m.numeric min_brightness (0x0515, 0-99 %) and max_brightness
// (0x0516, 1-100 %). Upstream folds three white labels into this definition:
// ZNSD01LM / ZNSD02LM / ZNSD03LM.
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"

namespace zhc::devices::lumi {
namespace {

// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // lumiLight: lumi_bulb_interval, no lumi_basic
    static constexpr std::array<const FzConverter*, 5> fz{{
        &::zhc::lumi::kFzLumiBulbInterval,
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettings,      // power_on_behavior read-back
        &::zhc::lumi::kFzLumiSettingRead,   // min / max_brightness
        &::zhc::generic::kFzLevelConfig,
    }};
    static constexpr std::array<const TzConverter*, 4> tz{{
        &::zhc::lumi::kTzLumiPowerOnBehaviorLight,
        &::zhc::lumi::kTzLumiMinBrightness,
        &::zhc::lumi::kTzLumiMaxBrightness,
        &::zhc::generic::kTzLevelConfig,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{
        .level      = true,
        .color_temp = true,
    }, X>;

constexpr const char* kZigbeeModels[] = { "lumi.light.acn036" };

constexpr Expose kExposes[] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, "Light state",         nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness",          nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", "Colour temperature",  nullptr, 0,
     ExposeCategory::State, 166, 370, 1},
    {"on_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
     "Seconds taken to move the current level from the minimum level to the maximum level when an On command is "
     "received", nullptr, 0},
    {"off_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
     "Seconds taken to move the current level from the maximum level to the minimum level when an Off command is "
     "received", nullptr, 0},
    {"on_level", ExposeType::Numeric, Access::StateSet, nullptr,
     "Specifies the level that shall be applied, when an on/toggle command causes the light to turn on.", nullptr, 0,
     ExposeCategory::State, 1, 254},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorLightValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorLightValues),
     ExposeCategory::Config},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, "%", "Minimum brightness level", nullptr, 0,
     ExposeCategory::State, 0, 99},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, "%", "Maximum brightness level", nullptr, 0,
     ExposeCategory::State, 1, 100},
};

constexpr WhiteLabel kWhiteLabels[] = {
    {"Aqara", "ZNSD01LM"},
    {"Aqara", "ZNSD02LM"},
    {"Aqara", "ZNSD03LM"},
};

}  // namespace

extern const PreparedDefinition kDef_SSWQDYH02{
    .zigbee_models=kZigbeeModels,.zigbee_models_count=sizeof(kZigbeeModels)/sizeof(kZigbeeModels[0]),
    .model               = "SSWQDYH02",
    .vendor              = "Aqara",
    .meta                = nullptr,
    .exposes             = kExposes,
    .exposes_count       = sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels        = kWhiteLabels,
    .white_labels_count  = sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee         = FX::fz_list,
    .from_zigbee_count   = FX::fz_count,
    .to_zigbee           = FX::tz_list,
    .to_zigbee_count     = FX::tz_count,
    .configure           = nullptr,
    .on_event            = nullptr,
};

}  // namespace zhc::devices::lumi
