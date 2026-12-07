// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara QBKG26LM smart wall switch D1 (with neutral, triple rocker).
// z2m-source: lumi.ts #QBKG26LM (lumi.switch.n3acn3).
// z2m endpoint map {left: 1, center: 2, right: 3}; power from genAnalogInput
// (lumi_power), the rest from lumi_specific, the rockers from
// genMultistateInput on 41-43 / 51-53 / 61.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_left"}, {2,"state_center"}, {3,"state_right"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 5> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiSettings,
        &::zhc::lumi::kFzLumiSwitchActionLCR,   // lumi_action_multistate
        &::zhc::lumi::kFzLumiPowerAnalog,       // lumi_power
    }};
    static constexpr std::array<const TzConverter*, 7> tz{{
        &::zhc::lumi::kTzLumiStateLeft,
        &::zhc::lumi::kTzLumiStateCenter,
        &::zhc::lumi::kTzLumiStateRight3,
        &::zhc::lumi::kTzLumiOperationModeLeft,
        &::zhc::lumi::kTzLumiOperationModeCenter,
        &::zhc::lumi::kTzLumiOperationModeRight3,
        &::zhc::lumi::kTzLumiFlipIndicatorLight,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.n3acn3" };
}

constexpr Expose kExposes[] = {
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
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
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiSwitchActionsLCR,
     std::size(::zhc::lumi::kLumiSwitchActionsLCR)},
};

extern const PreparedDefinition kDefQBKG26LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="QBKG26LM",.vendor="Xiaomi",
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
