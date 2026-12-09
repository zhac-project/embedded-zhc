// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Slv 1005314 — graduated override (color_temp axis restored).
// QPAR111 GU10 tunable smart
// z2m-source: slv.ts #1005314 — m.light({colorTemp:{range:[153,370]}}).
// Gap: auto-port dropped the color_temp axis (lightingColorCtrl 0x0300);
// it carried only on/off + brightness.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::slv {
namespace {
static constexpr const auto& kFz_D1005314 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_D1005314 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_D1005314[] = { "1005314" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_D1005314{
    .zigbee_models=kModels_D1005314, .zigbee_models_count=sizeof(kModels_D1005314)/sizeof(kModels_D1005314[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="1005314", .vendor="Slv",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D1005314, .from_zigbee_count=sizeof(kFz_D1005314)/sizeof(kFz_D1005314[0]),
    .to_zigbee=kTz_D1005314, .to_zigbee_count=sizeof(kTz_D1005314)/sizeof(kTz_D1005314[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::slv
