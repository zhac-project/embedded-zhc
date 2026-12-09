// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adurosmart 81855 — hand-rewritten to use Adu_Light bundle.
// ERIA smart plug (dimmer).
// z2m extend: m.light({configureReporting: true}).
// z2m-source: adurosmart.ts #81855.
#include "definitions/_generic/_shared.hpp"
#include "definitions/adurosmart/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adurosmart {
namespace {
// dimmableLight() = m.light({powerOnBehavior: false}) (state, brightness, effect) + adurosmart onOffReporting
// (bind genOnOff, report onOff 0 / 300 / 1) — z2m's configure dump binds genOnOff only (W6-T7c).
static constexpr const auto& kTz_D81855 = ::zhc::shared_tables::kTbl_TzPtr_6f27ff426c10;
static constexpr const auto& kExposes_D81855 = ::zhc::shared_tables::kTbl_Expose_10941103014c;
static constexpr const auto& kBindings_D81855 = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
static constexpr const auto& kReports_D81855 = ::zhc::shared_tables::kTbl_ReportingSpec_780289124023;
}  // namespace

constexpr FingerprintPair kFp_D81855[] = {
    {"BDP3001", "AduroSmart ERIA"},
    {"BDP3001", "AduroSmart Eria"},
    {"BDP3", "AduroSmart ERIA"},
    {"BDP3", "AduroSmart Eria"},
};

extern const PreparedDefinition kDef_D81855{
    .zigbee_models=nullptr,
    .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="81855", .vendor="Adurosmart",
    .meta=nullptr,
    .exposes=kExposes_D81855, .exposes_count=sizeof(kExposes_D81855)/sizeof(kExposes_D81855[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzAduLight, .from_zigbee_count=kFzAduLightCount,
    .to_zigbee=kTz_D81855, .to_zigbee_count=sizeof(kTz_D81855)/sizeof(kTz_D81855[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D81855, .bindings_count=sizeof(kBindings_D81855)/sizeof(kBindings_D81855[0]),
    .reports=kReports_D81855, .reports_count=sizeof(kReports_D81855)/sizeof(kReports_D81855[0]),
    .fingerprints=kFp_D81855, .fingerprints_count=sizeof(kFp_D81855)/sizeof(kFp_D81855[0]),
};

}  // namespace zhc::devices::adurosmart
