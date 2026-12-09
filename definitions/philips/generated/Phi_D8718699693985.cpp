// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Philips 8718699693985 — Hue smart button.
// W6-T7a: action as z2m; no voltage expose (z2m has none) (hueNotification decoders in philips/_shared); the generated `state` expose + genOnOff
// state / write converters are gone (a remote: z2m has none). Not ported: z2m action_duration (press-start memory).
// z2m: fz.command_on, fz.command_off_with_effect, fz.command_step, hueNotification type only
// (press / hold / release / release).
// z2m-source: philips.ts #8718699693985
#include "definitions/philips/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::philips {
namespace {
namespace g = ::zhc::generic;
constexpr const char* kSmartButton[4] = {"press", "hold", "release", "release"};
constexpr HueNotifyConfig kNotifyCfg{kSmartButton, 1, 1, true};
constexpr FzConverter kFzNotify = hue_notification_fz(&kNotifyCfg);
const FzConverter* const kFz[] = {
    &g::kFzCommandOn, &g::kFzCommandOffWithEffect, &g::kFzCommandStep, &g::kFzCommandStepWithOnOff, &kFzNotify,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "ROM001", "RDM003" };
constexpr const char* kActions[] = {
    "on", "off", "press", "hold", "release" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_28d39564c16a;
}  // namespace

extern const PreparedDefinition kDef_D8718699693985{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="8718699693985", .vendor="Philips",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::philips
