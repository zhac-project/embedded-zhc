// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heimgard Technologies HC-BPW4-1 wireless switch, 4 channels on endpoints 1 and 2.
// z2m: m.deviceEndpoints({"1": 1, "2": 2}), m.battery(), m.commandsOnOff / commandsLevelCtrl /
//   commandsColorCtrl({endpointNames: ["1", "2"]}) — actions `<command>_<endpoint>`; configure binds
//   genOnOff / genLevelCtrl / lightingColorCtrl on both endpoints and genPowerCfg with
//   batteryPercentageRemaining {1 h, MAX, 10}.
// Deferred: the colour actions no library decoder publishes (see command_actions.hpp).
// z2m-source: heimgard_technologies.ts #HC-BPW4-1
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heimgard_technologies {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery, ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL, ZHC_FZ_COMMANDS_COLOR_CTRL,
};
constexpr const char* kActions[] = {
    ZHC_ACTIONS_ON_OFF("1"), ZHC_ACTIONS_ON_OFF("2"),
    ZHC_ACTIONS_LEVEL_CTRL("1"), ZHC_ACTIONS_LEVEL_CTRL("2"),
    ZHC_ACTIONS_COLOR_CTRL("1"), ZHC_ACTIONS_COLOR_CTRL("2"),
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr const char* kModels[] = { "HC-BPW4-1" };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr BindingSpec kBind[] = {
    {1, 0x0001}, {1, 0x0006}, {2, 0x0006}, {1, 0x0008}, {2, 0x0008}, {1, 0x0300}, {2, 0x0300},
};
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
}  // namespace

extern const PreparedDefinition kDef_HC_BPW4_1{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HC-BPW4-1", .vendor="Heimgard Technologies",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::heimgard_technologies
