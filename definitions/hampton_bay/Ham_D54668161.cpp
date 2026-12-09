// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: HamptonBay 54668161 — hand-rewritten for parity (CT axis).
// 12 in. LED smart puff.
//
// z2m: extend:[m.light({colorTemp: {range: undefined}})] — a tunable-white
// light (on/off + brightness + color_temp). The auto-port modelled only the
// on/off + brightness half and DROPPED the color_temp axis entirely, so the
// lightingColorCtrl (0x0300) colorTemperature attr was never decoded and the
// CT setter was unreachable. Added kFzColorTemperature (attr 0x0007 ->
// `color_temp`, mireds) + kTzColorTemp + the color_temp expose + the 0x0300
// binding, mirroring the Trust ZLED-TUNE9 tunable-white precedent.
//
// z2m-source: hampton_bay.ts #54668161.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::hampton_bay {
namespace {
static constexpr const auto& kFz_D54668161 = ::zhc::shared_tables::kTbl_FzPtr_f8d3b2b2a47c;
static constexpr const auto& kTz_D54668161 = ::zhc::shared_tables::kTbl_TzPtr_11db53aab68e;
constexpr const char* kModels_D54668161[] = { "ETI 12-in Puff light" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_564b17ee54b4;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_D54668161{
    .zigbee_models=kModels_D54668161, .zigbee_models_count=sizeof(kModels_D54668161)/sizeof(kModels_D54668161[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="54668161", .vendor="HamptonBay",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D54668161, .from_zigbee_count=sizeof(kFz_D54668161)/sizeof(kFz_D54668161[0]),
    .to_zigbee=kTz_D54668161, .to_zigbee_count=sizeof(kTz_D54668161)/sizeof(kTz_D54668161[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::hampton_bay
