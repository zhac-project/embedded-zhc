// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Qa QAT42Z1H — auto-generated.
// 1 channel wall switch
// z2m-source: qa.ts #QAT42Z1H
//   fingerprint TS0001 _TZ3000_dov0a3p1
//   tuya.modernExtend.tuyaBase(), m.deviceEndpoints({endpoints: {l1: 1}}),
//   tuya.modernExtend.tuyaOnOff({endpoints: ["l1"], backlightModeOffOn: true})
//
// state_<gang> per gang. power_on_behavior (genOnOff 0x8002, off / on / previous) and
// backlight_mode (genOnOff 0x5000, binary) are device-wide and bare, as z2m exposes them
// (ruling W2-T1: z2m's fz postfixes the endpoint, a name it never exposes).
// configure: tuyaBase's magic packet; z2m binds nothing, the port's genOnOff bind on 1 stays.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::qa {
namespace {
const FzConverter* const kFz_QAT42Z1H[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
};
const TzConverter* const kTz_QAT42Z1H[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
};
constexpr const char* kModels_QAT42Z1H[] = { "TS0001" };
constexpr const char* kManus_QAT42Z1H[] = { "_TZ3000_dov0a3p1" };
constexpr ::zhc::EndpointLabel kEndpoints_QAT42Z1H[] = { {"l1", 1} };
constexpr const char* kSkip_QAT42Z1H[] = { "power_on_behavior", "backlight_mode" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
}  // namespace

constexpr Expose kAutoExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0,
     ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
};

extern const PreparedDefinition kDef_QAT42Z1H{
    .zigbee_models=kModels_QAT42Z1H, .zigbee_models_count=sizeof(kModels_QAT42Z1H)/sizeof(kModels_QAT42Z1H[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_QAT42Z1H, .manufacturer_names_count=sizeof(kManus_QAT42Z1H)/sizeof(kManus_QAT42Z1H[0]),
    .model="QAT42Z1H", .vendor="Qa",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QAT42Z1H, .from_zigbee_count=sizeof(kFz_QAT42Z1H)/sizeof(kFz_QAT42Z1H[0]),
    .to_zigbee=kTz_QAT42Z1H, .to_zigbee_count=sizeof(kTz_QAT42Z1H)/sizeof(kTz_QAT42Z1H[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_QAT42Z1H,
    .endpoint_map_count = sizeof(kEndpoints_QAT42Z1H)/sizeof(kEndpoints_QAT42Z1H[0]),
    .endpoint_skip_keys=kSkip_QAT42Z1H, .endpoint_skip_keys_count=sizeof(kSkip_QAT42Z1H)/sizeof(kSkip_QAT42Z1H[0]),
};

}  // namespace zhc::devices::qa
