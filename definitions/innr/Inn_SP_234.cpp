// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Innr SP 234 — hand-maintained parity override.
// Smart plug with power monitoring.
//
// Graduated from generated/Inn_SP_234.cpp: the auto-generator wired only
// kFzMetering (seMetering 0x0702 -> energy/power) and dropped the current
// and voltage channels. z2m builds this with
//   m.onOff()
//   + m.electricityMeter({current:{divisor:1000}, voltage:{divisor:1},
//                          power:{divisor:1}, energy:{divisor:100}})
// and electricityMeter() defaults to cluster:"both" /
// electricalMeasurementType:"ac", so it ALSO decodes haElectricalMeasurement
// (0x0B04 -> rmsCurrent/rmsVoltage/activePower). Added the generic
// kFzElectricalMeasurement converter (-> power/voltage/current), the
// current/voltage exposes, and the 0x0B04 bind. Mirrors the Lidl HG08673
// power-plug override.
// z2m-source: innr.ts #SP 234.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::innr {
namespace {
constexpr ::zhc::generic::MeterPin kMeterPinRows_SP_234[] = { {0x0605, 1, 1, 0}, {0x0603, 1, 1000, 0}, {0x0601, 1, 1, 0}, {0x0302, 1, 100, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_SP_234{kMeterPinRows_SP_234, sizeof(kMeterPinRows_SP_234) / sizeof(kMeterPinRows_SP_234[0])};
constexpr FzConverter kFzMeteringPinned_SP_234 = ::zhc::generic::metering_fz(&kMeterPins_SP_234);
constexpr FzConverter kFzElectricalPinned_SP_234 = ::zhc::generic::electrical_measurement_fz(&kMeterPins_SP_234);
const FzConverter* const kFz_SP_234[] = {
    &::zhc::generic::kFzOnOff,
    &kFzElectricalPinned_SP_234,
    &kFzMeteringPinned_SP_234,
    &::zhc::generic::kFzPowerOnBehavior1,
};
static constexpr const auto& kTz_SP_234 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_SP_234[] = { "SP 234" };

static constexpr const auto& kMeterReports_Def_SP_234 = ::zhc::shared_tables::kTbl_ReportingSpec_83b016f35057;
}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_662ab19e3732;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_746d9436dcef;

extern const PreparedDefinition kDef_SP_234{
    .zigbee_models=kModels_SP_234, .zigbee_models_count=sizeof(kModels_SP_234)/sizeof(kModels_SP_234[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SP 234", .vendor="Innr",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SP_234, .from_zigbee_count=sizeof(kFz_SP_234)/sizeof(kFz_SP_234[0]),
    .to_zigbee=kTz_SP_234, .to_zigbee_count=sizeof(kTz_SP_234)/sizeof(kTz_SP_234[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_SP_234,
.reports_count=sizeof(kMeterReports_Def_SP_234)/sizeof(kMeterReports_Def_SP_234[0]),
};

}  // namespace zhc::devices::innr
