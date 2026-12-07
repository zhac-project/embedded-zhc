// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara QBKG24LM smart wall switch D1 (with neutral, double rocker).
// z2m-source: lumi.ts #QBKG24LM (lumi.switch.b2nacn02).
// z2m endpoint map {left: 1, right: 2, system: 1}. Power from genAnalogInput
// (lumi_power), energy from the MI struct (lumi_basic) or the 0x00F7
// heartbeat (lumi_specific), the rockers from genMultistateInput on 5 / 6 / 7.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_left"},{2,"state_right"}}; static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory's tz bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr std::array<const TzConverter*, 4> tz{{
        &::zhc::lumi::kTzLumiStateLeft,
        &::zhc::lumi::kTzLumiStateRight,
        &::zhc::lumi::kTzLumiOperationModeBasicLeft,
        &::zhc::lumi::kTzLumiOperationModeBasicRight,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
// The factory's fz with lumi_basic's energy tag.
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasicEnergy,
    &FX::kFzOnOffBound,
    &::zhc::lumi::kFzLumiSwitchActionLR5,   // lumi_action_multistate
    &::zhc::lumi::kFzLumiPowerAnalog,       // lumi_power
    &::zhc::lumi::kFzLumiHeartbeat,         // lumi_specific
    &::zhc::lumi::kFzLumiPreventReset,
    &::zhc::lumi::kFzLumiOperationMode,
};
constexpr const char* kModels[] = { "lumi.switch.b2nacn02" };
// z2m QBKG24LM offers each rocker its own relay or decoupled.
constexpr const char* kLeftValues[]  = {"control_left_relay", "decoupled"};
constexpr const char* kRightValues[] = {"control_right_relay", "decoupled"};
constexpr const char* kActions[] = {"hold_left", "single_left", "double_left", "single_right", "double_right",
                                    "single_both", "double_both"};
}

constexpr Expose kExposes[] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposePower,
    {"operation_mode_left", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for left button",
     kLeftValues, std::size(kLeftValues), ExposeCategory::Config},
    {"operation_mode_right", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for right button",
     kRightValues, std::size(kRightValues), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
};

extern const PreparedDefinition kDefQBKG24LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="QBKG24LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}
