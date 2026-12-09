// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WS-K07E light switch H2 EU (single rocker).
// z2m-source: lumi.ts #WS-K07E (lumi.switch.agl009)
// z2m endpoint map {up: 1, down: 4}: one relay, up (lumiOnOff, power_on_behavior
// "enum"), operation_mode / lock_relay on up, multi_click on down; presses from
// genMultistateInput (lumiAction {hold 0, single 1, double 2, release 255} on up /
// down). m.electricityMeter({voltage: false, current: {divisor: 1, multiplier: 1},
// configureReporting: false}): power from activePower, current from rmsCurrent,
// energy from currentSummDelivered — z2m reads no multiplier / divisor for them
// here, so as reported. led_indicator (0x0203) and flip_indicator_light written
// and read back.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_up"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// lumiAction({endpointNames: ["up", "down"], actionLookup: {hold: 0, single: 1, double: 2, release: 255}}).
constexpr ::zhc::lumi::LumiButton kButtons[] = {{1, "up"}, {4, "down"}};
constexpr ::zhc::lumi::LumiButtons kActionMap{kButtons, sizeof(kButtons) / sizeof(kButtons[0]),
                                              &::zhc::lumi::kLumiActionsHSDR};
constexpr FzConverter kFzAction = ::zhc::lumi::lumi_switch_action_converter(&kActionMap);
constexpr const char* kActions[] = {
    "hold_up", "hold_down", "single_up", "single_down", "double_up", "double_down", "release_up", "release_down"};
// lumiMultiClick({endpointName: "down"}).
constexpr TzConverter kTzMultiClickDown =
    ::zhc::lumi::lumi_setting_tz("multi_click_down", &::zhc::lumi::kLumiSettingMultiClick, 4);
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 7> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventLeave,
        &::zhc::lumi::kFzLumiSettings,             // operation_mode_up, power_on_behavior, flip
        &::zhc::lumi::kFzLumiSettingRead,          // led_indicator, lock_relay_up, multi_click_down
        &kFzAction,                                // lumiAction
        &::zhc::generic::kFzElectricalMeasurement, // m.electricityMeter: power, current
        &::zhc::generic::kFzMetering,              // m.electricityMeter: energy
    }};
    static constexpr std::array<const TzConverter*, 7> tz{{
        &::zhc::lumi::kTzLumiStateUp,
        &::zhc::lumi::kTzLumiOperationModeUp,
        &::zhc::lumi::kTzLumiPowerOnBehavior,
        &::zhc::lumi::kTzLumiLockRelayUp,
        &kTzMultiClickDown,
        &::zhc::lumi::kTzLumiLedIndicator,
        &::zhc::lumi::kTzLumiFlipIndicatorLightBinary,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.agl009" };
}

constexpr Expose kExposes[] = {
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeCurrent,
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposeLedIndicator,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
    {"state_up", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorValues), ExposeCategory::Config},
    {"operation_mode_up", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for switch",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"lock_relay_up", ExposeType::Binary, Access::StateSet, nullptr, "Lock switch", nullptr, 0,
     ExposeCategory::Config},
    {"multi_click_down", ExposeType::Binary, Access::StateSet, nullptr, "Multi-click mode for down button", nullptr, 0,
     ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
};

// z2m lumiOnOff -> modernExtend.onOff configure: setupAttributes binds genOnOff and
// reports onOff {MIN 0, MAX 65000, change 1} on every relay endpoint.
// (m.bindCluster genOnOff on the same endpoints adds no other bind.)
// m.electricityMeter({configureReporting: false}): no metering reporting.
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_bf90b87791e1;

extern const PreparedDefinition kDefWS_K07E{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="WS-K07E",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}
