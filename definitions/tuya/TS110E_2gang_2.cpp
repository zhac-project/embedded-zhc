// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS110E_2gang_2 — 2 channel dimmer.
// z2m-source: tuya.ts #TS110E_2gang_2
//   tuyaBase() + fz tuya TS110E (min / max brightness 0xFC03 / 0xFC04, brightness 0xF000) + on_off, switch_type per gang, power_on_behavior_1 (bare);
//   tz TS110E_onoff_brightness (state on / off; brightness = moveToLevelTuya 0xF0), TS110E_options (min / max
//   brightness, light_type, switch_type), power_on_behavior_1, light_brightness_move.
//   configure: magic packet; bind genOnOff + genLevelCtrl; onOff {0, 1 h, 0}.
//   endpoint {l1: 1, l2: 2}; z2m binds / reports endpoint 1 only.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/ts110e.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::tuya::kFzTuyaTs110e,
    &::zhc::tuya::kFzTuyaTs110eSwitchType,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::generic::kFzOnOff,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaTs110eBrightness,
    &::zhc::tuya::kTzTuyaTs110eMinBrightness,
    &::zhc::tuya::kTzTuyaTs110eMaxBrightness,
    &::zhc::tuya::kTzTuyaTs110eLightType,
    &::zhc::tuya::kTzTuyaTs110eSwitchType,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::generic::kTzBrightnessMove,
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "toggle", "state", "momentary" };
constexpr const char* kModels[] = { "TS110E" };
constexpr const char* kManus[] = {
    "_TZ3210_pagajpog", "_TZ3210_4ubylghk", "_TZ3210_vfwhhldz", "_TZ3210_3mpwqzuu", "_TZ3210_mt5xjoy6",
};
constexpr Expose kExposes[] = {
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"switch_type_l1", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"switch_type_l2", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
};
constexpr const char* kSkip[] = { "power_on_behavior" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {1, 0x0008} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Nedis", "ZBWD20RD"},
};
}  // namespace

extern const PreparedDefinition kDef_TS110E_2gang_2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS110E_2gang_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};
}  // namespace zhc::devices::tuya
