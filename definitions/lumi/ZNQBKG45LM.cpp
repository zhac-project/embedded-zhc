// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNQBKG45LM smart wall switch Z1 Pro (quadruple rocker).
// z2m-source: lumi.ts #ZNQBKG45LM (lumi.switch.acn059)
// z2m endpoint map {top: 1, center: 2, bottom: 3, wireless: 4}: a relay per rocker (lumiOnOff with operation_mode,
// power_on_behavior and lock_relay per rocker); presses from genMultistateInput
// (lumiAction {hold 0, single 1, double 2, release 255} on the endpoint names).
// power from genAnalogInput (lumiPower) and the heartbeat, energy / voltage / current
// from the 0x00F7 heartbeat (lumiElectricityMeter); led_disabled_night and click_mode
// (0x0286 {fast 1, multi 2}) written and read back. Z1 Pro: lumiSlider and mode_switch.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_top"},{2,"state_center"},{3,"state_bottom"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 7> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiSettings,   // operation_mode, power_on_behavior, led_disabled_night (+ mode_switch)
        &::zhc::lumi::kFzLumiSettingRead,   // lock_relay, click_mode
        &::zhc::lumi::kFzLumiActionHSDRTopCenterBottomWireless,   // lumiAction
        &::zhc::lumi::kFzLumiPowerAnalog,   // lumiPower
        &::zhc::lumi::kFzLumiSlider,   // lumiSlider
    }};
    static constexpr std::array<const TzConverter*, 12> tz{{
        &::zhc::lumi::kTzLumiStateTop,
        &::zhc::lumi::kTzLumiStateCenter,
        &::zhc::lumi::kTzLumiStateBottom3,
        &::zhc::lumi::kTzLumiOperationModeTop,
        &::zhc::lumi::kTzLumiOperationModeCenter,
        &::zhc::lumi::kTzLumiOperationModeBottom3,
        &::zhc::lumi::kTzLumiPowerOnBehavior,
        &::zhc::lumi::kTzLumiLockRelayTop,
        &::zhc::lumi::kTzLumiLockRelayCenter,
        &::zhc::lumi::kTzLumiLockRelayBottom3,
        &::zhc::lumi::kTzLumiClickMode,
        &::zhc::lumi::kTzLumiModeSwitch,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.acn059" };
constexpr const char* kActions[] = {
    "hold_top", "hold_center", "hold_bottom", "hold_wireless", "single_top", "single_center",
    "single_bottom", "single_wireless", "double_top", "double_center", "double_bottom", "double_wireless",
    "release_top", "release_center", "release_bottom", "release_wireless",
    ::zhc::lumi::kLumiSliderActions[0], ::zhc::lumi::kLumiSliderActions[1],
    ::zhc::lumi::kLumiSliderActions[2], ::zhc::lumi::kLumiSliderActions[3],
    ::zhc::lumi::kLumiSliderActions[4],
};
}

constexpr Expose kExposes[] = {
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode_top", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for top button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"operation_mode_center", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for center button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"operation_mode_bottom", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for bottom button",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorValues), ExposeCategory::Config},
    {"lock_relay_top", ExposeType::Binary, Access::StateSet, nullptr,
     "Locks top relay and prevents it from operating", nullptr, 0, ExposeCategory::Config},
    {"lock_relay_center", ExposeType::Binary, Access::StateSet, nullptr,
     "Locks center relay and prevents it from operating", nullptr, 0, ExposeCategory::Config},
    {"lock_relay_bottom", ExposeType::Binary, Access::StateSet, nullptr,
     "Locks bottom relay and prevents it from operating", nullptr, 0, ExposeCategory::Config},
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposeCurrent,
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    ::zhc::lumi::kLumiExposeClickMode,
    ZHC_LUMI_SLIDER_EXPOSES,
    ::zhc::lumi::kLumiExposeModeSwitch,
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
};

// z2m lumiOnOff -> modernExtend.onOff configure: setupAttributes binds genOnOff and
// reports onOff {MIN 0, MAX 65000, change 1} on every relay endpoint.
// Endpoint 4 (wireless) has no relay: not bound (unknown whether it has genOnOff).
// lumiPower reports genAnalogInput presentValue {10 s, 1 h, 5} (single float); z2m
// takes every endpoint with genAnalogInput, unnamed: endpoint 1, optional, no bind.
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x000C, 0x0055, 0x39, 10, 3600, 0x40A00000u /* 5.0f */, 0, kReportFlagOptional},
};

extern const PreparedDefinition kDefZNQBKG45LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNQBKG45LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}
