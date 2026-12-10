// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SNZB-03 motion sensor — hand-kept since the SONOFF/MiBoxer parity round (2026-12-10).
// z2m: ewelinkBattery() + m.iasZoneAlarm({zoneType: "occupancy", zoneAttributes: ["alarm_1", "battery_low"]}):
// `occupancy` and `battery_low` from the status change notification and a zoneStatus report / read response, no
// `alarm` and no zone `tamper`; battery and voltage.
// Besisglas MS01 (besisglas.ts) is a z2m definition of its own; here a {MS01, zbeacon} unit resolves through MS01 in
// zigbeeModel, as before (no Besisglas definition is ported).
// An eWeLink "66666" with the motion layout is this sensor (sonoff.ts:9750); the temperature layout goes to SNZB-02.
// The hub does not pass endpoints to find_definition yet, so the pair below has no layout: a 66666 unit whose
// endpoints are unknown stays here, as before (test_domraem_parity R14); with endpoints known SNZB-02's layout row is
// tried first (it comes first in the registry) and this row takes the rest.
// z2m-source: sonoff.ts #SNZB-03.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
const FzConverter* const kFz_SNZB_03[] = { &::zhc::generic::kFzIasZoneAlarmOccupancy, &::zhc::generic::kFzBattery };

constexpr const char* kModels_SNZB_03[] = { "MS01", "MSO1", "SNZB-03", "CK-TLSR8656-SS5-01(7002)" };

constexpr Expose kAutoExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr,
     "Indicates whether the battery of the device is almost empty", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};
}  // namespace

// z2m: m.iasZoneAlarm without zoneStatusReporting configures nothing, ewelinkBattery() binds genPowerCfg only: z2m binds no ssIasZone.
// DELIBERATE DEVIATION: ZHAC keeps {1, 0x0500} as the LAST, OPTIONAL bind (bindings_optional_count = 1) until the hub's IAS enrolment
// (C11, interview-time iasCieAddr write) is hardware-verified; an earlier round ruled IAS binds stay until then. Drop it once
// the C11 release gate is ticked (zhac-tools/parity/sls_2026_12_07/END_OF_ROUND.md).
constexpr BindingSpec kAutoBindings[] = { {1, 0x0001}, {1, 0x0500} };


constexpr WhiteLabel kWhiteLabels_SNZB_03[] = {
    {"eWeLink","RHK09"},
    {"eWeLink","SQ510A"},
    {"eWeLink","SNZB-03_eWeLink"},
    {"eWeLink","CK-TLSR8656-SS5-01(7002)"},
};
constexpr FingerprintPair kFp_SNZB_03[] = {
    {"66666", "eWeLink"},
    {"SNZB-03", "eWeLink"},
};

// z2m ewelinkBattery(): percentage {3600, 7200, 2}, voltage {3600, 7200, 100}.
static constexpr const auto& kZ2mReports = ::zhc::shared_tables::kTbl_ReportingSpec_6d3052b90dd2;

// z2m configure reads (W6-T3; the hub supplement did these before C5D).
constexpr ConfigStep kZ2mReads[] = { ::zhc::sonoff::kEwReadPctStep, ::zhc::sonoff::kEwReadVoltStep };

extern const PreparedDefinition kDef_SNZB_03{
    .zigbee_models=kModels_SNZB_03, .zigbee_models_count=sizeof(kModels_SNZB_03)/sizeof(kModels_SNZB_03[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-03", .vendor="SONOFF",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_SNZB_03, .white_labels_count=sizeof(kWhiteLabels_SNZB_03)/sizeof(kWhiteLabels_SNZB_03[0]),
    .from_zigbee=kFz_SNZB_03, .from_zigbee_count=sizeof(kFz_SNZB_03)/sizeof(kFz_SNZB_03[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .bindings_optional_count=1,
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
    .config_steps=kZ2mReads, .config_steps_count=sizeof(kZ2mReads)/sizeof(kZ2mReads[0]),
    .fingerprints=kFp_SNZB_03, .fingerprints_count=sizeof(kFp_SNZB_03)/sizeof(kFp_SNZB_03[0]),
};

}  // namespace zhc::devices::sonoff
