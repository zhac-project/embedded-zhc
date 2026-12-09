// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNQBCZ11LM smart wall outlet H2 (USB) (lumi.plug.acn005).
// z2m-source: lumi.ts #ZNQBCZ11LM.
// z2m: endpoints {relay: 1, usb: 2}, lumiOnOff({powerOutageMemory: "enum",
// endpointNames: [relay, usb]}) (state_relay / state_usb, power_on_behavior 0x0517,
// lumi_specific: no lumi_basic), lumiLedDisabledNight (0x0203), lumiPower
// (genAnalogInput), lumiElectricityMeter (heartbeat 149-152), lumiOverloadProtection
// (0x020B float), lumiButtonLock (0x0200), lumi_button_switch_mode (0x0226).
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_relay"}, {2,"state_usb"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,2}; };
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01)
    static constexpr std::array<const FzConverter*, 4> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettings,   // button_lock, power_on_behavior, led_disabled_night
        &::zhc::lumi::kFzLumiConsumerConnected,   // button_switch_mode, overload_protection
        &::zhc::lumi::kFzLumiPowerAnalog,
    }};
    static constexpr std::array<const TzConverter*, 6> tz{{
        &::zhc::lumi::kTzLumiStateRelay,
        &::zhc::lumi::kTzLumiStateUsb,
        &::zhc::lumi::kTzLumiButtonLockBinary,
        &::zhc::lumi::kTzLumiPowerOnBehavior,
        &::zhc::lumi::kTzLumiButtonSwitchMode,
        &::zhc::lumi::kTzLumiOverloadProtection,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.plug.acn005" };
}

constexpr Expose kExposes[] = {
    {"button_switch_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Control both relay and usb or only the relay with the physical switch button",
     ::zhc::lumi::kLumiButtonSwitchModeValues, std::size(::zhc::lumi::kLumiButtonSwitchModeValues)},
    {"state_relay", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_usb", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorValues), ExposeCategory::Config},
    {"led_disabled_night", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables LED indicator at night",
     nullptr, 0, ExposeCategory::Config},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposeCurrent,
    ::zhc::lumi::lumi_expose_overload_protection(100, 3840),
    {"button_lock", ExposeType::Binary, Access::StateSet, nullptr,
     "Disables the physical switch button", nullptr, 0, ExposeCategory::Config},
};

// lumiOnOff -> modernExtend.onOff configure on the relay and the USB endpoint: bind
// genOnOff, report onOff {MIN 0, MAX 65000, change 1}; lumiPower reports genAnalogInput
// presentValue {10 s, 1 h, 5} (endpoint 1, optional, no bind: z2m names no endpoint).
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x000C, 0x0055, 0x39, 10, 3600, 0x40A00000u /* 5.0f */, 0, kReportFlagOptional},
};

extern const PreparedDefinition kDefZNQBCZ11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNQBCZ11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}
