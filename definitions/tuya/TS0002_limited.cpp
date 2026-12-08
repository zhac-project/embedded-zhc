// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0002_limited — 2 gang switch module.
// z2m-source: tuya.ts #TS0002_limited
//   tuyaBase() + tuyaOnOff({switchType, onOffCountdown, indicatorMode,
//       backlightModeOffOn: m !== _TZ3000_dershnvx, powerOnBehavior2: _TZ3000_dershnvx / mtnpt6ws / sjb7pafq,
//       endpoints: [l1, l2]}), endpoint {l1: 1, l2: 2}
//   configure: magic packet; bind genOnOff on 1 and 2.
// The predicates only pick the exposes (z2m registers every converter), so the variants share converters.
// power_on_behavior_lN = manuSpecificTuya 0xE001 / 0xD010 (powerOnBehavior2).
#include "definitions/_generic/_shared.hpp"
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
};
constexpr const char* kModels[] = { "TS0002" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kEnum0[] = { "toggle", "state", "momentary" };
constexpr const char* kEnum1[] = { "off", "off/on", "on/off", "on" };
constexpr const char* kEnum2[] = { "off", "previous", "on" };
constexpr const char* kManus[] = {
    "_TZ3000_fisb3ajo", "_TZ3000_5gey1ohx", "_TZ3000_mufwv0ry", "_TZ3000_54hjn4vs", "_TZ3000_aa5t61rh",
    "_TZ3000_in5qxhtt", "_TZ3000_ogpla3lh", "_TZ3000_i9w5mehz",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
};
constexpr const char* kSkip[] = { "backlight_mode", "indicator_mode", "switch_type" };
constexpr const char* kManus_2[] = {
    "_TZ3000_mtnpt6ws", "_TZ3000_sjb7pafq",
};
constexpr Expose kExposes_2[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
};
constexpr const char* kSkip_2[] = { "backlight_mode", "indicator_mode", "switch_type" };
constexpr const char* kManus_3[] = {
    "_TZ3000_dershnvx",
};
constexpr Expose kExposes_3[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
};
constexpr const char* kSkip_3[] = { "backlight_mode", "indicator_mode", "switch_type" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {2, 0x0006} };
constexpr WhiteLabel kWhiteLabels[] = {
    {"AVATTO", "ZWSM16-2"},
    {"PSMART", "T442"},
    {"Lonsonho", "X702A"},
    {"Homeetec", "37022463-1"},
    {"RoomsAI", "37022463-2"},
    {"Rely Electronics", "_TZ3000_dershnvx"},
};
}  // namespace

#define DEF_TS0002_LIMITED(var, manus_, exposes_, skip_, skip_count_) \
    extern const PreparedDefinition var{ \
        .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]), \
        .manufacturer_name_prefix=nullptr, \
        .manufacturer_names=manus_, .manufacturer_names_count=sizeof(manus_)/sizeof(manus_[0]), \
        .model="TS0002_limited", .vendor="Tuya", \
        .meta=nullptr, .exposes=exposes_, .exposes_count=sizeof(exposes_)/sizeof(exposes_[0]), \
        .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]), \
        .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]), \
        .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]), \
        .configure=nullptr, .on_event=nullptr, \
        .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]), \
        .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket, \
        .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount, \
        .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]), \
        .endpoint_skip_keys=skip_, .endpoint_skip_keys_count=skip_count_, \
    };
DEF_TS0002_LIMITED(kDef_TS0002_limited, kManus, kExposes, kSkip, sizeof(kSkip) / sizeof(kSkip[0]))
DEF_TS0002_LIMITED(kDef_TS0002_limited_2, kManus_2, kExposes_2, kSkip_2, sizeof(kSkip_2) / sizeof(kSkip_2[0]))
DEF_TS0002_LIMITED(kDef_TS0002_limited_3, kManus_3, kExposes_3, kSkip_3, sizeof(kSkip_3) / sizeof(kSkip_3[0]))
#undef DEF_TS0002_LIMITED
}  // namespace zhc::devices::tuya
