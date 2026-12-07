// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara QBKG12LM 2-gang wall switch (L+N).
// z2m-source: lumi.ts #QBKG12LM (lumi.ctrl_ln2).
// z2m endpoint map {left: 1, right: 2, system: 1}. Rocker presses come as
// genOnOff on 4 / 5 / 6 (lumi_action) or genMultistateInput on 5 / 6 / 7
// (lumi_action_multistate); power from genAnalogInput, energy from the MI
// struct (lumi_basic).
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
    &::zhc::lumi::kFzLumiOnOffActionLR,     // lumi_action
    &::zhc::lumi::kFzLumiSwitchActionLR5,   // lumi_action_multistate
    &::zhc::lumi::kFzLumiPowerAnalog,       // lumi_power
    &::zhc::lumi::kFzLumiPreventReset,
    &::zhc::lumi::kFzLumiOperationMode,
};
constexpr const char* kModels[] = { "lumi.ctrl_ln2", "lumi.ctrl_ln2.aq1" };
constexpr const char* kActions[] = {
    "single_left", "single_right", "single_both", "double_left", "double_right", "double_both",
    "hold_left", "hold_right", "hold_both", "release_left", "release_right", "release_both"};
}

constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposePower,
    {"operation_mode_left", ExposeType::Enum, Access::StateSet, nullptr,
     "Operation mode for left button",
     ::zhc::lumi::kLumiOperationModeRelayValues, std::size(::zhc::lumi::kLumiOperationModeRelayValues), ExposeCategory::Config},
    {"operation_mode_right", ExposeType::Enum, Access::StateSet, nullptr,
     "Operation mode for right button",
     ::zhc::lumi::kLumiOperationModeRelayValues, std::size(::zhc::lumi::kLumiOperationModeRelayValues), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
};

extern const PreparedDefinition kDefQBKG12LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="QBKG12LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    // z2m m.forcePowerSource({powerSource: "Mains (single phase)"}).
    .power_source_override=0x01,
};
}
