// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya ATMS1601Z — din smart relay (without power monitoring).
// z2m-source: tuya.ts #ATMS1601Z
//   tuyaBase() + fz on_off / tuya power_outage_memory / relay_din_led_indicator; tz on_off / power_on_behavior_1 /
//   relay_din_led_indicator. configure: magic packet + bind genOnOff.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/onoff_extras.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaRelayDinIndicator,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaRelayDinIndicator,
};
constexpr const char* kEnum0[] = { "on", "off", "restore" };
constexpr const char* kEnum1[] = { "off", "on_off", "off_on" };
constexpr const char* kModels[] = { "TS011F" };
constexpr const char* kManus[] = {
    "_TZ3000_7issjl2q",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Relay LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
};
constexpr const char* kModels1[] = { "TS0011" };
constexpr const char* kManus_v2[] = {
    "_TZ3000_gzvniqjb",
};
constexpr Expose kExposes_v2[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Relay LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
};
constexpr BindingSpec kBindings[] = { {1, 0x0006} };
constexpr WhiteLabel kWhiteLabels[] = {
    {"Chayo", "TO-Q-SY1-ZT"},
};
}  // namespace

extern const PreparedDefinition kDef_ATMS1601Z{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ATMS1601Z", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
extern const PreparedDefinition kDef_ATMS1601Z_v2{
    .zigbee_models=kModels1, .zigbee_models_count=sizeof(kModels1)/sizeof(kModels1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v2, .manufacturer_names_count=sizeof(kManus_v2)/sizeof(kManus_v2[0]),
    .model="ATMS1601Z", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes_v2, .exposes_count=sizeof(kExposes_v2)/sizeof(kExposes_v2[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}  // namespace zhc::devices::tuya
