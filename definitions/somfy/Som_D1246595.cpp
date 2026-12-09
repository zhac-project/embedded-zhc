// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Somfy 1246595 Glydea 2 Ultra 50 WF curtain motor (z2m v26.115.1 window).
// z2m m.windowCovering({controls: [lift]}) + m.battery().
// z2m-source: somfy.ts #1246595.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::somfy {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_a086e7952ae8;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_41e783464c4c;
constexpr const char* kOpts0[] = { "OPEN", "CLOSE", "STOP" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kOpts0, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};
constexpr const char* kM[] = { "Glydea 2 Ultra WF Curtain" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_b7ca3479455d;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_73ed82e06528;
}  // namespace

extern const PreparedDefinition kDef_D1246595{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="1246595", .vendor="Somfy",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::somfy
