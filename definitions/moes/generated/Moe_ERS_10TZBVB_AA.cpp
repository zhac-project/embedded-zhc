// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Moes ERS-10TZBVB-AA — auto-generated; hand-edited 2026-04-27 for parity.
// Smart button. z2m: command_step/on/off/move_to_color_temp/move_to_level +
// tuya.fz.multi_action + tuya.fz.operation_mode + battery + tz.operation_mode.
// z2m-source: moes.ts #ERS-10TZBVB-AA.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::moes {
namespace {
const FzConverter* const kFz_ERS_10TZBVB_AA[] = {
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandMoveToColorTemp,
    &::zhc::generic::kFzCommandMoveToLevel, &::zhc::generic::kFzCommandMoveToLevelWithOnOff,
    &::zhc::tuya::kFzTuyaMultiAction,
    &::zhc::tuya::kFzTuyaOperationMode,
    &::zhc::generic::kFzBattery,
};
static constexpr const auto& kTz_ERS_10TZBVB_AA = ::zhc::shared_tables::kTbl_TzPtr_f4a64f1dcd88;
constexpr const char* kModels_ERS_10TZBVB_AA[] = { "ZG-101ZL", "TS004F" };
constexpr const char* kManus_ERS_10TZBVB_AA[] = { "_TZ3000_ja5osu5g", "_TZ3000_kjfzuycl", "_TZ3000_egvb1p2g", "_TZ3000_kaflzta4", "_TZ3000_lrfvzq1e", "_TZ3000_wc3gjyp3" };
}  // namespace


// z2m's action / operation_mode lists; no voltage expose (z2m has none) (W6-T7c2, W5-T5 review M2 / M3).
constexpr const char* kActions[] = {
    "single", "double", "hold", "brightness_move_to_level", "color_temperature_move", "brightness_step_up",
    "brightness_step_down", "on", "off" };
constexpr const char* kOperationModes[] = { "command", "event" };
constexpr Expose kAutoExposes[] = {
    {"action",         ExposeType::Enum,    Access::State,    nullptr, nullptr, kActions, sizeof(kActions) / sizeof(kActions[0])},
    {"battery",        ExposeType::Numeric, Access::State,    "%",     nullptr, nullptr, 0},
    {"operation_mode", ExposeType::Enum,    Access::StateSet, nullptr,
     "Operation mode: \"command\" - for group control, \"event\" - for clicks", kOperationModes,
     sizeof(kOperationModes) / sizeof(kOperationModes[0])},
};

// z2m configure: magic packet, tuyaOperationMode = 1 (event), read it back, read
// batteryVoltage / batteryPercentageRemaining, bind genPowerCfg + genOnOff, batteryPercentageRemaining reporting.
static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_e6bf04130131;
constexpr std::uint8_t kOpModeEvent[] = { 0x01 };
constexpr std::uint8_t kReadOpMode[] = { 0x04, 0x80 };
constexpr std::uint8_t kReadBattery[] = { 0x20, 0x00, 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0x00, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Write, 1, 0x0006, 0, 0, kOpModeEvent, sizeof(kOpModeEvent), 0, /*manu_code=*/0,
      /*attr_id=*/0x8004, /*attr_type=*/0x30 },
    { ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kReadOpMode, sizeof(kReadOpMode), 0 },
    { ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0 },
};


constexpr WhiteLabel kWhiteLabels_ERS_10TZBVB_AA[] = {
    {"Loginovo","ZG-101ZL"},
};
extern const PreparedDefinition kDef_ERS_10TZBVB_AA{
    .zigbee_models=kModels_ERS_10TZBVB_AA, .zigbee_models_count=sizeof(kModels_ERS_10TZBVB_AA)/sizeof(kModels_ERS_10TZBVB_AA[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ERS_10TZBVB_AA, .manufacturer_names_count=sizeof(kManus_ERS_10TZBVB_AA)/sizeof(kManus_ERS_10TZBVB_AA[0]),
    .model="ERS-10TZBVB-AA", .vendor="Moes",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_ERS_10TZBVB_AA, .white_labels_count=sizeof(kWhiteLabels_ERS_10TZBVB_AA)/sizeof(kWhiteLabels_ERS_10TZBVB_AA[0]),
    .from_zigbee=kFz_ERS_10TZBVB_AA, .from_zigbee_count=sizeof(kFz_ERS_10TZBVB_AA)/sizeof(kFz_ERS_10TZBVB_AA[0]),
    .to_zigbee=kTz_ERS_10TZBVB_AA, .to_zigbee_count=sizeof(kTz_ERS_10TZBVB_AA)/sizeof(kTz_ERS_10TZBVB_AA[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::moes
