// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0006 6-gang switch module with neutral (hand port; was a generated stub that bound
// manuSpecificTuya and decoded nothing but `action`).
// z2m-source: tuya.ts #TS0006  (zigbeeModel ["TS0006"])
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff()   (no endpoints)
//   exposes: e.switch().withEndpoint("l1" … "l6"); endpoint {l1: 1 … l6: 6}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket, bind genOnOff on 1-6 (no reporting)
//
// state_l1 … state_l6 per gang; tuyaOnOff() also exposes a bare `state` (written to endpoint 1) and a
// bare power_on_behavior (genOnOff moesStartUpOnOff 0x8002), decoded under that name (ruling W2-T1).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFzGen_TS0006[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
};
const TzConverter* const kTzGen_TS0006[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
};
constexpr const char* kModelsGen_TS0006[] = { "TS0006" };
constexpr ::zhc::EndpointLabel kEndpointsGen_TS0006[] = {
    {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"l5", 5}, {"l6", 6},
};
constexpr const char* kSkipGen_TS0006[] = { "power_on_behavior" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kExposesGen_TS0006[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindingsGen_TS0006[] = {
    {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006}, {6, 0x0006},
};
}  // namespace

constexpr WhiteLabel kWhiteLabels_Gen_TS0006[] = {
    {"AVATTO","TS0006_1"},
};
extern const PreparedDefinition kDefGen_TS0006{
    .zigbee_models=kModelsGen_TS0006,.zigbee_models_count=sizeof(kModelsGen_TS0006)/sizeof(kModelsGen_TS0006[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0006",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposesGen_TS0006,.exposes_count=sizeof(kExposesGen_TS0006)/sizeof(kExposesGen_TS0006[0]),
    .white_labels=kWhiteLabels_Gen_TS0006, .white_labels_count=sizeof(kWhiteLabels_Gen_TS0006)/sizeof(kWhiteLabels_Gen_TS0006[0]),
    .from_zigbee=kFzGen_TS0006,.from_zigbee_count=sizeof(kFzGen_TS0006)/sizeof(kFzGen_TS0006[0]),
    .to_zigbee=kTzGen_TS0006,.to_zigbee_count=sizeof(kTzGen_TS0006)/sizeof(kTzGen_TS0006[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindingsGen_TS0006,.bindings_count=sizeof(kBindingsGen_TS0006)/sizeof(kBindingsGen_TS0006[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpointsGen_TS0006,.endpoint_map_count=sizeof(kEndpointsGen_TS0006)/sizeof(kEndpointsGen_TS0006[0]),
    .endpoint_skip_keys=kSkipGen_TS0006,.endpoint_skip_keys_count=sizeof(kSkipGen_TS0006)/sizeof(kSkipGen_TS0006[0]),
};
}  // namespace zhc::devices::tuya
