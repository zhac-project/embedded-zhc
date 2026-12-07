// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Qa QARZ1DC — auto-generated.
// 1 channel switch
// z2m-source: qa.ts #QARZ1DC
//   fingerprint TS000F _TZ3210_a2erlvb8
//   m.deviceEndpoints({endpoints: {l1: 1}})
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff({endpoints: ["l1"]})
//
// One relay, named as z2m names it: state_l1 (the port decoded state_l1 already but exposed a
// bare `state`). power_on_behavior (genOnOff 0x8002, off / on / previous) is
// bare, as z2m exposes it.
// configure: tuyaBase's magic packet; z2m binds nothing, the port's genOnOff bind on 1 stays.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::qa {
namespace {
const FzConverter* const kFz_QARZ1DC[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
};
const TzConverter* const kTz_QARZ1DC[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
};
constexpr const char* kModels_QARZ1DC[] = { "TS000F" };
constexpr const char* kManus_QARZ1DC[] = { "_TZ3210_a2erlvb8" };
constexpr ::zhc::EndpointLabel kEndpoints_ARZ1DC[] = { {"l1", 1} };
constexpr const char* kSkip_QARZ1DC[] = { "power_on_behavior" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
}  // namespace

constexpr Expose kAutoExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
};

extern const PreparedDefinition kDef_QARZ1DC{
    .zigbee_models=kModels_QARZ1DC, .zigbee_models_count=sizeof(kModels_QARZ1DC)/sizeof(kModels_QARZ1DC[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_QARZ1DC, .manufacturer_names_count=sizeof(kManus_QARZ1DC)/sizeof(kManus_QARZ1DC[0]),
    .model="QARZ1DC", .vendor="Qa",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QARZ1DC, .from_zigbee_count=sizeof(kFz_QARZ1DC)/sizeof(kFz_QARZ1DC[0]),
    .to_zigbee=kTz_QARZ1DC, .to_zigbee_count=sizeof(kTz_QARZ1DC)/sizeof(kTz_QARZ1DC[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_ARZ1DC,
    .endpoint_map_count = sizeof(kEndpoints_ARZ1DC)/sizeof(kEndpoints_ARZ1DC[0]),
    .endpoint_skip_keys=kSkip_QARZ1DC, .endpoint_skip_keys_count=sizeof(kSkip_QARZ1DC)/sizeof(kSkip_QARZ1DC[0]),
};

}  // namespace zhc::devices::qa
