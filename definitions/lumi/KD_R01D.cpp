// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara KD-R01D dimmer switch H2 EU.
// z2m-source: lumi.ts #KD-R01D (lumi.switch.agl011)
// m.light (on/off, brightness; tz.effect on genIdentify), lumiPower (genAnalogInput
// presentValue), lumiElectricityMeter (0x00F7 heartbeat: energy, voltage x 0.01,
// current), lumiLedIndicator, lumiFlipIndicatorLight, lumiPowerOnBehavior,
// lumiKnobRotation with the knob press on EP72, lumiOperationMode (the knob's
// decoupled mode), lumiAction {hold 0, single 1, double 2, release 255},
// lumiMultiClick, lumiSwitchMode, event_mode (0x0009 {command 0, event 1}) and the
// m.enumLookup / m.numeric sensitivity (0x0234), phase (0x030A), min_brightness
// (0x0515) and max_brightness (0x0516) shared with WS-K05E / ZNXNKG02LM. m.light's
// levelConfig features (execute_if_off, on / off_transition_time) as flat keys (W3
// ruling: fz / tz.level_config). No lumi_basic (0xFF01). configure binds genOnOff and
// genLevelCtrl (m.bindCluster); lumiPower reports genAnalogInput presentValue
// {10 s, 1 h, 5} (endpoint 1, optional, no bind: the W1-T2 rows). m.light configures
// no reporting (configureReporting defaults to false).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
constexpr ::zhc::lumi::LumiKnobOpts kKnob{ .pressed_endpoint = 72 };
constexpr FzConverter kFzKnob = ::zhc::lumi::lumi_knob_rotation_converter(&kKnob);
constexpr const char* kActions[] = {
    "hold", "single", "double", "release", "start_rotating", "rotation", "stop_rotating" };
constexpr const char* kEventModes[] = { "command", "event" };
constexpr const char* kEffects[] = { "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect" };
// What z2m adds on top of the factory light bundle (on/off, brightness).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic, the heartbeat only
    static constexpr std::array<const FzConverter*, 8> fz{{
        &::zhc::lumi::kFzLumiActionHSDR,     // lumiAction
        &::zhc::lumi::kFzLumiHeartbeat,      // lumi_specific: energy / voltage / current, outage count
        &::zhc::lumi::kFzLumiPreventLeave,
        &::zhc::lumi::kFzLumiSettings,       // operation_mode, event_mode, mode_switch, flip, power_on_behavior
        &::zhc::lumi::kFzLumiSettingRead,    // led_indicator, multi_click, sensitivity, phase, min / max_brightness
        &::zhc::lumi::kFzLumiPowerAnalog,    // lumiPower
        &kFzKnob,
        &::zhc::generic::kFzLevelConfig,
    }};
    static constexpr std::array<const TzConverter*, 13> tz{{
        &::zhc::generic::kTzEffect,
        &::zhc::lumi::kTzLumiOperationMode,
        &::zhc::lumi::kTzLumiEventMode,
        &::zhc::lumi::kTzLumiModeSwitch,
        &::zhc::lumi::kTzLumiLedIndicator,
        &::zhc::lumi::kTzLumiFlipIndicatorLightBinary,
        &::zhc::lumi::kTzLumiPowerOnBehavior,
        &::zhc::lumi::kTzLumiMultiClick,
        &::zhc::lumi::kTzLumiRotationSensitivity,
        &::zhc::lumi::kTzLumiPhase,
        &::zhc::lumi::kTzLumiMinBrightness,
        &::zhc::lumi::kTzLumiMaxBrightness,
        &::zhc::generic::kTzLevelConfig,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=false}, X>;
constexpr const char* kModels[] = { "lumi.switch.agl011" };
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;
constexpr ReportingSpec kReports[] = {
    {1, 0x000C, 0x0055, 0x39, 10, 3600, 0x40A00000u /* 5.0f */, 0, kReportFlagOptional},   // lumiPower
};
}
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"on_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
     "Seconds taken to move the current level from the minimum level to the maximum level when an On command is "
     "received", nullptr, 0},
    {"off_transition_time", ExposeType::Numeric, Access::StateSet, nullptr,
     "Seconds taken to move the current level from the maximum level to the minimum level when an Off command is "
     "received", nullptr, 0},
    {"execute_if_off", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, nullptr, kEffects, std::size(kEffects)},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposeCurrent,
    ::zhc::lumi::kLumiExposeLedIndicator,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorValues), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for knob",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"multi_click", ExposeType::Binary, Access::StateSet, nullptr,
     "Enable multi-click mode for the switch, otherwise single click", nullptr, 0, ExposeCategory::Config},
    ::zhc::lumi::kLumiExposeModeSwitch,
    {"event_mode", ExposeType::Enum, Access::StateSet, nullptr, "Aqara command/event mode",
     kEventModes, std::size(kEventModes), ExposeCategory::Config},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Rotation sensitivity",
     ::zhc::lumi::kLumiRotationSensitivityValues, std::size(::zhc::lumi::kLumiRotationSensitivityValues)},
    {"phase", ExposeType::Enum, Access::StateSet, nullptr, "Dimming phase", ::zhc::lumi::kLumiPhaseValues,
     std::size(::zhc::lumi::kLumiPhaseValues)},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, "%", "Minimum brightness level", nullptr, 0,
     ExposeCategory::State, 0, 99},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, "%", "Maximum brightness level", nullptr, 0,
     ExposeCategory::State, 1, 100},
    ZHC_LUMI_KNOB_ROTATION_EXPOSES,
};
extern const PreparedDefinition kDefKD_R01D{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="KD-R01D",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}
