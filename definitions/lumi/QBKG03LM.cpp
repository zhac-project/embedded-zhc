// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara QBKG03LM 2-gang wall switch (no neutral).
// z2m-source: lumi.ts #QBKG03LM (lumi.ctrl_neutral2).
// z2m endpoint map {system: 1, left: 2, right: 3}; the rockers report presses
// as genOnOff on 4 / 5 / 6 (lumi_action). A report from endpoint 1 is z2m's
// state_system (postfixWithEndpointName), which z2m does not expose either.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_system"},{2,"state_left"},{3,"state_right"}}; static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr std::array<const FzConverter*, 3> fz{{
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiOperationMode,
        &::zhc::lumi::kFzLumiOnOffActionHoldLR,   // lumi_action
    }};
    static constexpr std::array<const TzConverter*, 4> tz{{
        &::zhc::lumi::kTzLumiStateLeft2,
        &::zhc::lumi::kTzLumiStateRight3,
        &::zhc::lumi::kTzLumiOperationModeBasicLeft,
        &::zhc::lumi::kTzLumiOperationModeBasicRight,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.ctrl_neutral2" };
}

constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode_left", ExposeType::Enum, Access::StateSet, nullptr,
     "Operation mode for left button",
     ::zhc::lumi::kLumiOperationModeRelayValues, std::size(::zhc::lumi::kLumiOperationModeRelayValues), ExposeCategory::Config},
    {"operation_mode_right", ExposeType::Enum, Access::StateSet, nullptr,
     "Operation mode for right button",
     ::zhc::lumi::kLumiOperationModeRelayValues, std::size(::zhc::lumi::kLumiOperationModeRelayValues), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiSwitchActionsHoldLR,
     std::size(::zhc::lumi::kLumiSwitchActionsHoldLR)},
};

extern const PreparedDefinition kDefQBKG03LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="QBKG03LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}
