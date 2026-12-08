// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: HOBEIAN ZG-305Z 2-gang switch with USB (hand port; was a generated stub that bound
// manuSpecificTuya and decoded nothing but `action`).
// z2m-source: hobeian.ts #ZG-305Z  (zigbeeModel ["ZG-305Z"])
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff({childLock, endpoints: ["l1", "l2"]})
//   endpoint {l1: 1, l2: 2}, meta {multiEndpoint, multiEndpointSkip: ["power_on_behavior"]}
//   configure: tuya.configureMagicPacket (z2m binds nothing)
//
// state_l1 / state_l2; bare: power_on_behavior (genOnOff moesStartUpOnOff 0x8002, multiEndpointSkip) and
// child_lock (genOnOff 0x8000, LOCK / UNLOCK; z2m's fz returns it bare). The generic genOnOff bind on 1
// is kept (non-z2m binds go in the W6 cleanup pass); the manuSpecificTuya bind is gone (not a DP device).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFzGen_ZG_305Z[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaChildLock,
};
const TzConverter* const kTzGen_ZG_305Z[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const char* kModelsGen_ZG_305Z[] = { "ZG-305Z" };
constexpr ::zhc::EndpointLabel kEndpointsGen_ZG_305Z[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkipGen_ZG_305Z[] = { "power_on_behavior", "child_lock" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kExposesGen_ZG_305Z[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     nullptr, 0},
};
constexpr BindingSpec kBindingsGen_ZG_305Z[] = {
    {1, 0x0006},
};
}  // namespace

extern const PreparedDefinition kDefGen_ZG_305Z{
    .zigbee_models=kModelsGen_ZG_305Z,.zigbee_models_count=sizeof(kModelsGen_ZG_305Z)/sizeof(kModelsGen_ZG_305Z[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="ZG-305Z",.vendor="HOBEIAN",
    .meta=nullptr,.exposes=kExposesGen_ZG_305Z,.exposes_count=sizeof(kExposesGen_ZG_305Z)/sizeof(kExposesGen_ZG_305Z[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzGen_ZG_305Z,.from_zigbee_count=sizeof(kFzGen_ZG_305Z)/sizeof(kFzGen_ZG_305Z[0]),
    .to_zigbee=kTzGen_ZG_305Z,.to_zigbee_count=sizeof(kTzGen_ZG_305Z)/sizeof(kTzGen_ZG_305Z[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindingsGen_ZG_305Z,.bindings_count=sizeof(kBindingsGen_ZG_305Z)/sizeof(kBindingsGen_ZG_305Z[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpointsGen_ZG_305Z,.endpoint_map_count=sizeof(kEndpointsGen_ZG_305Z)/sizeof(kEndpointsGen_ZG_305Z[0]),
    .endpoint_skip_keys=kSkipGen_ZG_305Z,.endpoint_skip_keys_count=sizeof(kSkipGen_ZG_305Z)/sizeof(kSkipGen_ZG_305Z[0]),
};
}  // namespace zhc::devices::tuya
