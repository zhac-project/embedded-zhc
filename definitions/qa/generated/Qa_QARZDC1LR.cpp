// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Qa QARZDC1LR — auto-generated.
// 1 channel long range switch
// z2m-source: qa.ts #QARZDC1LR
//   fingerprint TS0001 _TZ3000_gtdswg8k, _TZ3000_qh6qjuan
//   m.deviceEndpoints({endpoints: {l1: 1}})
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff({endpoints: ["l1"], switchType: true})
//
// One relay, named as z2m names it: state_l1 (the port decoded state_l1 already but exposed a
// bare `state`). power_on_behavior (genOnOff 0x8002, off / on / previous) and switch_type (manuSpecificTuya3
// 0xD030, toggle / state / momentary) are bare, as z2m exposes them.
// configure: tuyaBase's magic packet; z2m binds nothing, the port's genOnOff bind on 1 stays.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::qa {
namespace {
const FzConverter* const kFz_QARZDC1LR[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz_QARZDC1LR[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kModels_QARZDC1LR[] = { "TS0001" };
constexpr const char* kManus_QARZDC1LR[] = { "_TZ3000_gtdswg8k", "_TZ3000_qh6qjuan" };
constexpr ::zhc::EndpointLabel kEndpoints_ARZDC1LR[] = { {"l1", 1} };
constexpr const char* kSkip_QARZDC1LR[] = { "power_on_behavior", "switch_type" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kSwitchType[] = { "toggle", "state", "momentary" };
}  // namespace

constexpr Expose kAutoExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kSwitchType,
     sizeof(kSwitchType) / sizeof(kSwitchType[0]), ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
};

extern const PreparedDefinition kDef_QARZDC1LR{
    .zigbee_models=kModels_QARZDC1LR, .zigbee_models_count=sizeof(kModels_QARZDC1LR)/sizeof(kModels_QARZDC1LR[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_QARZDC1LR, .manufacturer_names_count=sizeof(kManus_QARZDC1LR)/sizeof(kManus_QARZDC1LR[0]),
    .model="QARZDC1LR", .vendor="Qa",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QARZDC1LR, .from_zigbee_count=sizeof(kFz_QARZDC1LR)/sizeof(kFz_QARZDC1LR[0]),
    .to_zigbee=kTz_QARZDC1LR, .to_zigbee_count=sizeof(kTz_QARZDC1LR)/sizeof(kTz_QARZDC1LR[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_ARZDC1LR,
    .endpoint_map_count = sizeof(kEndpoints_ARZDC1LR)/sizeof(kEndpoints_ARZDC1LR[0]),
    .endpoint_skip_keys=kSkip_QARZDC1LR, .endpoint_skip_keys_count=sizeof(kSkip_QARZDC1LR)/sizeof(kSkip_QARZDC1LR[0]),
};

}  // namespace zhc::devices::qa
