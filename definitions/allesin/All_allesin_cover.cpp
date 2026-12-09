// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Allesin roller shade (z2m v26.115.1 window, new vendor).
// Fingerprint TLSR82xx + manufacturer Aubor. z2m m.windowCovering({controls: [lift]})
// + m.battery({dontDividePercentage: true}) + m.forcePowerSource(Battery).
// z2m-source: allesin.ts #allesin_cover.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::allesin {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m,
    &::zhc::generic::kFzBatteryNoDivide,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_41e783464c4c;
constexpr const char* kOpts0[] = { "OPEN", "CLOSE", "STOP" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kOpts0, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};
constexpr const char* kM[] = { "TLSR82xx" };
constexpr const char* kN[] = { "Aubor" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_b7ca3479455d;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_73ed82e06528;
}  // namespace

extern const PreparedDefinition kDef_allesin_cover{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN, .manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="allesin_cover", .vendor="Allesin",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .power_source_override=0x03,
};

}  // namespace zhc::devices::allesin
