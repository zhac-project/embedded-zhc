// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0003_switch_module_3 — 3 gang switch module.
// z2m-source: tuya.ts #TS0003_switch_module_3
//   tuyaBase() + tuyaOnOff({switchType, powerOutageMemory: m === _TZ3000_ly9apzky, endpoints: [l1, l2, l3]})
//   endpoint {l1: 1, l2: 2, l3: 3}; configure: magic packet; bind genOnOff on 1-3.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kModels[] = { "TS0003" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr const char* kEnum0[] = { "toggle", "state", "momentary" };
constexpr const char* kEnum1[] = { "on", "off", "restore" };
constexpr const char* kManus[] = {
    "_TZ3000_pf7swkqp",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
};
constexpr const char* kSkip[] = { "power_outage_memory", "switch_type" };
constexpr const char* kManus_2[] = {
    "_TZ3000_ly9apzky",
};
constexpr Expose kExposes_2[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
};
constexpr const char* kSkip_2[] = { "power_outage_memory", "switch_type" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr WhiteLabel kWhiteLabels[] = {
    {"RSH", "SB03-Zigbee"},
    {"Tuya", "QS-Zigbee-S10-3C"},
    {"Auronen", "Zigbee-3C"},
};
}  // namespace

#define DEF_TS0003_SWITCH_MODULE_3(var, manus_, exposes_, skip_, skip_count_) \
    extern const PreparedDefinition var{ \
        .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]), \
        .manufacturer_name_prefix=nullptr, \
        .manufacturer_names=manus_, .manufacturer_names_count=sizeof(manus_)/sizeof(manus_[0]), \
        .model="TS0003_switch_module_3", .vendor="Tuya", \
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
DEF_TS0003_SWITCH_MODULE_3(kDef_TS0003_switch_module_3, kManus, kExposes, kSkip, sizeof(kSkip) / sizeof(kSkip[0]))
DEF_TS0003_SWITCH_MODULE_3(kDef_TS0003_switch_module_3_2, kManus_2, kExposes_2, kSkip_2, sizeof(kSkip_2) / sizeof(kSkip_2[0]))
#undef DEF_TS0003_SWITCH_MODULE_3
}  // namespace zhc::devices::tuya
