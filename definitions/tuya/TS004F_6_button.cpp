// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS004F_6_button — wireless switch with 6 buttons.
// z2m-source: tuya.ts #TS004F_6_button
//   tuyaBase() + fz battery / tuya on_off_action (N_single per endpoint) / operation_mode / command_on / off / step / move;
//   tz operation_mode. configure: bind genPowerCfg on 1 + genOnOff on 1-6 (those present: 2-6 optional); battery % report.
// Converter order: the Tuya 0xFD action before command_on / off, so z2m's bare on / off win on 0x00 / 0x01.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure: read genBasic (magic packet), write tuyaOperationMode 1 (event), read it back, read battery.
// The 0xE001 0xD011 read (z2m try/catch, no converter decodes it) is left out.
constexpr std::uint8_t kOpModeEvent[] = { 0x01 };
constexpr std::uint8_t kOpModeAttr[] = { 0x04, 0x80 };
constexpr std::uint8_t kBatteryAttrs[] = { 0x20, 0x00, 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Write, 1, 0x0006, 0, 0, kOpModeEvent, sizeof(kOpModeEvent), 0, 0, 0x8004, 0x30 },
    { ConfigStepOp::Read, 1, 0x0006, 0, 0, kOpModeAttr, sizeof(kOpModeAttr), 0 },
    { ConfigStepOp::Read, 1, 0x0001, 0, 0, kBatteryAttrs, sizeof(kBatteryAttrs), 0 },
};
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::tuya::kFzTuyaActionPerEp,
    &::zhc::tuya::kFzTuyaOperationMode,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_f4a64f1dcd88;
constexpr const char* kEnum0[] = { "command", "event" };
constexpr const char* kEnum1[] = { "on", "off", "brightness_step_up", "brightness_step_down", "brightness_move_up", "brightness_move_down", "1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold", "3_single", "3_double", "3_hold", "4_single", "4_double", "4_hold", "5_single", "5_double", "5_hold", "6_single", "6_double", "6_hold" };
constexpr const char* kModels[] = { "TS004F" };
constexpr const char* kManus[] = {
    "_TZ3000_r0o2dahu",
};
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr, "Operation mode: \"command\" - for group control, \"event\" - for clicks", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBindings[] = { {1, 0x0001}, {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006}, {6, 0x0006} };
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_6f46ac449346;
}  // namespace

extern const PreparedDefinition kDef_TS004F_6_button{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS004F_6_button", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .bindings_optional_count=5,
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};
}  // namespace zhc::devices::tuya
