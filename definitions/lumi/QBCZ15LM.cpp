// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara QBCZ15LM smart wall outlet H1 (USB) (lumi.plug.sacn03).
// z2m-source: lumi.ts #QBCZ15LM.
// z2m: endpoints {relay: 1, usb: 2} (state_relay / state_usb; power and energy the
// device's own), fz on_off, lumi_power (genAnalogInput), lumi_specific (no lumi_basic:
// the 0x00F7 heartbeat, relay / USB state at tags 100 / 101, and the 0xFCC0 settings).
// tz: power_outage_memory, led_disabled_night, button_switch_mode (0x0226),
// overload_protection (0x020B float), button_lock.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_relay"}, {2,"state_usb"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,2}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01)
    static constexpr std::array<const FzConverter*, 4> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettings,   // its settings read back, button_lock among them
        &::zhc::lumi::kFzLumiConsumerConnected,   // button_switch_mode, overload_protection
        &::zhc::lumi::kFzLumiPowerAnalog,
    }};
    static constexpr std::array<const TzConverter*, 5> tz{{
        &::zhc::lumi::kTzLumiStateRelay,
        &::zhc::lumi::kTzLumiStateUsb,
        &::zhc::lumi::kTzLumiButtonLock,
        &::zhc::lumi::kTzLumiButtonSwitchMode,
        &::zhc::lumi::kTzLumiOverloadProtection,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.plug.sacn03" };
}

constexpr Expose kExposes[] = {
    {"state_relay", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_usb", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposeCurrent,
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    {"button_lock", ExposeType::Binary, Access::StateSet, nullptr,
     "Disables the physical switch button", nullptr, 0, ExposeCategory::Config},
    {"button_switch_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Control both relay and usb or only the relay with the physical switch button",
     ::zhc::lumi::kLumiButtonSwitchModeValues, std::size(::zhc::lumi::kLumiButtonSwitchModeValues)},
    ::zhc::lumi::lumi_expose_overload_protection(100, 2500),
};

extern const PreparedDefinition kDefQBCZ15LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="QBCZ15LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}
