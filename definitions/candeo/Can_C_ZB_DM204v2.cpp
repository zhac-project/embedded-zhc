// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: hand-authored z2m v26.76.0 parity port (Phase A).
// Candeo C-ZB-DM204v2 — Zigbee micro smart dimmer (z2m v26.76.0 parity, new device).
//
// z2m-source: candeo.ts #C-ZB-DM204v2. Hardware v2 of C-ZB-DM204 with an
// identical converter surface. Primary function = dimmable light (genOnOff
// 0x0006 + genLevelCtrl 0x0008) plus electricity metering (seMetering 0x0702 +
// haElectricalMeasurement 0x0B04) and the Candeo manu-specific external switch
// type attribute. The manu-specific minimum_brightness_level attribute (custom
// genBasic attr, no generic converter) is DEFERRED — mirrors the in-tree
// C-ZB-DM204 def exactly. Fingerprint carries both the upper- and lower-case
// modelID spellings emitted by the hardware.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/candeo/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::candeo {
namespace {
const FzConverter* const kFz_C_ZB_DM204v2[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::candeo::kFzExternalSwitchType,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzLevelConfig,
};
const TzConverter* const kTz_C_ZB_DM204v2[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::candeo::kTzExternalSwitchType,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_70054f1755a2;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_56bd023a5fe2;

static constexpr const auto& kMeterReports_Def_C_ZB_DM204v2 = ::zhc::shared_tables::kTbl_ReportingSpec_c69bb76fe51d;
static constexpr const auto& kMeterSteps_Def_C_ZB_DM204v2 = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

constexpr FingerprintPair kFp_C_ZB_DM204v2[] = { {"C-ZB-DM204V2", "Candeo"}, {"C-ZB-DM204v2", "Candeo"} };

extern const PreparedDefinition kDef_C_ZB_DM204v2{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-DM204v2", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_DM204v2, .from_zigbee_count=sizeof(kFz_C_ZB_DM204v2)/sizeof(kFz_C_ZB_DM204v2[0]),
    .to_zigbee=kTz_C_ZB_DM204v2, .to_zigbee_count=sizeof(kTz_C_ZB_DM204v2)/sizeof(kTz_C_ZB_DM204v2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .bindings_optional_count=2,
    .reports=kMeterReports_Def_C_ZB_DM204v2,
    .reports_count=sizeof(kMeterReports_Def_C_ZB_DM204v2)/sizeof(kMeterReports_Def_C_ZB_DM204v2[0]),
    .config_steps=kMeterSteps_Def_C_ZB_DM204v2,
    .config_steps_count=sizeof(kMeterSteps_Def_C_ZB_DM204v2)/sizeof(kMeterSteps_Def_C_ZB_DM204v2[0]),
    .fingerprints=kFp_C_ZB_DM204v2, .fingerprints_count=sizeof(kFp_C_ZB_DM204v2)/sizeof(kFp_C_ZB_DM204v2[0]),
};

}  // namespace zhc::devices::candeo
