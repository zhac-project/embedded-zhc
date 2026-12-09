// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9002KR12-Pro — Zigbee smart wall panel remote.
// W6-T7a: action as z2m (the 0xFF03 press / rotation decoder in sunricher/_shared; action_buttons as JSON text); the
// generated `state` expose + genOnOff state / write converters are gone (a remote: z2m has none).
// z2m-source: sunricher.ts #SR-ZG9002KR12-Pro
#include "definitions/sunricher/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = {
    &::zhc::sunricher::kFzProRemoteKR12,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "HK-ZRC-K12&RS-E" };
constexpr const char* kActions[] = {
    "short_press", "double_press", "hold", "hold_released",
    "clockwise_rotation", "anti_clockwise_rotation" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_e39e34c840a8;
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9002KR12_Pro{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9002KR12-Pro", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::sunricher
