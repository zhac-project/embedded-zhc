// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Slv 1005318 — graduated override (color + color_temp restored).
// VALETO LED E27 RGBW
// z2m-source: slv.ts #1005318 — m.light({colorTemp:{range:[153,555]}, color:true}).
// Gap: auto-port dropped both the color (color_x/color_y) and color_temp
// axes (lightingColorCtrl 0x0300); it carried only on/off + brightness.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::slv {
namespace {
static constexpr const auto& kFz_D1005318 = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_D1005318 = ::zhc::shared_tables::kTbl_TzPtr_ceeb50f41f95;
constexpr const char* kModels_D1005318[] = { "1005318" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_8bccbcbbe907;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_D1005318{
    .zigbee_models=kModels_D1005318, .zigbee_models_count=sizeof(kModels_D1005318)/sizeof(kModels_D1005318[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="1005318", .vendor="Slv",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D1005318, .from_zigbee_count=sizeof(kFz_D1005318)/sizeof(kFz_D1005318[0]),
    .to_zigbee=kTz_D1005318, .to_zigbee_count=sizeof(kTz_D1005318)/sizeof(kTz_D1005318[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::slv
