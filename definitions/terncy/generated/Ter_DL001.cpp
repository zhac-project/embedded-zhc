// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Terncy DL001 — generic on/off + level + color_temp.
// Two color-temperature intelligent downlight (range 156..476 mireds).
// The auto-generator collapsed `m.light({colorTemp: {range: …}})` to
// on/off+brightness only, dropping the CT axis. Hand-rewritten to add
// kFzColorTemperature / kTzColorTemp + the lightingColorCtrl binding.
// z2m-source: terncy.ts #DL001.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::terncy {
namespace {

static constexpr const auto& kFz_DL001 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_DL001 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_DL001[] = { "DL001" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_DL001{
    .zigbee_models=kModels_DL001, .zigbee_models_count=sizeof(kModels_DL001)/sizeof(kModels_DL001[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DL001", .vendor="Terncy",
    .meta=nullptr,
    .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_DL001, .from_zigbee_count=sizeof(kFz_DL001)/sizeof(kFz_DL001[0]),
    .to_zigbee=kTz_DL001, .to_zigbee_count=sizeof(kTz_DL001)/sizeof(kTz_DL001[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::terncy
