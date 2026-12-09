// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Owon WLS316 water leak sensor (z2m v26.115.1 window).
// z2m m.iasZoneAlarm({zoneType: water_leak, zoneAttributes: [alarm_1, battery_low]})
// + m.forcePowerSource(Battery).
// z2m-source: owon.ts #WLS316.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::owon {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_89f59da32564;
static constexpr const auto& kExp = ::zhc::shared_tables::kTbl_Expose_cc32c650482d;
constexpr const char* kM[] = { "WLS316" };
}  // namespace

extern const PreparedDefinition kDef_WLS316{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WLS316", .vendor="Owon",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .power_source_override=0x03,
};

}  // namespace zhc::devices::owon
