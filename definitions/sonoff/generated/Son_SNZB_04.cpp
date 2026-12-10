// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SNZB-04 contact sensor — hand-kept since the SONOFF/MiBoxer parity round (2026-12-10).
// z2m: ewelinkBattery() + m.iasZoneAlarm({zoneType: "contact", zoneAttributes: ["alarm_1", "battery_low"]}): `contact`
// (= !zoneStatus bit 0) and `battery_low` from the status change notification and from a zoneStatus report / read
// response, no `alarm` and no zone `tamper`; battery and voltage. An eWeLink "TH01" with the contact layout (device id
// 1026, clusters 0 3 1280 1, output 3) is this sensor too (a firmware that sends the temperature sensor's model id).
// z2m-source: sonoff.ts #SNZB-04.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
const FzConverter* const kFz_SNZB_04[] = { &::zhc::generic::kFzIasZoneAlarmContact, &::zhc::generic::kFzBattery };

constexpr const char* kModels_SNZB_04[] = { "DS01", "SNZB-04", "CK-TLSR8656-SS5-01(7003)" };

constexpr Expose kAutoExposes[] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is opened or closed", nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr,
     "Indicates whether the battery of the device is almost empty", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};

constexpr std::uint16_t kCtxIn[]  = {0, 3, 1280, 1};
constexpr std::uint16_t kCtxOut[] = {3};
constexpr EndpointFingerprint kCtxEp[] = { {1, 260, 1026, kCtxIn, 4, kCtxOut, 1} };
constexpr EndpointLayout kCtxLayout{kCtxEp, 1};
}  // namespace

constexpr FingerprintPair kFp_SNZB_04[] = { {"TH01", "eWeLink", &kCtxLayout} };

// z2m: m.iasZoneAlarm without zoneStatusReporting configures nothing, ewelinkBattery() binds genPowerCfg only: z2m binds no ssIasZone.
// DELIBERATE DEVIATION: ZHAC keeps {1, 0x0500} as the LAST, OPTIONAL bind (bindings_optional_count = 1) until the hub's IAS enrolment
// (C11, interview-time iasCieAddr write) is hardware-verified; an earlier round ruled IAS binds stay until then. Drop it once
// the C11 release gate is ticked (zhac-tools/parity/sls_2026_12_07/END_OF_ROUND.md).
constexpr BindingSpec kAutoBindings[] = { {1, 0x0001}, {1, 0x0500} };

// z2m ewelinkBattery(): percentage {3600, 7200, 2}, voltage {3600, 7200, 100}.
static constexpr const auto& kZ2mReports = ::zhc::shared_tables::kTbl_ReportingSpec_6d3052b90dd2;

constexpr WhiteLabel kWhiteLabels_SNZB_04[] = {
    {"eWeLink","RHK06"},
    {"eWeLink","SNZB-04_eWeLink"},
    {"eWeLink","CK-TLSR8656-SS5-01(7003)"},
    {"Tuya","WL-19DWZ"},   // tuya.whitelabel("Tuya", "WL-19DWZ", ..., ["_TZ3000_n2egfsli"]): a contact sensor of its own
    {"zbeacon","DS01"},    // tuya.whitelabel("zbeacon", "DS01", ..., ["zbeacon", "Zbeacon"])
};
// z2m configure reads (W6-T3; the hub supplement did these before C5D).
constexpr ConfigStep kZ2mReads[] = { ::zhc::sonoff::kEwReadPctStep, ::zhc::sonoff::kEwReadVoltStep };

extern const PreparedDefinition kDef_SNZB_04{
    .zigbee_models=kModels_SNZB_04, .zigbee_models_count=sizeof(kModels_SNZB_04)/sizeof(kModels_SNZB_04[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-04", .vendor="SONOFF",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_SNZB_04, .white_labels_count=sizeof(kWhiteLabels_SNZB_04)/sizeof(kWhiteLabels_SNZB_04[0]),
    .from_zigbee=kFz_SNZB_04, .from_zigbee_count=sizeof(kFz_SNZB_04)/sizeof(kFz_SNZB_04[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .bindings_optional_count=1,
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
    .config_steps=kZ2mReads, .config_steps_count=sizeof(kZ2mReads)/sizeof(kZ2mReads[0]),
    .fingerprints=kFp_SNZB_04, .fingerprints_count=sizeof(kFp_SNZB_04)/sizeof(kFp_SNZB_04[0]),
};

}  // namespace zhc::devices::sonoff
