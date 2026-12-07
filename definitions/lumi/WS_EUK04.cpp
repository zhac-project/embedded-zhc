// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WS-EUK04 smart wall switch H1 EU (with neutral, double rocker).
// z2m-source: lumi.ts #WS-EUK04 (lumi.switch.n2aeu1)
// z2m endpoint map {left: 1, right: 2}. power from genAnalogInput (lumi_power)
// and the 0x00F7 heartbeat, energy from the heartbeat; the rockers from
// genMultistateInput on 41 / 42 / 51; settings written and read back.
// lumi.switch.l0acn1 (z2m DLKZMK12LM, a single switch module) moved to SSM-U02.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_left"},{2,"state_right"}}; static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 5> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiSettings,
        &::zhc::lumi::kFzLumiSwitchActionLR,   // lumi_action_multistate
        &::zhc::lumi::kFzLumiPowerAnalog,      // lumi_power
    }};
    static constexpr std::array<const TzConverter*, 5> tz{{
        &::zhc::lumi::kTzLumiStateLeft,
        &::zhc::lumi::kTzLumiStateRight,
        &::zhc::lumi::kTzLumiOperationModeLeft,
        &::zhc::lumi::kTzLumiOperationModeRight2,
        &::zhc::lumi::kTzLumiFlipIndicatorLight,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.n2aeu1" };
}

constexpr Expose kExposes[] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode_left", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for left button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"operation_mode_right", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for right button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiSwitchActionsLR,
     std::size(::zhc::lumi::kLumiSwitchActionsLR)},
};

extern const PreparedDefinition kDefWSEUK04{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="WS-EUK04",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    // z2m: manuSpecificLumi mode (0x0009) = 1, "event", at configure.
    .config_steps = ::zhc::lumi::kConfigStepsLumiEventMode,
    .config_steps_count = std::size(::zhc::lumi::kConfigStepsLumiEventMode),
};
}
