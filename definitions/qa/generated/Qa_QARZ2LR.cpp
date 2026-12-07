// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Qa QARZ2LR — auto-generated.
// 2 channel long range switch
// z2m-source: qa.ts #QARZ2LR
//   fingerprint TS0002 _TZ3000_rfjctviq, _TZ3210_pdnwpnz5, _TZ3210_a2erlvb8, _TZ3000_yxmafzmd
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}}), meta {multiEndpoint}
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff({endpoints: ["l1", "l2"], switchType: true})
//
// state_lN per gang. power_on_behavior (genOnOff 0x8002, off / on / previous) and switch_type
// (manuSpecificTuya3 0xD030, toggle / state / momentary) are device-wide and bare, as z2m
// exposes them (ruling W2-T1: z2m's fz postfixes the endpoint, a name it never exposes).
// configure: tuyaBase's magic packet; z2m binds nothing, the port's genOnOff bind on 1 stays.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::qa {
namespace {
const FzConverter* const kFz_QARZ2LR[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz_QARZ2LR[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kModels_QARZ2LR[] = { "TS0002" };
constexpr const char* kManus_QARZ2LR[] = { "_TZ3000_rfjctviq", "_TZ3210_pdnwpnz5", "_TZ3210_a2erlvb8", "_TZ3000_yxmafzmd" };
constexpr ::zhc::EndpointLabel kEndpoints_ARZ2LR[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_QARZ2LR[] = { "power_on_behavior", "switch_type" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kSwitchType[] = { "toggle", "state", "momentary" };
}  // namespace

constexpr Expose kAutoExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kSwitchType,
     sizeof(kSwitchType) / sizeof(kSwitchType[0]), ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
};

extern const PreparedDefinition kDef_QARZ2LR{
    .zigbee_models=kModels_QARZ2LR, .zigbee_models_count=sizeof(kModels_QARZ2LR)/sizeof(kModels_QARZ2LR[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_QARZ2LR, .manufacturer_names_count=sizeof(kManus_QARZ2LR)/sizeof(kManus_QARZ2LR[0]),
    .model="QARZ2LR", .vendor="Qa",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QARZ2LR, .from_zigbee_count=sizeof(kFz_QARZ2LR)/sizeof(kFz_QARZ2LR[0]),
    .to_zigbee=kTz_QARZ2LR, .to_zigbee_count=sizeof(kTz_QARZ2LR)/sizeof(kTz_QARZ2LR[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_ARZ2LR,
    .endpoint_map_count = sizeof(kEndpoints_ARZ2LR)/sizeof(kEndpoints_ARZ2LR[0]),
    .endpoint_skip_keys=kSkip_QARZ2LR, .endpoint_skip_keys_count=sizeof(kSkip_QARZ2LR)/sizeof(kSkip_QARZ2LR[0]),
};

}  // namespace zhc::devices::qa
