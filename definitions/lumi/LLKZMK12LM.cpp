// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara LLKZMK12LM dual relay module T2 (white label DCM-K01).
// z2m-source: lumi.ts #LLKZMK12LM (lumi.switch.acn047)
// z2m endpoint map {l1: 1, l2: 2}. power from genAnalogInput (lumi_power) and the
// 0x00F7 heartbeat, energy (as reported: z2m divides by 1000 below firmware 33,
// which converters cannot see) / voltage / current from the heartbeat;
// lumiAction {single 1} on l1 / l2; switch_type, power_on_behavior, interlock,
// mode and pulse_length (0xFCC0) written and read back.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
using ::zhc::lumi::lumi_setting_tz;
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_l1"}, {2,"state_l2"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// lumiAction({endpointNames: ["l1", "l2"]}) with the default {single: 1}.
constexpr ::zhc::lumi::LumiButton kButtons[] = {{1, "l1"}, {2, "l2"}};
constexpr ::zhc::lumi::LumiButtons kActionMap{kButtons, sizeof(kButtons) / sizeof(kButtons[0]),
                                              &::zhc::lumi::kLumiActionsSingle};
constexpr FzConverter kFzAction = ::zhc::lumi::lumi_switch_action_converter(&kActionMap);
constexpr const char* kActions[] = {"single_l1", "single_l2"};
// lumiSwitchType(): 0x000A {toggle 1, momentary 2, none 3}.
constexpr ::zhc::generic::ZclWriteLookup kSwitchTypeLut[] = {{"toggle", 1}, {"momentary", 2}, {"none", 3}};
constexpr LumiSetting kSwitchType{0x000A, 0x20, LumiSettingKind::Enum, 1, 0, kSwitchTypeLut,
                                  sizeof(kSwitchTypeLut) / sizeof(kSwitchTypeLut[0])};
constexpr const char* kSwitchTypes[] = {"toggle", "momentary", "none"};
// lumiPowerOnBehavior({lookup: {on: 0, previous: 1, off: 2, toggle: 3}}): 0x0517.
constexpr ::zhc::generic::ZclWriteLookup kPowerOnLut[] = {{"on", 0}, {"previous", 1}, {"off", 2}, {"toggle", 3}};
constexpr LumiSetting kPowerOn{0x0517, 0x20, LumiSettingKind::Enum, 1, 0, kPowerOnLut,
                               sizeof(kPowerOnLut) / sizeof(kPowerOnLut[0])};
constexpr const char* kPowerOnValues[] = {"on", "previous", "off", "toggle"};
// m.binary interlock: 0x02D0 bool {ON 1, OFF 0}.
constexpr LumiSetting kInterlock{0x02D0, 0x10, LumiSettingKind::Binary};
// m.enumLookup mode: 0x0289 {power 0, pulse 1, dry 3}.
constexpr ::zhc::generic::ZclWriteLookup kModeLut[] = {{"power", 0}, {"pulse", 1}, {"dry", 3}};
constexpr LumiSetting kMode{0x0289, 0x20, LumiSettingKind::Enum, 1, 0, kModeLut, sizeof(kModeLut) / sizeof(kModeLut[0])};
constexpr const char* kModes[] = {"power", "pulse", "dry"};
// m.numeric pulse_length: 0x00EB u16, 200-2000 ms.
constexpr LumiSetting kPulseLength{0x00EB, 0x21, LumiSettingKind::Numeric};
constexpr TzConverter kTzSwitchType = lumi_setting_tz("switch_type", &kSwitchType);
constexpr TzConverter kTzPowerOn = lumi_setting_tz("power_on_behavior", &kPowerOn);
constexpr TzConverter kTzInterlock = lumi_setting_tz("interlock", &kInterlock);
constexpr TzConverter kTzMode = lumi_setting_tz("mode", &kMode);
constexpr TzConverter kTzPulseLength = lumi_setting_tz("pulse_length", &kPulseLength);
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 5> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiOperationMode,
        &::zhc::lumi::kFzLumiSettingRead,
        &::zhc::lumi::kFzLumiPowerAnalog,   // lumi_power
        &kFzAction,
    }};
    static constexpr std::array<const TzConverter*, 9> tz{{
        &::zhc::lumi::kTzLumiStateL1,
        &::zhc::lumi::kTzLumiStateL2,
        &::zhc::lumi::kTzLumiOperationModeL1,
        &::zhc::lumi::kTzLumiOperationModeL2,
        &kTzSwitchType,
        &kTzPowerOn,
        &kTzInterlock,
        &kTzMode,
        &kTzPulseLength,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.acn047" };
}

constexpr Expose kExposes[] = {
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode_l1", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for 1st relay",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"operation_mode_l2", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode for 2nd relay",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeCurrent,
    ::zhc::lumi::kLumiExposeEnergy,
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "External switch type", kSwitchTypes,
     std::size(kSwitchTypes), ExposeCategory::Config},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss", kPowerOnValues,
     std::size(kPowerOnValues), ExposeCategory::Config},
    {"interlock", ExposeType::Binary, Access::StateSet, nullptr,
     "Enabling prevents both relays being on at the same time (Interlock)", nullptr, 0},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, "Work mode: Power mode, Dry mode with impulse, Dry mode",
     kModes, std::size(kModes)},
    {"pulse_length", ExposeType::Numeric, Access::StateSet, "ms", "Impulse length in Dry mode with impulse", nullptr,
     0, ExposeCategory::State, 200, 2000},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
};

constexpr WhiteLabel kWhiteLabels_LLKZMK12LM[] = {
    {"Aqara","DCM-K01"},
};
extern const PreparedDefinition kDefLLKZMK12LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="LLKZMK12LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_LLKZMK12LM, .white_labels_count=sizeof(kWhiteLabels_LLKZMK12LM)/sizeof(kWhiteLabels_LLKZMK12LM[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}
