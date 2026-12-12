// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS011F_din_smart_relay_polling — din smart relay (with power monitoring via polling).
// z2m-source: tuya.ts #TS011F_din_smart_relay_polling
//   tuyaBase() + fz on_off / electrical_measurement / metering / tuya power_outage_memory / relay_din_led_indicator;
//   tz on_off / tuya power_on_behavior_1 / relay_din_led_indicator (indicator_mode set only, genOnOff 0x8001).
//   configure: magic packet; bind genOnOff + haElectricalMeasurement + seMetering; rmsVoltage {5, 1 h, 5} /
//   rmsCurrent {5, 1 h, 50} / activePower {5, 1 h, 10} / currentSummDelivered {5, 1 h, 257}; acCurrentDivisor 1000
//   + metering divisor 100 (pinned here).
//   + electricityMeasurementPoll() default: rmsVoltage / rmsCurrent / activePower read every 60 s (meter_poll);
//   fz.ignore_temperature_report (z2m tuya.ts:16363-16370, z2m#32125 "Device reports weird temperature value"): the relay's msTemperatureMeasurement
//   reports are taken and nothing is published; a converter on that cluster also keeps the hub from adding its own temperature supplement (Task 50).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/tuya/onoff_extras.hpp"
#include "definitions/sinope/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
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
    &::zhc::tuya::kFzTuyaRelayDinIndicator,
    &::zhc::sinope::kFzSinopeIgnoreTemperature,   // the same converter as z2m's fz.ignore_temperature_report (Sinope relies on it too)
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_6eb790530ffc;
constexpr const char* kEnum0[] = { "on", "off", "restore" };
constexpr const char* kEnum1[] = { "off", "on_off", "off_on" };
constexpr const char* kModels[] = { "TS011F" };
constexpr const char* kManus[] = {
    "_TZ3000_qeuvnohg", "_TZ3000_6l1pjfqe", "_TZ3000_2iiimqs9", "_TZ3000_viqwamhn", "_TZ3000_ky0fq4ho",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Relay LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_3859b9653431;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_4f6f47efc239;
constexpr WhiteLabel kWhiteLabels[] = {
    {"Chayo", "TO-Q-SY1-JZT"},
    {"TOMZN", "TOB9Z-63M"},
    {"Nous", "DZ"},
};
}  // namespace

extern const PreparedDefinition kDef_TS011F_din_smart_relay_polling{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS011F_din_smart_relay_polling", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .meter_poll=::zhc::kMeterPollElectrical,
};
}  // namespace zhc::devices::tuya
