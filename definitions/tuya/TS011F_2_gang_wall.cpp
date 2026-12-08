// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS011F_2_gang_wall — 2 gang wall outlet.
// z2m-source: tuya.ts #TS011F_2_gang_wall
//   tuyaBase() + tuyaOnOff({backlightModeLowMediumHigh, childLock, endpoints: [l1, l2]})
//   endpoint {l1: 1, l2: 2}, meta multiEndpointSkip [power_on_behavior]; configure: magic packet (no binds).
// power_on_behavior bare (genOnOff 0x8002); backlight_mode low / medium / high on 0x8001; child_lock 0x8000.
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
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "low", "medium", "high" };
constexpr const char* kModels[] = { "TS011F" };
constexpr const char* kManus[] = {
    "_TZ3000_mvn6jl7x", "_TZ3000_raviyuvk", "_TYZB01_hlla45kx", "_TZ3000_92qd4sqa", "_TZ3000_zwaadvus",
    "_TZ3000_k6fvknrr", "_TZ3000_6s5dc9lx", "_TZ3000_helyqdvs", "_TZ3000_rgpqqmbj", "_TZ3000_8nyaanzb",
    "_TZ3000_iy2c3n6p", "_TZ3000_46vasa5h", "_TZ3000_qlmnxmac", "_TZ3000_sgb0xhwn", "_TZ3210_ph1joc22",
    "_TZ3210_sgb0xhwn",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, "Intensity of the backlight", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0, ExposeCategory::State},
};
constexpr const char* kSkip[] = { "backlight_mode", "child_lock", "power_on_behavior" };
constexpr WhiteLabel kWhiteLabels[] = {
    {"ClickSmart+", "CMA30036"},
    {"Rylike", "RY-WS02Z"},
    {"Nova Digital", "NT-S2"},
    {"Nova Digital", "QZ-S2Q"},
};
}  // namespace

extern const PreparedDefinition kDef_TS011F_2_gang_wall{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS011F_2_gang_wall", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};
}  // namespace zhc::devices::tuya
