// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0202 IAS motion sensor (MiBoxer PIR1-ZB and the other white labels).
// z2m-source: tuya.ts #TS0202 (zigbeeModel TS0202 + fingerprint WHD02 / _TZ3000_hktqahrq).
//   fromZigbee: [fz.ias_occupancy_alarm_1, fz.battery, fz.ias_occupancy_alarm_1_report]
//   exposes:    occupancy, battery_low, battery, battery_voltage, tamper (not for _TZ3000_bsvqrxru, which
//               TS0202_1 matches first, and _TZ3000_nss8amz9: second registration below)
//   configure:  bind genPowerCfg, batteryPercentageRemaining and batteryVoltage reporting (1 h .. MAX, change 0),
//               each read back; the two reports and reads in try/catch (zigbee2mqtt#13708).
//
// kFzIasMotionAlarm decodes the zone status change notification (command 0x00), kFzIasOccupancyAlarm1Report the
// zoneStatus attribute (report / read response). IAS Zone enrolment is global (zigbee_mgr zcl_maybe_respond_ias_enroll),
// ssIasZone is only an optional bind (see kBindings); ZHC's ConfigStepOp has no Write op precisely because IAS enroll never needs one.
// The two reports are optional (a refusal does not abort the configure) and the reads are `every endpoint` reads,
// which a failure does not abort either: z2m's try/catch.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasMotionAlarm, &::zhc::generic::kFzBattery, &::zhc::generic::kFzIasOccupancyAlarm1Report };
constexpr const char* kModels[] = { "TS0202" };
// z2m: fingerprint WHD02 + _TZ3000_hktqahrq only; any other WHD02 is not this sensor.
constexpr FingerprintPair kFp[] = { {"WHD02", "_TZ3000_hktqahrq"} };
constexpr const char* kManusNoTamper[] = { "_TZ3000_nss8amz9" };

constexpr Expose kExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
// z2m exposes(device): no tamper for _TZ3000_nss8amz9 (Nedis ZBSM10WT).
constexpr std::size_t kExposesNoTamperCount = sizeof(kExposes) / sizeof(kExposes[0]) - 1;

// z2m binds genPowerCfg only (reporting.bind) and no ssIasZone. DELIBERATE DEVIATION: ZHAC keeps ssIasZone {1, 0x0500} as the LAST,
// OPTIONAL bind (bindings_optional_count = 1) until the hub's IAS enrolment (C11, interview-time iasCieAddr write) is
// hardware-verified; an earlier round ruled IAS binds stay until then. This reaches every TS0202 white label (MiBoxer PIR1-ZB,
// Nedis, Niceboy, Luminea, ...). Drop it once the C11 release gate is ticked (zhac-tools/parity/sls_2026_12_07/END_OF_ROUND.md).
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;  // {1, 0x0001}, {1, 0x0500}
// reporting.batteryPercentageRemaining / batteryVoltage: HOUR .. MAX, change 0.
constexpr ReportingSpec kReports[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0, kReportFlagOptional},
    {1, 0x0001, 0x0020, 0x20, 3600, 65000, 0, 0, kReportFlagOptional},
};
// ...and the read of each attribute after its Configure Reporting.
constexpr std::uint8_t kReadBatteryPercentage[] = { 0x21, 0x00 };
constexpr std::uint8_t kReadBatteryVoltage[] = { 0x20, 0x00 };
constexpr ConfigStep kConfigSteps[] = {
    {ConfigStepOp::Read, 0, 0x0001, 0, kStepFlagEveryEndpoint, kReadBatteryPercentage, sizeof(kReadBatteryPercentage), 0, 0},
    {ConfigStepOp::Read, 0, 0x0001, 0, kStepFlagEveryEndpoint, kReadBatteryVoltage, sizeof(kReadBatteryVoltage), 0, 0},
};

// z2m whiteLabel list (11).
constexpr WhiteLabel kWhiteLabels_TS0202[] = {
    {"MiBoxer","PIR1-ZB"},
    {"Tuya","ZMS01"},
    {"Nous","E2"},
    {"Tuya","809WZT"},
    {"Niceboy","ORBIS Motion Sensor"},
    {"Luminea","ZX-5311"},
    {"Tuya","HW500A"},
    {"Nedis","ZBSM10WT"},
    {"Mercator Ikuü","SMA02P"},
    {"Tuya","TY-ZPR06"},
    {"Tesla Smart","TS0202"},
};
}  // namespace

extern const PreparedDefinition kDefTS0202{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0202",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0202, .white_labels_count=sizeof(kWhiteLabels_TS0202)/sizeof(kWhiteLabels_TS0202[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .bindings_optional_count=1,
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kConfigSteps,.config_steps_count=sizeof(kConfigSteps)/sizeof(kConfigSteps[0]),
    .fingerprints=kFp,.fingerprints_count=sizeof(kFp)/sizeof(kFp[0]),
};

// The Nedis ZBSM10WT: the same definition without the tamper expose.
static constexpr const auto& kWL_kDefTS0202_noTamper = ::zhc::tuya::z2m_white_labels::kTS0202;
extern const PreparedDefinition kDefTS0202_noTamper{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManusNoTamper,.manufacturer_names_count=sizeof(kManusNoTamper)/sizeof(kManusNoTamper[0]),
    .model="TS0202",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=kExposesNoTamperCount,
    .white_labels=kWL_kDefTS0202_noTamper, .white_labels_count=sizeof(kWL_kDefTS0202_noTamper)/sizeof(kWL_kDefTS0202_noTamper[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .bindings_optional_count=1,
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kConfigSteps,.config_steps_count=sizeof(kConfigSteps)/sizeof(kConfigSteps[0]),
};
}
