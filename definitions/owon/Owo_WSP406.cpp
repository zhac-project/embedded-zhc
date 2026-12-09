// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Owon WSP406 smart plug with energy metering (z2m v26.115.1 window).
// z2m m.onOff({powerOnBehavior: false}) + m.electricityMeter({cluster: metering})
// + m.forcePowerSource(Mains). publishDuplicateTransaction is runtime-level.
// z2m-source: owon.ts #WSP406.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::owon {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_29b0bdc6c560;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
static constexpr const auto& kExp = ::zhc::shared_tables::kTbl_Expose_963bcf2b5af0;
constexpr const char* kM[] = { "WSP406", "WSP406-UK", "WSP406-E" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_197c12966bd4;
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORT_SCALED(0x0702, 0x0400, 0x2A, 10, 65000, 5),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
static constexpr const auto& kMeterSteps_Def_WSP406 = ::zhc::shared_tables::kTbl_ConfigStep_e40be0b87493;
}  // namespace

extern const PreparedDefinition kDef_WSP406{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WSP406", .vendor="Owon",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=1,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kMeterSteps_Def_WSP406,
    .config_steps_count=sizeof(kMeterSteps_Def_WSP406)/sizeof(kMeterSteps_Def_WSP406[0]),
    .power_source_override=0x01,
};

}  // namespace zhc::devices::owon
