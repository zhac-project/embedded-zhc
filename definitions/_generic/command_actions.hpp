// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m m.commandsOnOff / m.commandsLevelCtrl / m.commandsColorCtrl / m.commandsWindowCovering:
// the generic command decoders each extend uses, and z2m's action values for one endpoint
// name (`<command>_<endpoint>`, the definition sets `endpoint_action_value_suffix`).
//
// The colour list is the subset a generic decoder publishes; z2m's color_hue_step_*,
// color_saturation_step_*, move_to_hue, move_to_saturation and stop_move_step have no decoder
// in the library and are left out of the value lists until one exists.
//
// z2m-source: modernExtend.ts commandsOnOff / commandsLevelCtrl / commandsColorCtrl /
// commandsWindowCovering.

#include "definitions/_generic/_shared.hpp"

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
    &::zhc::generic::kFzCommandEnhancedMoveToHueAndSat, &::zhc::generic::kFzCommandColorLoopSet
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
    "move_to_hue_and_saturation_" e, "color_loop_set_" e, "color_temperature_move_" e,             \
    "color_move_" e, "hue_move_" e, "hue_stop_" e
#define ZHC_ACTIONS_WINDOW_COVERING(e) "open_" e, "close_" e, "stop_" e
