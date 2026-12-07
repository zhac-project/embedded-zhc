// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara TDL01LM Spotlight T3 (white labels MZSD11LM, MZSD12LM, MZTD11LM).
// z2m-source: lumi.ts #TDL01LM (lumi.light.acn128)
//
// z2m: the SSWQDYH02 stack — lumiLight({colorTemp: true, colorTempRange: [166, 370],
// powerOutageMemory: "enum", levelConfig: {features: [on_transition_time,
// off_transition_time, on_level]}}) + m.numeric min_brightness (0xFCC0 0x0515,
// 0-99 %) / max_brightness (0x0516, 1-100 %). No lumi_basic (lumi_bulb_interval
// instead); level_config features as flat keys (W3 ruling).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"

namespace zhc::devices::lumi {
namespace {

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

constexpr const char* kModels[] = { "lumi.light.acn128" };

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
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorLightValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorLightValues),
     ExposeCategory::Config},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, "%", "Minimum brightness level", nullptr, 0,
     ExposeCategory::State, 0, 99},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, "%", "Maximum brightness level", nullptr, 0,
     ExposeCategory::State, 1, 100},
};

constexpr WhiteLabel kWhiteLabels_TDL01LM[] = {
    {"Aqara","MZSD11LM"},
    {"Aqara","MZSD12LM"},
    {"Aqara","MZTD11LM"},
};

}  // namespace

extern const PreparedDefinition kDefTDL01LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TDL01LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TDL01LM, .white_labels_count=sizeof(kWhiteLabels_TDL01LM)/sizeof(kWhiteLabels_TDL01LM[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};

}  // namespace zhc::devices::lumi
