// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: OpenLumi LR-DGNWG05LM, Lumi router firmware for the Xiaomi/Aqara DGNWG05LM.
// z2m v26.115.1 split it out of GWRJN5169: m.deviceTemperature with
// reporting 5 min .. 1 h, change 1.
// z2m-source: openlumi.ts #LR-DGNWG05LM.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::openlumi {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_6cad9a01496f;
static constexpr const auto& kExp = ::zhc::shared_tables::kTbl_Expose_ecfd826b6c02;
constexpr const char* kM[] = { "openlumi.gw_router.dgnwg05lm" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_e6fb683bb035;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_fd664d80857d;
}  // namespace

extern const PreparedDefinition kDef_LR_DGNWG05LM{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="LR-DGNWG05LM", .vendor="OpenLumi",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::openlumi
