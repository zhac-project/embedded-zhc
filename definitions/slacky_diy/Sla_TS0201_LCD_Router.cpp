// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Slacky-DIY TS0201-LCD-SlD (model "TS0201-z2C-SlD") and Router-ZG-807Z-SlD.
// TS0201-LCD-SlD: m.battery (percentage + voltage, both {3600, 21600, 0}), temperature / humidity ({10, 3600,
//   10}); custom attributes on msTemperatureMeasurement — read_interval 0xF000 (s), temperature_offset 0xF001
//   (int16 / 100), enabling_temperature_control 0xF002, low_temperature 0xF003 / high_temperature 0xF004
//   (/ 100), enabling_repeat_command 0xF009 — and on msRelativeHumidity — humidity_offset 0xF005,
//   enabling_humidity_control 0xF006, low_humidity 0xF007 / high_humidity 0xF008 (/ 100); genOnOffSwitchCfg
//   switchActions as temperature_actions_1 (endpoint 1: heat 0 / cool 1) and humidity_actions_2 (endpoint 2:
//   wet 0 / dry 1). Every exposed name is published as z2m exposes it (only the two actions carry an endpoint),
//   the settings are read at configure as z2m's extends do.
// Router-ZG-807Z-SlD: m.battery (percentage + voltage {5, 3600, 0}, batteryAlarmState -> battery_low {0, 3600,
//   0}), uptime_time = genTime time ({60, 3600, 15}), tx_power = SlackyDiyCustomCluster (0xFF65, code 0x6565)
//   txPower (0 / 5 / 10 dBm), switch_actions = genOnOffSwitchCfg switchActions (on_off / off_on / toggle).
// Deferred: OTA.
// z2m-source: slacky_diy.ts #TS0201-LCD-SlD #Router-ZG-807Z-SlD
#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::slacky_diy {
namespace {
namespace g = ::zhc::generic;

// ── TS0201-LCD-SlD ──────────────────────────────────────────────────
constexpr g::ZclAttrRow kTempRows[] = {
    {0xF000, "read_interval"},
    {0xF001, "temperature_offset", 100},
    {0xF002, "enabling_temperature_control", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0xF003, "low_temperature", 100},
    {0xF004, "high_temperature", 100},
    {0xF009, "enabling_repeat_command", 1, nullptr, 0, g::kZclAttrFlagBool},
};
constexpr g::ZclAttrMap kTempMap{ kTempRows, sizeof(kTempRows) / sizeof(kTempRows[0]) };
constexpr FzConverter kFzTempSettings = g::zcl_attr_fz("msTemperatureMeasurement", &kTempMap);
constexpr g::ZclAttrRow kHumRows[] = {
    {0xF005, "humidity_offset", 100},
    {0xF006, "enabling_humidity_control", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0xF007, "low_humidity", 100},
    {0xF008, "high_humidity", 100},
};
constexpr g::ZclAttrMap kHumMap{ kHumRows, sizeof(kHumRows) / sizeof(kHumRows[0]) };
constexpr FzConverter kFzHumSettings = g::zcl_attr_fz("msRelativeHumidity", &kHumMap);
constexpr g::ZclWriteLookup kTempActions[] = { {"heat", 0}, {"cool", 1} };
constexpr g::ZclWriteLookup kHumActions[] = { {"wet", 0}, {"dry", 1} };
constexpr g::ZclAttrRow kTempActionRows[] = {
    {0x0010, "temperature_actions", 1, kTempActions, sizeof(kTempActions) / sizeof(kTempActions[0])} };
constexpr g::ZclAttrRow kHumActionRows[] = {
    {0x0010, "humidity_actions", 1, kHumActions, sizeof(kHumActions) / sizeof(kHumActions[0])} };
constexpr g::ZclAttrMap kTempActionMap{ kTempActionRows, sizeof(kTempActionRows) / sizeof(kTempActionRows[0]) };
constexpr g::ZclAttrMap kHumActionMap{ kHumActionRows, sizeof(kHumActionRows) / sizeof(kHumActionRows[0]) };
constexpr FzConverter on_endpoint(FzConverter c, std::uint8_t ep) { c.endpoint = ep; return c; }
constexpr FzConverter kFzTempActions = on_endpoint(g::zcl_attr_fz("genOnOffSwitchCfg", &kTempActionMap), 1);
constexpr FzConverter kFzHumActions = on_endpoint(g::zcl_attr_fz("genOnOffSwitchCfg", &kHumActionMap), 2);

#define SPEC(var, key, attr, type, mult) \
    constexpr g::ZclWriteSpec var{ key, attr, type, 0, nullptr, 0, 0, mult }
SPEC(kReadIntervalSpec, "read_interval", 0xF000, 0x21, 1);
SPEC(kTempOffsetSpec, "temperature_offset", 0xF001, 0x29, 100);
constexpr g::ZclWriteSpec kTempControlSpec{"enabling_temperature_control", 0xF002, 0x10, 0, nullptr, 0, g::kZclWriteBinary};   // m.binary "ON"
SPEC(kLowTempSpec, "low_temperature", 0xF003, 0x29, 100);
SPEC(kHighTempSpec, "high_temperature", 0xF004, 0x29, 100);
constexpr g::ZclWriteSpec kRepeatSpec{"enabling_repeat_command", 0xF009, 0x10, 0, nullptr, 0, g::kZclWriteBinary};   // m.binary "ON"
SPEC(kHumOffsetSpec, "humidity_offset", 0xF005, 0x29, 100);
constexpr g::ZclWriteSpec kHumControlSpec{"enabling_humidity_control", 0xF006, 0x10, 0, nullptr, 0, g::kZclWriteBinary};   // m.binary "ON"
SPEC(kLowHumSpec, "low_humidity", 0xF007, 0x29, 100);
SPEC(kHighHumSpec, "high_humidity", 0xF008, 0x29, 100);
#undef SPEC
constexpr g::ZclWriteSpec kTempActionSpec{ "temperature_actions", 0x0010, 0x30, 0, kTempActions,
                                           sizeof(kTempActions) / sizeof(kTempActions[0]) };
constexpr g::ZclWriteSpec kHumActionSpec{ "humidity_actions", 0x0010, 0x30, 0, kHumActions,
                                          sizeof(kHumActions) / sizeof(kHumActions[0]) };
constexpr TzConverter kTzTs0201[] = {
    g::zcl_write_tz("msTemperatureMeasurement", 0x0402, &kReadIntervalSpec),
    g::zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTempOffsetSpec),
    g::zcl_write_tz("msTemperatureMeasurement", 0x0402, &kTempControlSpec),
    g::zcl_write_tz("msTemperatureMeasurement", 0x0402, &kLowTempSpec),
    g::zcl_write_tz("msTemperatureMeasurement", 0x0402, &kHighTempSpec),
    g::zcl_write_tz("msTemperatureMeasurement", 0x0402, &kRepeatSpec),
    g::zcl_write_tz("msRelativeHumidity", 0x0405, &kHumOffsetSpec),
    g::zcl_write_tz("msRelativeHumidity", 0x0405, &kHumControlSpec),
    g::zcl_write_tz("msRelativeHumidity", 0x0405, &kLowHumSpec),
    g::zcl_write_tz("msRelativeHumidity", 0x0405, &kHighHumSpec),
    g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kTempActionSpec),
    g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kHumActionSpec),
};
const TzConverter* const kTz_TS0201[] = {
    &kTzTs0201[0], &kTzTs0201[1], &kTzTs0201[2], &kTzTs0201[3], &kTzTs0201[4], &kTzTs0201[5], &kTzTs0201[6],
    &kTzTs0201[7], &kTzTs0201[8], &kTzTs0201[9], &kTzTs0201[10], &kTzTs0201[11] };
static_assert(sizeof(kTz_TS0201) / sizeof(kTz_TS0201[0]) == sizeof(kTzTs0201) / sizeof(kTzTs0201[0]));
const FzConverter* const kFz_TS0201[] = {
    &g::kFzBattery, &g::kFzTemperature, &g::kFzHumidity, &kFzTempSettings, &kFzHumSettings, &kFzTempActions,
    &kFzHumActions };
constexpr const char* kTempActionValues[] = { "heat", "cool" };
constexpr const char* kHumActionValues[] = { "wet", "dry" };
#define DEG "\xC2\xB0""C"
constexpr Expose kExp_TS0201[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
    {"temperature", ExposeType::Numeric, Access::State, DEG, "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, DEG,
     "Offset to add/subtract to the inside temperature", nullptr, 0, ExposeCategory::State, -5, 5, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Offset to add/subtract to the inside humidity",
     nullptr, 0, ExposeCategory::State, -10, 10, 1},
    {"read_interval", ExposeType::Numeric, Access::StateSet, "Sec", "Sensors reading period", nullptr, 0,
     ExposeCategory::State, 5, 600, 1},
    {"enabling_repeat_command", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables repeat command",
     nullptr, 0},
    {"enabling_temperature_control", ExposeType::Binary, Access::StateSet, nullptr,
     "Enables/disables Tempearure control", nullptr, 0},
    {"low_temperature", ExposeType::Numeric, Access::StateSet, DEG, "Temperature low turn-off limit", nullptr, 0,
     ExposeCategory::State, -40, 125, 0},
    {"high_temperature", ExposeType::Numeric, Access::StateSet, DEG, "Temperature high turn-on limit", nullptr, 0,
     ExposeCategory::State, -40, 125, 0},
    {"temperature_actions_1", ExposeType::Enum, Access::StateSet, nullptr, "Heat or cool", kTempActionValues,
     sizeof(kTempActionValues) / sizeof(kTempActionValues[0])},
    {"enabling_humidity_control", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables Humidity control",
     nullptr, 0},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Humidity low turn-off limit", nullptr, 0,
     ExposeCategory::State, 1, 100, 1},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "Humidity high turn-on limit", nullptr, 0,
     ExposeCategory::State, 1, 100, 1},
    {"humidity_actions_2", ExposeType::Enum, Access::StateSet, nullptr, "Wet or dry", kHumActionValues,
     sizeof(kHumActionValues) / sizeof(kHumActionValues[0])},
};
#undef DEG
static constexpr const auto& kEp_TS0201 = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
// Published as z2m exposes them: everything but the two per-endpoint actions stays bare.
constexpr const char* kSkip_TS0201[] = {
    "temperature", "humidity", "temperature_offset", "humidity_offset", "read_interval", "enabling_repeat_command",
    "enabling_temperature_control", "low_temperature", "high_temperature", "enabling_humidity_control",
    "low_humidity", "high_humidity" };
constexpr BindingSpec kBind_TS0201[] = { {0, 0x0001}, {0, 0x0402}, {0, 0x0405} };
constexpr ReportingSpec kRep_TS0201[] = {
    {0, 0x0001, 0x0021, 0x20, 3600, 21600, 0, 0},
    {0, 0x0001, 0x0020, 0x20, 3600, 21600, 0, 0},
    {0, 0x0402, 0x0000, 0x29, 10, 3600, 10, 0},
    {0, 0x0405, 0x0000, 0x21, 10, 3600, 10, 0},
};
constexpr std::uint8_t kReadTempSettings[] = {
    0x01, 0xF0, 0x00, 0xF0, 0x09, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x04, 0xF0 };
constexpr std::uint8_t kReadHumSettings[] = { 0x05, 0xF0, 0x06, 0xF0, 0x07, 0xF0, 0x08, 0xF0 };
constexpr std::uint8_t kReadSwitchActions[] = { 0x10, 0x00 };
#define READ_ALL(cl, ids) {ConfigStepOp::Read, 0, cl, 0, kStepFlagEveryEndpoint, ids, sizeof(ids), 0, 0}
constexpr ConfigStep kSteps_TS0201[] = {
    READ_ALL(0x0402, kReadTempSettings), READ_ALL(0x0405, kReadHumSettings), READ_ALL(0x0007, kReadSwitchActions) };
constexpr const char* kModels_TS0201[] = { "TS0201-z2C-SlD" };

// ── Router-ZG-807Z-SlD ──────────────────────────────────────────────
constexpr std::uint16_t kSlackyCode = 0x6565;
constexpr g::ZclAttrRow kUptimeRows[] = { {0x0000, "uptime_time"} };
constexpr g::ZclAttrMap kUptimeMap{ kUptimeRows, sizeof(kUptimeRows) / sizeof(kUptimeRows[0]) };
constexpr FzConverter kFzUptime = g::zcl_attr_fz("genTime", &kUptimeMap);
constexpr g::ZclWriteLookup kTxPower[] = { {"0 dBm", 0}, {"5 dBm", 1}, {"10 dBm", 2} };
constexpr g::ZclAttrRow kTxRows[] = { {0x0000, "tx_power", 1, kTxPower, sizeof(kTxPower) / sizeof(kTxPower[0])} };
constexpr g::ZclAttrMap kTxMap{ kTxRows, sizeof(kTxRows) / sizeof(kTxRows[0]) };
constexpr FzConverter kFzTxPower = g::zcl_attr_fz("SlackyDiyCustomCluster", &kTxMap);
constexpr g::ZclWriteLookup kRouterActions[] = { {"on_off", 0}, {"off_on", 1}, {"toggle", 2} };
constexpr g::ZclAttrRow kRouterActionRows[] = {
    {0x0010, "switch_actions", 1, kRouterActions, sizeof(kRouterActions) / sizeof(kRouterActions[0])} };
constexpr g::ZclAttrMap kRouterActionMap{ kRouterActionRows, sizeof(kRouterActionRows) / sizeof(kRouterActionRows[0]) };
constexpr FzConverter kFzRouterActions = g::zcl_attr_fz("genOnOffSwitchCfg", &kRouterActionMap);
constexpr g::ZclWriteSpec kTxSpec{ "tx_power", 0x0000, 0x30, kSlackyCode, kTxPower, sizeof(kTxPower) / sizeof(kTxPower[0]) };
constexpr g::ZclWriteSpec kRouterActionSpec{ "switch_actions", 0x0010, 0x30, 0, kRouterActions,
                                             sizeof(kRouterActions) / sizeof(kRouterActions[0]) };
constexpr TzConverter kTzTxPower = g::zcl_write_tz("SlackyDiyCustomCluster", 0xFF65, &kTxSpec);
constexpr TzConverter kTzRouterActions = g::zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kRouterActionSpec);
const FzConverter* const kFz_Router[] = { &g::kFzBattery, &kFzUptime, &kFzTxPower, &kFzRouterActions };
const TzConverter* const kTz_Router[] = { &kTzTxPower, &kTzRouterActions };
constexpr const char* kTxValues[] = { "0 dBm", "5 dBm", "10 dBm" };
constexpr const char* kRouterActionValues[] = { "on_off", "off_on", "toggle" };
constexpr Expose kExp_Router[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0,
     ExposeCategory::Diagnostic},
    {"uptime_time", ExposeType::Numeric, Access::State, "sec", "Uptime of device", nullptr, 0},
    {"tx_power", ExposeType::Enum, Access::StateSet, nullptr, "Rf power config", kTxValues,
     sizeof(kTxValues) / sizeof(kTxValues[0])},
    {"switch_actions", ExposeType::Enum, Access::StateSet, nullptr, "Actions switch", kRouterActionValues,
     sizeof(kRouterActionValues) / sizeof(kRouterActionValues[0])},
};
constexpr BindingSpec kBind_Router[] = { {0, 0x0001}, {0, 0x000A} };
constexpr ReportingSpec kRep_Router[] = {
    {0, 0x0001, 0x0021, 0x20, 5, 3600, 0, 0},
    {0, 0x0001, 0x0020, 0x20, 5, 3600, 0, 0},
    {0, 0x0001, 0x003E, 0x1B, 0, 3600, 0, 0},
    {0, 0x000A, 0x0000, 0xE2, 60, 3600, 15, 0},
};
constexpr std::uint8_t kReadTx[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps_Router[] = {
    {ConfigStepOp::Read, 0, 0xFF65, 0, static_cast<std::uint8_t>(kStepFlagEveryEndpoint | kStepFlagManuSpecific),
     kReadTx, sizeof(kReadTx), 0, kSlackyCode},
    READ_ALL(0x0007, kReadSwitchActions) };
#undef READ_ALL
constexpr const char* kModels_Router[] = { "Router-ZG-807Z-SlD" };
}  // namespace

extern const PreparedDefinition kDef_TS0201_LCD_SlD{
    .zigbee_models=kModels_TS0201, .zigbee_models_count=sizeof(kModels_TS0201)/sizeof(kModels_TS0201[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TS0201-LCD-SlD", .vendor="Slacky-DIY",
    .meta=nullptr, .exposes=kExp_TS0201, .exposes_count=sizeof(kExp_TS0201)/sizeof(kExp_TS0201[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TS0201, .from_zigbee_count=sizeof(kFz_TS0201)/sizeof(kFz_TS0201[0]),
    .to_zigbee=kTz_TS0201, .to_zigbee_count=sizeof(kTz_TS0201)/sizeof(kTz_TS0201[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_TS0201, .bindings_count=sizeof(kBind_TS0201)/sizeof(kBind_TS0201[0]),
    .reports=kRep_TS0201, .reports_count=sizeof(kRep_TS0201)/sizeof(kRep_TS0201[0]),
    .config_steps=kSteps_TS0201, .config_steps_count=sizeof(kSteps_TS0201)/sizeof(kSteps_TS0201[0]),
    .endpoint_map=kEp_TS0201, .endpoint_map_count=sizeof(kEp_TS0201)/sizeof(kEp_TS0201[0]),
    .endpoint_skip_keys=kSkip_TS0201, .endpoint_skip_keys_count=sizeof(kSkip_TS0201)/sizeof(kSkip_TS0201[0]),
    .default_endpoint=1,
};

extern const PreparedDefinition kDef_Router_ZG_807Z_SlD{
    .zigbee_models=kModels_Router, .zigbee_models_count=sizeof(kModels_Router)/sizeof(kModels_Router[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Router-ZG-807Z-SlD", .vendor="Slacky-DIY",
    .meta=nullptr, .exposes=kExp_Router, .exposes_count=sizeof(kExp_Router)/sizeof(kExp_Router[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_Router, .from_zigbee_count=sizeof(kFz_Router)/sizeof(kFz_Router[0]),
    .to_zigbee=kTz_Router, .to_zigbee_count=sizeof(kTz_Router)/sizeof(kTz_Router[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_Router, .bindings_count=sizeof(kBind_Router)/sizeof(kBind_Router[0]),
    .reports=kRep_Router, .reports_count=sizeof(kRep_Router)/sizeof(kRep_Router[0]),
    .config_steps=kSteps_Router, .config_steps_count=sizeof(kSteps_Router)/sizeof(kSteps_Router[0]),
};

}  // namespace zhc::devices::slacky_diy
