// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: uses shared heiman converters — Heiman S1-M (smoke) and C1-M (carbon monoxide) detectors.
// z2m: m.battery, m.temperature (S1-M reports {10, 3600, 200}), S1-M m.humidity ({10, 3600, 500}), C1-M co
//   (msCarbonMonoxide measuredValue × 1e6 ppm, reports {1, 14400, 0.00001}), m.iasZoneAlarm (smoke /
//   carbon_monoxide alarm_1 + battery_low + test), and the heimanClusterSpecial (0xFC90, code 0x120B)
//   helpers: fault_state / muted (" | "-joined bit labels), temporary_mute, heartbeat_indicator
//   (indicatorLightLevelControlOf1), interconnectable + link_available (one attribute), alarm_state
//   (sensorPrealarmState), siren_for_automation_only (deviceCascadeState), C1-M endoflife + preheating, S1-M
//   smoke_level (/ 100), smoke_unit, chamber_contamination, shielding_sensor_detection, humidity_offset;
//   temperature_offset (/ 100, written × 100), reported_packages, rejoin_count, reboot_count;
//   trigger_selftest = ssIasZone initiateTestMode {1, 1}. Where fzLocal.heimanClusterSpecialfz and an extend
//   both publish a key, the extend's value is the one z2m keeps (it runs later): smoke_level / offsets as
//   numbers, link_available with gas_active 3 / heat_active 4.
//   Configure: bind genPowerCfg + heimanClusterSpecial on 1, temperature / humidity / co bound and reported
//   where the cluster is, battery {3600, MAX, 10} (m.battery runs after the definition's own report), the
//   definition's reads (ssIasZone, the cluster's settings with the Heiman code, measured values).
// Deferred: identify; tz.warning (in z2m's list, no warning expose); OTA.
// z2m-source: heiman.ts #S1-M #C1-M
#include <cmath>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/heiman/_shared.hpp"

namespace zhc::devices::heiman {
namespace {
namespace g = ::zhc::generic;
namespace h = ::zhc::heiman;

// fault_state / muted text (shared decoder, per-device map with z2m's labels).
constexpr h::HeimanBitmapEntry kFaultBits[] = {
    {0, "fault"}, {1, "open_circuit_fault"}, {2, "short_circuit_fault"}, {3, "pollution_fault"} };
constexpr h::HeimanBitmapEntry kMuteBits[] = {
    {0, "muted"}, {1, "alarm_muted"}, {2, "fault_muted"}, {3, "low_battery_muted"}, {4, "endoflife_muted"},
    {5, "warning_muted"} };
constexpr h::HeimanSpecificEntry kStateEntries[] = {
    {0x0002, "fault_state", h::HeimanSpecificType::BitmapText, kFaultBits, sizeof(kFaultBits) / sizeof(kFaultBits[0])},
    {0x0009, "muted", h::HeimanSpecificType::BitmapText, kMuteBits, sizeof(kMuteBits) / sizeof(kMuteBits[0])},
};
constexpr h::HeimanSpecificMap kStateMap{ kStateEntries, sizeof(kStateEntries) / sizeof(kStateEntries[0]) };
constexpr FzConverter kFzState{
    .family = FrameFamily::Zcl, .cluster = "heimanClusterSpecial",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = &h::fz_heiman_manu_specific }, .user_config = &kStateMap };

constexpr g::ZclWriteLookup kSiren[] = { {"stop", 0}, {"smoke_siren", 1}, {"co_siren", 2} };
constexpr g::ZclWriteLookup kLink[] = {
    {"inactive", 0}, {"smoke_active", 1}, {"co_active", 2}, {"gas_active", 3}, {"heat_active", 4} };
constexpr g::ZclWriteLookup kAlarmStateS1[] = { {"normal", 0}, {"prealarm", 1}, {"alarmed", 2}, {"critical_alarm", 3} };
constexpr g::ZclWriteLookup kAlarmStateC1[] = {
    {"normal", 0}, {"prealarm", 1}, {"warning_alarm", 2}, {"critical_alarm", 3} };
constexpr g::ZclWriteLookup kSmokeUnit[] = { {"dB/m", 0}, {"%ft OBS", 1} };
constexpr g::ZclWriteLookup kContamination[] = {
    {"normal", 0}, {"light_contamination", 1}, {"medium_contamination", 2}, {"critical_contamination", 3} };
constexpr g::ZclWriteLookup kEndOfLife[] = { {"normal", 0}, {"expires_soon", 1}, {"expired", 2} };
constexpr g::ZclWriteLookup kPreheating[] = { {"normal", 0}, {"preheating", 1} };
#define LK(t) t, sizeof(t) / sizeof(t[0])
#define HEIMAN_COMMON_ROWS                                                                                  \
    {0x0008, "temporary_mute", 1, nullptr, 0, g::kZclAttrFlagBool},                                       \
    {0x1004, "heartbeat_indicator", 1, nullptr, 0, g::kZclAttrFlagBool},                                  \
    {0x1007, "interconnectable", 1, nullptr, 0, g::kZclAttrFlagBool},                                     \
    {0x1007, "link_available", 1, LK(kLink)},                                                             \
    {0x0012, "siren_for_automation_only", 1, LK(kSiren)},                                                 \
    {0x100D, "temperature_offset", 100},                                                                  \
    {0x001B, "reported_packages"},                                                                        \
    {0x001A, "rejoin_count"},                                                                             \
    {0x0019, "reboot_count"}
constexpr g::ZclAttrRow kRowsS1[] = {
    HEIMAN_COMMON_ROWS,
    {0x0013, "alarm_state", 1, LK(kAlarmStateS1)},
    {0x0016, "smoke_level", 100},
    {0x0018, "smoke_unit", 1, LK(kSmokeUnit)},
    {0x0017, "chamber_contamination", 1, LK(kContamination)},
    {0x002D, "shielding_sensor_detection"},
    {0x1012, "humidity_offset", 100},
};
constexpr g::ZclAttrRow kRowsC1[] = {
    HEIMAN_COMMON_ROWS,
    {0x0013, "alarm_state", 1, LK(kAlarmStateC1)},
    {0x0006, "endoflife", 1, LK(kEndOfLife)},
    {0x0000, "preheating", 1, LK(kPreheating)},
};
#undef HEIMAN_COMMON_ROWS
constexpr g::ZclAttrMap kMapS1{ kRowsS1, sizeof(kRowsS1) / sizeof(kRowsS1[0]) };
constexpr g::ZclAttrMap kMapC1{ kRowsC1, sizeof(kRowsC1) / sizeof(kRowsC1[0]) };
constexpr FzConverter kFzSpecialS1 = g::zcl_attr_fz("heimanClusterSpecial", &kMapS1);
constexpr FzConverter kFzSpecialC1 = g::zcl_attr_fz("heimanClusterSpecial", &kMapC1);

// m.numeric co: msCarbonMonoxide measuredValue (single, ppm fraction) / scale 0.000001.
bool fz_co(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v || v->type != ValueType::Float || !std::isfinite(v->f)) return false;
    Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(static_cast<double>(v->f) * 1e6);
    return out.put("co", o);
}
constexpr FzConverter kFzCo{
    .family = FrameFamily::Zcl, .cluster = "msCarbonMonoxide",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_co }, .user_config = nullptr };

constexpr g::IasZoneAlarmCfg kSmoke{ "smoke", nullptr, g::kIasAlarm1 | g::kIasBatteryLow | g::kIasTest, false };
constexpr g::IasZoneAlarmCfg kCo{ "carbon_monoxide", nullptr, g::kIasAlarm1 | g::kIasBatteryLow | g::kIasTest, false };
constexpr FzConverter kFzSmoke = g::ias_zone_alarm_fz(&kSmoke);
constexpr FzConverter kFzCoAlarm = g::ias_zone_alarm_fz(&kCo);

constexpr std::uint16_t kCode = h::kHeimanMfgCode;
constexpr g::ZclWriteSpec kSirenSpec{ "siren_for_automation_only", 0x0012, 0x30, kCode, LK(kSiren) };
constexpr g::ZclWriteSpec kShieldingSpec{ "shielding_sensor_detection", 0x002D, 0x21, kCode, nullptr, 0 };
constexpr g::ZclWriteSpec kTempOffsetSpec{ "temperature_offset", 0x100D, 0x29, kCode, nullptr, 0, 0, 100 };
constexpr g::ZclWriteSpec kHumOffsetSpec{ "humidity_offset", 0x1012, 0x29, kCode, nullptr, 0, 0, 100 };
#undef LK
constexpr TzConverter kTzSiren = g::zcl_write_tz("heimanClusterSpecial", 0xFC90, &kSirenSpec);
constexpr TzConverter kTzShielding = g::zcl_write_tz("heimanClusterSpecial", 0xFC90, &kShieldingSpec);
constexpr TzConverter kTzTempOffset = g::zcl_write_tz("heimanClusterSpecial", 0xFC90, &kTempOffsetSpec);
constexpr TzConverter kTzHumOffset = g::zcl_write_tz("heimanClusterSpecial", 0xFC90, &kHumOffsetSpec);

const FzConverter* const kFzS1[] = {
    &g::kFzBattery, &g::kFzTemperature, &g::kFzHumidity, &kFzSmoke, &kFzState, &kFzSpecialS1 };
const FzConverter* const kFzC1[] = { &g::kFzBattery, &g::kFzTemperature, &kFzCoAlarm, &kFzCo, &kFzState, &kFzSpecialC1 };
#define HEIMAN_COMMON_TZ                                                                                  \
    &h::kTzHeimanInitiateTestMode, &h::kTzHeimanTemporaryMute, &h::kTzHeimanIndicatorLight, &kTzSiren,       \
    &kTzTempOffset
const TzConverter* const kTzS1[] = { HEIMAN_COMMON_TZ, &kTzShielding, &kTzHumOffset };
const TzConverter* const kTzC1[] = { HEIMAN_COMMON_TZ };
#undef HEIMAN_COMMON_TZ

constexpr const char* kTest[] = { "test" };
constexpr const char* kSirenValues[] = { "stop", "smoke_siren", "co_siren" };
constexpr const char* kLinkValues[] = { "inactive", "smoke_active", "co_active", "gas_active", "heat_active" };
constexpr const char* kAlarmS1Values[] = { "normal", "prealarm", "alarmed", "critical_alarm" };
constexpr const char* kAlarmC1Values[] = { "normal", "prealarm", "warning_alarm", "critical_alarm" };
constexpr const char* kUnitValues[] = { "dB/m", "%ft OBS" };
constexpr const char* kContaminationValues[] = {
    "normal", "light_contamination", "medium_contamination", "critical_contamination" };
constexpr const char* kEndOfLifeValues[] = { "normal", "expires_soon", "expired" };
constexpr const char* kPreheatingValues[] = { "normal", "preheating" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define E_BATTERY {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, \
    ExposeCategory::Diagnostic, 0, 100, 0}
#define E_TEMPERATURE {"temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C", \
    "Measured temperature value", nullptr, 0}
#define E_IAS(key)                                                                                           \
    {key, ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},                                   \
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates whether the battery of the device is " \
     "almost empty", nullptr, 0, ExposeCategory::Diagnostic},                                                \
    {"test", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is being tested", nullptr, 0, \
     ExposeCategory::Diagnostic}
#define E_STATE_TEXT                                                                                         \
    {"fault_state", ExposeType::String, Access::State, nullptr, "Device fault status (normal or fault types).", \
     nullptr, 0},                                                                                             \
    {"muted", ExposeType::String, Access::State, nullptr, "Device mute status (normal or mute types).", nullptr, 0}, \
    {"trigger_selftest", ExposeType::Enum, Access::Set, nullptr, "Trigger alarm self-check.", N(kTest)},     \
    {"temporary_mute", ExposeType::Binary, Access::StateSet, nullptr, "Silence the alarm temporarily", nullptr, 0}, \
    {"heartbeat_indicator", ExposeType::Binary, Access::StateSet, nullptr,                                   \
     "Enable/disable the indicator on product", nullptr, 0},                                                  \
    {"interconnectable", ExposeType::Binary, Access::State, nullptr, "used for interconnection automation.",  \
     nullptr, 0}
#define E_SIREN {"siren_for_automation_only", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kSirenValues)}
#define E_TEMP_OFFSET {"temperature_offset", ExposeType::Numeric, Access::StateSet, nullptr, \
    "used for temperature offset, unit: \xE2\x84\x83", nullptr, 0, ExposeCategory::State, -15, 15, 0}
#define E_LINK {"link_available", ExposeType::Enum, Access::State, nullptr, nullptr, N(kLinkValues)}
#define E_COUNTERS                                                                                           \
    {"reported_packages", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0,                   \
     ExposeCategory::Diagnostic, 0, 60000, 0},                                                                \
    {"rejoin_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic, \
     0, 60000, 0},                                                                                            \
    {"reboot_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic, \
     0, 60000, 0}
constexpr Expose kExpS1[] = {
    E_BATTERY, E_TEMPERATURE,
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    E_IAS("smoke"),
    {"alarm_state", ExposeType::Enum, Access::State, nullptr, nullptr, N(kAlarmS1Values)},
    E_STATE_TEXT,
    {"smoke_level", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 20, 0},
    {"smoke_unit", ExposeType::Enum, Access::State, nullptr, nullptr, N(kUnitValues)},
    {"chamber_contamination", ExposeType::Enum, Access::State, nullptr, nullptr, N(kContaminationValues)},
    E_LINK, E_SIREN,
    {"shielding_sensor_detection", ExposeType::Numeric, Access::StateSet, "min", nullptr, nullptr, 0,
     ExposeCategory::State, 0, 20, 0},
    E_TEMP_OFFSET,
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, nullptr, "used for humidity offset, unit: RH%",
     nullptr, 0, ExposeCategory::State, -15, 15, 0},
    E_COUNTERS,
};
constexpr Expose kExpC1[] = {
    E_BATTERY, E_TEMPERATURE, E_IAS("carbon_monoxide"),
    {"co", ExposeType::Numeric, Access::State, "ppm", nullptr, nullptr, 0, ExposeCategory::State, 0, 900, 0},
    {"endoflife", ExposeType::Enum, Access::State, nullptr, nullptr, N(kEndOfLifeValues)},
    {"alarm_state", ExposeType::Enum, Access::State, nullptr, nullptr, N(kAlarmC1Values)},
    {"preheating", ExposeType::Enum, Access::State, nullptr, nullptr, N(kPreheatingValues)},
    E_STATE_TEXT, E_SIREN, E_TEMP_OFFSET, E_LINK, E_COUNTERS,
};
#undef N
#undef E_BATTERY
#undef E_TEMPERATURE
#undef E_IAS
#undef E_STATE_TEXT
#undef E_SIREN
#undef E_TEMP_OFFSET
#undef E_LINK
#undef E_COUNTERS

constexpr BindingSpec kBindS1[] = { {1, 0x0001}, {1, 0xFC90}, {0, 0x0402}, {0, 0x0405} };
constexpr ReportingSpec kRepS1[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {0, 0x0402, 0x0000, 0x29, 10, 3600, 200, 0},
    {0, 0x0405, 0x0000, 0x21, 10, 3600, 500, 0},
};
constexpr BindingSpec kBindC1[] = { {1, 0x0001}, {1, 0xFC90}, {0, 0x0402}, {0, 0x040C} };
constexpr ReportingSpec kRepC1[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {0, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
    {0, 0x040C, 0x0000, 0x39, 1, 14400, 0x3727C5ACu /* 0.00001f */, 0},
};
// The definition's reads: ssIasZone zoneStatus / zoneState / iasCieAddr / zoneId, measured values, and the
// heimanClusterSpecial settings with the Heiman code.
constexpr std::uint8_t kReadIas[] = { 0x02, 0x00, 0x00, 0x00, 0x10, 0x00, 0x11, 0x00 };
constexpr std::uint8_t kReadMeasured[] = { 0x00, 0x00 };
constexpr std::uint8_t kReadSpecialS1[] = {
    0x02, 0x00, 0x08, 0x00, 0x09, 0x00, 0x13, 0x00, 0x04, 0x10, 0x07, 0x10, 0x16, 0x00, 0x17, 0x00, 0x18, 0x00,
    0x19, 0x00, 0x1A, 0x00, 0x1B, 0x00 };
constexpr std::uint8_t kReadSpecialS1b[] = { 0x12, 0x10, 0x0D, 0x10, 0x2D, 0x00 };
constexpr std::uint8_t kReadSpecialC1[] = {
    0x02, 0x00, 0x08, 0x00, 0x09, 0x00, 0x04, 0x10, 0x07, 0x10, 0x0D, 0x10, 0x06, 0x00, 0x13, 0x00, 0x00, 0x00,
    0x19, 0x00, 0x1A, 0x00, 0x1B, 0x00 };
#define READ(ep, cl, ids, manu) {ConfigStepOp::Read, ep, cl, 0, static_cast<std::uint8_t>(manu ? kStepFlagManuSpecific : 0), \
    ids, sizeof(ids), 0, manu}
constexpr ConfigStep kStepsS1[] = {
    READ(1, 0x0500, kReadIas, 0), READ(1, 0x0402, kReadMeasured, 0), READ(1, 0xFC90, kReadSpecialS1, kCode),
    READ(1, 0xFC90, kReadSpecialS1b, kCode), READ(2, 0x0405, kReadMeasured, 0) };
constexpr ConfigStep kStepsC1[] = {
    READ(1, 0x0500, kReadIas, 0), READ(1, 0x0402, kReadMeasured, 0), READ(1, 0x040C, kReadMeasured, 0),
    READ(1, 0xFC90, kReadSpecialC1, kCode) };
#undef READ
constexpr const char* kModelsS1[] = { "S1-M" };
constexpr const char* kModelsC1[] = { "C1-M" };
}  // namespace

extern const PreparedDefinition kDef_S1_M{
    .zigbee_models=kModelsS1, .zigbee_models_count=sizeof(kModelsS1)/sizeof(kModelsS1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="S1-M", .vendor="Heiman",
    .meta=nullptr, .exposes=kExpS1, .exposes_count=sizeof(kExpS1)/sizeof(kExpS1[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzS1, .from_zigbee_count=sizeof(kFzS1)/sizeof(kFzS1[0]),
    .to_zigbee=kTzS1, .to_zigbee_count=sizeof(kTzS1)/sizeof(kTzS1[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindS1, .bindings_count=sizeof(kBindS1)/sizeof(kBindS1[0]),
    .reports=kRepS1, .reports_count=sizeof(kRepS1)/sizeof(kRepS1[0]),
    .config_steps=kStepsS1, .config_steps_count=sizeof(kStepsS1)/sizeof(kStepsS1[0]),
};

extern const PreparedDefinition kDef_C1_M{
    .zigbee_models=kModelsC1, .zigbee_models_count=sizeof(kModelsC1)/sizeof(kModelsC1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C1-M", .vendor="Heiman",
    .meta=nullptr, .exposes=kExpC1, .exposes_count=sizeof(kExpC1)/sizeof(kExpC1[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzC1, .from_zigbee_count=sizeof(kFzC1)/sizeof(kFzC1[0]),
    .to_zigbee=kTzC1, .to_zigbee_count=sizeof(kTzC1)/sizeof(kTzC1[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindC1, .bindings_count=sizeof(kBindC1)/sizeof(kBindC1[0]),
    .reports=kRepC1, .reports_count=sizeof(kRepC1)/sizeof(kRepC1[0]),
    .config_steps=kStepsC1, .config_steps_count=sizeof(kStepsC1)/sizeof(kStepsC1[0]),
};

}  // namespace zhc::devices::heiman
