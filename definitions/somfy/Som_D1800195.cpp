// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Somfy 1800195 Situo 4 channel blinds remote (modelID "Situo 4 Zigbee").
// z2m: m.deviceEndpoints({"1": 1, "2": 2, "3": 3, "4": 4, "232": 232}), m.battery(),
//   m.commandsOnOff / m.commandsWindowCovering({endpointNames: ["1", "2", "3", "4"]}) — actions
//   `<command>_<channel>`; configure binds genOnOff / closuresWindowCovering on 1-4 and genPowerCfg with
//   batteryPercentageRemaining {1 h, MAX, 10}.
// z2m-source: somfy.ts #1800195
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::somfy {
namespace {
const FzConverter* const kFz[] = { &::zhc::generic::kFzBattery, ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_WINDOW_COVERING };
constexpr const char* kActions[] = {
    ZHC_ACTIONS_ON_OFF("1"), ZHC_ACTIONS_ON_OFF("2"), ZHC_ACTIONS_ON_OFF("3"), ZHC_ACTIONS_ON_OFF("4"),
    ZHC_ACTIONS_WINDOW_COVERING("1"), ZHC_ACTIONS_WINDOW_COVERING("2"), ZHC_ACTIONS_WINDOW_COVERING("3"),
    ZHC_ACTIONS_WINDOW_COVERING("4"),
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr const char* kModels[] = { "Situo 4 Zigbee" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"232", 232} };
constexpr BindingSpec kBind[] = {
    {1, 0x0001}, {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006},
    {1, 0x0102}, {2, 0x0102}, {3, 0x0102}, {4, 0x0102},
};
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
}  // namespace

extern const PreparedDefinition kDef_D1800195{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="1800195", .vendor="Somfy",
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

}  // namespace zhc::devices::somfy
