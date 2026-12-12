// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS004F 4-button scene remote.
// z2m-source: tuya.ts #TS004F (:9097-9179): tuyaBase() + m.battery({voltage: true}) + m.identify({isSleepy: true}); fromZigbee
// [tuya.fz.on_off_action, tuya.fz.operation_mode, fz.command_on, command_off, command_step, command_move, command_stop,
// command_step_color_temperature]; toZigbee [tuya.tz.operation_mode]; the 21-value action list; configure: genBasic read (magic
// packet), write tuyaOperationMode (genOnOff 0x8004, enum8) = 1 (event mode), read it back, read 0xE001 / 0xD011 (try / catch, no
// converter decodes it: left out), bind genOnOff on endpoints 1-4 (not every variant has them), then m.battery's genPowerCfg bind and
// batteryPercentageRemaining report {1 h, MAX, 10}.
#include "definitions/_generic/_shared.hpp"   // kFzBattery, kFzCommand*
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
// TS004F is rotary-capable (4 buttons + clockwise/counter-clockwise wheel). In event mode it emits genOnOff cmd 0xFD `tuyaAction`
// (single / double / hold per button endpoint) and cmd 0xFC `tuyaAction2`; kFzTuyaActionPerEp reads both and prefixes the button
// number `<ep>_` (z2m on_off_action does on a device with more than one endpoint, lib/tuya.ts:4057-4058). In command mode (group
// control) the genOnOff / genLevelCtrl / lightingColorCtrl commands of z2m's command_* converters give the bare actions; those
// converters filter re-sent frames by transaction number, as z2m's do.
// ponytail: a single-endpoint TS004F variant also gets the `1_` prefix (z2m drops it there); the library has no endpoint count.
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::tuya::kFzTuyaActionPerEp,
    &::zhc::tuya::kFzTuyaOperationMode,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzCommandStepColorTemp,
};
constexpr const char* kModels[] = { "TS004F" };
constexpr const char* kOperationValues[] = {"command", "event"};
constexpr const char* kActionValues[] = {
    "on", "off", "brightness_step_up", "brightness_step_down", "brightness_move_up", "brightness_move_down",
    "color_temperature_step_up", "color_temperature_step_down", "brightness_stop",
    "1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold",
    "3_single", "3_double", "3_hold", "4_single", "4_double", "4_hold",
};
// z2m exposes: operation_mode, action, then m.battery({voltage: true}) adds battery and voltage.
constexpr Expose kExposes[] = {
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Operation mode: \"command\" - for group control, \"event\" - for clicks", kOperationValues,
     sizeof(kOperationValues) / sizeof(kOperationValues[0]), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActionValues,
     sizeof(kActionValues) / sizeof(kActionValues[0]), ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
};

// configure: magic packet read, event-mode write + read-back (the template is TS004F_6_button).
constexpr std::uint8_t kOpModeEvent[] = { 0x01 };
constexpr std::uint8_t kOpModeAttr[] = { 0x04, 0x80 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Write, 1, 0x0006, 0, 0, kOpModeEvent, sizeof(kOpModeEvent), 0, 0, 0x8004, 0x30 },
    { ConfigStepOp::Read, 1, 0x0006, 0, 0, kOpModeAttr, sizeof(kOpModeAttr), 0 },
};
// genPowerCfg (m.battery) and genOnOff on endpoints 1-4; endpoints 2-4 are the optional tail (z2m binds the ones that exist).
constexpr BindingSpec kBindings[] = { {1, 0x0001}, {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006} };
// reporting.batteryPercentageRemaining with m.battery's default {1 h, MAX 65000, change 10}.
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
}

static constexpr const auto& kTzW6_TS004F = ::zhc::shared_tables::kTbl_TzPtr_f4a64f1dcd88;

static constexpr const auto& kWL_kDefTS004F = ::zhc::tuya::z2m_white_labels::kTS004F;
extern const PreparedDefinition kDefTS004F{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS004F",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWL_kDefTS004F, .white_labels_count=sizeof(kWL_kDefTS004F)/sizeof(kWL_kDefTS004F[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTzW6_TS004F,.to_zigbee_count=sizeof(kTzW6_TS004F)/sizeof(kTzW6_TS004F[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .bindings_optional_count=3,
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps,.config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_when_unknown=0x03,
};
}
