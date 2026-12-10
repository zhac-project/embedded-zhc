// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SNZB-01-KF wireless button — hand-kept since the SONOFF/MiBoxer parity round (2026-12-10).
// z2m: ewelinkBattery(), `action` (off / single) from fz.command_status_change_notification_action (the whole
// ssIasZone zonestatus of commandStatusChangeNotification through {0 off, 1 single, 2 double, 3 hold}: the shared
// SmartThings button converter), no toZigbee; configure binds ssIasZone.
// z2m-source: sonoff.ts #SNZB-01-KF.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "definitions/smartthings/_shared.hpp"

namespace zhc::devices::sonoff {
namespace {
const FzConverter* const kFz_SNZB_01_KF[] = { &::zhc::smartthings::kFzStButtonAction, &::zhc::generic::kFzBattery };
constexpr const char* kModels_SNZB_01_KF[] = { "KF01", "KF-01" };
constexpr const char* kActions[] = { "off", "single" };

constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions)/sizeof(kActions[0]), ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};
}  // namespace

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_8f76959aa466;   // ssIasZone, genPowerCfg

static constexpr const auto& kZ2mReports = ::zhc::shared_tables::kTbl_ReportingSpec_6d3052b90dd2;

constexpr ConfigStep kZ2mReads[] = { ::zhc::sonoff::kEwReadPctStep, ::zhc::sonoff::kEwReadVoltStep };

extern const PreparedDefinition kDef_SNZB_01_KF{
    .zigbee_models=kModels_SNZB_01_KF, .zigbee_models_count=sizeof(kModels_SNZB_01_KF)/sizeof(kModels_SNZB_01_KF[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-01-KF", .vendor="SONOFF",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_01_KF, .from_zigbee_count=sizeof(kFz_SNZB_01_KF)/sizeof(kFz_SNZB_01_KF[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
    .config_steps=kZ2mReads, .config_steps_count=sizeof(kZ2mReads)/sizeof(kZ2mReads[0]),
};

}  // namespace zhc::devices::sonoff
