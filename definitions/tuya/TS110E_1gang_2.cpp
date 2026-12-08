// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS110E_1gang_2 — 1 channel dimmer.
// z2m-source: tuya.ts #TS110E_1gang_2
//   tuyaBase() + fz tuya TS110E (min / max brightness 0xFC03 / 0xFC04, brightness 0xF000) + on_off, light_type (switch_type on _TZ3210_k1msuvg6: attribute 0xFC02 is its switch type), power_on_behavior_1;
//   tz TS110E_onoff_brightness (state on / off; brightness = moveToLevelTuya 0xF0), TS110E_options (min / max
//   brightness, light_type, switch_type), power_on_behavior_1, tzLocal.ts110eCountdown (genOnOff tuyaCountdown 0xF0, set only), light_brightness_move.
//   configure: magic packet; bind genOnOff + genLevelCtrl; onOff {0, 1 h, 0}.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/ts110e.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::tuya::kFzTuyaTs110e,
    &::zhc::tuya::kFzTuyaTs110eLightType,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::generic::kFzOnOff,
};
// _TZ3210_k1msuvg6: attribute 0xFC02 is its switch type (z2m's per-manufacturer converter).
const FzConverter* const kFzSwitchType[] = {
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
    &::zhc::tuya::kTzTuyaTs110eCountdown,
};
constexpr const char* kEnum0[] = { "led", "incandescent", "halogen" };
constexpr const char* kEnum1[] = { "off", "previous", "on" };
constexpr const char* kEnum2[] = { "toggle", "state", "momentary" };
constexpr const char* kModels[] = { "TS110E" };
constexpr const char* kManus[] = {
    "_TZ3210_ngqk6jia",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"light_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of light attached to the device", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 30},
};
constexpr const char* kManus_v2[] = {
    "_TZ3210_weaqkhab", "_TZ3210_o235agwx",
};
constexpr Expose kExposes_v2[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"light_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of light attached to the device", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
};
constexpr const char* kManus_v3[] = {
    "_TZ3210_k1msuvg6",
};
constexpr Expose kExposes_v3[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
};
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {1, 0x0008} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Lonsonho", "QS-Zigbee-D02-TRIAC-L_1"},
    {"Lonsonho", "QS-Zigbee-D02-TRIAC-LN_1"},
};
}  // namespace

extern const PreparedDefinition kDef_TS110E_1gang_2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS110E_1gang_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
extern const PreparedDefinition kDef_TS110E_1gang_2_v2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v2, .manufacturer_names_count=sizeof(kManus_v2)/sizeof(kManus_v2[0]),
    .model="TS110E_1gang_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes_v2, .exposes_count=sizeof(kExposes_v2)/sizeof(kExposes_v2[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
extern const PreparedDefinition kDef_TS110E_1gang_2_v3{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v3, .manufacturer_names_count=sizeof(kManus_v3)/sizeof(kManus_v3[0]),
    .model="TS110E_1gang_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes_v3, .exposes_count=sizeof(kExposes_v3)/sizeof(kExposes_v3[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFzSwitchType, .from_zigbee_count=sizeof(kFzSwitchType)/sizeof(kFzSwitchType[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}  // namespace zhc::devices::tuya
