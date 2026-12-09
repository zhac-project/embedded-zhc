// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Envilar 1CH-HP-RELAY-7853 — hand-rewritten for parity.
// 1 channel high power box relay
// z2m-source: envilar.ts #1CH-HP-RELAY-7853.
//
// z2m bundle: m.onOff({powerOnBehavior:true}), m.identify(),
//   m.electricityMeter(). The electricityMeter modernExtend defaults to
//   cluster:"both" + electricalMeasurementType:"ac", so it decodes BOTH
//   seMetering 0x0702 (energy) AND haElectricalMeasurement 0x0B04
//   (power/voltage/current). The previous auto-port wired only
//   kFzMetering (0x0702) and exposed energy+power, dropping the entire
//   0x0B04 half (voltage + current). Restored kFzElectricalMeasurement,
//   the voltage/current exposes, and the 0x0B04 binding to match z2m.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::envilar {
namespace {
static constexpr const auto& kFz_D1CH_HP_RELAY_7853 = ::zhc::shared_tables::kTbl_FzPtr_1dcd85013280;
static constexpr const auto& kTz_D1CH_HP_RELAY_7853 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_D1CH_HP_RELAY_7853[] = { "7853" };

static constexpr const auto& kMeterReports_Def_D1CH_HP_RELAY_7853 = ::zhc::shared_tables::kTbl_ReportingSpec_759ab596c7a2;
static constexpr const auto& kMeterSteps_Def_D1CH_HP_RELAY_7853 = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_90ffed5813df;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_746d9436dcef;


static constexpr const auto& kWhiteLabels_D1CH_HP_RELAY_7853 = ::zhc::shared_tables::kTbl_WhiteLabel_7a368d28919d;
extern const PreparedDefinition kDef_D1CH_HP_RELAY_7853{
    .zigbee_models=kModels_D1CH_HP_RELAY_7853, .zigbee_models_count=sizeof(kModels_D1CH_HP_RELAY_7853)/sizeof(kModels_D1CH_HP_RELAY_7853[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="1CH-HP-RELAY-7853", .vendor="Envilar",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_D1CH_HP_RELAY_7853, .white_labels_count=sizeof(kWhiteLabels_D1CH_HP_RELAY_7853)/sizeof(kWhiteLabels_D1CH_HP_RELAY_7853[0]),
    .from_zigbee=kFz_D1CH_HP_RELAY_7853, .from_zigbee_count=sizeof(kFz_D1CH_HP_RELAY_7853)/sizeof(kFz_D1CH_HP_RELAY_7853[0]),
    .to_zigbee=kTz_D1CH_HP_RELAY_7853, .to_zigbee_count=sizeof(kTz_D1CH_HP_RELAY_7853)/sizeof(kTz_D1CH_HP_RELAY_7853[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_D1CH_HP_RELAY_7853,
.reports_count=sizeof(kMeterReports_Def_D1CH_HP_RELAY_7853)/sizeof(kMeterReports_Def_D1CH_HP_RELAY_7853[0]),
.config_steps=kMeterSteps_Def_D1CH_HP_RELAY_7853,
.config_steps_count=sizeof(kMeterSteps_Def_D1CH_HP_RELAY_7853)/sizeof(kMeterSteps_Def_D1CH_HP_RELAY_7853[0]),
};

}  // namespace zhc::devices::envilar
