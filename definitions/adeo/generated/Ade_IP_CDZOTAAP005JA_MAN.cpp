// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adeo IP-CDZOTAAP005JA-MAN — hand-rewritten for parity.
// ENKI LEXMAN E14 LED RGBW
// z2m-source: adeo.ts #IP-CDZOTAAP005JA-MAN.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adeo {
namespace {
static constexpr const auto& kFz_IP_CDZOTAAP005JA_MAN = ::zhc::shared_tables::kTbl_FzPtr_dd40b8780201;
static constexpr const auto& kTz_IP_CDZOTAAP005JA_MAN = ::zhc::shared_tables::kTbl_TzPtr_61728e5837e4;
constexpr const char* kModels_IP_CDZOTAAP005JA_MAN[] = { "ZBEK-3" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3962c80f5f46;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

extern const PreparedDefinition kDef_IP_CDZOTAAP005JA_MAN{
    .zigbee_models=kModels_IP_CDZOTAAP005JA_MAN, .zigbee_models_count=sizeof(kModels_IP_CDZOTAAP005JA_MAN)/sizeof(kModels_IP_CDZOTAAP005JA_MAN[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IP-CDZOTAAP005JA-MAN", .vendor="Adeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IP_CDZOTAAP005JA_MAN, .from_zigbee_count=sizeof(kFz_IP_CDZOTAAP005JA_MAN)/sizeof(kFz_IP_CDZOTAAP005JA_MAN[0]),
    .to_zigbee=kTz_IP_CDZOTAAP005JA_MAN, .to_zigbee_count=sizeof(kTz_IP_CDZOTAAP005JA_MAN)/sizeof(kTz_IP_CDZOTAAP005JA_MAN[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::adeo
