// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lifecontrol MCLH-03 — hand-rewritten (vendor parity sweep).
// Smart socket (on/off + full power metering).
// z2m-source: lifecontrol.ts #MCLH-03.
//
// z2m: m.onOff + m.electricityMeter({configureReporting: false}) +
// electricityMeterPoll(). m.electricityMeter() defaults to cluster
// "both" → seMetering (0x0702) energy AND haElectricalMeasurement
// (0x0B04) power/voltage/current. The custom poll reads exactly
// haElectricalMeasurement.{rmsVoltage,rmsCurrent,activePower} and
// seMetering.currentSummDelivered. The auto-generated port wired only
// kFzMetering (0x0702) → energy/power and dropped the entire 0x0B04
// half (voltage/current dead). Wire kFzElectricalMeasurement alongside
// and expose voltage/current + the 0x0B04 bind.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lifecontrol {
namespace {
static constexpr const auto& kFz_MCLH_03 = ::zhc::shared_tables::kTbl_FzPtr_862a4b8fafca;
static constexpr const auto& kTz_MCLH_03 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_MCLH_03[] = { "RICI01" };

constexpr ReportingSpec kMeterReports_Def_MCLH_03[] = {
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 5, 3600, 257),
};
static constexpr const auto& kMeterSteps_Def_MCLH_03 = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_c67821c5f0d1;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_746d9436dcef;

extern const PreparedDefinition kDef_MCLH_03{
    .zigbee_models=kModels_MCLH_03, .zigbee_models_count=sizeof(kModels_MCLH_03)/sizeof(kModels_MCLH_03[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MCLH-03", .vendor="Lifecontrol",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MCLH_03, .from_zigbee_count=sizeof(kFz_MCLH_03)/sizeof(kFz_MCLH_03[0]),
    .to_zigbee=kTz_MCLH_03, .to_zigbee_count=sizeof(kTz_MCLH_03)/sizeof(kTz_MCLH_03[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_MCLH_03,
.reports_count=sizeof(kMeterReports_Def_MCLH_03)/sizeof(kMeterReports_Def_MCLH_03[0]),
.config_steps=kMeterSteps_Def_MCLH_03,
.config_steps_count=sizeof(kMeterSteps_Def_MCLH_03)/sizeof(kMeterSteps_Def_MCLH_03[0]),
};

}  // namespace zhc::devices::lifecontrol
