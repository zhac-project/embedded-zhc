// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SlackyDiy QS-Zigbee-SEC02-Mod — per-channel hand port (z2m v26.139.0 parity).
// Smart light switch module 2 gang (Svetomaniya)
// z2m-source: slacky_diy.ts #QS-Zigbee-SEC02-Mod
//   m.deviceEndpoints({"1": 1, "2": 2}), m.onOff({powerOnBehavior: true, endpointNames}),
//   m.commandsOnOff / commandsLevelCtrl / commandsColorCtrl / commandsScenes({endpointNames}),
//   localActionExtend({endpointNames, reporting: false}) (genMultistateInput presentValue),
//   m.enumLookup switch_actions (genOnOffSwitchCfg switchActions 0x0010), switch_type (0xF000) and
//   operation_mode (0xF001, reported {0, 65000, 0}), all enum8, per endpoint;
//   m.numeric scene_id / group_id (genScenes 0xF000 uint8 / 0xF001 uint16) and min_level / max_level
//   (genLevelCtrl 0x0002 / 0x0003 uint8), per endpoint.
//
// Every setting is per channel (`switch_type_1`, `scene_id_2`, …); actions carry the endpoint in the
// value (`double_1`, `on_2`, `recall_3_1`). Configure binds what z2m binds on both endpoints and
// reports onOff {0, 65000, 1} and customRelayControl {0, 65000, 0}.
// Not ported: the color-command actions no generic decoder covers (color_hue_step_*,
// color_saturation_step_*, move_to_hue, move_to_saturation, stop_move_step) and the scene
// add / remove / remove_all actions; configure reads.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::slacky_diy {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclWriteLookup kSwitchActions[] = { {"off", 0}, {"on", 1} };
constexpr g::ZclWriteLookup kSwitchTypes[] = {
    {"toggle", 0}, {"momentary", 1}, {"multifunction", 2}, {"light_cct_control", 3}, {"light_cct_control_up", 4},
    {"light_cct_control_down", 5}, {"light_rgb_control", 6}, {"light_rgb_control_up", 7},
    {"light_rgb_control_down", 8}, {"scene", 9},
};
constexpr g::ZclWriteLookup kOperationModes[] = { {"control_relay", 0}, {"decoupled", 1} };
// localActionExtend actionPayloadLookup (300 = "N/A" is not an exposed value).
constexpr g::ZclWriteLookup kLocalActions[] = {
    {"hold", 0}, {"single", 1}, {"double", 2}, {"triple", 3}, {"quadruple", 4}, {"quintuple", 5}, {"release", 255},
};

constexpr g::ZclAttrRow kSwitchCfgRows[] = {
    { 0x0010, "switch_actions", 1, kSwitchActions, sizeof(kSwitchActions) / sizeof(kSwitchActions[0]) },
    { 0xF000, "switch_type", 1, kSwitchTypes, sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]) },
    { 0xF001, "operation_mode", 1, kOperationModes, sizeof(kOperationModes) / sizeof(kOperationModes[0]) },
};
constexpr g::ZclAttrMap kSwitchCfgMap{ kSwitchCfgRows, sizeof(kSwitchCfgRows) / sizeof(kSwitchCfgRows[0]) };
constexpr g::ZclAttrRow kSceneRows[] = { { 0xF000, "scene_id" }, { 0xF001, "group_id" } };
constexpr g::ZclAttrMap kSceneMap{ kSceneRows, sizeof(kSceneRows) / sizeof(kSceneRows[0]) };
constexpr g::ZclAttrRow kLevelRows[] = { { 0x0002, "min_level" }, { 0x0003, "max_level" } };
constexpr g::ZclAttrMap kLevelMap{ kLevelRows, sizeof(kLevelRows) / sizeof(kLevelRows[0]) };
constexpr g::ZclAttrRow kActionRows[] = {
    { 0x0055, "action", 1, kLocalActions, sizeof(kLocalActions) / sizeof(kLocalActions[0]) },
};
constexpr g::ZclAttrMap kActionMap{ kActionRows, sizeof(kActionRows) / sizeof(kActionRows[0]) };
constexpr FzConverter kFzSwitchCfg = g::zcl_attr_fz("genOnOffSwitchCfg", &kSwitchCfgMap);
constexpr FzConverter kFzScenes = g::zcl_attr_fz("genScenes", &kSceneMap);
constexpr FzConverter kFzLevels = g::zcl_attr_fz("genLevelCtrl", &kLevelMap);
constexpr FzConverter kFzLocalAction = g::zcl_attr_fz("genMultistateInput", &kActionMap);

constexpr g::ZclWriteSpec kSwitchActionsSpec{ "switch_actions", 0x0010, 0x30, 0, kSwitchActions,
                                              sizeof(kSwitchActions) / sizeof(kSwitchActions[0]) };
constexpr g::ZclWriteSpec kSwitchTypeSpec{ "switch_type", 0xF000, 0x30, 0, kSwitchTypes,
                                           sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]) };
constexpr g::ZclWriteSpec kOperationModeSpec{ "operation_mode", 0xF001, 0x30, 0, kOperationModes,
                                              sizeof(kOperationModes) / sizeof(kOperationModes[0]) };
constexpr g::ZclWriteSpec kSceneIdSpec{ "scene_id", 0xF000, 0x20, 0, nullptr, 0 };
constexpr g::ZclWriteSpec kGroupIdSpec{ "group_id", 0xF001, 0x21, 0, nullptr, 0 };
constexpr g::ZclWriteSpec kMinLevelSpec{ "min_level", 0x0002, 0x20, 0, nullptr, 0 };
constexpr g::ZclWriteSpec kMaxLevelSpec{ "max_level", 0x0003, 0x20, 0, nullptr, 0 };
constexpr TzConverter kTzSwitchActions = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSwitchActionsSpec);
constexpr TzConverter kTzSwitchType = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSwitchTypeSpec);
constexpr TzConverter kTzOperationMode = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kOperationModeSpec);
constexpr TzConverter kTzSceneId = g::zcl_write_tz("genScenes", 0x0005, &kSceneIdSpec);
constexpr TzConverter kTzGroupId = g::zcl_write_tz("genScenes", 0x0005, &kGroupIdSpec);
constexpr TzConverter kTzMinLevel = g::zcl_write_tz("genLevelCtrl", 0x0008, &kMinLevelSpec);
constexpr TzConverter kTzMaxLevel = g::zcl_write_tz("genLevelCtrl", 0x0008, &kMaxLevelSpec);

const FzConverter* const kFz_QS_Zigbee_SEC02_Mod[] = {
    &g::kFzOnOff,
    &g::kFzPowerOnBehavior1,
    &kFzSwitchCfg,
    &kFzScenes,
    &kFzLevels,
    &kFzLocalAction,
    &g::kFzCommandOn,
    &g::kFzCommandOff,
    &g::kFzCommandOffWithEffect,
    &g::kFzCommandToggle,
    &g::kFzCommandMoveToLevel,
    &g::kFzCommandMoveToLevelWithOnOff,
    &g::kFzCommandMove,
    &g::kFzCommandMoveWithOnOff,
    &g::kFzCommandStep,
    &g::kFzCommandStepWithOnOff,
    &g::kFzCommandStop,
    &g::kFzCommandStopWithOnOff,
    &g::kFzCommandMoveToColorTemp,
    &g::kFzCommandMoveColorTemperature,
    &g::kFzCommandStepColorTemp,
    &g::kFzCommandMoveToColor,
    &g::kFzCommandMoveHue,
    &g::kFzCommandMoveToHueAndSaturation,
    &g::kFzCommandEnhancedMoveToHueAndSat,
    &g::kFzCommandColorLoopSet,
    &g::kFzCommandRecall,
    &g::kFzCommandStore,
};
const TzConverter* const kTz_QS_Zigbee_SEC02_Mod[] = {
    &g::kTzOnOff,
    &g::kTzPowerOnBehavior1,
    &kTzSwitchActions,
    &kTzSwitchType,
    &kTzOperationMode,
    &kTzSceneId,
    &kTzGroupId,
    &kTzMinLevel,
    &kTzMaxLevel,
};
constexpr const char* kModels_QS_Zigbee_SEC02_Mod[] = { "QS-Zigbee-SEC02-Mod" };

constexpr ::zhc::EndpointLabel kEndpoints_QS_Zigbee_SEC02_Mod[] = { {"1", 1}, {"2", 2} };
constexpr auto& kPob = g::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr const char* kSwitchActionValues[] = { "off", "on" };
constexpr const char* kSwitchTypeValues[] = {
    "toggle", "momentary", "multifunction", "light_cct_control", "light_cct_control_up", "light_cct_control_down",
    "light_rgb_control", "light_rgb_control_up", "light_rgb_control_down", "scene",
};
constexpr const char* kOperationModeValues[] = { "control_relay", "decoupled" };
// z2m's action values per extend, `<action>_<endpoint>` (the decoded subset, see above).
#define ACTIONS(e) \
    "hold_" e, "single_" e, "double_" e, "triple_" e, "quadruple_" e, "quintuple_" e, "release_" e, \
    "on_" e, "off_" e, "toggle_" e, "brightness_move_to_level_" e, "brightness_move_up_" e, \
    "brightness_move_down_" e, "brightness_step_up_" e, "brightness_step_down_" e, "brightness_stop_" e, \
    "color_temperature_move_stop_" e, "color_temperature_move_up_" e, "color_temperature_move_down_" e, \
    "color_temperature_step_up_" e, "color_temperature_step_down_" e, "enhanced_move_to_hue_and_saturation_" e, \
    "move_to_hue_and_saturation_" e, "color_loop_set_" e, "color_temperature_move_" e, "color_move_" e, \
    "hue_move_" e, "hue_stop_" e, "recall_" e, "store_" e
constexpr const char* kActionValues[] = { ACTIONS("1"), ACTIONS("2") };
#undef ACTIONS
#define CHANNEL(e) \
    {"state_" e, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" e, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}, \
    {"switch_actions_" e, ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kSwitchActionValues, \
     sizeof(kSwitchActionValues) / sizeof(kSwitchActionValues[0])}, \
    {"switch_type_" e, ExposeType::Enum, Access::StateSet, nullptr, "Switch type", kSwitchTypeValues, \
     sizeof(kSwitchTypeValues) / sizeof(kSwitchTypeValues[0])}, \
    {"operation_mode_" e, ExposeType::Enum, Access::StateSet, nullptr, "Relay decoupled", kOperationModeValues, \
     sizeof(kOperationModeValues) / sizeof(kOperationModeValues[0])}, \
    {"scene_id_" e, ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, \
     ExposeCategory::State, 0, 255, 0}, \
    {"group_id_" e, ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, \
     ExposeCategory::State, 0, 65527, 0}, \
    {"min_level_" e, ExposeType::Numeric, Access::StateSet, nullptr, "Minimum level when decreasing", nullptr, 0, \
     ExposeCategory::State, 1, 255, 0}, \
    {"max_level_" e, ExposeType::Numeric, Access::StateSet, nullptr, "Maximum level when increasing", nullptr, 0, \
     ExposeCategory::State, 1, 255, 0}
constexpr Expose kExposes_QS_Zigbee_SEC02_Mod[] = {
    CHANNEL("1"), CHANNEL("2"),
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActionValues,
     sizeof(kActionValues) / sizeof(kActionValues[0])},
};
#undef CHANNEL
constexpr BindingSpec kBindings_QS_Zigbee_SEC02_Mod[] = {
    {1, 0x0006}, {2, 0x0006}, {1, 0x0012}, {2, 0x0012}, {1, 0x0008}, {2, 0x0008},
    {1, 0x0300}, {2, 0x0300}, {1, 0x0007}, {2, 0x0007}, {1, 0x0005}, {2, 0x0005},
};
constexpr ReportingSpec kReports_QS_Zigbee_SEC02_Mod[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0007, 0xF001, 0x30, 0, 65000, 0, 0},
    {2, 0x0007, 0xF001, 0x30, 0, 65000, 0, 0},
};
}  // namespace

extern const PreparedDefinition kDef_QS_Zigbee_SEC02_Mod{
    .zigbee_models=kModels_QS_Zigbee_SEC02_Mod, .zigbee_models_count=sizeof(kModels_QS_Zigbee_SEC02_Mod)/sizeof(kModels_QS_Zigbee_SEC02_Mod[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="QS-Zigbee-SEC02-Mod", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExposes_QS_Zigbee_SEC02_Mod, .exposes_count=sizeof(kExposes_QS_Zigbee_SEC02_Mod)/sizeof(kExposes_QS_Zigbee_SEC02_Mod[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QS_Zigbee_SEC02_Mod, .from_zigbee_count=sizeof(kFz_QS_Zigbee_SEC02_Mod)/sizeof(kFz_QS_Zigbee_SEC02_Mod[0]),
    .to_zigbee=kTz_QS_Zigbee_SEC02_Mod, .to_zigbee_count=sizeof(kTz_QS_Zigbee_SEC02_Mod)/sizeof(kTz_QS_Zigbee_SEC02_Mod[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_QS_Zigbee_SEC02_Mod, .bindings_count=sizeof(kBindings_QS_Zigbee_SEC02_Mod)/sizeof(kBindings_QS_Zigbee_SEC02_Mod[0]),
    .reports=kReports_QS_Zigbee_SEC02_Mod, .reports_count=sizeof(kReports_QS_Zigbee_SEC02_Mod)/sizeof(kReports_QS_Zigbee_SEC02_Mod[0]),
    .endpoint_map=kEndpoints_QS_Zigbee_SEC02_Mod, .endpoint_map_count=sizeof(kEndpoints_QS_Zigbee_SEC02_Mod)/sizeof(kEndpoints_QS_Zigbee_SEC02_Mod[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::slacky_diy
