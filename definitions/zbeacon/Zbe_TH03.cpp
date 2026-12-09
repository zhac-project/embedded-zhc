// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Zbeacon TH03 temperature & humidity sensor (zigbeeModel TH03), new in
// z2m v26.126.0..v26.133.0. m.battery + m.temperature + m.humidity (10 s .. 1 h
// on 1 C / 1 %). Generic converters only. Exact-match "TH03" does not touch the
// zigbeetlc TS0201-z def, which lists "TH03Z-z" / "TH03Z-bz".
// Not ported: identify, battery-percentage reporting.
// z2m-source: zbeacon.ts #TH03
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::zbeacon {
namespace {
static constexpr const auto& kFz_TH03 = ::zhc::shared_tables::kTbl_FzPtr_b1744f3b84a6;
constexpr const char* kModels_TH03[] = { "TH03" };
static constexpr const auto& kExposes_TH03 = ::zhc::shared_tables::kTbl_Expose_f906b0c2109c;
static constexpr const auto& kBindings_TH03 = ::zhc::shared_tables::kTbl_BindingSpec_3b0ecc408c8a;
static constexpr const auto& kReports_TH03 = ::zhc::shared_tables::kTbl_ReportingSpec_ac00ff73d7d9;
}  // namespace

extern const PreparedDefinition kDef_TH03{
    .zigbee_models=kModels_TH03, .zigbee_models_count=sizeof(kModels_TH03)/sizeof(kModels_TH03[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TH03", .vendor="Zbeacon",
    .meta=nullptr, .exposes=kExposes_TH03, .exposes_count=sizeof(kExposes_TH03)/sizeof(kExposes_TH03[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TH03, .from_zigbee_count=sizeof(kFz_TH03)/sizeof(kFz_TH03[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_TH03, .bindings_count=sizeof(kBindings_TH03)/sizeof(kBindings_TH03[0]),
    .reports=kReports_TH03, .reports_count=sizeof(kReports_TH03)/sizeof(kReports_TH03[0]),
};

}  // namespace zhc::devices::zbeacon
