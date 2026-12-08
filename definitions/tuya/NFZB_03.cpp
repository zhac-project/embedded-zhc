// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Nova Digital NFZB-03 — 3 gang switch with power-on behavior and indicator mode.
// z2m-source: tuya.ts #NFZB-03
//   tuyaBase() + deviceEndpoints {l1: 1, l2: 2, l3: 3} + tuyaOnOff({endpoints: [l1, l2, l3],
//       powerOutageMemory, switchType: m !== _TZ3210_aracgljk, indicatorMode, backlightModeOffOn,
//       inchingSwitch, onOffCountdown}) + addTuyaCommonPrivateCluster
//   configure: magic packet; bind genOnOff on 1-3.
// inching_control_set: definitions/tuya/inching.hpp (W6-T3).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/inching.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    ZHC_TUYA_INCHING_TZ_3,
};
constexpr const char* kModels[] = { "TS0003" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr const char* kEnum0[] = { "on", "off", "restore" };
constexpr const char* kEnum1[] = { "toggle", "state", "momentary" };
constexpr const char* kEnum2[] = { "off", "off/on", "on/off", "on" };
constexpr const char* kManus[] = {
    "_TZ3000_fawk5xjv", "_TZ3000_bvij6kod", "_TZ3000_aracgljk", "_TZ3210_fawk5xjv",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l3", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    ZHC_TUYA_INCHING_EXPOSES_3,
};
constexpr const char* kSkip[] = { "backlight_mode", "indicator_mode", "power_outage_memory", "switch_type" };
constexpr const char* kManus_2[] = {
    "_TZ3210_aracgljk",
};
constexpr Expose kExposes_2[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l3", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    ZHC_TUYA_INCHING_EXPOSES_3,
};
constexpr const char* kSkip_2[] = { "backlight_mode", "indicator_mode", "power_outage_memory", "switch_type" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr WhiteLabel kWhiteLabels[] = {
    {"Nova Digital", "SA-3"},
};
}  // namespace

#define DEF_NFZB_03(var, manus_, exposes_, skip_, skip_count_) \
    extern const PreparedDefinition var{ \
        .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]), \
        .manufacturer_name_prefix=nullptr, \
        .manufacturer_names=manus_, .manufacturer_names_count=sizeof(manus_)/sizeof(manus_[0]), \
        .model="NFZB-03", .vendor="Nova Digital", \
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
DEF_NFZB_03(kDef_NFZB_03, kManus, kExposes, kSkip, sizeof(kSkip) / sizeof(kSkip[0]))
DEF_NFZB_03(kDef_NFZB_03_2, kManus_2, kExposes_2, kSkip_2, sizeof(kSkip_2) / sizeof(kSkip_2[0]))
#undef DEF_NFZB_03
}  // namespace zhc::devices::tuya
