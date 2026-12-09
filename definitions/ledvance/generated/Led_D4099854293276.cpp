// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Ledvance 4099854293276 — auto-generated.
// SMART+ Compact outdoor plug EU with energy meter
// Bundle: OnOffEM (ON/OFF + electricity meter).
// z2m-source: ledvance.ts #4099854293276.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/ledvance/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ledvance {
namespace {

constexpr const char* kModels_D4099854293276[] = { "PLUG COMPACT OUTDOOR EU EM T", "PLUG COMPACT EU EM T" };

static constexpr const auto& kMeterReports_Def_D4099854293276 = ::zhc::shared_tables::kTbl_ReportingSpec_0fd9988d7f15;
static constexpr const auto& kMeterSteps_Def_D4099854293276 = ::zhc::shared_tables::kTbl_ConfigStep_70f152c2178d;
}  // namespace

extern const PreparedDefinition kDef_D4099854293276{
    .zigbee_models=kModels_D4099854293276, .zigbee_models_count=sizeof(kModels_D4099854293276)/sizeof(kModels_D4099854293276[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4099854293276", .vendor="Ledvance",
    .meta=nullptr, .exposes=kExposesLedvanceOnOffEM, .exposes_count=kExposesLedvanceOnOffEMCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzLedvanceOnOffEM, .from_zigbee_count=kFzLedvanceOnOffEMCount,
    .to_zigbee=kTzLedvanceOnOffEM, .to_zigbee_count=kTzLedvanceOnOffEMCount,
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsLedvanceOnOffEM,
    .bindings_count           = kBindingsLedvanceOnOffEMCount,
    .bindings_optional_count=2,
    .reports=kMeterReports_Def_D4099854293276,
    .reports_count=sizeof(kMeterReports_Def_D4099854293276)/sizeof(kMeterReports_Def_D4099854293276[0]),
    // z2m m.onOff({powerOnBehavior, configureReporting}): reads startUpOnOff at configure (W3-T2).
    .config_steps             = kMeterSteps_Def_D4099854293276,
    .config_steps_count       = sizeof(kMeterSteps_Def_D4099854293276)/sizeof(kMeterSteps_Def_D4099854293276[0]),
};

}  // namespace zhc::devices::ledvance
