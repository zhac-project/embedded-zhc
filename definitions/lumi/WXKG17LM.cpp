// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WXKG17LM wireless remote switch E1 (double rocker).
// z2m-source: lumi.ts #WXKG17LM (lumi.remote.acn004)
// lumi_action_multistate: actionLookup {0 hold, 1 single, 2 double, 3 triple, 255
// release} with buttonLookup {1 left, 2 right, 3 both}, re-sent frames dropped (hasAlreadyProcessedMessage);
// lumi_specific (0x00F7 heartbeat, tag 100 click_mode; 0x0125 click_mode read back);
// lumi_switch_click_mode (0x0125 {fast 1, multi 2}).
// configure: 0x0125 = 2, multi-click.
// Not ported: nothing (the old def was an on/off light stub: no action, a `state` z2m does not have).
#include "definitions/lumi/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiSwitchActionLRB,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
    &::zhc::lumi::kFzLumiSettingRead,       // click_mode
    &::zhc::lumi::kFzLumiPreventReset,      // lumiPreventReset
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_821aefdeb245;
constexpr const char* kModels[] = { "lumi.remote.acn004" };
// Field order: op, endpoint, cluster_id, cmd_id, flags, payload, payload_len,
// wait_ms, manu_code, attr_id, attr_type.
constexpr std::uint8_t kMultiClick[] = { 0x02 };
constexpr ConfigStep kConfigSteps[] = {
    {ConfigStepOp::Write, 1, 0xFCC0, 0, 0, kMultiClick, sizeof(kMultiClick), 0, 0x115F, 0x0125, 0x20},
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
};
extern const PreparedDefinition kDefWXKG17LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "WXKG17LM", .vendor = "Xiaomi",
    .meta = nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = kTz, .to_zigbee_count = sizeof(kTz)/sizeof(kTz[0]),
    .configure = nullptr, .on_event = nullptr,
    .config_steps = kConfigSteps,
    .config_steps_count = sizeof(kConfigSteps)/sizeof(kConfigSteps[0]),
};
}
