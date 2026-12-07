// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WS-K01D smart wall switch H1 20A (with neutral, single rocker).
// z2m-source: lumi.ts #WS-K01D (lumi.switch.acn061)
// lumiOnOff with operation_mode and power_outage_memory "binary"; presses from
// genMultistateInput (lumiAction {single 1, double 2}); power from genAnalogInput
// (lumiPower) and the heartbeat, energy / voltage / current from the 0x00F7
// heartbeat (lumiElectricityMeter); led_disabled_night and flip_indicator_light
// written and read back.
// Not ported: lumiPower configure-reporting of genAnalogInput (10 s / 1 h / 5).
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr std::array<const FzConverter*, 5> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiSettings,         // operation_mode, power_outage_memory, led / flip
        &::zhc::lumi::kFzLumiSwitchActionT1,   // lumiAction {single 1, double 2}
        &::zhc::lumi::kFzLumiPowerAnalog,      // lumiPower
    }};
    static constexpr std::array<const TzConverter*, 2> tz{{
        &::zhc::lumi::kTzLumiOperationMode,
        &::zhc::lumi::kTzLumiFlipIndicatorLight,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.acn061" };
}

constexpr Expose kExposes[] = {
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for a button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposeCurrent,
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiSwitchActionsSingleDouble,
     std::size(::zhc::lumi::kLumiSwitchActionsSingleDouble)},
};

constexpr BindingSpec kBindings[] = {
    {1, 0x0006},
};

extern const PreparedDefinition kDefWS_K01D{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="WS-K01D",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    // z2m lumiSetEventMode: manuSpecificLumi mode (0x0009) = 1, "event", at configure.
    .config_steps = ::zhc::lumi::kConfigStepsLumiEventMode,
    .config_steps_count = std::size(::zhc::lumi::kConfigStepsLumiEventMode),
};
}
