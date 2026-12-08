// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0001_power — switch with power monitoring.
// z2m-source: tuya.ts #TS0001_power
//   fz on_off, electrical_measurement, metering, tuya power_outage_memory, switch_type;
//   tz on_off, tuya power_on_behavior_1 (power_on_behavior / power_outage_memory on 0x8002), switch_type
//   exposes state, power, current, voltage, energy, switch_type, power_outage_memory
//   configure: magic packet; bind genOnOff + haElectricalMeasurement + seMetering, reporting rmsVoltage {5, 1 h, 5}
//   / rmsCurrent {5, 1 h, 50} / activePower {5, 1 h, 10} / currentSummDelivered {5, 1 h, 257}; save
//   acCurrentDivisor 1000 + metering divisor 100 (pinned here).
//   _TZ3000_tgddllx4: bind genOnOff only + electricityMeasurementPoll (meter_poll: hub polls V / I / P and
//   energy every 60 s).
// _TZ3000_x3ewpzyr / _TZ3000_xkap8wtb (appVersion 162 / 100) and _TZ3000_mkhkxx1p / _TZ3000_kqvb5akv
// (appVersion 74): z2m polls instead of reporting on those firmware versions (it reads genBasic appVersion; the
// hub's interview does not). Their variant (kDef_TS0001_power_v3) does both on every firmware: the reporting
// branch's binds and reports, the reports optional (a firmware that rejects them still finishes configure), plus
// poll steps reading V / I / P and energy every 60 s (z2m electricityMeasurementPoll) — not worse than z2m on
// any firmware (W5-T4 ruling, M3).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/poll.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure saveClusterAttributeKeyValue: acCurrentDivisor 1000, seMetering divisor 100.
constexpr ::zhc::generic::MeterPin kPinRows[] = { {0x0603, 1, 1000, 0}, {0x0302, 1, 100, 0} };
constexpr ::zhc::generic::MeterPins kPins{kPinRows, sizeof(kPinRows) / sizeof(kPinRows[0])};
constexpr FzConverter kFzElectrical = ::zhc::generic::electrical_measurement_fz(&kPins);
constexpr FzConverter kFzMetering = ::zhc::generic::metering_fz(&kPins);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &kFzElectrical,
    &kFzMetering,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kEnum0[] = { "toggle", "state", "momentary" };
constexpr const char* kEnum1[] = { "on", "off", "restore" };
constexpr const char* kModels[] = { "TS0001" };
constexpr const char* kManus[] = {
    "_TZ3000_qnejhcsu",
    "_TZ3000_q8r0bbvy", "_TZ3000_g92baclx", "_TZ3000_qlai3277", "_TZ3000_qaabwu5c", "_TZ3000_qorepo2x",
    "_TZ3000_ikuxinvo", "_TZ3000_hzlsaltw", "_TZ3000_jsfzkftc", "_TZ3000_0ghwhypc", "_TZ3000_1adss9de",
    "_TZ3000_x8mbwtsz", "_TZ3000_iktiy8ue", "_TZ3000_zojh9vz7", "_TZ3000_gsat0axs", "_TZ3000_olo5jhjk",
    "_TZ3000_ahvrgyac", "_TZ3000_g5pzotdr",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
};
constexpr const char* kManus_v2[] = {
    "_TZ3000_tgddllx4",
};
constexpr Expose kExposes_v2[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
};
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {1, 0x0B04}, {1, 0x0702} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10, 0},
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0},
};
constexpr BindingSpec kBindings_o0[] = { {1, 0x0006} };
// The four firmware-dependent manufacturers: reporting branch (optional reports) + z2m's 60 s poll.
constexpr const char* kManus_v3[] = {
    "_TZ3000_xkap8wtb", "_TZ3000_x3ewpzyr", "_TZ3000_mkhkxx1p", "_TZ3000_kqvb5akv",
};
constexpr ReportingSpec kReports_v3[] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0, kReportFlagOptional},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0, kReportFlagOptional},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10, 0, kReportFlagOptional},
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0, kReportFlagOptional},
};
constexpr std::uint8_t kPollElectrical[] = { 0x05, 0x05, 0x08, 0x05, 0x0B, 0x05 };   // rmsVoltage, rmsCurrent, activePower
constexpr std::uint8_t kPollMetering[] = { 0x00, 0x00 };                            // currentSummDelivered
constexpr ConfigStep kSteps_v3[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Read, 1, 0x0B04, 0, ::zhc::kStepFlagPoll, kPollElectrical, sizeof(kPollElectrical), 60, 0 },
    { ConfigStepOp::Read, 1, 0x0702, 0, ::zhc::kStepFlagPoll, kPollMetering, sizeof(kPollMetering), 60, 0 },
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Nous", "B2Z"},
    {"Colorock", "CR-MNZ1"},
    {"Nous", "L6Z"},
    {"Tuya", "XSH01A"},
    {"Moes", "ZM-104-M-16AM"},
    {"Nous", "B5Z"},
    {"MoveSmart", "MS-M2Z"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0001_power{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0001_power", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
extern const PreparedDefinition kDef_TS0001_power_v2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v2, .manufacturer_names_count=sizeof(kManus_v2)/sizeof(kManus_v2[0]),
    .model="TS0001_power", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes_v2, .exposes_count=sizeof(kExposes_v2)/sizeof(kExposes_v2[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_o0, .bindings_count=sizeof(kBindings_o0)/sizeof(kBindings_o0[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .meter_poll=::zhc::kMeterPollElectrical | ::zhc::kMeterPollMetering,
};
extern const PreparedDefinition kDef_TS0001_power_v3{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v3, .manufacturer_names_count=sizeof(kManus_v3)/sizeof(kManus_v3[0]),
    .model="TS0001_power", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports_v3, .reports_count=sizeof(kReports_v3)/sizeof(kReports_v3[0]),
    .config_steps=kSteps_v3, .config_steps_count=sizeof(kSteps_v3)/sizeof(kSteps_v3[0]),
};
}  // namespace zhc::devices::tuya
