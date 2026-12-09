// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SeastarIntelligence 020B0B — graduated override.
// LED Tischleuchte Beta Zig (Fischer & Honsel) — RGB + tunable-white bulb.
//
// z2m: m.light({colorTemp:{range:[153,370]}, color:true}) → on/off +
// brightness + colorTemp (mireds) + color (xy + hs). The Tier-1 auto-port
// collapsed it to on/off + brightness only, dropping the entire 0x0300
// lightingColorCtrl color/colorTemp axis. Restored kFzColorTemperature +
// kFzColor (+ kTzColorTemp / kTzColor), the color_temp / color_x / color_y /
// hue / saturation exposes, and the 0x0300 bind.
//
// z2m-source: seastar_intelligence.ts #020B0B.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::seastar_intelligence {
namespace {
static constexpr const auto& kFz_D020B0B = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_D020B0B = ::zhc::shared_tables::kTbl_TzPtr_ceeb50f41f95;
constexpr const char* kModels_D020B0B[] = { "020B0B" };

}  // namespace


// --- restored color/colorTemp axis (z2m m.light(colorTemp+color:true)) ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end restored block ---

extern const PreparedDefinition kDef_D020B0B{
    .zigbee_models=kModels_D020B0B, .zigbee_models_count=sizeof(kModels_D020B0B)/sizeof(kModels_D020B0B[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="020B0B", .vendor="SeastarIntelligence",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D020B0B, .from_zigbee_count=sizeof(kFz_D020B0B)/sizeof(kFz_D020B0B[0]),
    .to_zigbee=kTz_D020B0B, .to_zigbee_count=sizeof(kTz_D020B0B)/sizeof(kTz_D020B0B[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::seastar_intelligence
