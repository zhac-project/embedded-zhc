// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Qa QARZ3LR — auto-generated.
// 3 channel long range switch
// z2m-source: qa.ts #QARZ3LR
//   fingerprint TS0003 _TZ3000_zeuulson, _TZ33000_d9yfgzur
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3}}), meta {multiEndpoint}
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff({endpoints: ["l1", "l2", "l3"], switchType: true})
//
// state_lN per gang. power_on_behavior (genOnOff 0x8002, off / on / previous) and switch_type
// (manuSpecificTuya3 0xD030, toggle / state / momentary) are device-wide and bare, as z2m
// exposes them (ruling W2-T1: z2m's fz postfixes the endpoint, a name it never exposes).
// configure: tuyaBase's magic packet; z2m binds nothing, the port's genOnOff bind on 1 stays.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::qa {
namespace {
const FzConverter* const kFz_QARZ3LR[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz_QARZ3LR[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kModels_QARZ3LR[] = { "TS0003" };
constexpr const char* kManus_QARZ3LR[] = { "_TZ3000_zeuulson", "_TZ33000_d9yfgzur" };
constexpr ::zhc::EndpointLabel kEndpoints_ARZ3LR[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr const char* kSkip_QARZ3LR[] = { "power_on_behavior", "switch_type" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kSwitchType[] = { "toggle", "state", "momentary" };
}  // namespace

constexpr Expose kAutoExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kSwitchType,
     sizeof(kSwitchType) / sizeof(kSwitchType[0]), ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
};

extern const PreparedDefinition kDef_QARZ3LR{
    .zigbee_models=kModels_QARZ3LR, .zigbee_models_count=sizeof(kModels_QARZ3LR)/sizeof(kModels_QARZ3LR[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_QARZ3LR, .manufacturer_names_count=sizeof(kManus_QARZ3LR)/sizeof(kManus_QARZ3LR[0]),
    .model="QARZ3LR", .vendor="Qa",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QARZ3LR, .from_zigbee_count=sizeof(kFz_QARZ3LR)/sizeof(kFz_QARZ3LR[0]),
    .to_zigbee=kTz_QARZ3LR, .to_zigbee_count=sizeof(kTz_QARZ3LR)/sizeof(kTz_QARZ3LR[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_ARZ3LR,
    .endpoint_map_count = sizeof(kEndpoints_ARZ3LR)/sizeof(kEndpoints_ARZ3LR[0]),
    .endpoint_skip_keys=kSkip_QARZ3LR, .endpoint_skip_keys_count=sizeof(kSkip_QARZ3LR)/sizeof(kSkip_QARZ3LR[0]),
};

}  // namespace zhc::devices::qa
