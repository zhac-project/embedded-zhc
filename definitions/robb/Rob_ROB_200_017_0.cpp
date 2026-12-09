// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Robb ROB_200-017-0 — graduated from generated/ to fix a real parity gap.
// Zigbee smart plug (with internal temperature sensor).
// z2m-source: robb.ts #ROB_200-017-0 — fz.electrical_measurement, fz.on_off,
//   fz.metering, fz.temperature; exposes power/current/voltage/switch/energy/
//   temperature; configure binds msTemperatureMeasurement + reporting.temperature.
//
// PARITY FIX (missing temperature): the auto-generated port lowered on_off +
// metering + electrical_measurement but dropped fz.temperature, so the plug's
// built-in temperature reading (msTemperatureMeasurement, /100 °C) never
// surfaced. Add kFzTemperature + the `temperature` expose + the 0x0402 bind.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::robb {
namespace {
static constexpr const auto& kFz_ROB_200_017_0 = ::zhc::shared_tables::kTbl_FzPtr_4b4ad067d933;
static constexpr const auto& kTz_ROB_200_017_0 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_ROB_200_017_0[] = { "ROB_200-017-0", "HK-PLUG-A" };

static constexpr const auto& kMeterReports_Def_ROB_200_017_0 = ::zhc::shared_tables::kTbl_ReportingSpec_cbed67a148ab;
static constexpr const auto& kMeterSteps_Def_ROB_200_017_0 = ::zhc::shared_tables::kTbl_ConfigStep_312211abf38e;
}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_2aa23b9b6ef7;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_cc6c00de4218;

extern const PreparedDefinition kDef_ROB_200_017_0{
    .zigbee_models=kModels_ROB_200_017_0, .zigbee_models_count=sizeof(kModels_ROB_200_017_0)/sizeof(kModels_ROB_200_017_0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ROB_200-017-0", .vendor="Robb",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ROB_200_017_0, .from_zigbee_count=sizeof(kFz_ROB_200_017_0)/sizeof(kFz_ROB_200_017_0[0]),
    .to_zigbee=kTz_ROB_200_017_0, .to_zigbee_count=sizeof(kTz_ROB_200_017_0)/sizeof(kTz_ROB_200_017_0[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.reports=kMeterReports_Def_ROB_200_017_0,
.reports_count=sizeof(kMeterReports_Def_ROB_200_017_0)/sizeof(kMeterReports_Def_ROB_200_017_0[0]),
.config_steps=kMeterSteps_Def_ROB_200_017_0,
.config_steps_count=sizeof(kMeterSteps_Def_ROB_200_017_0)/sizeof(kMeterSteps_Def_ROB_200_017_0[0]),
};

}  // namespace zhc::devices::robb
