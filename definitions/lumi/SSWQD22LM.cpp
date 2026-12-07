// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara SSWQD22LM Spotlight T2 Pro dimmable CCT light.
// z2m-source: lumi.ts #SSWQD22LM
//
// z2m: lumiLight({color: false, colorTemp: true, colorTempRange: [166, 370],
// levelConfig: {features: [on_transition_time, off_transition_time, on_level]}}) —
// on/off, brightness, color_temp, lumi_bulb_interval (0xFF01; no lumi_basic),
// lumi_specific (0x00F7 heartbeat) and the level_config features as flat keys (W3
// ruling: fz / tz.level_config on genLevelCtrl) — plus m.numeric min_brightness
// (0xFCC0 0x0515, 0-99 %) and max_brightness (0x0516, 1-100 %).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // lumiLight: lumi_bulb_interval, no lumi_basic
    static constexpr std::array<const FzConverter*, 4> fz{{
        &::zhc::lumi::kFzLumiBulbInterval,
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettingRead,   // min / max_brightness
        &::zhc::generic::kFzLevelConfig,
    }};
    static constexpr std::array<const TzConverter*, 3> tz{{
        &::zhc::lumi::kTzLumiMinBrightness,
        &::zhc::lumi::kTzLumiMaxBrightness,
        &::zhc::generic::kTzLevelConfig,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{
        .level      = true,
        .color_temp = true,
    }, X>;
constexpr const char* kZigbeeModels[] = { "lumi.light.acn040" };
}  // namespace

constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 166, 370, 1},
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
    {"min_brightness", ExposeType::Numeric, Access::StateSet, "%", "Minimum brightness level", nullptr, 0,
     ExposeCategory::State, 0, 99},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, "%", "Maximum brightness level", nullptr, 0,
     ExposeCategory::State, 1, 100},
};

constexpr WhiteLabel kWhiteLabels[] = {
    {"Aqara", "ZNSD07LM"}, {"Aqara", "ZNSD08LM"}, {"Aqara", "ZNSD09LM"}, {"Aqara", "ZNSD10LM"},
};

extern const PreparedDefinition kDefSSWQD22LM{
    .zigbee_models=kZigbeeModels,.zigbee_models_count=sizeof(kZigbeeModels)/sizeof(kZigbeeModels[0]),
    .model="SSWQD22LM",.vendor="Xiaomi",
    .meta=nullptr,
    .exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels,.white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}  // namespace zhc::devices::lumi
