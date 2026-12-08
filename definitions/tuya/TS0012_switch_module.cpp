// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0012_switch_module — 2 gang switch module (no neutral).
// z2m-source: tuya.ts #TS0012_switch_module
//   tuyaBase() + tuyaOnOff({switchType, onOffCountdown, endpoints: [left, right]})
//   + m.forcePowerSource(Mains single phase), endpoint {left: 1, right: 2}
//   configure: magic packet; bind genOnOff on 1 and 2. power_on_behavior bare (genOnOff 0x8002).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"left", 1}, {"right", 2} };
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "toggle", "state", "momentary" };
constexpr const char* kModels[] = { "TS0012" };
constexpr const char* kManus[] = {
    "_TZ3000_jl7qyupf", "_TZ3000_nPGIPl5D", "_TZ3000_kpatq5pq", "_TZ3000_ljhbw1c9", "_TZ3000_4zf0crgo",
};
constexpr Expose kExposes[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown_left", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_right", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
};
constexpr const char* kSkip[] = { "power_on_behavior", "switch_type" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {2, 0x0006} };
constexpr WhiteLabel kWhiteLabels[] = {
    {"AVATTO", "2gang N-ZLWSM01"},
    {"AVATTO", "LZWSM16-2"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0012_switch_module{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0012_switch_module", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .power_source_override=0x01,
};
}  // namespace zhc::devices::tuya
