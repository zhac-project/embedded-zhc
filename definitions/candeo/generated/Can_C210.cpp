// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Candeo C210.
// Zigbee dimming smart plug
// z2m-source: candeo.ts #C210.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"


namespace zhc::devices::candeo {
namespace {
static constexpr const auto& kFz_C210 = ::zhc::shared_tables::kTbl_FzPtr_8aca8393350d;
static constexpr const auto& kTz_C210 = ::zhc::shared_tables::kTbl_TzPtr_e62c03b3e549;
constexpr const char* kModels_C210[] = { "Dimmer-Switch-ZB3.0" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_975de886d507;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;

}  // namespace

constexpr FingerprintPair kFp_C210[] = { {"C210", "Candeo"}, {"Dimmer-Switch-ZB3.0", "Smart Dim"} };

extern const PreparedDefinition kDef_C210{
    .zigbee_models=kModels_C210, .zigbee_models_count=sizeof(kModels_C210)/sizeof(kModels_C210[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C210", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C210, .from_zigbee_count=sizeof(kFz_C210)/sizeof(kFz_C210[0]),
    .to_zigbee=kTz_C210, .to_zigbee_count=sizeof(kTz_C210)/sizeof(kTz_C210[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_C210, .fingerprints_count=sizeof(kFp_C210)/sizeof(kFp_C210[0]),
};

}  // namespace zhc::devices::candeo
