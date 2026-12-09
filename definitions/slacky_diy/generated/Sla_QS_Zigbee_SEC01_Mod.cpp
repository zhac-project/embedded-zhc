// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: SlackyDiy QS-Zigbee-SEC01-Mod — Smart light switch module 1 gang.
// T7b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// W6-T7b: action from the shared localActionExtend decoder (slacky_diy/_actions.hpp) and z2m's command
// decoders (m.commandsOnOff / LevelCtrl / ColorCtrl / Scenes); the generator's genMultistateInput action rows
// (sweep artefacts) dropped.
// z2m-source: slacky_diy.ts #QS-Zigbee-SEC01-Mod.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/slacky_diy/_actions.hpp"

namespace zhc::devices::slacky_diy {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclWriteLookup kLk_2[] = { {"off", 0}, {"on", 1} };
constexpr ZclWriteLookup kLk_4[] = { {"toggle", 0}, {"momentary", 1}, {"multifunction", 2}, {"light_cct_control", 3}, {"light_rgb_control", 6}, {"scene", 9} };
constexpr ZclWriteLookup kLk_6[] = { {"control_relay", 0}, {"decoupled", 1} };
constexpr ZclAttrRow kRows1[] = { {0x0010, "switch_actions", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0xF000, "switch_type", 1, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])}, {0xF001, "operation_mode", 1, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("genOnOffSwitchCfg", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0xF000, "scene_id"}, {0xF001, "group_id"} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("genScenes", &kMap2);
constexpr ZclAttrRow kRows3[] = { {0x0002, "min_level"}, {0x0003, "max_level"} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = zcl_attr_fz("genLevelCtrl", &kMap3);
constexpr ZclWriteSpec kSpec1{"switch_actions", 0x0010, 0x30, 0x0000, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])};
constexpr TzConverter kTzA1 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec1);
constexpr ZclWriteSpec kSpec2{"switch_type", 0xF000, 0x30, 0x0000, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])};
constexpr TzConverter kTzA2 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec2);
constexpr ZclWriteSpec kSpec3{"operation_mode", 0xF001, 0x30, 0x0000, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])};
constexpr TzConverter kTzA3 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec3);
constexpr ZclWriteSpec kSpec4{"scene_id", 0xF000, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("genScenes", 0x0005, &kSpec4);
constexpr ZclWriteSpec kSpec5{"group_id", 0xF001, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("genScenes", 0x0005, &kSpec5);
constexpr ZclWriteSpec kSpec6{"min_level", 0x0002, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA6 = type_range_write_tz("genLevelCtrl", 0x0008, &kSpec6);
constexpr ZclWriteSpec kSpec7{"max_level", 0x0003, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA7 = type_range_write_tz("genLevelCtrl", 0x0008, &kSpec7);
constexpr const char* kV_power_on_behavior[] = { "off", "on", "toggle", "previous" };
constexpr const char* kV_switch_actions[] = { "off", "on" };
constexpr const char* kV_switch_type[] = { "toggle", "momentary", "multifunction", "light_cct_control", "light_rgb_control", "scene" };
constexpr const char* kV_operation_mode[] = { "control_relay", "decoupled" };
constexpr const char* kV_action[] = { "on", "off", "toggle", "hold", "single", "double", "triple", "quadruple", "quintuple", "release", "brightness_move_to_level", "brightness_move_up", "brightness_move_down", "brightness_step_up", "brightness_step_down", "brightness_stop", "color_temperature_move_stop", "color_temperature_move_up", "color_temperature_move_down", "color_temperature_step_up", "color_temperature_step_down", "enhanced_move_to_hue_and_saturation", "move_to_hue_and_saturation", "color_hue_step_up", "color_hue_step_down", "color_saturation_step_up", "color_saturation_step_down", "color_loop_set", "color_temperature_move", "color_move", "hue_move", "hue_stop", "move_to_saturation", "move_to_hue", "stop_move_step", "recall", "store", "add", "remove", "remove_all" };
const FzConverter* const kFz[] = {
    &kFzSlackyLocalAction,
    ZHC_FZ_COMMANDS_ON_OFF,
    ZHC_FZ_COMMANDS_LEVEL_CTRL,
    ZHC_FZ_COMMANDS_COLOR_CTRL,
    ZHC_FZ_COMMANDS_SCENES,
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzA1,
    &kFzA2,
    &kFzA3,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
    &kTzA6,
    &kTzA7,
};
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kV_power_on_behavior, sizeof(kV_power_on_behavior) / sizeof(kV_power_on_behavior[0]), ExposeCategory::Config},
    {"switch_actions", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kV_switch_actions, sizeof(kV_switch_actions) / sizeof(kV_switch_actions[0]), ExposeCategory::State},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", kV_switch_type, sizeof(kV_switch_type) / sizeof(kV_switch_type[0]), ExposeCategory::State},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Relay decoupled", kV_operation_mode, sizeof(kV_operation_mode) / sizeof(kV_operation_mode[0]), ExposeCategory::State},
    {"scene_id", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"group_id", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"min_level", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum level when decreasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_level", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum level when increasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kV_action, sizeof(kV_action) / sizeof(kV_action[0])},
};
constexpr BindingSpec kBind[] = { {1, 0x0006}, {1, 0x0012}, {1, 0x0008}, {1, 0x0300}, {1, 0x0007}, {1, 0x0005} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
    {1, 0x0007, 0xF001, 0x30, 0, 65000, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00, 0x03, 0x40 };
constexpr std::uint8_t kRead1[] = { 0x10, 0x00, 0x00, 0xF0, 0x01, 0xF0 };
constexpr std::uint8_t kRead2[] = { 0x00, 0xF0, 0x01, 0xF0 };
constexpr std::uint8_t kRead3[] = { 0x02, 0x00, 0x03, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0007, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0005, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
};
constexpr const char* kModels[] = { "QS-Zigbee-SEC01-Mod" };

}  // namespace

extern const PreparedDefinition kDef_QS_Zigbee_SEC01_Mod{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="QS-Zigbee-SEC01-Mod", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::slacky_diy
