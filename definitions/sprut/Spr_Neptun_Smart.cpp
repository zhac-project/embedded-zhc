// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sprut.device Neptun.Smart leak protection controller (valves, wired / radio leak sensors, water meters).
// z2m (teploluxe.ts): endpoints controller 1, valve_group_1 / _2 2-3, both_zones 4, zone_1 / _2 5-6, wire_1..4
//   7-10, meter_1..4 11-14. Custom clusters, all manufacturer 0x6666 (writes carry the code): SprutDevice 0x6600
//   (modbus_address 0x6605 uint32 1-247, uart_baud_rate 0x6601 int32 1200..115200); LeakController 0x0415
//   (wireless_sensor_pairing 0x6600, zone_count 0x6601 Single-zone 1 / Dual-zone 2, close_valves_if_sensor_lost
//   0x6602, child_lock 0x6603, switch_relay_on_alarm 0x6604, switch_relay_on_valve_closing 0x6605,
//   rf_sensor_count 0x6606, wired_sensor_feedback 0x6607, count_wired_sensors 0x6608, alarm_duration 0x6609 min,
//   error_code 0x660A, valve_1..4_status 0x6610-0x6613); LeakLine 0x0416 per wire endpoint (type 0x6600,
//   zone_assignment 0x6601, status 0x6602, wired_sensor_count 0x6603); LeakSensor 0x6604 attr 0x6602 per zone /
//   wire endpoint -> water_leak_<endpoint>. floor_washing_mode = genOnOff onOff (written as an attribute) on the
//   controller; valve groups = m.onOff (no power-on behaviour) on endpoints 2 / 3; water_leak = IAS alarm_1;
//   seMetering currentSummDelivered / multiplier / divisor per meter endpoint. The binary settings publish Bool.
//   Configure: bind seMetering and report the three meter attributes {5, 1 h, 1} on each meter endpoint.
//   floor_washing_mode is decoded from every endpoint's onOff report, as z2m's m.binary (no endpoint name) does: a
//   valve group's report sets it too. m.onOff's configure is device-wide: bind + report onOff {0, MAX, 1} on every
//   endpoint with genOnOff (controller included).
// Deferred: OTA.
// z2m-source: teploluxe.ts #Neptun.Smart
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"

namespace zhc::devices::sprut {
namespace {
namespace g = ::zhc::generic;
constexpr std::uint16_t kManu = 0x6666;
#define LK(t) t, sizeof(t) / sizeof(t[0])
constexpr FzConverter at_endpoint(FzConverter c, std::uint8_t ep) { c.endpoint = ep; return c; }

constexpr g::ZclWriteLookup kBaud[] = {
    {"1200", 1200}, {"2400", 2400}, {"4800", 4800}, {"9600", 9600}, {"19200", 19200}, {"38400", 38400},
    {"57600", 57600}, {"115200", 115200} };
constexpr g::ZclWriteLookup kOnOff[] = { {"On", 1}, {"Off", 0}, {"ON", 1}, {"OFF", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kZones[] = { {"Single-zone", 1}, {"Dual-zone", 2} };
constexpr g::ZclWriteLookup kRelayAlarm[] = {
    {"Dont switch", 0}, {"On first zone alarm", 1}, {"On second zone alarm", 2}, {"On any zone alarm", 3} };
constexpr g::ZclWriteLookup kRelayClosing[] = {
    {"Dont switch", 0}, {"On first zone", 1}, {"On second zone", 2}, {"On any zone", 3} };
constexpr g::ZclWriteLookup kValveStatus[] = { {"Unknown", 0}, {"Ok", 1}, {"Open circuit", 2}, {"Valve stuck", 3} };
constexpr g::ZclWriteLookup kLineType[] = {
    {"Water leak sensor", 0}, {"Button (falling edge trigger)", 1}, {"Switch (switch valve on signal level)", 2} };
constexpr g::ZclWriteLookup kLineZone[] = {
    {"Close valves in zone 1", 1}, {"Close valves in zone 2", 2}, {"Close valves in both zones", 3} };
constexpr g::ZclWriteLookup kLineStatus[] = { {"Ok", 0}, {"Sensor lost", 1}, {"Sensor detected", 2}, {"Short circuit", 3} };

constexpr g::ZclAttrRow kDeviceRows[] = { {0x6605, "modbus_address"}, {0x6601, "uart_baud_rate", 1, LK(kBaud)} };
constexpr g::ZclAttrMap kDeviceMap{ kDeviceRows, 2 };
constexpr g::ZclAttrRow kControllerRows[] = {
    {0x6600, "wireless_sensor_pairing", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6601, "zone_count", 1, LK(kZones)},
    {0x6602, "close_valves_if_sensor_lost", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6603, "child_lock", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6604, "switch_relay_on_alarm", 1, LK(kRelayAlarm)},
    {0x6605, "switch_relay_on_valve_closing", 1, LK(kRelayClosing)},
    {0x6606, "rf_sensor_count"},
    {0x6607, "wired_sensor_feedback", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6608, "count_wired_sensors", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x6609, "alarm_duration"},
    {0x660A, "error_code"},
    {0x6610, "valve_1_status", 1, LK(kValveStatus)}, {0x6611, "valve_2_status", 1, LK(kValveStatus)},
    {0x6612, "valve_3_status", 1, LK(kValveStatus)}, {0x6613, "valve_4_status", 1, LK(kValveStatus)},
};
constexpr g::ZclAttrMap kControllerMap{ kControllerRows, sizeof(kControllerRows) / sizeof(kControllerRows[0]) };
constexpr g::ZclAttrRow kLineRows[] = {
    {0x6600, "type", 1, LK(kLineType)}, {0x6601, "zone_assignment", 1, LK(kLineZone)},
    {0x6602, "status", 1, LK(kLineStatus)}, {0x6603, "wired_sensor_count"} };
constexpr g::ZclAttrMap kLineMap{ kLineRows, sizeof(kLineRows) / sizeof(kLineRows[0]) };
constexpr g::ZclAttrRow kLeakRows[] = { {0x6602, "water_leak", 1, nullptr, 0, g::kZclAttrFlagBool} };
constexpr g::ZclAttrMap kLeakMap{ kLeakRows, 1 };
constexpr g::ZclAttrRow kStateRows[] = { {0x0000, "state", 1, nullptr, 0, g::kZclAttrFlagBool} };
constexpr g::ZclAttrMap kStateMap{ kStateRows, 1 };
constexpr g::ZclAttrRow kWashRows[] = { {0x0000, "floor_washing_mode", 1, nullptr, 0, g::kZclAttrFlagBool} };
constexpr g::ZclAttrMap kWashMap{ kWashRows, 1 };
constexpr g::ZclAttrRow kMeterRows[] = {
    {0x0000, "summation_delivered"}, {0x0301, "multiplier"}, {0x0302, "divisor"} };
constexpr g::ZclAttrMap kMeterMap{ kMeterRows, sizeof(kMeterRows) / sizeof(kMeterRows[0]) };
constexpr g::IasZoneAlarmCfg kLeakIas{ "water_leak", nullptr, g::kIasAlarm1, false };

constexpr FzConverter kFzDevice = g::zcl_attr_fz("sprutDevice", &kDeviceMap);
constexpr FzConverter kFzController = g::zcl_attr_fz("sprutLeakController", &kControllerMap);
constexpr FzConverter kFzLine = g::zcl_attr_fz("sprutLeakLine", &kLineMap);
// LeakSensor 0x6604 (the library labels the id ensystecLeakProtect: the same manufacturer's cluster).
constexpr FzConverter kFzLeak = g::zcl_attr_fz("ensystecLeakProtect", &kLeakMap);
constexpr FzConverter kFzValve1 = at_endpoint(g::zcl_attr_fz("genOnOff", &kStateMap), 2);
constexpr FzConverter kFzValve2 = at_endpoint(g::zcl_attr_fz("genOnOff", &kStateMap), 3);
constexpr FzConverter kFzWash = g::zcl_attr_fz("genOnOff", &kWashMap);
constexpr FzConverter kFzMeter = g::zcl_attr_fz("seMetering", &kMeterMap);
constexpr FzConverter kFzIas = g::ias_zone_alarm_fz(&kLeakIas);
const FzConverter* const kFz[] = {
    &kFzDevice, &kFzController, &kFzLine, &kFzLeak, &kFzValve1, &kFzValve2, &kFzWash, &kFzMeter, &kFzIas };

constexpr g::ZclWriteSpec kDeviceSpecs[] = {
    {"modbus_address", 0x6605, 0x23, kManu, nullptr, 0},
};
// uart_baud_rate: an int32 (0x2B) write, a type the shared writer does not encode.
bool tz_baud(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
             std::span<std::uint8_t> out, std::size_t& n) {
    if (v.type != ValueType::StringRef || !v.str || out.size() < 12) return false;
    for (const auto& b : kBaud) {
        if (std::strcmp(v.str, b.label) != 0) continue;
        const std::uint8_t frame[] = { 0x14, std::uint8_t(kManu & 0xFF), std::uint8_t(kManu >> 8), 0x00, 0x02,
                                       0x01, 0x66, 0x2B, std::uint8_t(b.value), std::uint8_t(b.value >> 8),
                                       std::uint8_t(b.value >> 16), std::uint8_t(b.value >> 24) };
        std::memcpy(out.data(), frame, sizeof(frame));
        n = sizeof(frame);
        return true;
    }
    return false;
}
constexpr g::ZclWriteSpec kControllerSpecs[] = {
    {"wireless_sensor_pairing", 0x6600, 0x10, kManu, LK(kOnOff), ::zhc::generic::kZclWriteBinaryBool},
    {"zone_count", 0x6601, 0x20, kManu, LK(kZones)},
    {"close_valves_if_sensor_lost", 0x6602, 0x10, kManu, LK(kOnOff), ::zhc::generic::kZclWriteBinaryBool},
    {"child_lock", 0x6603, 0x10, kManu, LK(kOnOff), ::zhc::generic::kZclWriteBinaryBool},
    {"switch_relay_on_alarm", 0x6604, 0x20, kManu, LK(kRelayAlarm)},
    {"switch_relay_on_valve_closing", 0x6605, 0x20, kManu, LK(kRelayClosing)},
    {"wired_sensor_feedback", 0x6607, 0x10, kManu, LK(kOnOff), ::zhc::generic::kZclWriteBinaryBool},
    {"count_wired_sensors", 0x6608, 0x10, kManu, LK(kOnOff), ::zhc::generic::kZclWriteBinaryBool},
    {"alarm_duration", 0x6609, 0x21, kManu, nullptr, 0},
};
constexpr g::ZclWriteSpec kLineSpecs[] = {
    {"type", 0x6600, 0x20, kManu, LK(kLineType)},
    {"zone_assignment", 0x6601, 0x20, kManu, LK(kLineZone)},
};
constexpr g::ZclWriteSpec kWashSpec{"floor_washing_mode", 0x0000, 0x10, 0, LK(kOnOff), ::zhc::generic::kZclWriteBinaryBool};
#undef LK
#define DEV(i) g::zcl_write_tz("sprutDevice", 0x6600, &kDeviceSpecs[i])
#define CTL(i) g::zcl_write_tz("sprutLeakController", 0x0415, &kControllerSpecs[i])
#define LINE(i) g::zcl_write_tz("sprutLeakLine", 0x0416, &kLineSpecs[i])
constexpr TzConverter kTzWrites[] = {
    DEV(0), TzConverter{ .key = "uart_baud_rate", .cluster = "sprutDevice", .cluster_id = 0x6600, .command_id = 0x02,
                         .fn = tz_baud, .user_config = nullptr },
    CTL(0), CTL(1), CTL(2), CTL(3), CTL(4), CTL(5), CTL(6), CTL(7), CTL(8), LINE(0), LINE(1),
    g::zcl_write_tz("genOnOff", 0x0006, &kWashSpec, 1) };
#undef DEV
#undef CTL
#undef LINE
const TzConverter* const kTz[] = {
    &g::kTzOnOff, &kTzWrites[0], &kTzWrites[1], &kTzWrites[2], &kTzWrites[3], &kTzWrites[4], &kTzWrites[5],
    &kTzWrites[6], &kTzWrites[7], &kTzWrites[8], &kTzWrites[9], &kTzWrites[10], &kTzWrites[11], &kTzWrites[12],
    &kTzWrites[13] };

constexpr const char* kBaudValues[] = { "1200", "2400", "4800", "9600", "19200", "38400", "57600", "115200" };
constexpr const char* kZoneValues[] = { "Single-zone", "Dual-zone" };
constexpr const char* kRelayAlarmValues[] = {
    "Dont switch", "On first zone alarm", "On second zone alarm", "On any zone alarm" };
constexpr const char* kRelayClosingValues[] = { "Dont switch", "On first zone", "On second zone", "On any zone" };
constexpr const char* kValveStatusValues[] = { "Unknown", "Ok", "Open circuit", "Valve stuck" };
constexpr const char* kLineTypeValues[] = {
    "Water leak sensor", "Button (falling edge trigger)", "Switch (switch valve on signal level)" };
constexpr const char* kLineZoneValues[] = {
    "Close valves in zone 1", "Close valves in zone 2", "Close valves in both zones" };
constexpr const char* kLineStatusValues[] = { "Ok", "Sensor lost", "Sensor detected", "Short circuit" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define CFG_BOOL(k) {k, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config}
#define CFG_ENUM(k, v) {k, ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(v), ExposeCategory::Config}
#define DIAG_ENUM(k, v) {k, ExposeType::Enum, Access::State, nullptr, nullptr, N(v), ExposeCategory::Diagnostic}
#define DIAG_NUM(k) {k, ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic}
#define LEAK(k) {k, ExposeType::Binary, Access::State, nullptr, "Water leak detected", nullptr, 0}
#define WIRE(n) CFG_ENUM("type_wire_" #n, kLineTypeValues), CFG_ENUM("zone_assignment_wire_" #n, kLineZoneValues), \
    DIAG_ENUM("status_wire_" #n, kLineStatusValues), DIAG_NUM("wired_sensor_count_wire_" #n)
#define METER(n) {"summation_delivered_meter_" #n, ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0}, \
    DIAG_NUM("multiplier_meter_" #n), DIAG_NUM("divisor_meter_" #n)
constexpr Expose kExp[] = {
    {"modbus_address", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config,
     1, 247, 1},
    CFG_ENUM("uart_baud_rate", kBaudValues), CFG_BOOL("wireless_sensor_pairing"), CFG_BOOL("child_lock"),
    CFG_ENUM("zone_count", kZoneValues), CFG_BOOL("close_valves_if_sensor_lost"),
    CFG_ENUM("switch_relay_on_alarm", kRelayAlarmValues), CFG_ENUM("switch_relay_on_valve_closing", kRelayClosingValues),
    DIAG_NUM("rf_sensor_count"), CFG_BOOL("wired_sensor_feedback"), CFG_BOOL("count_wired_sensors"),
    {"alarm_duration", ExposeType::Numeric, Access::StateSet, "min", nullptr, nullptr, 0, ExposeCategory::Config, 0,
     255, 1},
    DIAG_NUM("error_code"), DIAG_ENUM("valve_1_status", kValveStatusValues),
    DIAG_ENUM("valve_2_status", kValveStatusValues), DIAG_ENUM("valve_3_status", kValveStatusValues),
    DIAG_ENUM("valve_4_status", kValveStatusValues),
    {"floor_washing_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_valve_group_1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"state_valve_group_2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    WIRE(1), WIRE(2), WIRE(3), WIRE(4),
    LEAK("water_leak_both_zones"), LEAK("water_leak_zone_1"), LEAK("water_leak_zone_2"), LEAK("water_leak_wire_1"),
    LEAK("water_leak_wire_2"), LEAK("water_leak_wire_3"), LEAK("water_leak_wire_4"),
    {"water_leak", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected a water leak",
     nullptr, 0},
    METER(1), METER(2), METER(3), METER(4),
};
#undef N
#undef CFG_BOOL
#undef CFG_ENUM
#undef DIAG_ENUM
#undef DIAG_NUM
#undef LEAK
#undef WIRE
#undef METER
constexpr EndpointLabel kEp[] = {
    {"valve_group_1", 2}, {"valve_group_2", 3}, {"both_zones", 4}, {"zone_1", 5}, {"zone_2", 6}, {"wire_1", 7},
    {"wire_2", 8}, {"wire_3", 9}, {"wire_4", 10}, {"meter_1", 11}, {"meter_2", 12}, {"meter_3", 13}, {"meter_4", 14} };
constexpr const char* kSkip[] = { "floor_washing_mode" };   // z2m publishes it without an endpoint name
constexpr BindingSpec kBind[] = { {0, 0x0006}, {11, 0x0702}, {12, 0x0702}, {13, 0x0702}, {14, 0x0702} };
#define METER_REP(ep) {ep, 0x0702, 0x0000, 0x25, 5, 3600, 1, 0}, {ep, 0x0702, 0x0301, 0x22, 5, 3600, 1, 0}, \
    {ep, 0x0702, 0x0302, 0x22, 5, 3600, 1, 0}
constexpr ReportingSpec kRep[] = {
    {0, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    METER_REP(11), METER_REP(12), METER_REP(13), METER_REP(14) };
#undef METER_REP
constexpr const char* kModels[] = { "Neptun.Smart" };
// z2m reporting.readMeteringMultiplierDivisor on each meter endpoint (W6-T3b).
constexpr ConfigStep kMeterSteps_Def_Neptun_Smart[] = {
    ZHC_METER_READ_EP(11, 0x0702, ::zhc::generic::kReadMeteringScale),
    ZHC_METER_READ_EP(12, 0x0702, ::zhc::generic::kReadMeteringScale),
    ZHC_METER_READ_EP(13, 0x0702, ::zhc::generic::kReadMeteringScale),
    ZHC_METER_READ_EP(14, 0x0702, ::zhc::generic::kReadMeteringScale),
};
}  // namespace

extern const PreparedDefinition kDef_Neptun_Smart{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Neptun.Smart", .vendor="Sprut.device",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kMeterSteps_Def_Neptun_Smart,
    .config_steps_count=sizeof(kMeterSteps_Def_Neptun_Smart)/sizeof(kMeterSteps_Def_Neptun_Smart[0]),
    .endpoint_map=kEp, .endpoint_map_count=sizeof(kEp)/sizeof(kEp[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .default_endpoint=1,
};

}  // namespace zhc::devices::sprut
