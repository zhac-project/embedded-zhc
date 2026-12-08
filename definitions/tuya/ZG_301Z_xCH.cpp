// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: HOBEIAN ZG-301Z-2CH / ZG-301Z-3CH switch modules. Their model IDs used to ride on the bare
// TS0002 / TS0003 definitions; z2m gives each its own definition.
// z2m-source: hobeian.ts #ZG-301Z-2CH, #ZG-301Z-3CH
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({endpoints: ["l1", "l2"(, "l3")], switchType, powerOutageMemory})
//   endpoint {l1: 1, l2: 2(, l3: 3)}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket; 2CH: bind genOnOff + reporting.onOff {0, 1 h, 0} on 1 and 2;
//   3CH: bind genOnOff on 1-3 (no reporting).
//
// state_lN per gang; bare, as z2m's fz returns them: power_outage_memory (genOnOff moesStartUpOnOff
// 0x8002, on / off / restore) and switch_type (manuSpecificTuya3 0xD030).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kSkip[] = { "power_outage_memory", "switch_type" };
constexpr const char* kPomValues[] = { "on", "off", "restore" };
constexpr const char* kSwitchTypes[] = { "toggle", "state", "momentary" };
#define GANG(l) {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}
#define SETTINGS \
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", \
     kPomValues, sizeof(kPomValues) / sizeof(kPomValues[0]), ExposeCategory::Config}, \
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kSwitchTypes, \
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config}

constexpr const char* kModels2[] = { "ZG-301Z-2CH" };
constexpr ::zhc::EndpointLabel kEndpoints2[] = { {"l1", 1}, {"l2", 2} };
constexpr Expose kExposes2[] = { GANG("l1"), GANG("l2"), SETTINGS };
constexpr BindingSpec kBindings2[] = { {1, 0x0006}, {2, 0x0006} };
constexpr ReportingSpec kReports2[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};

constexpr const char* kModels3[] = { "ZG-301Z-3CH" };
constexpr ::zhc::EndpointLabel kEndpoints3[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr Expose kExposes3[] = { GANG("l1"), GANG("l2"), GANG("l3"), SETTINGS };
constexpr BindingSpec kBindings3[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
#undef GANG
#undef SETTINGS
}  // namespace

extern const PreparedDefinition kDef_ZG_301Z_2CH{
    .zigbee_models=kModels2,.zigbee_models_count=sizeof(kModels2)/sizeof(kModels2[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZG-301Z-2CH",.vendor="HOBEIAN",
    .meta=nullptr,.exposes=kExposes2,.exposes_count=sizeof(kExposes2)/sizeof(kExposes2[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings2,.bindings_count=sizeof(kBindings2)/sizeof(kBindings2[0]),
    .reports=kReports2,.reports_count=sizeof(kReports2)/sizeof(kReports2[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints2,.endpoint_map_count=sizeof(kEndpoints2)/sizeof(kEndpoints2[0]),
    .endpoint_skip_keys=kSkip,.endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

extern const PreparedDefinition kDef_ZG_301Z_3CH{
    .zigbee_models=kModels3,.zigbee_models_count=sizeof(kModels3)/sizeof(kModels3[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZG-301Z-3CH",.vendor="HOBEIAN",
    .meta=nullptr,.exposes=kExposes3,.exposes_count=sizeof(kExposes3)/sizeof(kExposes3[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings3,.bindings_count=sizeof(kBindings3)/sizeof(kBindings3[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints3,.endpoint_map_count=sizeof(kEndpoints3)/sizeof(kEndpoints3[0]),
    .endpoint_skip_keys=kSkip,.endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};
}  // namespace zhc::devices::tuya
