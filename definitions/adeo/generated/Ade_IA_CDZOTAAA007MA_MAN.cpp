// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adeo IA-CDZOTAAA007MA-MAN — hand-rewritten for parity.
// ENKI LEXMAN E27 7.2 to 60W LED RGBW
// z2m-source: adeo.ts #IA-CDZOTAAA007MA-MAN.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adeo {
namespace {
static constexpr const auto& kFz_IA_CDZOTAAA007MA_MAN = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_IA_CDZOTAAA007MA_MAN = ::zhc::shared_tables::kTbl_TzPtr_61728e5837e4;
constexpr const char* kModels_IA_CDZOTAAA007MA_MAN[] = { "ZBEK-1" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_IA_CDZOTAAA007MA_MAN{
    .zigbee_models=kModels_IA_CDZOTAAA007MA_MAN, .zigbee_models_count=sizeof(kModels_IA_CDZOTAAA007MA_MAN)/sizeof(kModels_IA_CDZOTAAA007MA_MAN[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IA-CDZOTAAA007MA-MAN", .vendor="Adeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IA_CDZOTAAA007MA_MAN, .from_zigbee_count=sizeof(kFz_IA_CDZOTAAA007MA_MAN)/sizeof(kFz_IA_CDZOTAAA007MA_MAN[0]),
    .to_zigbee=kTz_IA_CDZOTAAA007MA_MAN, .to_zigbee_count=sizeof(kTz_IA_CDZOTAAA007MA_MAN)/sizeof(kTz_IA_CDZOTAAA007MA_MAN[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::adeo
