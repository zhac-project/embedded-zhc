// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Xyzroe ZigUSB_C6 — Zigbee USB switch with monitoring (endpoints 1-4).
// z2m-source: xyzroe.ts #ZigUSB_C6
//   m.deviceEndpoints({1: 1, 2: 2, 3: 3, 4: 4}), meta {multiEndpoint}
//   m.electricityMeter({cluster: "electrical", electricalMeasurementType: "both", current / power / voltage
//   {change: 100}, endpointNames: ["1"]}) → power_1 / voltage_1 / current_1 (AC or DC readings)
//   m.temperature() → temperature (no endpoint name)
//   m.onOff({endpointNames: ["1"]}) (+ power_on_behavior_1), m.onOff({powerOnBehavior: false}) on "2" / "3"
//   m.iasZoneAlarm({zoneType: "generic", zoneAttributes: ["alarm_1"]}) → alarm_1 (over-current)
//   restart_4: tzLocal.zigusb_restart_interval — genOnOff onWithTimedOff {ctrlbits 0, ontime value × 10,
//   offwaittime 0} on endpoint 4, 1-30 s.
//   configure: m.onOff / m.temperature bind and report on every endpoint that has the cluster
//   (setupAttributes): onOff {0, MAX, 1}, temperature {10 s, 1 h, 100}; the meter binds
//   haElectricalMeasurement, reads the acPower / acCurrent / acVoltage / dcPower / dcVoltage / dcCurrent
//   multiplier / divisor pairs and reports those six readings {10 s, MAX, 100} (changes this definition
//   forces) on every endpoint that lists the cluster; the decoder scales by those pairs (metering.hpp).
//
// temperature and alarm_1 are published bare, as z2m names them (skip keys); voltage per endpoint
// (voltage_1). Deferred: identify (round-level class). The generated ssIasZone bind on 1 stays (z2m binds
// none; herdsman enrols IAS at interview) until the hub's interview enrolment (C11) is HW-verified — W6-T3 fix 1.
#include <cmath>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::xyzroe {
namespace {
// tzLocal.zigusb_restart_interval, key "restart".
bool tz_zigusb_restart(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                       RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double s = 0;
    if (in.type == ValueType::Uint) s = static_cast<double>(in.u);
    else if (in.type == ValueType::Int) s = static_cast<double>(in.i);
    else if (in.type == ValueType::Float) s = in.f;
    else return false;
    if (key != "restart" || !(s >= 1 && s <= 30) || out.size() < 8) return false;
    const auto ontime = static_cast<std::uint16_t>(std::lround(s * 10));
    out[0] = 0x01;   // cluster-specific, client to server
    out[1] = 0x00;   // tsn
    out[2] = 0x42;   // onWithTimedOff
    out[3] = 0x00;   // ctrlbits
    out[4] = static_cast<std::uint8_t>(ontime & 0xFF);
    out[5] = static_cast<std::uint8_t>(ontime >> 8);
    out[6] = 0x00;   // offwaittime
    out[7] = 0x00;
    n = 8;
    return true;
}
constexpr TzConverter kTzRestart{
    .key = "restart", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x42,
    .fn = tz_zigusb_restart, .user_config = nullptr, .endpoint = 4,
};

const FzConverter* const kFz_ZigUSB_C6[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIasZoneStatusChange,  // over-current alarm -> alarm_1
};
const TzConverter* const kTz_ZigUSB_C6[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzRestart,
};
constexpr const char* kModels_ZigUSB_C6[] = { "ZigUSB_C6" };

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExp_ZigUSB_C6[] = {
    {"restart_4",           ExposeType::Numeric, Access::Set,      "seconds", "Restart USB device - OFF time",
     nullptr, 0, ExposeCategory::State, 1, 30, 1},
    {"power_1",             ExposeType::Numeric, Access::State,    "W",       nullptr, nullptr, 0},
    {"voltage_1",           ExposeType::Numeric, Access::State,    "V",       nullptr, nullptr, 0},
    {"current_1",           ExposeType::Numeric, Access::State,    "A",       nullptr, nullptr, 0},
    {"temperature",         ExposeType::Numeric, Access::State,    "°C",      nullptr, nullptr, 0},
    {"state_1",             ExposeType::Binary,  Access::StateSet, nullptr,   "Controls the USB port", nullptr, 0},
    {"power_on_behavior_1", ExposeType::Enum,    Access::StateSet, nullptr,   nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"state_2",             ExposeType::Binary,  Access::StateSet, nullptr,   "LED indicates the Zigbee status", nullptr, 0},
    {"state_3",             ExposeType::Binary,  Access::StateSet, nullptr,   "LED indicates the USB state", nullptr, 0},
    {"alarm_1",             ExposeType::Binary,  Access::State,    nullptr,   "Over current alarm", nullptr, 0},
};

// Endpoint 0: every endpoint whose simple descriptor lists the cluster (z2m setupAttributes).
constexpr BindingSpec kBind_ZigUSB_C6[] = {
    {0, 0x0006},
    {0, 0x0402},
    {1, 0x0500},  // ssIasZone (over-current alarm): kept until the hub enrols IAS zones at interview (C11)
    {0, 0x0B04},  // haElectricalMeasurement (power / voltage / current), optional like every meter bind
};
constexpr ReportingSpec kReports_ZigUSB_C6[] = {
    {0, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {0, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 100),   // activePower
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 65000, 100),   // rmsCurrent
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 65000, 100),   // rmsVoltage
    ZHC_METER_REPORT(0x0B04, 0x0106, 0x29, 10, 65000, 100),   // dcPower
    ZHC_METER_REPORT(0x0B04, 0x0100, 0x29, 10, 65000, 100),   // dcVoltage
    ZHC_METER_REPORT(0x0B04, 0x0103, 0x29, 10, 65000, 100),   // dcCurrent
};
constexpr ConfigStep kSteps_ZigUSB_C6[] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadDcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadDcVoltageScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadDcCurrentScale),
};
static constexpr const auto& kEndpoints_ZigUSB_C6 = ::zhc::shared_tables::kTbl_EndpointLabel_476fd26465be;
constexpr const char* kSkip_ZigUSB_C6[] = { "temperature", "alarm_1" };

}  // namespace

extern const PreparedDefinition kDef_ZigUSB_C6{
    .zigbee_models=kModels_ZigUSB_C6, .zigbee_models_count=sizeof(kModels_ZigUSB_C6)/sizeof(kModels_ZigUSB_C6[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZigUSB_C6", .vendor="Xyzroe",
    .meta=nullptr, .exposes=kExp_ZigUSB_C6, .exposes_count=sizeof(kExp_ZigUSB_C6)/sizeof(kExp_ZigUSB_C6[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZigUSB_C6, .from_zigbee_count=sizeof(kFz_ZigUSB_C6)/sizeof(kFz_ZigUSB_C6[0]),
    .to_zigbee=kTz_ZigUSB_C6, .to_zigbee_count=sizeof(kTz_ZigUSB_C6)/sizeof(kTz_ZigUSB_C6[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_ZigUSB_C6, .bindings_count=sizeof(kBind_ZigUSB_C6)/sizeof(kBind_ZigUSB_C6[0]),
    .bindings_optional_count=1,   // the meter row
    .reports=kReports_ZigUSB_C6, .reports_count=sizeof(kReports_ZigUSB_C6)/sizeof(kReports_ZigUSB_C6[0]),
    .config_steps=kSteps_ZigUSB_C6, .config_steps_count=sizeof(kSteps_ZigUSB_C6)/sizeof(kSteps_ZigUSB_C6[0]),
    .endpoint_map       = kEndpoints_ZigUSB_C6,
    .endpoint_map_count = sizeof(kEndpoints_ZigUSB_C6)/sizeof(kEndpoints_ZigUSB_C6[0]),
    .endpoint_skip_keys=kSkip_ZigUSB_C6, .endpoint_skip_keys_count=sizeof(kSkip_ZigUSB_C6)/sizeof(kSkip_ZigUSB_C6[0]),
    .endpoint_suffix_globals=::zhc::kEpSuffixVoltage,
};

}  // namespace zhc::devices::xyzroe
