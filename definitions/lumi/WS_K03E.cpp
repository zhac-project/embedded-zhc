// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WS-K03E light switch H2 US (2 Buttons, 2 Channels).
// z2m-source: lumi.ts #WS-K03E (lumi.switch.agl005)
// z2m endpoint map {up: 1, down: 2}: relays up / down (lumiOnOff with
// operation_mode, power_on_behavior and lock_relay per relay); presses from
// genMultistateInput (lumiAction {hold 0, single 1, double 2, release 255} on the
// endpoint names); power from genAnalogInput (lumiPower); led_disabled_night,
// flip_indicator_light and mode_switch written and read back.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_up"},{2,"state_down"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// lumiAction({actionLookup: {hold: 0, single: 1, double: 2, release: 255}, endpointNames}).
constexpr ::zhc::lumi::LumiButton kButtons[] = {{1, "up"}, {2, "down"}};
constexpr ::zhc::lumi::LumiButtons kActionMap{kButtons, sizeof(kButtons) / sizeof(kButtons[0]),
                                              &::zhc::lumi::kLumiActionsHSDR};
constexpr FzConverter kFzAction = ::zhc::lumi::lumi_switch_action_converter(&kActionMap);
constexpr const char* kActions[] = {
    "hold_up", "hold_down", "single_up", "single_down", "double_up", "double_down", "release_up",
    "release_down",
};
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 6> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiSettings,   // operation_mode, power_on_behavior, led_disabled_night, flip, mode_switch
        &::zhc::lumi::kFzLumiSettingRead,   // lock_relay
        &kFzAction,   // lumiAction
        &::zhc::lumi::kFzLumiPowerAnalog,   // lumiPower
    }};
    static constexpr std::array<const TzConverter*, 9> tz{{
        &::zhc::lumi::kTzLumiStateUp,
        &::zhc::lumi::kTzLumiStateDown,
        &::zhc::lumi::kTzLumiOperationModeUp,
        &::zhc::lumi::kTzLumiOperationModeDown,
        &::zhc::lumi::kTzLumiPowerOnBehavior,
        &::zhc::lumi::kTzLumiLockRelayUp,
        &::zhc::lumi::kTzLumiLockRelayDown,
        &::zhc::lumi::kTzLumiFlipIndicatorLightBinary,
        &::zhc::lumi::kTzLumiModeSwitch,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.agl005" };
}

constexpr Expose kExposes[] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_up", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_down", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode_up", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for up button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"operation_mode_down", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for down button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorValues), ExposeCategory::Config},
    {"lock_relay_up", ExposeType::Binary, Access::StateSet, nullptr,
     "Locks up relay and prevents it from operating", nullptr, 0, ExposeCategory::Config},
    {"lock_relay_down", ExposeType::Binary, Access::StateSet, nullptr,
     "Locks down relay and prevents it from operating", nullptr, 0, ExposeCategory::Config},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
    ::zhc::lumi::kLumiExposeModeSwitch,
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
};

// z2m lumiOnOff -> modernExtend.onOff configure: setupAttributes binds genOnOff and
// reports onOff {MIN 0, MAX 65000, change 1} on every relay endpoint.
// (m.bindCluster genOnOff on the same endpoints adds no other bind.)
// lumiPower reports genAnalogInput presentValue {10 s, 1 h, 5} (single float); z2m
// takes every endpoint with genAnalogInput, unnamed: endpoint 1, optional, no bind.
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x000C, 0x0055, 0x39, 10, 3600, 0x40A00000u /* 5.0f */, 0, kReportFlagOptional},
};

extern const PreparedDefinition kDefWS_K03E{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="WS-K03E",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}
