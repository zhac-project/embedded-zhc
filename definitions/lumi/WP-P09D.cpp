// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WP-P09D Wall outlet H2 UK (lumi.plug.aeu002).
// New upstream in z2m v26.100.0.
//
// Three switched loads on endpoints 1, 2 and 3 — z2m labels them "1", "2" and
// "usb", and this def keeps those labels so the published keys match
// (`state_1`, `state_2`, `state_usb`).
//
// The metering endpoints DO NOT line up with the switching ones, which is the
// trap on this device and worth restating from upstream's own comment:
//   endpoint 1 measures the WHOLE outlet,
//   endpoint 2 measures socket 1 PLUS the USB ports combined,
//   endpoint 3 measures socket 2.
// So `power_2` is not "the power of what state_2 controls". The labels are
// preserved verbatim rather than renamed, because renaming them would diverge
// from z2m and from the vendor app without making the mapping any less
// confusing. Anyone automating on these should read this comment first.
//
// This model reports no voltage (z2m passes `voltage: false`) and has no
// device-temperature sensor, so neither is exposed.
//
// power_on_behavior (lumiOnOff powerOutageMemory: "enum", 0x0517), the meter's energy /
// current (0x00F7 heartbeat), overload_protection (0x020B float, z2m access STATE_SET),
// led_indicator (0x0203) and flip_indicator_light (0x00F0) are the device's own:
// unsuffixed (endpoint_skip_keys). lumiMultiClick (0x0286) and lumiChildLock (0x0285)
// per socket button, on its endpoint: multi_click_1 / _2, child_lock_1 / _2.
// lumiAction({endpointNames: ["1", "2"]}, {hold 0, single 1, double 2, release 255})
// publishes single_1 etc. Not ported: identify.
//
// z2m-source: lumi.ts #WP-P09D.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"

namespace zhc::devices::lumi {
namespace {

constexpr ::zhc::lumi::LumiButton kButtons[] = {{1, "1"}, {2, "2"}};
constexpr ::zhc::lumi::LumiButtons kActions{kButtons, sizeof(kButtons) / sizeof(kButtons[0]),
                                            &::zhc::lumi::kLumiActionsHSDR};
constexpr FzConverter kFzAction = ::zhc::lumi::lumi_switch_action_converter(&kActions);
constexpr TzConverter kTzMultiClick1 =
    ::zhc::lumi::lumi_setting_tz("multi_click_1", &::zhc::lumi::kLumiSettingMultiClick, 1);
constexpr TzConverter kTzMultiClick2 =
    ::zhc::lumi::lumi_setting_tz("multi_click_2", &::zhc::lumi::kLumiSettingMultiClick, 2);
constexpr TzConverter kTzChildLock1 = ::zhc::lumi::lumi_setting_tz("child_lock_1", &::zhc::lumi::kLumiSettingLockRelay, 1);
constexpr TzConverter kTzChildLock2 = ::zhc::lumi::lumi_setting_tz("child_lock_2", &::zhc::lumi::kLumiSettingLockRelay, 2);

const FzConverter* const kFz_WP_P09D[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::lumi::kFzLumiElectricityMeter,
    &::zhc::lumi::kFzLumiManuSpecific,
    &::zhc::lumi::kFzLumiHeartbeat,
    &::zhc::lumi::kFzLumiSettings,      // power_on_behavior, flip_indicator_light
    &::zhc::lumi::kFzLumiSettingRead,   // the LumiSetting writers below
    &kFzAction,
};
const TzConverter* const kTz_WP_P09D[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::lumi::kTzLumiPowerOnBehavior,
    &::zhc::lumi::kTzLumiOverloadProtection,
    &::zhc::lumi::kTzLumiLedIndicator,
    &::zhc::lumi::kTzLumiFlipIndicatorLightBinary,
    &kTzMultiClick1,
    &kTzMultiClick2,
    &kTzChildLock1,
    &kTzChildLock2,
};

constexpr const char* kModels_WP_P09D[] = { "lumi.plug.aeu002" };
constexpr ::zhc::EndpointLabel kEndpoints_WP_P09D[] = {
    {"1", 1}, {"2", 2}, {"usb", 3},
};
constexpr const char* kSkip_WP_P09D[] = {
    "power_on_behavior", "energy", "current", "overload_protection", "led_indicator", "flip_indicator_light",
    "multi_click_1", "multi_click_2", "child_lock_1", "child_lock_2",
};
constexpr const char* kActions_WP_P09D[] = {
    "hold_1", "single_1", "double_1", "release_1", "hold_2", "single_2", "double_2", "release_2",
};

constexpr Expose kExposes_WP_P09D[] = {
    {"state_1",   ExposeType::Binary,  Access::StateSet, nullptr, "Socket 1", nullptr, 0},
    {"state_2",   ExposeType::Binary,  Access::StateSet, nullptr, "Socket 2", nullptr, 0},
    {"state_usb", ExposeType::Binary,  Access::StateSet, nullptr, "USB ports", nullptr, 0},
    {"power_1",   ExposeType::Numeric, Access::State, "W",
     "Total power consumption of the outlet", nullptr, 0},
    {"power_2",   ExposeType::Numeric, Access::State, "W",
     "Combined power consumption of socket 1 and the USB ports", nullptr, 0},
    {"power_usb", ExposeType::Numeric, Access::State, "W",
     "Power consumption of socket 2", nullptr, 0},
    {"energy",    ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss",
     ::zhc::lumi::kLumiPowerOnBehaviorValues, std::size(::zhc::lumi::kLumiPowerOnBehaviorValues),
     ExposeCategory::Config},
    {"power_outage_count",  ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0,
     ExposeCategory::Diagnostic},
    ::zhc::lumi::kLumiExposeCurrent,
    {"multi_click_1", ExposeType::Binary, Access::StateSet, nullptr, "Multi-click mode for the socket 1 button",
     nullptr, 0, ExposeCategory::Config},
    {"multi_click_2", ExposeType::Binary, Access::StateSet, nullptr, "Multi-click mode for the socket 2 button",
     nullptr, 0, ExposeCategory::Config},
    {"child_lock_1", ExposeType::Binary, Access::StateSet, nullptr, "Disables the socket 1 button", nullptr, 0,
     ExposeCategory::Config},
    {"child_lock_2", ExposeType::Binary, Access::StateSet, nullptr, "Disables the socket 2 button", nullptr, 0,
     ExposeCategory::Config},
    ::zhc::lumi::lumi_expose_overload_protection(100, 3250),
    ::zhc::lumi::kLumiExposeLedIndicator,
    ::zhc::lumi::kLumiExposeFlipIndicatorLight,
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions_WP_P09D,
     std::size(kActions_WP_P09D)},
};

// lumiOnOff -> modernExtend.onOff configure on every socket: bind genOnOff and report
// onOff {MIN 0, MAX 65000, change 1}.
constexpr BindingSpec kBindings_WP_P09D[] = {
    {1, 0x0006},   // genOnOff — socket 1
    {2, 0x0006},   // genOnOff — socket 2
    {3, 0x0006},   // genOnOff — USB
};
constexpr ReportingSpec kReports_WP_P09D[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};

}  // namespace

extern const PreparedDefinition kDefWP_P09D{
    .zigbee_models=kModels_WP_P09D,
    .zigbee_models_count=sizeof(kModels_WP_P09D)/sizeof(kModels_WP_P09D[0]),
    .model="WP-P09D", .vendor="Aqara",
    .meta=nullptr,
    .exposes=kExposes_WP_P09D,
    .exposes_count=sizeof(kExposes_WP_P09D)/sizeof(kExposes_WP_P09D[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WP_P09D, .from_zigbee_count=sizeof(kFz_WP_P09D)/sizeof(kFz_WP_P09D[0]),
    .to_zigbee=kTz_WP_P09D, .to_zigbee_count=sizeof(kTz_WP_P09D)/sizeof(kTz_WP_P09D[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_WP_P09D,
    .bindings_count=sizeof(kBindings_WP_P09D)/sizeof(kBindings_WP_P09D[0]),
    .reports=kReports_WP_P09D,
    .reports_count=sizeof(kReports_WP_P09D)/sizeof(kReports_WP_P09D[0]),
    .endpoint_map       = kEndpoints_WP_P09D,
    .endpoint_map_count = sizeof(kEndpoints_WP_P09D)/sizeof(kEndpoints_WP_P09D[0]),
    .endpoint_skip_keys = kSkip_WP_P09D,
    .endpoint_skip_keys_count = sizeof(kSkip_WP_P09D)/sizeof(kSkip_WP_P09D[0]),
    .power_source_override = 0x01,   // ZCL Basic 0x0007 = Mains (single phase)
};

}  // namespace zhc::devices::lumi
