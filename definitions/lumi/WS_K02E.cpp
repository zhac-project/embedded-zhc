// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WS-K02E light switch H2 US (double rocker).
// z2m-source: lumi.ts #WS-K02E (lumi.switch.agl004)
// z2m endpoint map {top: 1, wireless: 4}: one relay, top (lumiOnOff with
// operation_mode, power_on_behavior and lock_relay per relay); presses from
// genMultistateInput (lumiAction {hold 0, single 1, double 2, release 255} on the
// endpoint names); power from genAnalogInput (lumiPower); led_disabled_night,
// flip_indicator_light, mode_switch and multi_click_wireless written and read back.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_top"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// lumiAction({actionLookup: {hold: 0, single: 1, double: 2, release: 255}, endpointNames}).
constexpr ::zhc::lumi::LumiButton kButtons[] = {{1, "top"}, {4, "wireless"}};
constexpr ::zhc::lumi::LumiButtons kActionMap{kButtons, sizeof(kButtons) / sizeof(kButtons[0]),
                                              &::zhc::lumi::kLumiActionsHSDR};
constexpr FzConverter kFzAction = ::zhc::lumi::lumi_switch_action_converter(&kActionMap);
constexpr const char* kActions[] = {
    "hold_top", "hold_wireless", "single_top", "single_wireless", "double_top", "double_wireless",
    "release_top", "release_wireless",
};
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 6> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiSettings,   // operation_mode, power_on_behavior, led_disabled_night, flip, mode_switch
        &::zhc::lumi::kFzLumiSettingRead,   // lock_relay, multi_click
        &kFzAction,   // lumiAction
        &::zhc::lumi::kFzLumiPowerAnalog,   // lumiPower
    }};
    static constexpr std::array<const TzConverter*, 7> tz{{
        &::zhc::lumi::kTzLumiStateTop,
        &::zhc::lumi::kTzLumiOperationModeTop,
        &::zhc::lumi::kTzLumiPowerOnBehavior,
        &::zhc::lumi::kTzLumiLockRelayTop,
        &::zhc::lumi::kTzLumiMultiClickWireless,
        &::zhc::lumi::kTzLumiFlipIndicatorLightBinary,
        &::zhc::lumi::kTzLumiModeSwitch,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.agl004" };
}

constexpr Expose kExposes[] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode_top", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for top button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorValues), ExposeCategory::Config},
    {"lock_relay_top", ExposeType::Binary, Access::StateSet, nullptr,
     "Locks top relay and prevents it from operating", nullptr, 0, ExposeCategory::Config},
    {"multi_click_wireless", ExposeType::Binary, Access::StateSet, nullptr,
     "Multi-click mode for wireless button", nullptr, 0, ExposeCategory::Config},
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
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x000C, 0x0055, 0x39, 10, 3600, 0x40A00000u /* 5.0f */, 0, kReportFlagOptional},
};

extern const PreparedDefinition kDefWS_K02E{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="WS-K02E",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}
