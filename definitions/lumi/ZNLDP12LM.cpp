// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNLDP12LM light bulb (CT).
// z2m-source: lumi.ts #ZNLDP12LM (lumi.light.aqcn02).
// lumiLight({colorTemp: true, powerOutageMemory: "light"}): on/off, brightness,
// color_temp (153-370 mired), lumi_bulb_interval (0xFF01: state / brightness /
// color_temp; no lumi_basic), lumi_specific (0x00F7 heartbeat) and power_outage_memory
// written to genBasic 0xFF19 (lumi_light_power_outage_memory: no read-back in z2m).
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // lumiLight: lumi_bulb_interval, no lumi_basic
    static constexpr std::array<const FzConverter*, 2> fz{{
        &::zhc::lumi::kFzLumiBulbInterval,
        &::zhc::lumi::kFzLumiHeartbeat,
    }};
    static constexpr std::array<const TzConverter*, 1> tz{{
        &::zhc::lumi::kTzLumiLightPowerOutageMemory,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=true}, X>;
constexpr const char* kModels[] = { "lumi.light.aqcn02" };   // cwopcn01 is z2m XDD11LM (XDD11LM.cpp)
}

constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
};

extern const PreparedDefinition kDefZNLDP12LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNLDP12LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}
