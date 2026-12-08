// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0002 2-gang switch — the fallback for every TS0002 manufacturer no
// fingerprint-specific definition lists.
// z2m-source: tuya.ts #TS0002  (zigbeeModel ["TS0002"], z2m's default TS0002 definition)
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({switchType, powerOnBehavior2, backlightModeOffOn: (m) => m !== "_TZ3000_criiahcg",
//                                indicatorMode, onOffCountdown, inchingSwitch, endpoints: ["l1", "l2"]})
//   endpoint {l1: 1, l2: 2}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket, bind genOnOff on 1 and 2 (no reporting)
//
// Per gang: state_lN, countdown_lN (genOnOff onTime / offWaitTime, set by onWithTimedOff) and
// power_on_behavior_lN (manuSpecificTuya3 0xD010, off / on / previous; its fz postfixes the endpoint).
// Device-wide and bare, as z2m's fz returns them: switch_type (0xD030), backlight_mode (genOnOff 0x5000
// tuyaBacklightSwitch, binary ON / OFF), indicator_mode (genOnOff 0x8001).
// inching_control_set + inching_control_N / inching_time_N: definitions/tuya/inching.hpp (W6-T3). Not ported:
// tuyaOnOff's configureSetPowerSourceWhenUnknown. Static exposes: the Moes
// ZM4LT2 (_TZ3000_criiahcg), which z2m shows without backlight_mode, lists it too.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/inching.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaSwitchType,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaSwitchType,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    ZHC_TUYA_INCHING_TZ_2,
};
constexpr const char* kModels[] = { "TS0002" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip[] = { "switch_type", "backlight_mode", "indicator_mode" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kSwitchTypes[] = { "toggle", "state", "momentary" };
constexpr const char* kIndicatorModes[] = { "off", "off/on", "on/off", "on" };
// tuyaExposes.countdown(): 0 … 43200 s, step 1.
#define GANG(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"countdown_" l, ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, \
     0, 43200, 1}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes[] = {
    GANG("l1"), GANG("l2"),
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kSwitchTypes,
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0,
     ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kIndicatorModes,
     sizeof(kIndicatorModes) / sizeof(kIndicatorModes[0]), ExposeCategory::Config},
    ZHC_TUYA_INCHING_EXPOSES_2,
};
#undef GANG
constexpr BindingSpec kBindings[] = {
    {1, 0x0006},
    {2, 0x0006},
};
}  // namespace

constexpr WhiteLabel kWhiteLabels_TS0002[] = {
    {"Zemismart","TB26-2"},
    {"PSMART","T462"},
    {"Nova Digital","FZB-2"},
    {"iHseno","_TZ3000_zxrfobzw"},
    {"Moes","ZM4LT2"},
    {"Tuya","ZG-2002-RF"},
    {"Zemismart","ZM-CSW002-D_switch"},
    {"Lonsonho","X702"},
    {"AVATTO","ZTS02"},
};
extern const PreparedDefinition kDefTS0002{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0002",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0002, .white_labels_count=sizeof(kWhiteLabels_TS0002)/sizeof(kWhiteLabels_TS0002[0]),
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
