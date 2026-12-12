// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0001_switch_module — 1 gang switch module.
// z2m-source: tuya.ts #TS0001_switch_module
//   tuyaBase() + tuyaOnOff({switchType, onOffCountdown: m !== _TZ3000_xfxpoxe0, indicatorMode: m !== xfxpoxe0,
//       powerOutageMemory, backlightModeOffOn: m === xfxpoxe0, inchingSwitch: m === _TZ3000_afgzktgb})
//   configure: magic packet; bind genOnOff on 1.
// z2m exposes countdown state + set when onOffCountdown is a predicate. Inching writers for every
// manufacturer (z2m toZigbee, W6-T3); the _TZ3000_afgzktgb-only exposes are deferred (shared definition).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/inching.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_d429db556390;
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    // Deviation (W6-T3 ruling M-2): this z2m definition lacks addTuyaCommonPrivateCluster, so z2m's own
    // inching write throws UNSUPPORTED_CLUSTER and sends nothing; ZHAC sends z2m's frame (feature as intended).
    ZHC_TUYA_INCHING_TZ_1,
};
constexpr const char* kEnum0[] = { "on", "off", "restore" };
constexpr const char* kEnum1[] = { "toggle", "state", "momentary" };
constexpr const char* kEnum2[] = { "off", "off/on", "on/off", "on" };
constexpr const char* kModels[] = { "TS0001" };
constexpr const char* kManus[] = {
    "_TZ3000_tqlv4ug4", "_TZ3210_tqlv4ug4", "_TZ3000_gjrubzje", "_TZ3000_tygpxwqa", "_TZ3000_4rbqgcuv",
    "_TZ3000_veu2v775", "_TZ3000_prits6g4", "_TZ3210_9hbau615", "_TZ3000_qamj2vnn", "_TZ3000_n6fqajob",
    "_TZ3000_9il3ag1z",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
};
// Task 58 (z2m inchingSwitch predicate: m === "_TZ3000_afgzktgb", tuya.ts): the one manufacturer that shows the inching controls has a definition of its own.
constexpr const char* kManus_inching[] = { "_TZ3000_afgzktgb" };
constexpr Expose kExposes_inching[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
    ZHC_TUYA_INCHING_EXPOSES_1,
};

constexpr const char* kManus_v2[] = {
    "_TZ3000_xfxpoxe0",
};
constexpr Expose kExposes_v2[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
constexpr WhiteLabel kWhiteLabels[] = {
    {"OXT", "SWTZ21"},
    {"Moes", "ZM-104-M"},
    {"AVATTO", "ZWSM16-1"},
    {"AVATTO", "ZWSM16-DC-1"},
    {"AVATTO", "ZBTS60-01"},
    {"Moes", "ZM4LT1"},
    {"Nous", "B6Z"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0001_switch_module{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0001_switch_module", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .power_source_when_unknown=0x01,
};
extern const PreparedDefinition kDef_TS0001_switch_module_inching{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_inching, .manufacturer_names_count=sizeof(kManus_inching)/sizeof(kManus_inching[0]),
    .model="TS0001_switch_module", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes_inching, .exposes_count=sizeof(kExposes_inching)/sizeof(kExposes_inching[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .power_source_when_unknown=0x01,
};
extern const PreparedDefinition kDef_TS0001_switch_module_v2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v2, .manufacturer_names_count=sizeof(kManus_v2)/sizeof(kManus_v2[0]),
    .model="TS0001_switch_module", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes_v2, .exposes_count=sizeof(kExposes_v2)/sizeof(kExposes_v2[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
