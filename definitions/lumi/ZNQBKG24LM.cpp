// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNQBKG24LM smart wall switch H1M (with neutral, single rocker).
// z2m-source: lumi.ts #ZNQBKG24LM (lumi.switch.acn029).
// Was resolved by QBKG40LM. fz.on_off, lumi_power (genAnalogInput), the rocker
// from lumi_action_multistate (no buttonLookup), lumi_specific (0x00F7: energy,
// voltage; settings read back); lumiPreventReset. No configure in z2m.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state"}}; static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 5> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiSettings,
        &::zhc::lumi::kFzLumiSwitchAction,   // lumi_action_multistate
        &::zhc::lumi::kFzLumiPowerAnalog,    // lumi_power
    }};
    static constexpr std::array<const TzConverter*, 2> tz{{
        &::zhc::lumi::kTzLumiOperationMode,          // lumi_switch_operation_mode_opple
        &::zhc::lumi::kTzLumiFlipIndicatorLight,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.acn029" };
}

constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiSwitchActionsSingleDouble,
     std::size(::zhc::lumi::kLumiSwitchActionsSingleDouble)},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
};

extern const PreparedDefinition kDefZNQBKG24LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNQBKG24LM",.vendor="Aqara",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}
