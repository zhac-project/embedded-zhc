// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNXNKG01LM smart rotary knob H1 (with neutral).
// Knob rotation: lumiKnobRotation (z2m v26.125.0 parity, no pressed endpoint).
// z2m-source: lumi.ts #ZNXNKG01LM (lumi.switch.rkna01)
// Three relays, z2m endpoint map {left: 1, center: 2, right: 3} (lumiOnOff with
// power_outage_memory "binary"); presses from genMultistateInput (lumiAction
// {hold 0, single 1, double 2, release 255}, no endpoint names); power from
// genAnalogInput (lumiPower) and the heartbeat, energy / voltage / current from
// the 0x00F7 heartbeat (lumiElectricityMeter); operation_mode = lumiCommandMode.
// lumi.dimmer.rcbac1 is z2m ZNDDMK11LM (a light strip driver): its own definition.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_left"},{2,"state_center"},{3,"state_right"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 6> fz{{
        &::zhc::lumi::kFzLumiKnobRotation,
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiSettings,      // operation_mode (0x0009), power_outage_memory
        &::zhc::lumi::kFzLumiActionHSDR,    // lumiAction
        &::zhc::lumi::kFzLumiPowerAnalog,   // lumiPower
    }};
    static constexpr std::array<const TzConverter*, 4> tz{{
        &::zhc::lumi::kTzLumiStateLeft,
        &::zhc::lumi::kTzLumiStateCenter,
        &::zhc::lumi::kTzLumiStateRight3,
        &::zhc::lumi::kTzLumiCommandMode,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.rkna01" };
}

// lumiAction's options, then lumiKnobRotation's.
constexpr const char* kActions[] = {
    "hold", "single", "double", "release", "start_rotating", "rotation", "stop_rotating"};
constexpr Expose kExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
    ZHC_LUMI_KNOB_ROTATION_EXPOSES,
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Command mode is useful for binding. Event mode is useful for processing.",
     ::zhc::lumi::kLumiCommandModeValues, std::size(::zhc::lumi::kLumiCommandModeValues), ExposeCategory::Config},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposeCurrent,
    ::zhc::lumi::kLumiExposePower,
};

// z2m lumiOnOff -> modernExtend.onOff configure: setupAttributes binds genOnOff and
// reports onOff {MIN 0, MAX 65000, change 1} on every relay endpoint.
// lumiPower({reporting: false}): no power reporting.
constexpr BindingSpec kBindings[] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
};
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};

extern const PreparedDefinition kDefZNXNKG01LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNXNKG01LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
.bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    // z2m: manuSpecificLumi mode (0x0009) = 1, "event", at configure.
    .config_steps = ::zhc::lumi::kConfigStepsLumiEventMode,
    .config_steps_count = std::size(::zhc::lumi::kConfigStepsLumiEventMode),
};
}
