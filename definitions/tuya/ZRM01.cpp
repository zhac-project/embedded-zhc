// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Novato ZRM01 — 1 gang relay module.
// z2m-source: tuya.ts #ZRM01
//   tuyaBase() + tuyaOnOff({powerOutageMemory}) + m.enumLookup switch_type (genOnOff 0x8001, manufacturer 0x1141).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/onoff_extras.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure: tuyaBase's magic packet; the switch_type enumLookup reads genOnOff 0x8001 (manufacturer 0x1141).
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Read, 1, 0x0006, 0, 0, ::zhc::tuya::kSwitchType1141Attr, sizeof(::zhc::tuya::kSwitchType1141Attr), 0, 0x1141 },
};
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType1141,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType1141,
};
constexpr const char* kEnum0[] = { "on", "off", "restore" };
constexpr const char* kEnum1[] = { "momentary", "toggle", "state" };
constexpr const char* kModels[] = { "TS000F" };
constexpr const char* kManus[] = {
    "_TZ3218_n0jsuogs",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "External switch type", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
};
}  // namespace

extern const PreparedDefinition kDef_ZRM01{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ZRM01", .vendor="Novato",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};
}  // namespace zhc::devices::tuya
