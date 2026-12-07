// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara QBKG25LM smart wall switch D1 (no neutral, triple rocker).
// z2m-source: lumi.ts #QBKG25LM (lumi.switch.l3acn3).
// z2m endpoint map {left: 1, center: 2, right: 3}; the rockers on 41 / 42 / 43
// (and 51-53 / 61 for several at once), genMultistateInput.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_left"},{2,"state_center"},{3,"state_right"}}; static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr std::array<const FzConverter*, 4> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiSettings,
        &::zhc::lumi::kFzLumiSwitchActionLCR,   // lumi_action_multistate
    }};
    static constexpr std::array<const TzConverter*, 8> tz{{
        &::zhc::lumi::kTzLumiStateLeft,
        &::zhc::lumi::kTzLumiStateCenter,
        &::zhc::lumi::kTzLumiStateRight3,
        &::zhc::lumi::kTzLumiOperationModeLeft,
        &::zhc::lumi::kTzLumiOperationModeCenter,
        &::zhc::lumi::kTzLumiOperationModeRight3,
        &::zhc::lumi::kTzLumiModeSwitch,
        &::zhc::lumi::kTzLumiFlipIndicatorLight,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.l3acn3" };
}

// z2m lists the actions as left_single etc.; its converter publishes
// single_left etc., which is what the option list carries here.
constexpr Expose kExposes[] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode_left", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for left button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"operation_mode_center", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for center button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"operation_mode_right", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for right button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    ::zhc::lumi::kLumiExposeModeSwitch,
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiSwitchActionsLCR,
     std::size(::zhc::lumi::kLumiSwitchActionsLCR)},
};

extern const PreparedDefinition kDefQBKG25LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="QBKG25LM",.vendor="Xiaomi",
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
