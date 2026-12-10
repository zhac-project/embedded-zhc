// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SNZB-01P wireless button — hand-kept since the SONOFF/MiBoxer parity round (2026-12-10).
// z2m: ewelinkAction() (`action` single / double / long from fz.ewelink_action: genOnOff toggle single, on double, off
// long; binds genOnOff) + m.battery with the percentage and the voltage reported {3600, 7200, 0} and read.
// z2m-source: sonoff.ts #SNZB-01P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
static constexpr const auto& kFz_SNZB_01P = ::zhc::shared_tables::kTbl_FzPtr_b86e8fbefe9e;   // kFzEwelinkAction, kFzBattery

constexpr const char* kModels_SNZB_01P[] = { "SNZB-01P" };
constexpr const char* kActions[] = { "single", "double", "long" };

constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions)/sizeof(kActions[0]), ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};

constexpr ReportingSpec kReports[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 7200, 0, 0},
    {1, 0x0001, 0x0020, 0x20, 3600, 7200, 0, 0},
};
constexpr ConfigStep kReads[] = { ::zhc::sonoff::kEwReadPctStep, ::zhc::sonoff::kEwReadVoltStep };
}  // namespace

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;   // genPowerCfg, genOnOff

extern const PreparedDefinition kDef_SNZB_01P{
    .zigbee_models=kModels_SNZB_01P, .zigbee_models_count=sizeof(kModels_SNZB_01P)/sizeof(kModels_SNZB_01P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-01P", .vendor="Sonoff",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_01P, .from_zigbee_count=sizeof(kFz_SNZB_01P)/sizeof(kFz_SNZB_01P[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kReads, .config_steps_count=sizeof(kReads)/sizeof(kReads[0]),
};

}  // namespace zhc::devices::sonoff
