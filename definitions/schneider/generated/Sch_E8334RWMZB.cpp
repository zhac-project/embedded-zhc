// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Schneider E8334RWMZB — Wiser AvatarOn 4K Freelocate.
// W6-T7a: action as z2m (visaConfiguration key event attributes → scene_<n>);
// the generated `state` expose + genOnOff state / write converters are gone (z2m has none).
// Not in this slice: indicator_luminance_level / indicator_color settings.
// z2m-source: schneider.ts #E8334RWMZB
#include "definitions/_generic/_shared.hpp"
#include "definitions/schneider/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schneider {
namespace {
namespace g = ::zhc::generic;
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_5fd17bf75b70;
constexpr const char* kModels[] = { "E8334RWMZB" };
constexpr const char* kActions[] = {
    "key1", "key2", "key3", "key4" };
constexpr Expose kExp[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure binds nothing (the remote sends to its group / the coordinator).
}  // namespace

extern const PreparedDefinition kDef_E8334RWMZB{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E8334RWMZB", .vendor="Schneider",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=nullptr, .bindings_count=0,
};

}  // namespace zhc::devices::schneider
