// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Schwaiger HAL800 — hand-rewritten for parity (full CT+color).
// LED candle bulb E14 470 lumen, dimmable, color, white 1800-6500K.
// z2m drives it via m.light({colorTemp:{range:[153,555]}, color:true}) —
// both the lightingColorCtrl 0x0300 colour-temperature axis AND the
// XY/HS colour axis. The auto-port wired only kFzOnOff + kFzBrightness,
// dropping the entire colour channel. Restored kFzColor +
// kFzColorTemperature / kTzColor + kTzColorTemp + the colour/CT exposes +
// the 0x0300 binding.
// z2m-source: schwaiger.ts #HAL800.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schwaiger {
namespace {
static constexpr const auto& kFz_HAL800 = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_HAL800 = ::zhc::shared_tables::kTbl_TzPtr_3e71f57af0b2;
constexpr const char* kModels_HAL800[] = { "ZBT-RGBWLight-C4700114" };

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_HAL800{
    .zigbee_models=kModels_HAL800, .zigbee_models_count=sizeof(kModels_HAL800)/sizeof(kModels_HAL800[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HAL800", .vendor="Schwaiger",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HAL800, .from_zigbee_count=sizeof(kFz_HAL800)/sizeof(kFz_HAL800[0]),
    .to_zigbee=kTz_HAL800, .to_zigbee_count=sizeof(kTz_HAL800)/sizeof(kTz_HAL800[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::schwaiger
