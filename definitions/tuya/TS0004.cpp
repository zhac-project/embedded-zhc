// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0004 4-gang switch — the fallback for every TS0004 manufacturer no
// fingerprint-specific definition lists.
// z2m-source: tuya.ts #TS0004  (zigbeeModel ["TS0004"], z2m's default TS0004 definition)
//   tuya.modernExtend.tuyaBase(), m.deviceEndpoints({l1: 1 … l4: 4})
//   tuya.modernExtend.tuyaOnOff({powerOnBehavior2, backlightModeOffOn, endpoints: ["l1" … "l4"],
//                                switchType: (m) => m === "_TZ3000_r9e2w7dn" || m === "_TZ3000_excgg5kb"})
//   configure: tuya.configureMagicPacket, bind genOnOff on 1-4 (no reporting)
//
// Per gang: state_lN, power_on_behavior_lN (manuSpecificTuya3 0xD010, off / on / previous, postfixed).
// backlight_mode (genOnOff 0x5000, binary ON / OFF) bare. switch_type is z2m's only for _TZ3000_r9e2w7dn /
// _TZ3000_excgg5kb (AVATTO ZBTS60-04): not exposed here, the fallback for unlisted manufacturers.
// tuyaOnOff's configureSetPowerSourceWhenUnknown is not ported.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
};
constexpr const char* kModels[] = { "TS0004" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4} };
constexpr const char* kSkip[] = { "backlight_mode" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
#define GANG(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes[] = {
    GANG("l1"), GANG("l2"), GANG("l3"), GANG("l4"),
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0,
     ExposeCategory::Config},
};
#undef GANG
constexpr BindingSpec kBindings[] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
    {4, 0x0006},
};
}  // namespace

constexpr WhiteLabel kWhiteLabels_TS0004[] = {
    {"Tuya","DS-111"},
    {"MHCOZY","TYWB 4ch-RF"},
    {"AVATTO","TS0004_1"},
    {"Nova Digital","SA-4"},
    {"AVATTO","ZBTS60-04"},
};
extern const PreparedDefinition kDefTS0004{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0004",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0004, .white_labels_count=sizeof(kWhiteLabels_TS0004)/sizeof(kWhiteLabels_TS0004[0]),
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
