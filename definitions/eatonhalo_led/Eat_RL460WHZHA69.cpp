// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: EatonhaloLed RL460WHZHA69 — hand-rewritten ColorTempLight bundle.
// Wireless Controlled LED retrofit downlight ("Eaton/Halo LED").
// z2m extend: m.light({colorTemp: {range: [200, 370]}})
//   → on/off + level + colorTemp (mireds, CCT-only, no xy/hs color).
// The auto-generator collapses m.light() to on/off + brightness only,
// dropping the colorTemp axis — this file restores it.
// z2m-source: eatonhalo_led.ts #RL460WHZHA69.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::eatonhalo_led {
namespace {
static constexpr const auto& kFz_RL460WHZHA69 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_RL460WHZHA69 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_RL460WHZHA69[] = { "Halo_RL5601" };

}  // namespace


// Hand-curated ColorTempLight surface (CCT-only, range [200, 370] mireds).
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end hand-curated block ---

extern const PreparedDefinition kDef_RL460WHZHA69{
    .zigbee_models=kModels_RL460WHZHA69, .zigbee_models_count=sizeof(kModels_RL460WHZHA69)/sizeof(kModels_RL460WHZHA69[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="RL460WHZHA69", .vendor="EatonhaloLed",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_RL460WHZHA69, .from_zigbee_count=sizeof(kFz_RL460WHZHA69)/sizeof(kFz_RL460WHZHA69[0]),
    .to_zigbee=kTz_RL460WHZHA69, .to_zigbee_count=sizeof(kTz_RL460WHZHA69)/sizeof(kTz_RL460WHZHA69[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::eatonhalo_led
