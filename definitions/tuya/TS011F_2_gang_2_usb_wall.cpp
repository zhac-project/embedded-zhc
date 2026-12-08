// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS011F_2_gang_2_usb_wall — 2 gang 2 USB wall outlet.
// z2m-source: tuya.ts #TS011F_2_gang_2_usb_wall
//   tuyaBase() + tuyaOnOff({backlightModeLowMediumHigh, endpoints: [l1, l2, l3, l4], childLock})
//   endpoint {l1: 1 … l4: 4}; configure: magic packet; bind genOnOff + reporting.onOff {0, 1 h, 0} on 1-4.
// power_on_behavior bare (genOnOff 0x8002).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightModeLmh,
    &::zhc::tuya::kFzTuyaChildLock,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaBacklightMode,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4} };
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "low", "medium", "high" };
constexpr const char* kModels[] = { "TS011F" };
constexpr const char* kManus[] = {
    "_TZ3000_3zofvcaa", "_TZ3000_pvlvoxvt", "_TZ3000_lqb7lcq9", "_TZ3210_lqb7lcq9", "_TZ3210_urjf5u18",
    "_TZ3210_8n4dn1ne",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, "Intensity of the backlight", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0, ExposeCategory::State},
};
constexpr const char* kSkip[] = { "backlight_mode", "child_lock", "power_on_behavior" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Nova Digital", "NTS2-W-B"},
    {"Nova Digital", "SA-WK"},
    {"AVATTO", "ZWOT12"},
    {"Coibeu", "ZB414"},
};
}  // namespace

extern const PreparedDefinition kDef_TS011F_2_gang_2_usb_wall{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS011F_2_gang_2_usb_wall", .vendor="Tuya",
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
