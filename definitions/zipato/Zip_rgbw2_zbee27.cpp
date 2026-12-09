// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Zipato rgbw2.zbee27 — hand-rewritten for parity (full color + colorTemp).
// RGBW LED bulb with dimmer. z2m = m.light({colorTemp:{range:undefined},
// color:true}) → on/off + brightness + colorTemp (mireds) + color (xy + hs).
// The auto-port collapsed it to on/off + brightness only, dropping the colour
// and colour-temperature axes; restored kFzColorTemperature + kFzColor
// (+ kTzColorTemp / kTzColor), color_temp/color_x/color_y/hue/saturation
// exposes, and bind 0x0300 lightingColorCtrl.
// z2m-source: zipato.ts #rgbw2.zbee27.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::zipato {
namespace {
static constexpr const auto& kFz_rgbw2_zbee27 = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_rgbw2_zbee27 = ::zhc::shared_tables::kTbl_TzPtr_3e71f57af0b2;
constexpr const char* kModels_rgbw2_zbee27[] = { "ZHA-ColorLight" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_rgbw2_zbee27{
    .zigbee_models=kModels_rgbw2_zbee27, .zigbee_models_count=sizeof(kModels_rgbw2_zbee27)/sizeof(kModels_rgbw2_zbee27[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="rgbw2.zbee27", .vendor="Zipato",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_rgbw2_zbee27, .from_zigbee_count=sizeof(kFz_rgbw2_zbee27)/sizeof(kFz_rgbw2_zbee27[0]),
    .to_zigbee=kTz_rgbw2_zbee27, .to_zigbee_count=sizeof(kTz_rgbw2_zbee27)/sizeof(kTz_rgbw2_zbee27[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::zipato
