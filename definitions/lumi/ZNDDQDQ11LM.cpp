// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara T1 light strip controllers ZNDDQDQ11LM (lumi.dimmer.acn003),
// ZNDDQDQ12LM (lumi.dimmer.acn004) and ZNDDQDQ13LM (lumi.dimmer.acn005): one
// z2m definition each, the same extends.
// z2m-source: lumi.ts #ZNDDQDQ11LM, #ZNDDQDQ12LM, #ZNDDQDQ13LM.
// lumiLight({colorTemp: true, colorTempRange: [154, 370], color: false,
// powerOutageMemory: "enum"}) — on/off, brightness, color_temp, lumi_bulb_interval
// (0xFF01; no lumi_basic), lumi_specific (0x00F7 heartbeat), power_on_behavior
// (0x0517 {on, previous, off}) — lumiDimmingRangeMin / Max, lumiOffOnDuration /
// lumiOnOffDuration (genLevelCtrl 0x0012 / 0x0013, s x 10) and
// lumiTransitionCurveCurvature (0x0528 float). m.forcePowerSource Mains.
// Not ported: identify.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // lumiLight: lumi_bulb_interval, no lumi_basic
    static constexpr std::array<const FzConverter*, 5> fz{{
        &::zhc::lumi::kFzLumiBulbInterval,
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettings,      // power_on_behavior
        &::zhc::lumi::kFzLumiSettingRead,   // dimming range, curvature
        &::zhc::lumi::kFzLumiLightDurations,
    }};
    static constexpr std::array<const TzConverter*, 6> tz{{
        &::zhc::lumi::kTzLumiPowerOnBehaviorLight,
        &::zhc::lumi::kTzLumiDimmingRangeMin,
        &::zhc::lumi::kTzLumiDimmingRangeMax,
        &::zhc::lumi::kTzLumiOffOnDuration,
        &::zhc::lumi::kTzLumiOnOffDuration,
        &::zhc::lumi::kTzLumiTransitionCurveCurvature,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=true}, X>;
constexpr const char* kModels11[] = { "lumi.dimmer.acn003" };
constexpr const char* kModels12[] = { "lumi.dimmer.acn004" };
constexpr const char* kModels13[] = { "lumi.dimmer.acn005" };

constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 154, 370, 1},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorLightValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorLightValues),
     ExposeCategory::Config},
    ::zhc::lumi::kLumiExposeDimmingRangeMin,
    ::zhc::lumi::kLumiExposeDimmingRangeMax,
    ::zhc::lumi::kLumiExposeOffOnDuration,
    ::zhc::lumi::kLumiExposeOnOffDuration,
    ::zhc::lumi::kLumiExposeTransitionCurveCurvature,
};
}  // namespace

extern const PreparedDefinition kDefZNDDQDQ11LM{
    .zigbee_models=kModels11,.zigbee_models_count=sizeof(kModels11)/sizeof(kModels11[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNDDQDQ11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .power_source_override = 0x01,   // m.forcePowerSource: Mains (single phase)
};
extern const PreparedDefinition kDefZNDDQDQ12LM{
    .zigbee_models=kModels12,.zigbee_models_count=sizeof(kModels12)/sizeof(kModels12[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNDDQDQ12LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .power_source_override = 0x01,   // m.forcePowerSource: Mains (single phase)
};
extern const PreparedDefinition kDefZNDDQDQ13LM{
    .zigbee_models=kModels13,.zigbee_models_count=sizeof(kModels13)/sizeof(kModels13[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNDDQDQ13LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .power_source_override = 0x01,   // m.forcePowerSource: Mains (single phase)
};
}
