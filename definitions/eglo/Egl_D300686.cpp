// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Eglo 300686 (EZMB-RGB-TW-CLB) — MASSIGNANO-Z RGBW ceiling light.
//
// z2m models it with m.light({colorTemp:{range:[153,370]},
// color:{modes:["xy","hs"], enhancedHue:true}}). The generated def wired
// on/off + brightness only — the lightingColorCtrl (0x0300) reports for
// color_temp / colour (hue/sat/xy) were dead. Re-wired to the eglo/_shared
// full-RGBW bundle so color_temp + colour decode and set.
//
// W6-T6b: m.commandsOnOff / commandsLevelCtrl / commandsColorCtrl — action from the library's command decoders
// (command_actions.hpp). W6-T7a: + color_hue_step_*, color_saturation_step_*, move_to_hue, move_to_saturation,
// stop_move_step (z2m's whole list).
// z2m-source: eglo.ts #300686.
#include "definitions/eglo/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"

namespace zhc::devices::eglo {
namespace {
constexpr const char* kModels_D300686[] = { "EZMB-RGB-TW-CLB" };
const FzConverter* const kFz_D300686[] = {
    ZHC_EGLO_COLOR_CT_LIGHT_FZ, ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL, ZHC_FZ_COMMANDS_COLOR_CTRL };
constexpr const char* kActions_D300686[] = {
    "on", "off", "toggle",
    "brightness_move_to_level", "brightness_move_up", "brightness_move_down", "brightness_step_up",
    "brightness_step_down", "brightness_stop",
    "color_temperature_move_stop", "color_temperature_move_up", "color_temperature_move_down",
    "color_temperature_step_up", "color_temperature_step_down", "enhanced_move_to_hue_and_saturation",
    "move_to_hue_and_saturation", "color_hue_step_up", "color_hue_step_down", "color_saturation_step_up",
    "color_saturation_step_down", "color_loop_set", "color_temperature_move", "color_move", "hue_move", "hue_stop",
    "move_to_saturation", "move_to_hue", "stop_move_step" };
const Expose kExp_D300686[] = {
    ZHC_EGLO_COLOR_CT_LIGHT_EXPOSES,
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions_D300686,
     sizeof(kActions_D300686) / sizeof(kActions_D300686[0])},
};
}  // namespace

// W3-T2: kTzEgloColorCTLight with this model's z2m m.light() meta / settings (enhancedHue).
const ::zhc::TzConverter* const kTzEgloColorCTLight_D300686[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
extern const PreparedDefinition kDef_D300686{
    .zigbee_models=kModels_D300686, .zigbee_models_count=sizeof(kModels_D300686)/sizeof(kModels_D300686[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="300686", .vendor="Eglo",
    .meta=nullptr, .exposes=kExp_D300686, .exposes_count=sizeof(kExp_D300686)/sizeof(kExp_D300686[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D300686, .from_zigbee_count=sizeof(kFz_D300686)/sizeof(kFz_D300686[0]),
    .to_zigbee=kTzEgloColorCTLight_D300686, .to_zigbee_count=sizeof(kTzEgloColorCTLight_D300686) / sizeof(kTzEgloColorCTLight_D300686[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kBindingsEgloColorCTLight,.bindings_count=kBindingsEgloColorCTLightCount,
};

}  // namespace zhc::devices::eglo
