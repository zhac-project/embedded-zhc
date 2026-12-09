// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: SlackyDiy TS0044-z-SlD — Tuya wireless switch with 4 buttons with custom firmware.
// T7b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// W6-T7b: action from the shared localActionExtend decoder (slacky_diy/_actions.hpp) and z2m's command
// decoders (m.commandsOnOff / LevelCtrl / ColorCtrl / Scenes); the generator's genMultistateInput action rows
// (sweep artefacts) dropped.
// z2m-source: slacky_diy.ts #TS0044-z-SlD.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/slacky_diy/_actions.hpp"
#include "definitions/_shared_tables/tables.hpp"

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

constexpr ZclWriteLookup kLk_0[] = { {"off", 0}, {"on", 1}, {"toggle", 2} };
constexpr ZclWriteLookup kLk_8[] = { {"toggle", 0}, {"momentary", 1}, {"multifunction", 2}, {"brightness_level", 3}, {"brightness_level_up", 4}, {"brightness_level_down", 5}, {"move_to_color_temperature", 6}, {"move_to_color_temperature_up", 7}, {"move_to_color_temperature_down", 8}, {"scene", 9} };
constexpr ZclAttrRow kRows0[] = { {0x0010, "switch_actions", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0xF000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap0), 1);
constexpr ZclAttrRow kRows1[] = { {0x0010, "switch_actions", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0xF000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap1), 2);
constexpr ZclAttrRow kRows2[] = { {0x0010, "switch_actions", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0xF000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap2), 3);
constexpr ZclAttrRow kRows3[] = { {0x0010, "switch_actions", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0xF000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap3), 4);
constexpr ZclAttrRow kRows4[] = { {0xF000, "scene_id"}, {0xF001, "group_id"} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x0000};
constexpr FzConverter kFzA4 = on_endpoint(zcl_attr_fz("genScenes", &kMap4), 1);
constexpr ZclAttrRow kRows5[] = { {0xF000, "scene_id"}, {0xF001, "group_id"} };
constexpr ZclAttrMap kMap5{kRows5, sizeof(kRows5) / sizeof(kRows5[0]), 0x0000};
constexpr FzConverter kFzA5 = on_endpoint(zcl_attr_fz("genScenes", &kMap5), 2);
constexpr ZclAttrRow kRows6[] = { {0xF000, "scene_id"}, {0xF001, "group_id"} };
constexpr ZclAttrMap kMap6{kRows6, sizeof(kRows6) / sizeof(kRows6[0]), 0x0000};
constexpr FzConverter kFzA6 = on_endpoint(zcl_attr_fz("genScenes", &kMap6), 3);
constexpr ZclAttrRow kRows7[] = { {0xF000, "scene_id"}, {0xF001, "group_id"} };
constexpr ZclAttrMap kMap7{kRows7, sizeof(kRows7) / sizeof(kRows7[0]), 0x0000};
constexpr FzConverter kFzA7 = on_endpoint(zcl_attr_fz("genScenes", &kMap7), 4);
constexpr ZclAttrRow kRows8[] = { {0x0002, "min_level"}, {0x0003, "max_level"} };
constexpr ZclAttrMap kMap8{kRows8, sizeof(kRows8) / sizeof(kRows8[0]), 0x0000};
constexpr FzConverter kFzA8 = on_endpoint(zcl_attr_fz("genLevelCtrl", &kMap8), 1);
constexpr ZclAttrRow kRows9[] = { {0x0002, "min_level"}, {0x0003, "max_level"} };
constexpr ZclAttrMap kMap9{kRows9, sizeof(kRows9) / sizeof(kRows9[0]), 0x0000};
constexpr FzConverter kFzA9 = on_endpoint(zcl_attr_fz("genLevelCtrl", &kMap9), 2);
constexpr ZclAttrRow kRows10[] = { {0x0002, "min_level"}, {0x0003, "max_level"} };
constexpr ZclAttrMap kMap10{kRows10, sizeof(kRows10) / sizeof(kRows10[0]), 0x0000};
constexpr FzConverter kFzA10 = on_endpoint(zcl_attr_fz("genLevelCtrl", &kMap10), 3);
constexpr ZclAttrRow kRows11[] = { {0x0002, "min_level"}, {0x0003, "max_level"} };
constexpr ZclAttrMap kMap11{kRows11, sizeof(kRows11) / sizeof(kRows11[0]), 0x0000};
constexpr FzConverter kFzA11 = on_endpoint(zcl_attr_fz("genLevelCtrl", &kMap11), 4);
constexpr ZclWriteSpec kSpec0{"switch_actions", 0x0010, 0x30, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec0);
constexpr ZclWriteSpec kSpec1{"switch_type", 0xF000, 0x30, 0x0000, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])};
constexpr TzConverter kTzA1 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec1);
constexpr ZclWriteSpec kSpec2{"scene_id", 0xF000, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA2 = type_range_write_tz("genScenes", 0x0005, &kSpec2);
constexpr ZclWriteSpec kSpec3{"group_id", 0xF001, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA3 = type_range_write_tz("genScenes", 0x0005, &kSpec3);
constexpr ZclWriteSpec kSpec4{"min_level", 0x0002, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("genLevelCtrl", 0x0008, &kSpec4);
constexpr ZclWriteSpec kSpec5{"max_level", 0x0003, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("genLevelCtrl", 0x0008, &kSpec5);
constexpr const char* kV_switch_actions_1[] = { "off", "on", "toggle" };
constexpr const char* kV_switch_actions_2[] = { "off", "on", "toggle" };
constexpr const char* kV_switch_actions_3[] = { "off", "on", "toggle" };
constexpr const char* kV_switch_actions_4[] = { "off", "on", "toggle" };
constexpr const char* kV_switch_type_1[] = { "toggle", "momentary", "multifunction", "brightness_level", "brightness_level_up", "brightness_level_down", "move_to_color_temperature", "move_to_color_temperature_up", "move_to_color_temperature_down", "scene" };
constexpr const char* kV_switch_type_2[] = { "toggle", "momentary", "multifunction", "brightness_level", "brightness_level_up", "brightness_level_down", "move_to_color_temperature", "move_to_color_temperature_up", "move_to_color_temperature_down", "scene" };
constexpr const char* kV_switch_type_3[] = { "toggle", "momentary", "multifunction", "brightness_level", "brightness_level_up", "brightness_level_down", "move_to_color_temperature", "move_to_color_temperature_up", "move_to_color_temperature_down", "scene" };
constexpr const char* kV_switch_type_4[] = { "toggle", "momentary", "multifunction", "brightness_level", "brightness_level_up", "brightness_level_down", "move_to_color_temperature", "move_to_color_temperature_up", "move_to_color_temperature_down", "scene" };
constexpr const char* kV_action[] = { "on_1", "on_2", "on_3", "on_4", "off_1", "off_2", "off_3", "off_4", "toggle_1", "toggle_2", "toggle_3", "toggle_4", "hold_1", "hold_2", "hold_3", "hold_4", "single_1", "single_2", "single_3", "single_4", "double_1", "double_2", "double_3", "double_4", "triple_1", "triple_2", "triple_3", "triple_4", "quadruple_1", "quadruple_2", "quadruple_3", "quadruple_4", "quintuple_1", "quintuple_2", "quintuple_3", "quintuple_4", "release_1", "release_2", "release_3", "release_4", "brightness_move_to_level_1", "brightness_move_to_level_2", "brightness_move_to_level_3", "brightness_move_to_level_4", "brightness_move_up_1", "brightness_move_up_2", "brightness_move_up_3", "brightness_move_up_4", "brightness_move_down_1", "brightness_move_down_2", "brightness_move_down_3", "brightness_move_down_4", "brightness_step_up_1", "brightness_step_up_2", "brightness_step_up_3", "brightness_step_up_4", "brightness_step_down_1", "brightness_step_down_2", "brightness_step_down_3", "brightness_step_down_4", "brightness_stop_1", "brightness_stop_2", "brightness_stop_3", "brightness_stop_4", "color_temperature_move_stop_1", "color_temperature_move_stop_2", "color_temperature_move_stop_3", "color_temperature_move_stop_4", "color_temperature_move_up_1", "color_temperature_move_up_2", "color_temperature_move_up_3", "color_temperature_move_up_4", "color_temperature_move_down_1", "color_temperature_move_down_2", "color_temperature_move_down_3", "color_temperature_move_down_4", "color_temperature_step_up_1", "color_temperature_step_up_2", "color_temperature_step_up_3", "color_temperature_step_up_4", "color_temperature_step_down_1", "color_temperature_step_down_2", "color_temperature_step_down_3", "color_temperature_step_down_4", "enhanced_move_to_hue_and_saturation_1", "enhanced_move_to_hue_and_saturation_2", "enhanced_move_to_hue_and_saturation_3", "enhanced_move_to_hue_and_saturation_4", "move_to_hue_and_saturation_1", "move_to_hue_and_saturation_2", "move_to_hue_and_saturation_3", "move_to_hue_and_saturation_4", "color_hue_step_up_1", "color_hue_step_up_2", "color_hue_step_up_3", "color_hue_step_up_4", "color_hue_step_down_1", "color_hue_step_down_2", "color_hue_step_down_3", "color_hue_step_down_4", "color_saturation_step_up_1", "color_saturation_step_up_2", "color_saturation_step_up_3", "color_saturation_step_up_4", "color_saturation_step_down_1", "color_saturation_step_down_2", "color_saturation_step_down_3", "color_saturation_step_down_4", "color_loop_set_1", "color_loop_set_2", "color_loop_set_3", "color_loop_set_4", "color_temperature_move_1", "color_temperature_move_2", "color_temperature_move_3", "color_temperature_move_4", "color_move_1", "color_move_2", "color_move_3", "color_move_4", "hue_move_1", "hue_move_2", "hue_move_3", "hue_move_4", "hue_stop_1", "hue_stop_2", "hue_stop_3", "hue_stop_4", "move_to_saturation_1", "move_to_saturation_2", "move_to_saturation_3", "move_to_saturation_4", "move_to_hue_1", "move_to_hue_2", "move_to_hue_3", "move_to_hue_4", "stop_move_step_1", "stop_move_step_2", "stop_move_step_3", "stop_move_step_4", "recall_1", "recall_2", "recall_3", "recall_4", "store_1", "store_2", "store_3", "store_4", "add_1", "add_2", "add_3", "add_4", "remove_1", "remove_2", "remove_3", "remove_4", "remove_all_1", "remove_all_2", "remove_all_3", "remove_all_4" };
const FzConverter* const kFz[] = {
    &kFzSlackyLocalAction,
    ZHC_FZ_COMMANDS_ON_OFF,
    ZHC_FZ_COMMANDS_LEVEL_CTRL,
    ZHC_FZ_COMMANDS_COLOR_CTRL,
    ZHC_FZ_COMMANDS_SCENES,
    &::zhc::generic::kFzBattery,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
    &kFzA5,
    &kFzA6,
    &kFzA7,
    &kFzA8,
    &kFzA9,
    &kFzA10,
    &kFzA11,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"switch_actions_1", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kV_switch_actions_1, sizeof(kV_switch_actions_1) / sizeof(kV_switch_actions_1[0]), ExposeCategory::State},
    {"switch_actions_2", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kV_switch_actions_2, sizeof(kV_switch_actions_2) / sizeof(kV_switch_actions_2[0]), ExposeCategory::State},
    {"switch_actions_3", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kV_switch_actions_3, sizeof(kV_switch_actions_3) / sizeof(kV_switch_actions_3[0]), ExposeCategory::State},
    {"switch_actions_4", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kV_switch_actions_4, sizeof(kV_switch_actions_4) / sizeof(kV_switch_actions_4[0]), ExposeCategory::State},
    {"switch_type_1", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", kV_switch_type_1, sizeof(kV_switch_type_1) / sizeof(kV_switch_type_1[0]), ExposeCategory::State},
    {"switch_type_2", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", kV_switch_type_2, sizeof(kV_switch_type_2) / sizeof(kV_switch_type_2[0]), ExposeCategory::State},
    {"switch_type_3", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", kV_switch_type_3, sizeof(kV_switch_type_3) / sizeof(kV_switch_type_3[0]), ExposeCategory::State},
    {"switch_type_4", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", kV_switch_type_4, sizeof(kV_switch_type_4) / sizeof(kV_switch_type_4[0]), ExposeCategory::State},
    {"scene_id_1", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_2", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_3", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_4", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"group_id_1", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_2", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_3", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_4", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"min_level_1", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum level when decreasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"min_level_2", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum level when decreasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"min_level_3", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum level when decreasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"min_level_4", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum level when decreasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_level_1", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum level when increasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_level_2", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum level when increasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_level_3", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum level when increasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_level_4", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum level when increasing", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kV_action, sizeof(kV_action) / sizeof(kV_action[0])},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_9dd9d1c54754;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_0f7992194bac;
constexpr std::uint8_t kRead0[] = { 0x21, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x10, 0x00, 0x00, 0xF0 };
constexpr std::uint8_t kRead2[] = { 0x00, 0xF0, 0x01, 0xF0 };
constexpr std::uint8_t kRead3[] = { 0x02, 0x00, 0x03, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0007, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0005, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0008, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead3, sizeof(kRead3), 0, 0x0000},
};
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_476fd26465be;
constexpr const char* kSkip[] = { "battery" };
constexpr const char* kModels[] = { "TS0044-z-SlD", "TS0044-M004-SlD" };

}  // namespace

extern const PreparedDefinition kDef_TS0044_z_SlD{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TS0044-z-SlD", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::slacky_diy
