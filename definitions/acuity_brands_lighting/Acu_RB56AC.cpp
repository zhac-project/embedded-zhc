// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: AcuityBrandsLighting RB56AC — graduated for a parity fix.
// Juno Retrobasics 4" and 6" LED smart adjustable downlight (RGB + CCT).
// z2m-source: acuity_brands_lighting.ts #RB56AC.
//
// z2m bundle:
//   m.light({colorTemp: {range: [200, 370], startup: false}, color: true}).
//   colorTemp + color both add the lightingColorCtrl (0x0300) cluster:
//   a color_temp channel (mireds, 200-370) and the full colour (xy) axis.
//   The auto-port wired only kFzOnOff + kFzBrightness and exposed
//   state + brightness, dropping the whole 0x0300 channel. Restored
//   kFzColorTemperature + kFzColor (decode) / kTzColorTemp + kTzColor
//   (control), the color_temp / color_x / color_y exposes, and the 0x0300
//   binding.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::acuity_brands_lighting {
namespace {
static constexpr const auto& kFz_RB56AC = ::zhc::shared_tables::kTbl_FzPtr_eb243901e890;
static constexpr const auto& kTz_RB56AC = ::zhc::shared_tables::kTbl_TzPtr_e9be20ab669e;
constexpr const char* kModels_RB56AC[] = { "ABL-LIGHT-Z-202" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_f0955a04447b;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_RB56AC{
    .zigbee_models=kModels_RB56AC, .zigbee_models_count=sizeof(kModels_RB56AC)/sizeof(kModels_RB56AC[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="RB56AC", .vendor="AcuityBrandsLighting",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_RB56AC, .from_zigbee_count=sizeof(kFz_RB56AC)/sizeof(kFz_RB56AC[0]),
    .to_zigbee=kTz_RB56AC, .to_zigbee_count=sizeof(kTz_RB56AC)/sizeof(kTz_RB56AC[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::acuity_brands_lighting
