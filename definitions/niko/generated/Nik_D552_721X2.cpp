// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Niko 552-721X2 — auto-generated.
// Double connectable switch
// z2m-source: niko.ts #552-721X2
//   fz: on_off, switch_operation_mode, switch_action, switch_status_led
//   tz: on_off, switch_operation_mode / action_reporting / led_enable / led_color / led_state /
//       led_sync_mode
//   endpoint {l1: 1, l2: 2}, meta {multiEndpointEnforce: {operation_mode: 1}, multiEndpoint}
//   configure: bind genOnOff + reporting.onOff on 1 and 2; on 1 read switchOperationMode / ledEnable /
//              ledState / outletLedColor, write switchActionReporting 17 ("enable action reporting by
//              default") and read it back; read ledSyncMode on 1 and 2, then ledState on 1 and 2.
//
// state_l1 / state_l2 per relay. The Niko settings (manuSpecificNikoConfig 0xFC00 / NikoState
// 0xFC01, manufacturer 0x125F) are device-wide and published bare; z2m's status-LED fz names the
// per-channel LED keys itself: led_state_l1 / _l2 (ledState bits 0 / 1) and led_sync_mode_l1 /
// _l2 (ledSyncMode bits 0-3 / 4-7), so they skip the endpoint suffix too. action =
// single / hold / release per left / left_ext / right / right_ext button.
// led_state_lN / led_sync_mode_lN writes as z2m: the written channel (the endpoint the send path
// picked) merged with the other channel's kept value into the one bitmap, sent to that channel's
// endpoint (kTzNikoSwitchLedState / kTzNikoSwitchLedSyncMode). The configure reads, as z2m's, give
// the hub both channels' values from pairing on (the switch does not report them by itself).
#include "definitions/_generic/_shared.hpp"
#include "definitions/niko/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::niko {
namespace {
const FzConverter* const kFz_D552_721X2[] = {
    &::zhc::generic::kFzOnOff,
    &kFzNikoConfig2Ep,
    &kFzNikoSwitchAction2Btn,
};
const TzConverter* const kTz_D552_721X2[] = {
    &::zhc::generic::kTzOnOff,
    &kTzNikoOperationMode,
    &kTzNikoActionReporting,
    &kTzNikoLedEnable,
    &kTzNikoLedColor,
    &kTzNikoSwitchLedState,
    &kTzNikoSwitchLedSyncMode,
};
constexpr const char* kModels_D552_721X2[] = { "Double connectable switch,10A" };

static constexpr const auto& kEndpoints_D552_721X2 = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr const char* kSkip_D552_721X2[] = {
    "operation_mode", "action_reporting", "led_enable", "led_color",
    "led_state_l1", "led_state_l2", "led_sync_mode_l1", "led_sync_mode_l2",
};
constexpr const char* kActions[] = {
    "single_left", "hold_left", "release_left", "single_left_ext", "hold_left_ext", "release_left_ext",
    "single_right", "hold_right", "release_right", "single_right_ext", "hold_right_ext", "release_right_ext",
};
constexpr const char* kOperationModes[] = { "control_relay", "decoupled" };
constexpr const char* kLedColors[] = { "ON", "OFF", "Blue", "Red", "Purple" };
constexpr const char* kLedSync[] = { "Off", "On", "Inverted" };
constexpr Expose kExposes_D552_721X2[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, sizeof(kActions) / sizeof(kActions[0])},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kOperationModes,
     sizeof(kOperationModes) / sizeof(kOperationModes[0])},
    {"action_reporting", ExposeType::Binary, Access::StateSet, nullptr, "Enable Action Reporting", nullptr, 0},
    {"led_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enable LED", nullptr, 0},
    {"led_color", ExposeType::Enum, Access::StateSet, nullptr, "LED ambient color", kLedColors,
     sizeof(kLedColors) / sizeof(kLedColors[0])},
    {"led_state_l1", ExposeType::Binary, Access::StateSet, nullptr, "LED state", nullptr, 0},
    {"led_state_l2", ExposeType::Binary, Access::StateSet, nullptr, "LED state", nullptr, 0},
    {"led_sync_mode_l1", ExposeType::Enum, Access::StateSet, nullptr, "Sync LED with relay state", kLedSync,
     sizeof(kLedSync) / sizeof(kLedSync[0])},
    {"led_sync_mode_l2", ExposeType::Enum, Access::StateSet, nullptr, "Sync LED with relay state", kLedSync,
     sizeof(kLedSync) / sizeof(kLedSync[0])},
};
static constexpr const auto& kBindings_D552_721X2 = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports_D552_721X2 = ::zhc::shared_tables::kTbl_ReportingSpec_dbdfe188fa2a;
// z2m configure after the binds / reports, in its order; manuSpecificNikoState switchActionReporting
// (bitmap8) = 17.
constexpr std::uint8_t kActionReporting[] = { 17 };
constexpr ConfigStep kSteps_D552_721X2[] = {
    { ConfigStepOp::Read, 1, 0xFC00, 0, 0, kNikoReadSwitchSettings, sizeof(kNikoReadSwitchSettings), 0, 0x125F },
    { ConfigStepOp::Write, 1, 0xFC01, 0, 0, kActionReporting, sizeof(kActionReporting), 0, 0x125F, 0x0001, 0x18 },
    { ConfigStepOp::Read, 1, 0xFC01, 0, 0, kNikoReadActionReporting, sizeof(kNikoReadActionReporting), 0, 0x125F },
    { ConfigStepOp::Read, 1, 0xFC00, 0, 0, kNikoReadLedSyncMode, sizeof(kNikoReadLedSyncMode), 0, 0x125F },
    { ConfigStepOp::Read, 2, 0xFC00, 0, 0, kNikoReadLedSyncMode, sizeof(kNikoReadLedSyncMode), 0, 0x125F },
    { ConfigStepOp::Read, 1, 0xFC00, 0, 0, kNikoReadLedState, sizeof(kNikoReadLedState), 0, 0x125F },
    { ConfigStepOp::Read, 2, 0xFC00, 0, 0, kNikoReadLedState, sizeof(kNikoReadLedState), 0, 0x125F },
};
}  // namespace

extern const PreparedDefinition kDef_D552_721X2{
    .zigbee_models=kModels_D552_721X2, .zigbee_models_count=sizeof(kModels_D552_721X2)/sizeof(kModels_D552_721X2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="552-721X2", .vendor="Niko",
    .meta=nullptr, .exposes=kExposes_D552_721X2, .exposes_count=sizeof(kExposes_D552_721X2)/sizeof(kExposes_D552_721X2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D552_721X2, .from_zigbee_count=sizeof(kFz_D552_721X2)/sizeof(kFz_D552_721X2[0]),
    .to_zigbee=kTz_D552_721X2, .to_zigbee_count=sizeof(kTz_D552_721X2)/sizeof(kTz_D552_721X2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D552_721X2, .bindings_count=sizeof(kBindings_D552_721X2)/sizeof(kBindings_D552_721X2[0]),
    .reports=kReports_D552_721X2, .reports_count=sizeof(kReports_D552_721X2)/sizeof(kReports_D552_721X2[0]),
    .config_steps=kSteps_D552_721X2, .config_steps_count=sizeof(kSteps_D552_721X2)/sizeof(kSteps_D552_721X2[0]),
    .endpoint_map=kEndpoints_D552_721X2, .endpoint_map_count=sizeof(kEndpoints_D552_721X2)/sizeof(kEndpoints_D552_721X2[0]),
    .endpoint_skip_keys=kSkip_D552_721X2, .endpoint_skip_keys_count=sizeof(kSkip_D552_721X2)/sizeof(kSkip_D552_721X2[0]),
    .default_endpoint=1,   // multiEndpointEnforce {operation_mode: 1}; the other settings live on 1 too
};

}  // namespace zhc::devices::niko
