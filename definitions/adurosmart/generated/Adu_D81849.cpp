// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adurosmart 81849 — hand-rewritten to use Adu_Light bundle.
// ERIA built-in multi dimmer module 300W.
// z2m: dimmableLight() = m.light({powerOnBehavior: false}) (state, brightness, effect) + adurosmart onOffReporting
// (bind genOnOff, report onOff 0 / 300 / 1) — as 81855 (W6-T7c2, T7c review m-10; was the Adu_Light bundle with a
// genLevelCtrl bind and no effect).
// z2m-source: adurosmart.ts #81849
#include "definitions/_generic/_shared.hpp"
#include "definitions/adurosmart/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adurosmart {
namespace {
static constexpr const auto& kTz_D81849 = ::zhc::shared_tables::kTbl_TzPtr_6f27ff426c10;
static constexpr const auto& kExposes_D81849 = ::zhc::shared_tables::kTbl_Expose_10941103014c;
static constexpr const auto& kBindings_D81849 = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
static constexpr const auto& kReports_D81849 = ::zhc::shared_tables::kTbl_ReportingSpec_780289124023;
}  // namespace

constexpr FingerprintPair kFp_D81849[] = {
    {"AD-Dimmer", "AduroSmart ERIA"},
    {"AD-Dimmer", "ERIA"},
    {"AD-Dimmer", "AduroSmart Eria"},
};

extern const PreparedDefinition kDef_D81849{
    .zigbee_models=nullptr,
    .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="81849", .vendor="Adurosmart",
    .meta=nullptr,
    .exposes=kExposes_D81849, .exposes_count=sizeof(kExposes_D81849)/sizeof(kExposes_D81849[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzAduLight, .from_zigbee_count=kFzAduLightCount,
    .to_zigbee=kTz_D81849, .to_zigbee_count=sizeof(kTz_D81849)/sizeof(kTz_D81849[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D81849, .bindings_count=sizeof(kBindings_D81849)/sizeof(kBindings_D81849[0]),
    .reports=kReports_D81849, .reports_count=sizeof(kReports_D81849)/sizeof(kReports_D81849[0]),
    .fingerprints=kFp_D81849, .fingerprints_count=sizeof(kFp_D81849)/sizeof(kFp_D81849[0]),
};

}  // namespace zhc::devices::adurosmart
