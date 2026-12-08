// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya E220-KR4N0Z0-HA power strip, 4 AC outlets + 2 USB (hand port of the generated stub).
// z2m-source: tuya.ts #E220-KR4N0Z0-HA  (zigbeeModel ["E220-KR4N0Z0-HA", "JZ-ZB-004"])
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff()   (no endpoints)
//   fromZigbee: fz.on_off_skip_duplicate_transaction; exposes: e.switch().withEndpoint("l1" … "l4")
//   endpoint {l1: 1 … l4: 4}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket, bind genOnOff on 1-4 (no reporting)
//
// state_l1 … state_l4; tuyaOnOff() also exposes a bare `state` (written to endpoint 1) and a bare
// power_on_behavior (genOnOff moesStartUpOnOff 0x8002, ruling W2-T1). The duplicate-transaction filter
// has no hub equivalent: a repeated onOff report publishes the same state again.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
};
constexpr const char* kModels[] = { "E220-KR4N0Z0-HA", "JZ-ZB-004" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4} };
constexpr const char* kSkip[] = { "power_on_behavior" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings[] = {
    {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006},
};
}  // namespace

constexpr WhiteLabel kWhiteLabels_E220_KR4N0Z0_HA[] = {
    {"LELLKI","WP33-EU"},
};
extern const PreparedDefinition kDefE220_KR4N0Z0_HA{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="E220-KR4N0Z0-HA",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_E220_KR4N0Z0_HA, .white_labels_count=sizeof(kWhiteLabels_E220_KR4N0Z0_HA)/sizeof(kWhiteLabels_E220_KR4N0Z0_HA[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints,.endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip,.endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};
}  // namespace zhc::devices::tuya
