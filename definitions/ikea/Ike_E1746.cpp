// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ikea E1746 — TRADFRI signal repeater.
//
// z2m-source: ikea.ts #E1746 — m.identify() + m.linkQuality() only;
// identify (W6-T7c); binds genBasic + reports zclVersion. A mains-powered
// Zigbee router with nothing else to read or set.
//
// The auto-generated def wired the full kFzIkeaLight bundle
// (state/brightness/color_temp + OnOff/Level/Color bindings), which is
// a phantom light on a device that has no genOnOff/genLevelCtrl/
// genColorCtrl. Stripped to an empty definition to match z2m.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ikea {
namespace {

constexpr const char* kModels_E1746[] = { "TRADFRI signal repeater" };

static constexpr const auto& kTz_E1746 = ::zhc::shared_tables::kTbl_TzPtr_894bf49fd072;
static constexpr const auto& kExposes_E1746 = ::zhc::shared_tables::kTbl_Expose_a81c62711291;
// m.linkQuality({reporting: true}): bind genBasic, report zclVersion (as SMLIGHT ZREL).
static constexpr const auto& kBindings_E1746 = ::zhc::shared_tables::kTbl_BindingSpec_1c5e5370145f;
static constexpr const auto& kReports_E1746 = ::zhc::shared_tables::kTbl_ReportingSpec_871bc096746e;

}  // namespace

extern const PreparedDefinition kDef_E1746{
    .zigbee_models=kModels_E1746, .zigbee_models_count=sizeof(kModels_E1746)/sizeof(kModels_E1746[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E1746", .vendor="Ikea",
    .meta=nullptr, .exposes=kExposes_E1746, .exposes_count=sizeof(kExposes_E1746)/sizeof(kExposes_E1746[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=nullptr, .from_zigbee_count=0,
    .to_zigbee=kTz_E1746, .to_zigbee_count=sizeof(kTz_E1746)/sizeof(kTz_E1746[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_E1746, .bindings_count=sizeof(kBindings_E1746)/sizeof(kBindings_E1746[0]),
    .reports=kReports_E1746, .reports_count=sizeof(kReports_E1746)/sizeof(kReports_E1746[0]),
};

}  // namespace zhc::devices::ikea
