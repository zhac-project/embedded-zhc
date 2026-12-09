// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Legrand 064873 — Home & away switch / master switch.
// W6-T7a: action as z2m (legrand scenes by group id + the center button raw frame, legrand/_shared); the generated
// `state` expose + genOnOff state / write converters are gone (a remote: z2m has none). Not ported: z2m answers
// the genPollCtrl check-in with fastPollStop (the hub sends nothing).
// z2m-source: legrand.ts #064873
#include "definitions/_generic/command_actions.hpp"
#include "definitions/legrand/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::legrand {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = {
    &::zhc::legrand::kFzLegrandScenes, &::zhc::legrand::kFzLegrandCenter,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { " Master remote SW Home / Away" };
constexpr const char* kActions[] = {
    "enter", "leave", "sleep", "wakeup",
    "center" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_042d339f70e3;
constexpr WhiteLabel kWhiteLabels[] = {
    {"BTicino","LN4570CWI"},
};
}  // namespace

extern const PreparedDefinition kDef_D064873{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="064873", .vendor="Legrand",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::legrand
