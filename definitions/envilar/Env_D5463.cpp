// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Envilar 5463 — hand-rewritten for parity.
// Zigbee CCT dimmable LED driver
// z2m-source: envilar.ts #5463.
//
// z2m bundle: m.light({colorTemp: {range: [160, 450]}}), m.identify().
//   The colorTemp option adds the lightingColorCtrl (0x0300)
//   color-temperature channel and a color_temp expose (mireds, 160-450).
//   The previous auto-port wired only kFzOnOff + kFzBrightness and
//   exposed state + brightness, dropping the entire CCT channel. Restored
//   kFzColorTemperature / kTzColorTemp, the color_temp expose, and the
//   0x0300 binding.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::envilar {
namespace {
static constexpr const auto& kFz_D5463 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_D5463 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_D5463[] = { "5463" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_f2e6da85e385;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_D5463{
    .zigbee_models=kModels_D5463, .zigbee_models_count=sizeof(kModels_D5463)/sizeof(kModels_D5463[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="5463", .vendor="Envilar",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D5463, .from_zigbee_count=sizeof(kFz_D5463)/sizeof(kFz_D5463[0]),
    .to_zigbee=kTz_D5463, .to_zigbee_count=sizeof(kTz_D5463)/sizeof(kTz_D5463[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::envilar
