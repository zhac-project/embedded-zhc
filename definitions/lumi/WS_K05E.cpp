// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WS-K05E dimmer switch H2 US.
// z2m-source: lumi.ts #WS-K05E (lumi.switch.agl007)
// lumiLight (on/off, brightness; state / brightness unsuffixed), z2m endpoint map
// {power: 1, bright: 2, dim: 3}: operation_mode and multi_click per button,
// presses from genMultistateInput (lumiAction {hold 0, single 1, double 2,
// release 255} on power / bright / dim); power from genAnalogInput (lumiPower) and
// the heartbeat, energy / voltage (x 0.01) / current from the 0x00F7 heartbeat;
// led_indicator, flip_indicator_light, mode_switch, power_on_behavior, phase and
// min / max_brightness written and read back.
// Not ported: level_config (execute_if_off, on / off_transition_time, on_level —
// z2m publishes it as a nested composite, which ZHAC exposes have no form for).
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
using ::zhc::lumi::lumi_setting_tz;
// lumiAction({actionLookup: {hold: 0, single: 1, double: 2, release: 255}, endpointNames: [power, bright, dim]}).
constexpr ::zhc::lumi::LumiButton kButtons[] = {{1, "power"}, {2, "bright"}, {3, "dim"}};
constexpr ::zhc::lumi::LumiButtons kActionMap{kButtons, sizeof(kButtons) / sizeof(kButtons[0]),
                                              &::zhc::lumi::kLumiActionsHSDR};
constexpr FzConverter kFzAction = ::zhc::lumi::lumi_switch_action_converter(&kActionMap);
constexpr const char* kActions[] = {
    "hold_power", "hold_bright", "hold_dim", "single_power", "single_bright", "single_dim",
    "double_power", "double_bright", "double_dim", "release_power", "release_bright", "release_dim"};
// lumiMultiClick per button.
constexpr TzConverter kTzMultiClickPower = lumi_setting_tz("multi_click_power", &::zhc::lumi::kLumiSettingMultiClick, 1);
constexpr TzConverter kTzMultiClickBright = lumi_setting_tz("multi_click_bright", &::zhc::lumi::kLumiSettingMultiClick, 2);
constexpr TzConverter kTzMultiClickDim = lumi_setting_tz("multi_click_dim", &::zhc::lumi::kLumiSettingMultiClick, 3);
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 7> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiPreventLeave,
        &::zhc::lumi::kFzLumiSettings,      // operation_mode_*, flip, mode_switch, power_on_behavior
        &::zhc::lumi::kFzLumiSettingRead,   // led_indicator, multi_click_*, phase, min / max_brightness
        &kFzAction,                         // lumiAction
        &::zhc::lumi::kFzLumiPowerAnalog,   // lumiPower
    }};
    static constexpr std::array<const TzConverter*, 13> tz{{
        &::zhc::lumi::kTzLumiOperationModePower,
        &::zhc::lumi::kTzLumiOperationModeBright,
        &::zhc::lumi::kTzLumiOperationModeDim,
        &::zhc::lumi::kTzLumiLedIndicator,
        &::zhc::lumi::kTzLumiFlipIndicatorLightBinary,
        &::zhc::lumi::kTzLumiModeSwitch,
        &::zhc::lumi::kTzLumiPowerOnBehavior,
        &kTzMultiClickPower,
        &kTzMultiClickBright,
        &kTzMultiClickDim,
        &::zhc::lumi::kTzLumiPhase,          // shared with KD-R01D
        &::zhc::lumi::kTzLumiMinBrightness,
        &::zhc::lumi::kTzLumiMaxBrightness,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=false}, X>;
constexpr const char* kModels[] = { "lumi.switch.agl007" };
}

constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposeCurrent,
    ::zhc::lumi::kLumiExposeLedIndicator,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
    ::zhc::lumi::kLumiExposeModeSwitch,
    {"operation_mode_power", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for the load relay (decoupling power disables bright/dim buttons)",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"operation_mode_bright", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for the brightness up button (disabled when power is decoupled)",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"operation_mode_dim", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for the brightness down button (disabled when power is decoupled)",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorValues), ExposeCategory::Config},
    {"multi_click_power", ExposeType::Binary, Access::StateSet, nullptr, "Multi-click mode for power button",
     nullptr, 0, ExposeCategory::Config},
    {"multi_click_bright", ExposeType::Binary, Access::StateSet, nullptr, "Multi-click mode for brightness up button",
     nullptr, 0, ExposeCategory::Config},
    {"multi_click_dim", ExposeType::Binary, Access::StateSet, nullptr, "Multi-click mode for brightness down button",
     nullptr, 0, ExposeCategory::Config},
    {"phase", ExposeType::Enum, Access::StateSet, nullptr, "Dimming phase", ::zhc::lumi::kLumiPhaseValues,
     std::size(::zhc::lumi::kLumiPhaseValues)},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, "%", "Minimum brightness level", nullptr, 0,
     ExposeCategory::Config, 0, 99},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, "%", "Maximum brightness level", nullptr, 0,
     ExposeCategory::Config, 1, 100},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
};

// lumiLight({configureReporting: true}): setupAttributes binds and reports genOnOff
// onOff {MIN 0, MAX 65000, 1} and genLevelCtrl currentLevel {5 s, MAX, 1}
// (m.bindCluster genOnOff / genLevelCtrl adds no other bind; manuSpecificLumi is
// never bound); lumiPower reports genAnalogInput presentValue {10 s, 1 h, 5},
// endpoint 1 (z2m names none), optional, no bind. The load is endpoint 1 (power).
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {1, 0x000C, 0x0055, 0x39, 10, 3600, 0x40A00000u /* 5.0f */, 0, kReportFlagOptional},
};

extern const PreparedDefinition kDefWS_K05E{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="WS-K05E",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    // z2m lumiSetEventMode: manuSpecificLumi mode (0x0009) = 1, "event", at configure.
    .config_steps = ::zhc::lumi::kConfigStepsLumiEventMode,
    .config_steps_count = std::size(::zhc::lumi::kConfigStepsLumiEventMode),
};
}
