// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Slacky-DIY FreePad-08K / 12K / 20K-SlD keypads and Svetomaniya Ledron-YK-16-Mod remote (8 groups).
// z2m (per button endpoint 1..N, m.deviceEndpoints "1".."N"):
//   m.commandsOnOff / m.commandsLevelCtrl / m.commandsColorCtrl ({endpointNames}) -> action <command>_<N>,
//   output binds; FreePad localActionExtend: genMultistateInput presentValue 0 hold / 1 single / 2 double /
//   3 triple / 4 quadruple / 5 quintuple / 255 release -> action <event>_<N>, genMultistateInput bound;
//   FreePad switch_actions_<N> (genOnOffSwitchCfg switchActions off 0 / on 1 / toggle 2), switch_type_<N>
//   (customSwitchType 0xF000, 10 types), scene_id_<N> / group_id_<N> (genScenes 0xF000 u8 / 0xF001 u16);
//   min_level_<N> / max_level_<N> (genLevelCtrl 0x0002 / 0x0003), Ledron night_level_<N> (0xF000, 1..20 %);
//   m.battery({percentageReportingConfig: {3600, 14400, 0}}). Configure: binds as z2m (the per-button ones
//   skipped when a button endpoint is absent), battery report, the settings read on every endpoint.
//   Every setting is written on its button's endpoint (the hub routes a key's _<N> to endpoint N).
// Deferred: the colour command actions without a library decoder (color_hue_step_*, color_saturation_step_*,
//   move_to_saturation, move_to_hue, stop_move_step: as in the library's command set); presentValue 300
//   (z2m publishes an unsuffixed "N/A"); OTA. FreePad-12K / 20K: the action value list (336 / 560 values)
//   does not fit Expose::enum_count (8-bit), so `action` is exposed without a value list there.
// z2m-source: slacky_diy.ts #FreePad-08K-SlD #FreePad-12K-SlD #FreePad-20K-SlD #Ledron-YK-16-Mod
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "zhc/runtime/attr_store.hpp"

namespace zhc::devices::slacky_diy {
namespace {
namespace g = ::zhc::generic;

constexpr g::ZclWriteLookup kLocalActions[] = {
    {"hold", 0}, {"single", 1}, {"double", 2}, {"triple", 3}, {"quadruple", 4}, {"quintuple", 5}, {"release", 255} };
constexpr g::ZclAttrRow kLocalActionRows[] = {
    {0x0055, "action", 1, kLocalActions, sizeof(kLocalActions) / sizeof(kLocalActions[0])} };
constexpr g::ZclAttrMap kLocalActionMap{ kLocalActionRows, sizeof(kLocalActionRows) / sizeof(kLocalActionRows[0]) };
constexpr FzConverter kFzLocalAction = g::zcl_attr_fz("genMultistateInput", &kLocalActionMap);

constexpr g::ZclWriteLookup kSwitchActions[] = { {"off", 0}, {"on", 1}, {"toggle", 2} };
constexpr g::ZclWriteLookup kSwitchTypes[] = {
    {"toggle", 0}, {"momentary", 1}, {"multifunction", 2}, {"brightness_level", 3}, {"brightness_level_up", 4},
    {"brightness_level_down", 5}, {"move_to_color_temperature", 6}, {"move_to_color_temperature_up", 7},
    {"move_to_color_temperature_down", 8}, {"scene", 9} };
constexpr g::ZclAttrRow kSwitchCfgRows[] = {
    {0x0010, "switch_actions", 1, kSwitchActions, sizeof(kSwitchActions) / sizeof(kSwitchActions[0])},
    {0xF000, "switch_type", 1, kSwitchTypes, sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0])} };
constexpr g::ZclAttrMap kSwitchCfgMap{ kSwitchCfgRows, sizeof(kSwitchCfgRows) / sizeof(kSwitchCfgRows[0]) };
constexpr FzConverter kFzSwitchCfg = g::zcl_attr_fz("genOnOffSwitchCfg", &kSwitchCfgMap);
constexpr g::ZclAttrRow kSceneRows[] = { {0xF000, "scene_id"}, {0xF001, "group_id"} };
constexpr g::ZclAttrMap kSceneMap{ kSceneRows, sizeof(kSceneRows) / sizeof(kSceneRows[0]) };
constexpr FzConverter kFzScene = g::zcl_attr_fz("genScenes", &kSceneMap);
constexpr g::ZclAttrRow kLevelRows[] = { {0x0002, "min_level"}, {0x0003, "max_level"} };
constexpr g::ZclAttrMap kLevelMap{ kLevelRows, sizeof(kLevelRows) / sizeof(kLevelRows[0]) };
constexpr FzConverter kFzLevel = g::zcl_attr_fz("genLevelCtrl", &kLevelMap);
constexpr g::ZclAttrRow kLedronLevelRows[] = { {0x0002, "min_level"}, {0x0003, "max_level"}, {0xF000, "night_level"} };
constexpr g::ZclAttrMap kLedronLevelMap{ kLedronLevelRows, sizeof(kLedronLevelRows) / sizeof(kLedronLevelRows[0]) };
constexpr FzConverter kFzLedronLevel = g::zcl_attr_fz("genLevelCtrl", &kLedronLevelMap);

constexpr g::ZclWriteSpec kSwitchActionsSpec{ "switch_actions", 0x0010, 0x30, 0, kSwitchActions,
                                              sizeof(kSwitchActions) / sizeof(kSwitchActions[0]) };
constexpr g::ZclWriteSpec kSwitchTypeSpec{ "switch_type", 0xF000, 0x30, 0, kSwitchTypes,
                                           sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]) };
constexpr g::ZclWriteSpec kSceneIdSpec{ "scene_id", 0xF000, 0x20, 0, nullptr, 0 };
constexpr g::ZclWriteSpec kGroupIdSpec{ "group_id", 0xF001, 0x21, 0, nullptr, 0 };
constexpr g::ZclWriteSpec kMinLevelSpec{ "min_level", 0x0002, 0x20, 0, nullptr, 0 };
constexpr g::ZclWriteSpec kMaxLevelSpec{ "max_level", 0x0003, 0x20, 0, nullptr, 0 };
constexpr g::ZclWriteSpec kNightLevelSpec{ "night_level", 0xF000, 0x20, 0, nullptr, 0 };
constexpr TzConverter kTzSwitchActions = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSwitchActionsSpec);
constexpr TzConverter kTzSwitchType = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSwitchTypeSpec);
constexpr TzConverter kTzSceneId = g::zcl_write_tz("genScenes", 0x0005, &kSceneIdSpec);
constexpr TzConverter kTzGroupId = g::zcl_write_tz("genScenes", 0x0005, &kGroupIdSpec);
constexpr TzConverter kTzMinLevel = g::zcl_write_tz("genLevelCtrl", 0x0008, &kMinLevelSpec);
constexpr TzConverter kTzMaxLevel = g::zcl_write_tz("genLevelCtrl", 0x0008, &kMaxLevelSpec);
constexpr TzConverter kTzNightLevel = g::zcl_write_tz("genLevelCtrl", 0x0008, &kNightLevelSpec);

const FzConverter* const kFzFreePad[] = {
    &g::kFzBattery, ZHC_FZ_COMMANDS_ON_OFF, &kFzLocalAction, ZHC_FZ_COMMANDS_LEVEL_CTRL, ZHC_FZ_COMMANDS_COLOR_CTRL,
    &kFzSwitchCfg, &kFzScene, &kFzLevel };
const TzConverter* const kTzFreePad[] = {
    &kTzSwitchActions, &kTzSwitchType, &kTzSceneId, &kTzGroupId, &kTzMinLevel, &kTzMaxLevel };
const FzConverter* const kFzLedron[] = {
    &g::kFzBattery, ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL, ZHC_FZ_COMMANDS_COLOR_CTRL, &kFzLedronLevel };
const TzConverter* const kTzLedron[] = { &kTzMinLevel, &kTzMaxLevel, &kTzNightLevel };

constexpr const char* kSwitchActionValues[] = { "off", "on", "toggle" };
constexpr const char* kSwitchTypeValues[] = {
    "toggle", "momentary", "multifunction", "brightness_level", "brightness_level_up", "brightness_level_down",
    "move_to_color_temperature", "move_to_color_temperature_up", "move_to_color_temperature_down", "scene" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define LOCAL_ACTIONS(e) "hold_" e, "single_" e, "double_" e, "triple_" e, "quadruple_" e, "quintuple_" e, "release_" e
#define BATTERY_EXPOSE {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, \
    ExposeCategory::Diagnostic, 0, 100, 0}
#define LEVEL_EXPOSES(e)                                                                                     \
    {"min_level_" e, ExposeType::Numeric, Access::StateSet, nullptr, "Minimum level when decreasing", nullptr, 0, \
     ExposeCategory::State, 1, 255, 0},                                                                       \
    {"max_level_" e, ExposeType::Numeric, Access::StateSet, nullptr, "Maximum level when increasing", nullptr, 0, \
     ExposeCategory::State, 1, 255, 0}
#define BATTERY_BIND {0, 0x0001}
#define BATTERY_REPORT {0, 0x0001, 0x0021, 0x20, 3600, 14400, 0, 0}
constexpr std::uint8_t kReadSwitchCfg[] = { 0x10, 0x00, 0x00, 0xF0 };
constexpr std::uint8_t kReadScene[] = { 0x00, 0xF0, 0x01, 0xF0 };
constexpr std::uint8_t kReadLevel[] = { 0x02, 0x00, 0x03, 0x00 };
constexpr std::uint8_t kReadLedronLevel[] = { 0x02, 0x00, 0x03, 0x00, 0x00, 0xF0 };
#define READ_ALL(cl, ids) {ConfigStepOp::Read, 0, cl, 0, kStepFlagEveryEndpoint, ids, sizeof(ids), 0, 0}
constexpr ConfigStep kStepsFreePad[] = {
    READ_ALL(0x0007, kReadSwitchCfg), READ_ALL(0x0005, kReadScene), READ_ALL(0x0008, kReadLevel) };
constexpr ConfigStep kStepsLedron[] = { READ_ALL(0x0008, kReadLedronLevel) };
#undef READ_ALL

// ── FreePad-08K-SlD ──
constexpr ::zhc::EndpointLabel kEp_FreePad_08K[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8} };
constexpr const char* kActions_FreePad_08K[] = {
    ZHC_ACTIONS_ON_OFF("1"), LOCAL_ACTIONS("1"), ZHC_ACTIONS_LEVEL_CTRL("1"), ZHC_ACTIONS_COLOR_CTRL("1"),
    ZHC_ACTIONS_ON_OFF("2"), LOCAL_ACTIONS("2"), ZHC_ACTIONS_LEVEL_CTRL("2"), ZHC_ACTIONS_COLOR_CTRL("2"),
    ZHC_ACTIONS_ON_OFF("3"), LOCAL_ACTIONS("3"), ZHC_ACTIONS_LEVEL_CTRL("3"), ZHC_ACTIONS_COLOR_CTRL("3"),
    ZHC_ACTIONS_ON_OFF("4"), LOCAL_ACTIONS("4"), ZHC_ACTIONS_LEVEL_CTRL("4"), ZHC_ACTIONS_COLOR_CTRL("4"),
    ZHC_ACTIONS_ON_OFF("5"), LOCAL_ACTIONS("5"), ZHC_ACTIONS_LEVEL_CTRL("5"), ZHC_ACTIONS_COLOR_CTRL("5"),
    ZHC_ACTIONS_ON_OFF("6"), LOCAL_ACTIONS("6"), ZHC_ACTIONS_LEVEL_CTRL("6"), ZHC_ACTIONS_COLOR_CTRL("6"),
    ZHC_ACTIONS_ON_OFF("7"), LOCAL_ACTIONS("7"), ZHC_ACTIONS_LEVEL_CTRL("7"), ZHC_ACTIONS_COLOR_CTRL("7"),
    ZHC_ACTIONS_ON_OFF("8"), LOCAL_ACTIONS("8"), ZHC_ACTIONS_LEVEL_CTRL("8"), ZHC_ACTIONS_COLOR_CTRL("8") };
constexpr Expose kExp_FreePad_08K[] = {
    BATTERY_EXPOSE,
    {"switch_actions_1", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_2", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_3", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_4", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_5", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_6", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_7", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_8", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_type_1", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_2", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_3", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_4", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_5", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_6", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_7", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_8", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"scene_id_1", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_2", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_3", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_4", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_5", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_6", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_7", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_8", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"group_id_1", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_2", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_3", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_4", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_5", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_6", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_7", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_8", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    LEVEL_EXPOSES("1"), LEVEL_EXPOSES("2"), LEVEL_EXPOSES("3"), LEVEL_EXPOSES("4"), LEVEL_EXPOSES("5"), LEVEL_EXPOSES("6"), LEVEL_EXPOSES("7"), LEVEL_EXPOSES("8"),
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", N(kActions_FreePad_08K)},
};
constexpr BindingSpec kBind_FreePad_08K[] = {
    BATTERY_BIND, {1, 0x0006}, {1, 0x0012}, {1, 0x0008}, {1, 0x0300}, {1, 0x0005}, {2, 0x0006}, {2, 0x0012}, {2, 0x0008}, {2, 0x0300}, {2, 0x0005}, {3, 0x0006}, {3, 0x0012}, {3, 0x0008}, {3, 0x0300}, {3, 0x0005}, {4, 0x0006}, {4, 0x0012}, {4, 0x0008}, {4, 0x0300}, {4, 0x0005}, {5, 0x0006}, {5, 0x0012}, {5, 0x0008}, {5, 0x0300}, {5, 0x0005}, {6, 0x0006}, {6, 0x0012}, {6, 0x0008}, {6, 0x0300}, {6, 0x0005}, {7, 0x0006}, {7, 0x0012}, {7, 0x0008}, {7, 0x0300}, {7, 0x0005}, {8, 0x0006}, {8, 0x0012}, {8, 0x0008}, {8, 0x0300}, {8, 0x0005} };
constexpr ReportingSpec kRep_FreePad_08K[] = { BATTERY_REPORT };
constexpr const char* kModels_FreePad_08K[] = { "FreePad-08K-SlD" };

// ── FreePad-12K-SlD ──
constexpr ::zhc::EndpointLabel kEp_FreePad_12K[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10}, {"11", 11}, {"12", 12} };
constexpr Expose kExp_FreePad_12K[] = {
    BATTERY_EXPOSE,
    {"switch_actions_1", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_2", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_3", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_4", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_5", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_6", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_7", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_8", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_9", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_10", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_11", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_12", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_type_1", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_2", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_3", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_4", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_5", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_6", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_7", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_8", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_9", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_10", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_11", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_12", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"scene_id_1", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_2", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_3", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_4", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_5", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_6", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_7", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_8", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_9", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_10", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_11", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_12", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"group_id_1", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_2", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_3", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_4", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_5", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_6", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_7", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_8", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_9", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_10", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_11", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_12", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    LEVEL_EXPOSES("1"), LEVEL_EXPOSES("2"), LEVEL_EXPOSES("3"), LEVEL_EXPOSES("4"), LEVEL_EXPOSES("5"), LEVEL_EXPOSES("6"), LEVEL_EXPOSES("7"), LEVEL_EXPOSES("8"), LEVEL_EXPOSES("9"), LEVEL_EXPOSES("10"), LEVEL_EXPOSES("11"), LEVEL_EXPOSES("12"),
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", nullptr, 0},
};
constexpr BindingSpec kBind_FreePad_12K[] = {
    BATTERY_BIND, {1, 0x0006}, {1, 0x0012}, {1, 0x0008}, {1, 0x0300}, {1, 0x0005}, {2, 0x0006}, {2, 0x0012}, {2, 0x0008}, {2, 0x0300}, {2, 0x0005}, {3, 0x0006}, {3, 0x0012}, {3, 0x0008}, {3, 0x0300}, {3, 0x0005}, {4, 0x0006}, {4, 0x0012}, {4, 0x0008}, {4, 0x0300}, {4, 0x0005}, {5, 0x0006}, {5, 0x0012}, {5, 0x0008}, {5, 0x0300}, {5, 0x0005}, {6, 0x0006}, {6, 0x0012}, {6, 0x0008}, {6, 0x0300}, {6, 0x0005}, {7, 0x0006}, {7, 0x0012}, {7, 0x0008}, {7, 0x0300}, {7, 0x0005}, {8, 0x0006}, {8, 0x0012}, {8, 0x0008}, {8, 0x0300}, {8, 0x0005}, {9, 0x0006}, {9, 0x0012}, {9, 0x0008}, {9, 0x0300}, {9, 0x0005}, {10, 0x0006}, {10, 0x0012}, {10, 0x0008}, {10, 0x0300}, {10, 0x0005}, {11, 0x0006}, {11, 0x0012}, {11, 0x0008}, {11, 0x0300}, {11, 0x0005}, {12, 0x0006}, {12, 0x0012}, {12, 0x0008}, {12, 0x0300}, {12, 0x0005} };
constexpr ReportingSpec kRep_FreePad_12K[] = { BATTERY_REPORT };
constexpr const char* kModels_FreePad_12K[] = { "FreePad-12K-SlD" };

// ── FreePad-20K-SlD ──
constexpr ::zhc::EndpointLabel kEp_FreePad_20K[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10}, {"11", 11}, {"12", 12}, {"13", 13}, {"14", 14}, {"15", 15}, {"16", 16}, {"17", 17}, {"18", 18}, {"19", 19}, {"20", 20} };
constexpr Expose kExp_FreePad_20K[] = {
    BATTERY_EXPOSE,
    {"switch_actions_1", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_2", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_3", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_4", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_5", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_6", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_7", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_8", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_9", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_10", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_11", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_12", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_13", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_14", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_15", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_16", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_17", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_18", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_19", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_actions_20", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", N(kSwitchActionValues)},
    {"switch_type_1", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_2", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_3", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_4", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_5", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_6", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_7", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_8", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_9", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_10", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_11", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_12", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_13", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_14", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_15", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_16", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_17", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_18", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_19", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"switch_type_20", ExposeType::Enum, Access::StateSet, nullptr, "Switch type", N(kSwitchTypeValues)},
    {"scene_id_1", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_2", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_3", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_4", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_5", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_6", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_7", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_8", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_9", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_10", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_11", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_12", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_13", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_14", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_15", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_16", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_17", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_18", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_19", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"scene_id_20", ExposeType::Numeric, Access::StateSet, nullptr, "Scene ID", nullptr, 0, ExposeCategory::State, 0, 255, 0},
    {"group_id_1", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_2", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_3", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_4", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_5", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_6", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_7", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_8", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_9", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_10", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_11", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_12", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_13", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_14", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_15", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_16", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_17", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_18", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_19", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    {"group_id_20", ExposeType::Numeric, Access::StateSet, nullptr, "Group ID for scenes", nullptr, 0, ExposeCategory::State, 0, 65527, 0},
    LEVEL_EXPOSES("1"), LEVEL_EXPOSES("2"), LEVEL_EXPOSES("3"), LEVEL_EXPOSES("4"), LEVEL_EXPOSES("5"), LEVEL_EXPOSES("6"), LEVEL_EXPOSES("7"), LEVEL_EXPOSES("8"), LEVEL_EXPOSES("9"), LEVEL_EXPOSES("10"), LEVEL_EXPOSES("11"), LEVEL_EXPOSES("12"), LEVEL_EXPOSES("13"), LEVEL_EXPOSES("14"), LEVEL_EXPOSES("15"), LEVEL_EXPOSES("16"), LEVEL_EXPOSES("17"), LEVEL_EXPOSES("18"), LEVEL_EXPOSES("19"), LEVEL_EXPOSES("20"),
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", nullptr, 0},
};
constexpr BindingSpec kBind_FreePad_20K[] = {
    BATTERY_BIND, {1, 0x0006}, {1, 0x0012}, {1, 0x0008}, {1, 0x0300}, {1, 0x0005}, {2, 0x0006}, {2, 0x0012}, {2, 0x0008}, {2, 0x0300}, {2, 0x0005}, {3, 0x0006}, {3, 0x0012}, {3, 0x0008}, {3, 0x0300}, {3, 0x0005}, {4, 0x0006}, {4, 0x0012}, {4, 0x0008}, {4, 0x0300}, {4, 0x0005}, {5, 0x0006}, {5, 0x0012}, {5, 0x0008}, {5, 0x0300}, {5, 0x0005}, {6, 0x0006}, {6, 0x0012}, {6, 0x0008}, {6, 0x0300}, {6, 0x0005}, {7, 0x0006}, {7, 0x0012}, {7, 0x0008}, {7, 0x0300}, {7, 0x0005}, {8, 0x0006}, {8, 0x0012}, {8, 0x0008}, {8, 0x0300}, {8, 0x0005}, {9, 0x0006}, {9, 0x0012}, {9, 0x0008}, {9, 0x0300}, {9, 0x0005}, {10, 0x0006}, {10, 0x0012}, {10, 0x0008}, {10, 0x0300}, {10, 0x0005}, {11, 0x0006}, {11, 0x0012}, {11, 0x0008}, {11, 0x0300}, {11, 0x0005}, {12, 0x0006}, {12, 0x0012}, {12, 0x0008}, {12, 0x0300}, {12, 0x0005}, {13, 0x0006}, {13, 0x0012}, {13, 0x0008}, {13, 0x0300}, {13, 0x0005}, {14, 0x0006}, {14, 0x0012}, {14, 0x0008}, {14, 0x0300}, {14, 0x0005}, {15, 0x0006}, {15, 0x0012}, {15, 0x0008}, {15, 0x0300}, {15, 0x0005}, {16, 0x0006}, {16, 0x0012}, {16, 0x0008}, {16, 0x0300}, {16, 0x0005}, {17, 0x0006}, {17, 0x0012}, {17, 0x0008}, {17, 0x0300}, {17, 0x0005}, {18, 0x0006}, {18, 0x0012}, {18, 0x0008}, {18, 0x0300}, {18, 0x0005}, {19, 0x0006}, {19, 0x0012}, {19, 0x0008}, {19, 0x0300}, {19, 0x0005}, {20, 0x0006}, {20, 0x0012}, {20, 0x0008}, {20, 0x0300}, {20, 0x0005} };
constexpr ReportingSpec kRep_FreePad_20K[] = { BATTERY_REPORT };
constexpr const char* kModels_FreePad_20K[] = { "FreePad-20K-SlD" };

// ── Ledron-YK-16-Mod ──
constexpr ::zhc::EndpointLabel kEp_Ledron[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8} };
constexpr const char* kActions_Ledron[] = {
    ZHC_ACTIONS_ON_OFF("1"), ZHC_ACTIONS_LEVEL_CTRL("1"), ZHC_ACTIONS_COLOR_CTRL("1"),
    ZHC_ACTIONS_ON_OFF("2"), ZHC_ACTIONS_LEVEL_CTRL("2"), ZHC_ACTIONS_COLOR_CTRL("2"),
    ZHC_ACTIONS_ON_OFF("3"), ZHC_ACTIONS_LEVEL_CTRL("3"), ZHC_ACTIONS_COLOR_CTRL("3"),
    ZHC_ACTIONS_ON_OFF("4"), ZHC_ACTIONS_LEVEL_CTRL("4"), ZHC_ACTIONS_COLOR_CTRL("4"),
    ZHC_ACTIONS_ON_OFF("5"), ZHC_ACTIONS_LEVEL_CTRL("5"), ZHC_ACTIONS_COLOR_CTRL("5"),
    ZHC_ACTIONS_ON_OFF("6"), ZHC_ACTIONS_LEVEL_CTRL("6"), ZHC_ACTIONS_COLOR_CTRL("6"),
    ZHC_ACTIONS_ON_OFF("7"), ZHC_ACTIONS_LEVEL_CTRL("7"), ZHC_ACTIONS_COLOR_CTRL("7"),
    ZHC_ACTIONS_ON_OFF("8"), ZHC_ACTIONS_LEVEL_CTRL("8"), ZHC_ACTIONS_COLOR_CTRL("8") };
constexpr Expose kExp_Ledron[] = {
    BATTERY_EXPOSE,
    LEVEL_EXPOSES("1"), LEVEL_EXPOSES("2"), LEVEL_EXPOSES("3"), LEVEL_EXPOSES("4"), LEVEL_EXPOSES("5"), LEVEL_EXPOSES("6"), LEVEL_EXPOSES("7"), LEVEL_EXPOSES("8"),
    {"night_level_1", ExposeType::Numeric, Access::StateSet, nullptr, "Night level in %", nullptr, 0, ExposeCategory::State, 1, 20, 0},
    {"night_level_2", ExposeType::Numeric, Access::StateSet, nullptr, "Night level in %", nullptr, 0, ExposeCategory::State, 1, 20, 0},
    {"night_level_3", ExposeType::Numeric, Access::StateSet, nullptr, "Night level in %", nullptr, 0, ExposeCategory::State, 1, 20, 0},
    {"night_level_4", ExposeType::Numeric, Access::StateSet, nullptr, "Night level in %", nullptr, 0, ExposeCategory::State, 1, 20, 0},
    {"night_level_5", ExposeType::Numeric, Access::StateSet, nullptr, "Night level in %", nullptr, 0, ExposeCategory::State, 1, 20, 0},
    {"night_level_6", ExposeType::Numeric, Access::StateSet, nullptr, "Night level in %", nullptr, 0, ExposeCategory::State, 1, 20, 0},
    {"night_level_7", ExposeType::Numeric, Access::StateSet, nullptr, "Night level in %", nullptr, 0, ExposeCategory::State, 1, 20, 0},
    {"night_level_8", ExposeType::Numeric, Access::StateSet, nullptr, "Night level in %", nullptr, 0, ExposeCategory::State, 1, 20, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", N(kActions_Ledron)},
};
constexpr BindingSpec kBind_Ledron[] = {
    BATTERY_BIND, {1, 0x0006}, {1, 0x0008}, {1, 0x0300}, {2, 0x0006}, {2, 0x0008}, {2, 0x0300}, {3, 0x0006}, {3, 0x0008}, {3, 0x0300}, {4, 0x0006}, {4, 0x0008}, {4, 0x0300}, {5, 0x0006}, {5, 0x0008}, {5, 0x0300}, {6, 0x0006}, {6, 0x0008}, {6, 0x0300}, {7, 0x0006}, {7, 0x0008}, {7, 0x0300}, {8, 0x0006}, {8, 0x0008}, {8, 0x0300} };
constexpr ReportingSpec kRep_Ledron[] = { BATTERY_REPORT };
constexpr const char* kModels_Ledron[] = { "Ledron-YK-16-Mod" };
#undef N
#undef LOCAL_ACTIONS
#undef BATTERY_EXPOSE
#undef LEVEL_EXPOSES
#undef BATTERY_BIND
#undef BATTERY_REPORT
}  // namespace

extern const PreparedDefinition kDef_FreePad_08K{
    .zigbee_models=kModels_FreePad_08K, .zigbee_models_count=sizeof(kModels_FreePad_08K)/sizeof(kModels_FreePad_08K[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FreePad-08K-SlD", .vendor="Slacky-DIY",
    .meta=nullptr, .exposes=kExp_FreePad_08K, .exposes_count=sizeof(kExp_FreePad_08K)/sizeof(kExp_FreePad_08K[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzFreePad, .from_zigbee_count=sizeof(kFzFreePad)/sizeof(kFzFreePad[0]),
    .to_zigbee=kTzFreePad, .to_zigbee_count=sizeof(kTzFreePad)/sizeof(kTzFreePad[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_FreePad_08K, .bindings_count=sizeof(kBind_FreePad_08K)/sizeof(kBind_FreePad_08K[0]),
    .bindings_optional_count=sizeof(kBind_FreePad_08K)/sizeof(kBind_FreePad_08K[0]) - 1,   // per button: skipped when absent
    .reports=kRep_FreePad_08K, .reports_count=sizeof(kRep_FreePad_08K)/sizeof(kRep_FreePad_08K[0]),
    .config_steps=kStepsFreePad, .config_steps_count=sizeof(kStepsFreePad)/sizeof(kStepsFreePad[0]),
    .endpoint_map=kEp_FreePad_08K, .endpoint_map_count=sizeof(kEp_FreePad_08K)/sizeof(kEp_FreePad_08K[0]),
    .endpoint_action_value_suffix=true,
};

extern const PreparedDefinition kDef_FreePad_12K{
    .zigbee_models=kModels_FreePad_12K, .zigbee_models_count=sizeof(kModels_FreePad_12K)/sizeof(kModels_FreePad_12K[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FreePad-12K-SlD", .vendor="Slacky-DIY",
    .meta=nullptr, .exposes=kExp_FreePad_12K, .exposes_count=sizeof(kExp_FreePad_12K)/sizeof(kExp_FreePad_12K[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzFreePad, .from_zigbee_count=sizeof(kFzFreePad)/sizeof(kFzFreePad[0]),
    .to_zigbee=kTzFreePad, .to_zigbee_count=sizeof(kTzFreePad)/sizeof(kTzFreePad[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_FreePad_12K, .bindings_count=sizeof(kBind_FreePad_12K)/sizeof(kBind_FreePad_12K[0]),
    .bindings_optional_count=sizeof(kBind_FreePad_12K)/sizeof(kBind_FreePad_12K[0]) - 1,   // per button: skipped when absent
    .reports=kRep_FreePad_12K, .reports_count=sizeof(kRep_FreePad_12K)/sizeof(kRep_FreePad_12K[0]),
    .config_steps=kStepsFreePad, .config_steps_count=sizeof(kStepsFreePad)/sizeof(kStepsFreePad[0]),
    .endpoint_map=kEp_FreePad_12K, .endpoint_map_count=sizeof(kEp_FreePad_12K)/sizeof(kEp_FreePad_12K[0]),
    .endpoint_action_value_suffix=true,
};

extern const PreparedDefinition kDef_FreePad_20K{
    .zigbee_models=kModels_FreePad_20K, .zigbee_models_count=sizeof(kModels_FreePad_20K)/sizeof(kModels_FreePad_20K[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FreePad-20K-SlD", .vendor="Slacky-DIY",
    .meta=nullptr, .exposes=kExp_FreePad_20K, .exposes_count=sizeof(kExp_FreePad_20K)/sizeof(kExp_FreePad_20K[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzFreePad, .from_zigbee_count=sizeof(kFzFreePad)/sizeof(kFzFreePad[0]),
    .to_zigbee=kTzFreePad, .to_zigbee_count=sizeof(kTzFreePad)/sizeof(kTzFreePad[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_FreePad_20K, .bindings_count=sizeof(kBind_FreePad_20K)/sizeof(kBind_FreePad_20K[0]),
    .bindings_optional_count=sizeof(kBind_FreePad_20K)/sizeof(kBind_FreePad_20K[0]) - 1,   // per button: skipped when absent
    .reports=kRep_FreePad_20K, .reports_count=sizeof(kRep_FreePad_20K)/sizeof(kRep_FreePad_20K[0]),
    .config_steps=kStepsFreePad, .config_steps_count=sizeof(kStepsFreePad)/sizeof(kStepsFreePad[0]),
    .endpoint_map=kEp_FreePad_20K, .endpoint_map_count=sizeof(kEp_FreePad_20K)/sizeof(kEp_FreePad_20K[0]),
    .endpoint_action_value_suffix=true,
};

extern const PreparedDefinition kDef_Ledron{
    .zigbee_models=kModels_Ledron, .zigbee_models_count=sizeof(kModels_Ledron)/sizeof(kModels_Ledron[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Ledron-YK-16-Mod", .vendor="Svetomaniya",
    .meta=nullptr, .exposes=kExp_Ledron, .exposes_count=sizeof(kExp_Ledron)/sizeof(kExp_Ledron[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzLedron, .from_zigbee_count=sizeof(kFzLedron)/sizeof(kFzLedron[0]),
    .to_zigbee=kTzLedron, .to_zigbee_count=sizeof(kTzLedron)/sizeof(kTzLedron[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_Ledron, .bindings_count=sizeof(kBind_Ledron)/sizeof(kBind_Ledron[0]),
    .bindings_optional_count=sizeof(kBind_Ledron)/sizeof(kBind_Ledron[0]) - 1,   // per button: skipped when absent
    .reports=kRep_Ledron, .reports_count=sizeof(kRep_Ledron)/sizeof(kRep_Ledron[0]),
    .config_steps=kStepsLedron, .config_steps_count=sizeof(kStepsLedron)/sizeof(kStepsLedron[0]),
    .endpoint_map=kEp_Ledron, .endpoint_map_count=sizeof(kEp_Ledron)/sizeof(kEp_Ledron[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::slacky_diy
