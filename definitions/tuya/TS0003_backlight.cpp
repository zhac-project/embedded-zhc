// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0003_switch_3_gang_with_backlight.
// z2m-source: tuya.ts #TS0003_switch_3_gang_with_backlight
//   tuyaBase() + deviceEndpoints {l1: 1, l2: 2, l3: 3} + tuyaOnOff({onOffCountdown: m !== pfc7i3kt,
//       powerOnBehavior2: m !== nwidmc4n / ok0ggpk7, indicatorMode: m !== nwidmc4n / pfc7i3kt,
//       inchingSwitch, backlightModeOffOn: m !== pfc7i3kt, powerOutageMemory: nwidmc4n / ok0ggpk7,
//       switchType: nwidmc4n / pfc7i3kt, endpoints: [l1, l2, l3]})
//   configure: magic packet; bind genOnOff on 1-3.
// z2m exposes one bare `countdown` (state + set) when onOffCountdown is a predicate; decoded under that name
// (ruling W2-T1). inching_control_set: definitions/tuya/inching.hpp (W6-T3;
// writers on all four definitions as z2m's toZigbee, exposes except _TZ3210_ok0ggpk7 / _TZ3000_pfc7i3kt).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/inching.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    // Deviation (W6-T3 ruling M-2): this z2m definition lacks addTuyaCommonPrivateCluster, so z2m's own
    // inching write throws UNSUPPORTED_CLUSTER and sends nothing; ZHAC sends z2m's frame (feature as intended).
    ZHC_TUYA_INCHING_TZ_3,
};
constexpr const char* kModels[] = { "TS0003" };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_987a836e801f;
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "off", "off/on", "on/off", "on" };
constexpr const char* kEnum2[] = { "on", "off", "restore" };
constexpr const char* kEnum3[] = { "toggle", "state", "momentary" };
constexpr const char* kManus[] = {
    "_TZ3000_rhkfbfcv", "_TZ3000_empogkya", "_TZ3000_lubfc1t5", "_TZ3000_lsunm46z", "_TZ3000_v4l4b0lp",
    "_TZ3000_uilitwsy", "_TZ3000_66fekqhh", "_TZ3000_ok0ggpk7", "_TZ3000_aknpkt02", "_TZ3210_xfbmf71h",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    ZHC_TUYA_INCHING_EXPOSES_3,
};
constexpr const char* kSkip[] = { "backlight_mode", "countdown", "indicator_mode", "power_outage_memory", "switch_type" };
constexpr const char* kManus_2[] = {
    "_TZ3210_ok0ggpk7",
};
constexpr Expose kExposes_2[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
};
constexpr const char* kSkip_2[] = { "backlight_mode", "countdown", "indicator_mode", "power_outage_memory", "switch_type" };
constexpr const char* kManus_3[] = {
    "_TZ3000_nwidmc4n",
};
constexpr Expose kExposes_3[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum3, sizeof(kEnum3) / sizeof(kEnum3[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    ZHC_TUYA_INCHING_EXPOSES_3,
};
constexpr const char* kSkip_3[] = { "backlight_mode", "countdown", "indicator_mode", "power_outage_memory", "switch_type" };
constexpr const char* kManus_4[] = {
    "_TZ3000_pfc7i3kt",
};
constexpr Expose kExposes_4[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum3, sizeof(kEnum3) / sizeof(kEnum3[0]), ExposeCategory::Config},
};
constexpr const char* kSkip_4[] = { "backlight_mode", "countdown", "indicator_mode", "power_outage_memory", "switch_type" };
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
constexpr WhiteLabel kWhiteLabels[] = {
    {"Moes", "MS-104CZ"},
    {"Lonsonho", "X703A"},
    {"Zemismart", "ZM-L03E-Z"},
    {"Zemismart", "KES-606US-L3"},
    {"AVATTO", "ZWOT16-W2"},
    {"AVATTO", "ZBTS60-03"},
    {"Tuya", "M10Z"},
    {"Zemismart", "ZMO-606-S2"},
    {"Nova Digital", "NTZB-02"},
    {"Nova Digital", "SA-WK-2C"},
};
}  // namespace

#define DEF_TS0003_BACKLIGHT(var, manus_, exposes_, skip_, skip_count_) \
    extern const PreparedDefinition var{ \
        .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]), \
        .manufacturer_name_prefix=nullptr, \
        .manufacturer_names=manus_, .manufacturer_names_count=sizeof(manus_)/sizeof(manus_[0]), \
        .model="TS0003_switch_3_gang_with_backlight", .vendor="Tuya", \
        .meta=nullptr, .exposes=exposes_, .exposes_count=sizeof(exposes_)/sizeof(exposes_[0]), \
        .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]), \
        .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]), \
        .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]), \
        .configure=nullptr, .on_event=nullptr, \
        .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]), \
        .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket, \
        .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount, \
        .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]), \
        .endpoint_skip_keys=skip_, .endpoint_skip_keys_count=skip_count_, .power_source_when_unknown=0x01, \
    };
DEF_TS0003_BACKLIGHT(kDef_TS0003_backlight, kManus, kExposes, kSkip, sizeof(kSkip) / sizeof(kSkip[0]))
DEF_TS0003_BACKLIGHT(kDef_TS0003_backlight_2, kManus_2, kExposes_2, kSkip_2, sizeof(kSkip_2) / sizeof(kSkip_2[0]))
DEF_TS0003_BACKLIGHT(kDef_TS0003_backlight_3, kManus_3, kExposes_3, kSkip_3, sizeof(kSkip_3) / sizeof(kSkip_3[0]))
DEF_TS0003_BACKLIGHT(kDef_TS0003_backlight_4, kManus_4, kExposes_4, kSkip_4, sizeof(kSkip_4) / sizeof(kSkip_4[0]))
#undef DEF_TS0003_BACKLIGHT
}  // namespace zhc::devices::tuya
