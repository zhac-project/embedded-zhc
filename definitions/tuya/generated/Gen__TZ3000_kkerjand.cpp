// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya SZT06 V2.0 smart mini temperature and humidity sensor (TS0601 / _TZ3000_kkerjand), z2m tuya.ts:22992-22998:
// m.temperature() + m.humidity() + m.identify({isSleepy: true}) + m.battery({voltage: true}). A plain Zigbee device (no 0xEF00 datapoints,
// no tuyaBase, so no magic packet). Was a placeholder with a `state` expose, a `kFzOnOff` decoder and no temperature or humidity.
//   temperature / humidity: msTemperatureMeasurement / msRelativeHumidity measuredValue /100, bound, reporting {10 s, 1 h, 100}, read back at configure.
//   battery: genPowerCfg percentage (half percent) and voltage (x 100 mV), reporting {1 h, MAX, 10} on the percentage, read back at configure;
//   a device that reported no power source gets Battery after the configure (m.battery -> configureSetPowerSourceWhenUnknown).
//   identify: genIdentify identify {identifytime 3} (a settable enum; z2m's identify_timeout option is a per-device option the hub does not offer).
// z2m-source: tuya.ts #SZT06 V2.0.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZ3000_kkerjand" };
const FzConverter* const kFz[] = { &::zhc::generic::kFzTemperature, &::zhc::generic::kFzHumidity, &::zhc::generic::kFzBattery };
const TzConverter* const kTz[] = { &::zhc::generic::kTzIdentify };
constexpr const char* const kIdentify[] = { "identify" };
// z2m's own list and order (modernExtend.ts: temperature :978, humidity :1020, identify :560, battery :393).
constexpr Expose kExp[] = {
    { "temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0 },
    { "humidity",    ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0 },
    { "identify",    ExposeType::Enum,    Access::Set, nullptr,
      "Initiate device identification. This device is asleep by default. You may need to wake it up first before sending the identify command.",
      kIdentify, 1, ExposeCategory::Config },
    { "battery",     ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0 },
    { "voltage",     ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic },
};
// m.temperature / m.humidity / m.battery: bind each cluster; reporting {10 s, 1 h, 100} x2 and {1 h, MAX, 10} on batteryPercentageRemaining.
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_244f40dc1530;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_39e375434933;

// z2m configure reads each attribute back after its reporting (setupConfigureForReporting access STATE_GET).
constexpr std::uint8_t kRead0[] = {0x00, 0x00};   // msTemperatureMeasurement measuredValue
constexpr std::uint8_t kRead1[] = {0x00, 0x00};   // msRelativeHumidity measuredValue
constexpr std::uint8_t kRead2[] = {0x21, 0x00};   // genPowerCfg batteryPercentageRemaining
constexpr ConfigStep kReads[] = {
    {ConfigStepOp::Read, 1, 0x0402, 0, 0, kRead0, sizeof(kRead0), 0},
    {ConfigStepOp::Read, 1, 0x0405, 0, 0, kRead1, sizeof(kRead1), 0},
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kRead2, sizeof(kRead2), 0},
};
}

extern const PreparedDefinition kDefGen__TZ3000_kkerjand{
    .zigbee_models=kM,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,
    .model="SZT06 V2.0",.vendor="Tuya",
    .meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBind,.bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep,
    .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kReads, .config_steps_count=sizeof(kReads)/sizeof(kReads[0]),
    .power_source_when_unknown=0x03,
};
}
