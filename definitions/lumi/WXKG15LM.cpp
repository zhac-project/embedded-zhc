// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WXKG15LM wireless remote switch H1 (double rocker).
// z2m-source: lumi.ts #WXKG15LM (lumi.remote.b28ac1)
// lumi_action_multistate: actionLookup {0 hold, 1 single, 2 double, 3 triple, 255
// release} with buttonLookup {1 left, 2 right, 3 both}, re-sent frames dropped (hasAlreadyProcessedMessage);
// lumi_specific (0x00F7 heartbeat; 0x0125 click_mode read back), fz.battery (genPowerCfg);
// lumi_switch_click_mode (0x0125 {fast 1, multi 2}) and lumi_operation_mode_opple (0x0009 {command 0, event 1} on endpoint 1, read back).
// configure: mode (0x0009) = 1, "event"; 0x0125 = 2, multi-click; bind genOnOff + genPowerCfg on endpoint 1, genOnOff on endpoint 3.
// Not ported: identify (no genIdentify writer in the library yet).
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiSwitchActionLRB,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
    &::zhc::lumi::kFzLumiSettingRead,       // click_mode
    &::zhc::lumi::kFzLumiCommandToggleEp,    // fz.command_toggle (command mode)
    &::zhc::lumi::kFzLumiOperationMode,     // operation_mode
    &::zhc::lumi::kFzLumiBatteryVoltage,    // fz.battery
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiSwitchClickMode,
    &::zhc::lumi::kTzLumiCommandMode,       // lumi_operation_mode_opple
};
constexpr const char* kModels[] = { "lumi.remote.b28ac1" };
// Field order: op, endpoint, cluster_id, cmd_id, flags, payload, payload_len,
// wait_ms, manu_code, attr_id, attr_type.
constexpr std::uint8_t kModeEvent[] = { 0x01 };
constexpr std::uint8_t kMultiClick[] = { 0x02 };
constexpr ConfigStep kConfigSteps[] = {
    {ConfigStepOp::Write, 1, 0xFCC0, 0, 0, kModeEvent, sizeof(kModeEvent), 0, 0x115F, 0x0009, 0x20},
    {ConfigStepOp::Write, 1, 0xFCC0, 0, 0, kMultiClick, sizeof(kMultiClick), 0, 0x115F, 0x0125, 0x20},
};
constexpr BindingSpec kBindings[] = {
    {1, 0x0006},
    {1, 0x0001},
    {3, 0x0006},
};
}
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiSwitchActionsLRB,
     std::size(::zhc::lumi::kLumiSwitchActionsLRB)},
    {"click_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Click mode, fast: only supports single click which will be send immediately after clicking. multi: supports "
     "more events like double and hold",
     ::zhc::lumi::kLumiClickModeValues, std::size(::zhc::lumi::kLumiClickModeValues)},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Operation mode, select \"command\" to enable bindings (wake up the device before changing modes!)",
     ::zhc::lumi::kLumiCommandModeValues, std::size(::zhc::lumi::kLumiCommandModeValues)},
};
extern const PreparedDefinition kDefWXKG15LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "WXKG15LM", .vendor = "Xiaomi",
    .meta = nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = kTz, .to_zigbee_count = sizeof(kTz)/sizeof(kTz[0]),
    .configure = nullptr, .on_event = nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .config_steps = kConfigSteps,
    .config_steps_count = sizeof(kConfigSteps)/sizeof(kConfigSteps[0]),
};
}
