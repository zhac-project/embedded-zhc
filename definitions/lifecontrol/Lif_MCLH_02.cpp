// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lifecontrol MCLH-02 — hand-rewritten (vendor parity sweep).
// Smart light bulb (full-colour CT bulb).
// z2m-source: lifecontrol.ts #MCLH-02.
//
// z2m: m.light({colorTemp: {range: [167, 333]}, color: true}) — i.e. a
// dimmable bulb with BOTH colour-temperature AND xy/hue-sat colour
// control. The auto-generated port wired only genOnOff + genLevelCtrl
// (state + brightness), dropping the entire lightingColorCtrl (0x0300)
// half — color_temp / color_x / color_y / hue / saturation were dead.
// Wire the generic colour-temperature + colour converters (fz + tz) and
// expose the full channel set, plus the 0x0300 bind.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lifecontrol {
namespace {
static constexpr const auto& kFz_MCLH_02 = ::zhc::shared_tables::kTbl_FzPtr_ead09f4f6bd2;
static constexpr const auto& kTz_MCLH_02 = ::zhc::shared_tables::kTbl_TzPtr_ceeb50f41f95;
constexpr const char* kModels_MCLH_02[] = { "vivi ZLight" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_fbccfa482e4d;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_MCLH_02{
    .zigbee_models=kModels_MCLH_02, .zigbee_models_count=sizeof(kModels_MCLH_02)/sizeof(kModels_MCLH_02[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MCLH-02", .vendor="Lifecontrol",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MCLH_02, .from_zigbee_count=sizeof(kFz_MCLH_02)/sizeof(kFz_MCLH_02[0]),
    .to_zigbee=kTz_MCLH_02, .to_zigbee_count=sizeof(kTz_MCLH_02)/sizeof(kTz_MCLH_02[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::lifecontrol
