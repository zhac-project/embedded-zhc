// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara Opple ceiling lights XDD11LM (MX960, lumi.light.cwopcn01) and XDD12LM
// (MX650, lumi.light.cwopcn02). Both sat on ZNLDP12LM / ZNLDP13LM, whose
// power_outage_memory differs from theirs. (cwopcn03, z2m XDD13LM, is ZNLDP14LM here.)
// z2m-source: lumi.ts #XDD11LM, #XDD12LM.
// lumiLight({colorTemp: true, powerOutageMemory: "switch"}): on/off, brightness,
// color_temp, lumi_bulb_interval (0xFF01; no
// lumi_basic), lumi_specific (0x00F7 heartbeat) and power_outage_memory (0xFCC0 0x0201,
// read back). Not ported: meta turnsOffAtBrightness1 (the hub has no such option).
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // lumiLight: lumi_bulb_interval, no lumi_basic
    static constexpr std::array<const FzConverter*, 3> fz{{
        &::zhc::lumi::kFzLumiBulbInterval,
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettings,   // power_outage_memory
    }};
    static constexpr std::array<const TzConverter*, 1> tz{{
        &::zhc::lumi::kTzLumiPowerOutageMemory,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=true}, X>;
constexpr const char* kModels11[] = { "lumi.light.cwopcn01" };
constexpr const char* kModels12[] = { "lumi.light.cwopcn02" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
};
}  // namespace

extern const PreparedDefinition kDefXDD11LM{
    .zigbee_models=kModels11,.zigbee_models_count=sizeof(kModels11)/sizeof(kModels11[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="XDD11LM",.vendor="Aqara",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
extern const PreparedDefinition kDefXDD12LM{
    .zigbee_models=kModels12,.zigbee_models_count=sizeof(kModels12)/sizeof(kModels12[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="XDD12LM",.vendor="Aqara",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}  // namespace zhc::devices::lumi
