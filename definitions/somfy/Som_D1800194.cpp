// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Somfy 1800194 — Situo 1 channel blinds remote.
// zigbeeModel "Situo 1 Zigbee". z2m wires this as
// `m.battery() + m.commandsOnOff() + m.commandsWindowCovering()` — a
// battery-powered command-emitting remote (no local relay/motor), so it
// is modelled identically to the already-ported single-channel Ysia 1
// remote (1871157): wire the command-receiver Fz pipeline (on/off/toggle
// + cover open/close/stop -> `action`) plus battery, with NO to_zigbee.
// z2m-source: somfy.ts #1800194.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::somfy {
namespace {
static constexpr const auto& kFz_D1800194 = ::zhc::shared_tables::kTbl_FzPtr_c74c8bd2f56c;
constexpr const char* kModels_D1800194[] = { "Situo 1 Zigbee" };

static constexpr const auto& kExposes_D1800194 = ::zhc::shared_tables::kTbl_Expose_b9683c27ad18;

static constexpr const auto& kBindings_D1800194 = ::zhc::shared_tables::kTbl_BindingSpec_d23d1f8fd8a3;
}  // namespace

extern const PreparedDefinition kDef_D1800194{
    .zigbee_models=kModels_D1800194, .zigbee_models_count=sizeof(kModels_D1800194)/sizeof(kModels_D1800194[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="1800194", .vendor="Somfy",
    .meta=nullptr, .exposes=kExposes_D1800194, .exposes_count=sizeof(kExposes_D1800194)/sizeof(kExposes_D1800194[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D1800194, .from_zigbee_count=sizeof(kFz_D1800194)/sizeof(kFz_D1800194[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D1800194, .bindings_count=sizeof(kBindings_D1800194)/sizeof(kBindings_D1800194[0]),
};

}  // namespace zhc::devices::somfy
