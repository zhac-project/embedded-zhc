// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aurora AU-A1ZB2WDM-Slave, AOne rotary slave dimmer (modelID WallDimmerSlave).
// z2m: m.deviceEndpoints({default: 2, backlight: 3}); m.commandsOnOff / m.commandsLevelCtrl({endpointNames:
//   ["default"]}) — actions `<command>_default`, genOnOff / genLevelCtrl bound on endpoint 2;
//   m.onOff({powerOnBehavior: false, endpointNames: ["backlight"]}) — state_backlight; its configure
//   binds genOnOff + reports onOff {MIN, MAX, 1} on every endpoint with a genOnOff server (endpoint-0 rows).
// Deferred: the configure read of onOff.
// z2m-source: aurora_lighting.ts #AU-A1ZB2WDM-Slave
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::aurora_lighting {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kActions[] = { ZHC_ACTIONS_ON_OFF("default"), ZHC_ACTIONS_LEVEL_CTRL("default") };
constexpr Expose kExp[] = {
    {"state_backlight", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr const char* kModels[] = { "WallDimmerSlave" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"default", 2}, {"backlight", 3} };
constexpr BindingSpec kBind[] = { {2, 0x0006}, {2, 0x0008}, {0, 0x0006} };
constexpr ReportingSpec kRep[] = { {0, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0, ::zhc::kReportFlagOptional} };
}  // namespace

extern const PreparedDefinition kDef_AU_A1ZB2WDM_Slave{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="AU-A1ZB2WDM-Slave", .vendor="Aurora",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=1,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::aurora_lighting
