// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Innr SP 240 — hand-maintained parity override.
// Smart plug (EU/UK/US: SP 240/242/244) with power monitoring.
//
// Graduated from generated/Inn_SP_240.cpp: the auto-generator wired only
// kFzMetering (seMetering 0x0702 -> energy/power) and dropped the current
// and voltage channels. z2m builds this with
//   m.onOff({configureReporting: true}) + m.electricityMeter()
// and electricityMeter() defaults to cluster:"both" /
// electricalMeasurementType:"ac", so it ALSO decodes haElectricalMeasurement
// (0x0B04 -> rmsCurrent/rmsVoltage/activePower). Added the generic
// kFzElectricalMeasurement converter (-> power/voltage/current), the
// current/voltage exposes, and the 0x0B04 bind. Mirrors the Lidl HG08673
// power-plug override.
// z2m-source: innr.ts #SP 240.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::innr {
namespace {
static constexpr const auto& kFz_SP_240 = ::zhc::shared_tables::kTbl_FzPtr_1088f0084e48;
static constexpr const auto& kTz_SP_240 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_SP_240[] = { "SP 240", "SP 242", "SP 244" };

static constexpr const auto& kMeterReports_Def_SP_240 = ::zhc::shared_tables::kTbl_ReportingSpec_759ab596c7a2;
static constexpr const auto& kMeterSteps_Def_SP_240 = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_662ab19e3732;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_746d9436dcef;

extern const PreparedDefinition kDef_SP_240{
    .zigbee_models=kModels_SP_240, .zigbee_models_count=sizeof(kModels_SP_240)/sizeof(kModels_SP_240[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SP 240", .vendor="Innr",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SP_240, .from_zigbee_count=sizeof(kFz_SP_240)/sizeof(kFz_SP_240[0]),
    .to_zigbee=kTz_SP_240, .to_zigbee_count=sizeof(kTz_SP_240)/sizeof(kTz_SP_240[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_SP_240,
.reports_count=sizeof(kMeterReports_Def_SP_240)/sizeof(kMeterReports_Def_SP_240[0]),
.config_steps=kMeterSteps_Def_SP_240,
.config_steps_count=sizeof(kMeterSteps_Def_SP_240)/sizeof(kMeterSteps_Def_SP_240[0]),
};

}  // namespace zhc::devices::innr
