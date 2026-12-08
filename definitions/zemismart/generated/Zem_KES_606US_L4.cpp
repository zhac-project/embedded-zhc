// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Zemismart KES-606US-L4 smart light switch, 4 gang (US) — hand port of the generated copy.
// z2m-source: zemismart.ts #KES-606US-L4  (fingerprint TS0004 / _TZ3000_nsa76jai, _TZ3000_a37eix1s)
//   m.deviceEndpoints({l1: 1 … l4: 4}), tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({endpoints: ["l1" … "l4"], powerOnBehavior2, backlightModeOffOn, indicatorMode})
//   configure: tuya.configureMagicPacket (z2m binds nothing)
//
// Per gang: state_lN, power_on_behavior_lN (manuSpecificTuya3 0xD010, postfixed). Bare: backlight_mode
// (genOnOff 0x5000, binary ON / OFF) and indicator_mode (genOnOff 0x8001). _TZ3000_a37eix1s was missing
// (it fell to the bare TS0004 definition). The generated genOnOff bind on 1 is kept (W6 cleanup pass).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::zemismart {
namespace {
const FzConverter* const kFz_KES_606US_L4[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
const TzConverter* const kTz_KES_606US_L4[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
};
constexpr const char* kModels_KES_606US_L4[] = { "TS0004" };
constexpr const char* kManus_KES_606US_L4[] = { "_TZ3000_nsa76jai", "_TZ3000_a37eix1s" };
constexpr ::zhc::EndpointLabel kEndpoints_KES_606US_L4[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4} };
constexpr const char* kSkip_KES_606US_L4[] = { "backlight_mode", "indicator_mode" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kIndicatorModes[] = { "off", "off/on", "on/off", "on" };
#define GANG(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_KES_606US_L4[] = {
    GANG("l1"), GANG("l2"), GANG("l3"), GANG("l4"),
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0,
     ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kIndicatorModes,
     sizeof(kIndicatorModes) / sizeof(kIndicatorModes[0]), ExposeCategory::Config},
};
#undef GANG
constexpr BindingSpec kBindings_KES_606US_L4[] = {
    {1, 0x0006},
};
}  // namespace

extern const PreparedDefinition kDef_KES_606US_L4{
    .zigbee_models=kModels_KES_606US_L4, .zigbee_models_count=sizeof(kModels_KES_606US_L4)/sizeof(kModels_KES_606US_L4[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_KES_606US_L4, .manufacturer_names_count=sizeof(kManus_KES_606US_L4)/sizeof(kManus_KES_606US_L4[0]),
    .model="KES-606US-L4", .vendor="Zemismart",
    .meta=nullptr, .exposes=kExposes_KES_606US_L4, .exposes_count=sizeof(kExposes_KES_606US_L4)/sizeof(kExposes_KES_606US_L4[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_KES_606US_L4, .from_zigbee_count=sizeof(kFz_KES_606US_L4)/sizeof(kFz_KES_606US_L4[0]),
    .to_zigbee=kTz_KES_606US_L4, .to_zigbee_count=sizeof(kTz_KES_606US_L4)/sizeof(kTz_KES_606US_L4[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_KES_606US_L4, .bindings_count=sizeof(kBindings_KES_606US_L4)/sizeof(kBindings_KES_606US_L4[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map       = kEndpoints_KES_606US_L4,
    .endpoint_map_count = sizeof(kEndpoints_KES_606US_L4)/sizeof(kEndpoints_KES_606US_L4[0]),
    .endpoint_skip_keys=kSkip_KES_606US_L4, .endpoint_skip_keys_count=sizeof(kSkip_KES_606US_L4)/sizeof(kSkip_KES_606US_L4[0]),
};

}  // namespace zhc::devices::zemismart
