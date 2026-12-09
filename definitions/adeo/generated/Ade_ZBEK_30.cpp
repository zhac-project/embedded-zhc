// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adeo ZBEK-30 — hand-rewritten for parity.
// ENKI LEXMAN Gdansk
// z2m-source: adeo.ts #ZBEK-30.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adeo {
namespace {
static constexpr const auto& kFz_ZBEK_30 = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
const TzConverter* const kTz_ZBEK_30[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const char* kModels_ZBEK_30[] = { "ZBEK-30" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_ZBEK_30{
    .zigbee_models=kModels_ZBEK_30, .zigbee_models_count=sizeof(kModels_ZBEK_30)/sizeof(kModels_ZBEK_30[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZBEK-30", .vendor="Adeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZBEK_30, .from_zigbee_count=sizeof(kFz_ZBEK_30)/sizeof(kFz_ZBEK_30[0]),
    .to_zigbee=kTz_ZBEK_30, .to_zigbee_count=sizeof(kTz_ZBEK_30)/sizeof(kTz_ZBEK_30[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::adeo
