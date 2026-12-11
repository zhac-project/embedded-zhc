// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m m.commandsOnOff / m.commandsLevelCtrl / m.commandsColorCtrl / m.commandsWindowCovering:
// the generic command decoders each extend uses, and z2m's action values for one endpoint
// name (`<command>_<endpoint>`, the definition sets `endpoint_action_value_suffix`).
//
// W6-T7a: + z2m's stepHue / stepSaturation / moveToSaturation / moveToHue / stopMoveStep and the
// genScenes add / remove / removeAll decoders (command_actions.cpp), so the colour list is z2m's whole
// commandsColorCtrl list.
//
// z2m-source: modernExtend.ts commandsOnOff / commandsLevelCtrl / commandsColorCtrl /
// commandsWindowCovering.

#include "definitions/_generic/_shared.hpp"

namespace zhc::generic {
// z2m-source: fromZigbee.ts command_step_hue / command_step_saturation / command_move_to_saturation /
// command_move_to_hue / command_stop_move_step; modernExtend.ts commandsScenes (add / remove / remove_all).
extern const FzConverter kFzCommandStepHue;            // 0x0300 / 0x02 -> color_hue_step_up / _down
extern const FzConverter kFzCommandStepSaturation;     // 0x0300 / 0x05 -> color_saturation_step_up / _down
extern const FzConverter kFzCommandMoveToSaturation;   // 0x0300 / 0x03 -> move_to_saturation
extern const FzConverter kFzCommandMoveToHue;          // 0x0300 / 0x00 -> move_to_hue
extern const FzConverter kFzCommandStopMoveStep;       // 0x0300 / 0x47 -> stop_move_step
// z2m fzLocal.command_stop_move_raw (tuya.ts:2460, hobeian.ts:117, the ERS-10TZBVK-AA / ZG-101ZD knobs): the same frame
// as kFzCommandStopMoveStep, published as `hue_stop`. List one of the two, not both.
extern const FzConverter kFzCommandStopMoveRaw;        // 0x0300 / 0x47 -> hue_stop
// The same decoders as kFzCommandOn / kFzCommandStepColorTemp / kFzCommandMoveToColorTemp (_shared.cpp), without the transaction-number
// filter: z2m's local eglo99099_command_on, eglo99099_color_temp_step and tint404011_move_to_color_temp never call
// hasAlreadyProcessedMessage. Only for definitions whose z2m converter for that frame is one of those three.
extern const FzConverter kFzCommandOnNoDedupe;               // 0x0006 / 0x01 -> on          (Eglo 99099)
extern const FzConverter kFzCommandStepColorTempNoDedupe;    // 0x0300 / 0x4C -> color_temperature_step_up / _down (Eglo 99099)
extern const FzConverter kFzCommandMoveToColorTempNoDedupe;  // 0x0300 / 0x0A -> color_temperature_move (Müller Licht MLI-404011)
extern const FzConverter kFzCommandSceneAdd;           // 0x0005 / 0x00 -> add
extern const FzConverter kFzCommandSceneRemove;        // 0x0005 / 0x02 -> remove
extern const FzConverter kFzCommandSceneRemoveAll;     // 0x0005 / 0x03 -> remove_all
// z2m fz.identify: any genIdentify attribute report / read response -> action "identify".
extern const FzConverter kFzIdentifyAction;
}  // namespace zhc::generic

// Converter pointers, for a definition's from_zigbee list.
#define ZHC_FZ_COMMANDS_ON_OFF                                                                     \
    &::zhc::generic::kFzCommandOn, &::zhc::generic::kFzCommandOff,                                 \
    &::zhc::generic::kFzCommandOffWithEffect, &::zhc::generic::kFzCommandToggle
#define ZHC_FZ_COMMANDS_LEVEL_CTRL                                                                 \
    &::zhc::generic::kFzCommandMoveToLevel, &::zhc::generic::kFzCommandMoveToLevelWithOnOff,      \
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,                     \
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,                     \
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff
#define ZHC_FZ_COMMANDS_COLOR_CTRL                                                                 \
    &::zhc::generic::kFzCommandMoveToColorTemp, &::zhc::generic::kFzCommandMoveColorTemperature,   \
    &::zhc::generic::kFzCommandStepColorTemp, &::zhc::generic::kFzCommandMoveToColor,              \
    &::zhc::generic::kFzCommandMoveHue, &::zhc::generic::kFzCommandMoveToHueAndSaturation,         \
    &::zhc::generic::kFzCommandEnhancedMoveToHueAndSat, &::zhc::generic::kFzCommandColorLoopSet,     \
    &::zhc::generic::kFzCommandStepHue, &::zhc::generic::kFzCommandStepSaturation,                 \
    &::zhc::generic::kFzCommandMoveToSaturation, &::zhc::generic::kFzCommandMoveToHue,             \
    &::zhc::generic::kFzCommandStopMoveStep
// m.commandsScenes: recall_<scene> / store_<scene> / add / remove / remove_all.
#define ZHC_FZ_COMMANDS_SCENES                                                                     \
    &::zhc::generic::kFzCommandRecall, &::zhc::generic::kFzCommandStore,                           \
    &::zhc::generic::kFzCommandSceneAdd, &::zhc::generic::kFzCommandSceneRemove,                   \
    &::zhc::generic::kFzCommandSceneRemoveAll
#define ZHC_FZ_COMMANDS_WINDOW_COVERING                                                            \
    &::zhc::generic::kFzCommandCoverOpen, &::zhc::generic::kFzCommandCoverClose,                   \
    &::zhc::generic::kFzCommandCoverStop

// Action values for one endpoint name `e` (a string literal), z2m's order per extend.
#define ZHC_ACTIONS_ON_OFF(e) "on_" e, "off_" e, "toggle_" e
#define ZHC_ACTIONS_LEVEL_CTRL(e)                                                                  \
    "brightness_move_to_level_" e, "brightness_move_up_" e, "brightness_move_down_" e,             \
    "brightness_step_up_" e, "brightness_step_down_" e, "brightness_stop_" e
#define ZHC_ACTIONS_COLOR_CTRL(e)                                                                  \
    "color_temperature_move_stop_" e, "color_temperature_move_up_" e,                              \
    "color_temperature_move_down_" e, "color_temperature_step_up_" e,                              \
    "color_temperature_step_down_" e, "enhanced_move_to_hue_and_saturation_" e,                    \
    "move_to_hue_and_saturation_" e, "color_hue_step_up_" e, "color_hue_step_down_" e,             \
    "color_saturation_step_up_" e, "color_saturation_step_down_" e, "color_loop_set_" e,           \
    "color_temperature_move_" e, "color_move_" e, "hue_move_" e, "hue_stop_" e,                    \
    "move_to_saturation_" e, "move_to_hue_" e, "stop_move_step_" e
#define ZHC_ACTIONS_WINDOW_COVERING(e) "open_" e, "close_" e, "stop_" e
