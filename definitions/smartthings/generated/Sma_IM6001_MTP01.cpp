// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Smartthings IM6001-MTP01 — parity-extended 2026-04-28.
// Motion sensor (2018 model, manuf Samjin Co. Ltd.).
// z2m-source: smartthings.ts #IM6001-MTP01.
//
// z2m bundle: temperature + IAS motion (alarm_1 → occupancy, battery_low,
// tamper) + battery + ignore_iaszone_report.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::smartthings {
namespace {
static constexpr const auto& kFz_IM6001_MTP01 = ::zhc::shared_tables::kTbl_FzPtr_225e1d8cae65;

constexpr const char* kModels_IM6001_MTP01[] = { "motion" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_049a6011275f;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_bd67f3824e54;
}  // namespace

extern const PreparedDefinition kDef_IM6001_MTP01{
    .zigbee_models=kModels_IM6001_MTP01, .zigbee_models_count=sizeof(kModels_IM6001_MTP01)/sizeof(kModels_IM6001_MTP01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IM6001-MTP01", .vendor="Smartthings",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IM6001_MTP01, .from_zigbee_count=sizeof(kFz_IM6001_MTP01)/sizeof(kFz_IM6001_MTP01[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::smartthings
