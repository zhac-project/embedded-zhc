// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lightsolutions 42-032 — CCT LED driver.
// LED driver CCT 12V - 30W - CCT
// z2m-source: lightsolutions.ts #42-032 — m.light({colorTemp:{range:[160,450]}}).
//
// The auto-port dropped the colorTemp axis: z2m wires a CCT light
// (lightingColorCtrl 0x0300 colorTemperature) but the generated def only
// carried OnOff + Brightness. Add the generic colorTemp fz/tz, a `color_temp`
// expose and the 0x0300 binding so tunable-white round-trips.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lightsolutions {
namespace {
static constexpr const auto& kFz_D42_032 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_D42_032 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_D42_032[] = { "42-032" };

}  // namespace


// --- Tier 2 override: CCT light (state + brightness + color_temp) ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// --- end Tier 2 override block ---

extern const PreparedDefinition kDef_D42_032{
    .zigbee_models=kModels_D42_032, .zigbee_models_count=sizeof(kModels_D42_032)/sizeof(kModels_D42_032[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="42-032", .vendor="Lightsolutions",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D42_032, .from_zigbee_count=sizeof(kFz_D42_032)/sizeof(kFz_D42_032[0]),
    .to_zigbee=kTz_D42_032, .to_zigbee_count=sizeof(kTz_D42_032)/sizeof(kTz_D42_032[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::lightsolutions
