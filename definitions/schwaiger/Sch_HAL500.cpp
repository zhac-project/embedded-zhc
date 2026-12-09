// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Schwaiger HAL500 — hand-rewritten for parity (CT axis).
// LED bulb GU10 350 lumen, dimmable, color, white 2700-6500K.
// z2m drives it via m.light({colorTemp:{range:[153,370]}}) — the
// lightingColorCtrl 0x0300 colour-temperature channel + a color_temp
// expose. The auto-port wired only kFzOnOff + kFzBrightness, dropping the
// entire CCT channel. Restored kFzColorTemperature / kTzColorTemp + the
// color_temp expose + the 0x0300 binding.
// z2m-source: schwaiger.ts #HAL500.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::schwaiger {
namespace {
static constexpr const auto& kFz_HAL500 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_HAL500 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

constexpr FingerprintPair kFp_HAL500[] = { {"ZBT-CCTLight-GU100904", "LDS"} };

extern const PreparedDefinition kDef_HAL500{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HAL500", .vendor="Schwaiger",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HAL500, .from_zigbee_count=sizeof(kFz_HAL500)/sizeof(kFz_HAL500[0]),
    .to_zigbee=kTz_HAL500, .to_zigbee_count=sizeof(kTz_HAL500)/sizeof(kTz_HAL500[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_HAL500, .fingerprints_count=sizeof(kFp_HAL500)/sizeof(kFp_HAL500[0]),
};

}  // namespace zhc::devices::schwaiger
