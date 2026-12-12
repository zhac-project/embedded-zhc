// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS011F_3_gang — 3 gang wall outlet.
// z2m-source: tuya.ts #TS011F_3_gang
//   tuyaBase() + tuyaOnOff({powerOutageMemory, childLock, onOffCountdown, endpoints: [l1, l2, l3]})
//   endpoint {l1: 1, l2: 2, l3: 3}; configure: magic packet; bind genOnOff on 1-3.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaChildLock,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaChildLock,
};
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_987a836e801f;
constexpr const char* kEnum0[] = { "on", "off", "restore" };
constexpr const char* kModels[] = { "TS011F" };
constexpr const char* kManus[] = {
    "_TZ3000_dlug3kbc", "_TZ3000_9tg32trw",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l3", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0, ExposeCategory::State},
};
constexpr const char* kSkip[] = { "child_lock", "power_outage_memory" };
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
constexpr WhiteLabel kWhiteLabels[] = {
    {"Mifra", "KS-604S"},
};
}  // namespace

extern const PreparedDefinition kDef_TS011F_3_gang{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS011F_3_gang", .vendor="Tuya",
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
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
