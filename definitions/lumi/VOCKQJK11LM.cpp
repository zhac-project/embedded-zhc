// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara VOCKQJK11LM TVOC air quality monitor.
// z2m-source: lumi.ts #VOCKQJK11LM (lumi.airmonitor.acn01)
// lumi_specific (0x00F7 heartbeat: battery, voltage, device temperature, outage
// count, tags 100 temperature / 100 and 101 humidity / 100), fz.battery,
// m.temperature / m.humidity (reporting 10 s .. 1 h, change 100), lumiVoc
// (genAnalogInput presentValue, reporting 10 s .. 1 h, change 5), lumiAirQuality
// (manuSpecificLumi airQuality 0x0129, read only) and lumiDisplayUnit (displayUnit
// 0x0114). configure binds genPowerCfg and reports batteryVoltage.
// Not ported: lumiOutageCountRestoreBindReporting (re-binds and re-reports when the
// heartbeat's outage count rises; the hub has no re-configure from a converter).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
// lumiVoc: genAnalogInput presentValue → voc (ppb).
bool fz_voc(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");   // presentValue
    if (!v || (v->type != ValueType::Float && v->type != ValueType::Uint && v->type != ValueType::Int)) return false;
    return out.put("voc", *v);
}
constexpr FzConverter kFzVoc{
    .family            = FrameFamily::Zcl,
    .cluster           = "genAnalogInput",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_voc },
    .user_config       = nullptr,
};
constexpr ::zhc::generic::ZclWriteLookup kAirQualityLut[] = {
    {"excellent", 1}, {"good", 2}, {"moderate", 3}, {"poor", 4}, {"unhealthy", 5}, {"unknown", 0}};
constexpr ::zhc::generic::ZclWriteLookup kDisplayUnitLut[] = {
    {"mgm3_celsius", 0x00}, {"ppb_celsius", 0x01}, {"mgm3_fahrenheit", 0x10}, {"ppb_fahrenheit", 0x11}};
constexpr LumiSetting kAirQuality{0x0129, 0x20, LumiSettingKind::Enum, 1, 0, kAirQualityLut,
                                  sizeof(kAirQualityLut) / sizeof(kAirQualityLut[0])};
constexpr LumiSetting kDisplayUnit{0x0114, 0x20, LumiSettingKind::Enum, 1, 0, kDisplayUnitLut,
                                   sizeof(kDisplayUnitLut) / sizeof(kDisplayUnitLut[0])};
constexpr ::zhc::lumi::LumiStateRead kReadList[] = {{"air_quality", &kAirQuality}};
constexpr ::zhc::lumi::LumiStateReads kReads{kReadList, sizeof(kReadList) / sizeof(kReadList[0])};
constexpr FzConverter kFzSettings = ::zhc::lumi::lumi_setting_read_converter(&kReads);
constexpr TzConverter kTzDisplayUnit = ::zhc::lumi::lumi_setting_tz("display_unit", &kDisplayUnit);
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
    &::zhc::lumi::kFzLumiBatteryVoltage,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &kFzVoc,
    &kFzSettings,   // air_quality, display_unit
};
const TzConverter* const kTz[] = { &kTzDisplayUnit };
constexpr const char* kModels[] = { "lumi.airmonitor.acn01" };
constexpr const char* kAirQualities[] = {"excellent", "good", "moderate", "poor", "unhealthy", "unknown"};
constexpr const char* kDisplayUnits[] = {"mgm3_celsius", "ppb_celsius", "mgm3_fahrenheit", "ppb_fahrenheit"};
constexpr BindingSpec kBindings[] = {
    {1, 0x0001},  // genPowerCfg
    {1, 0x0402},  // msTemperatureMeasurement
    {1, 0x0405},  // msRelativeHumidity
    {1, 0x000C},  // genAnalogInput
};
constexpr ReportingSpec kReports[] = {
    {1, 0x0001, 0x0020, 0x20, 3600, 62000, 0, 0},                    // reporting.batteryVoltage
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},                     // m.temperature
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0},                     // m.humidity
    {1, 0x000C, 0x0055, 0x39, 10, 3600, 0x40A00000u /* 5.0f */, 0},  // lumiVoc
};
}
constexpr Expose kExposes[] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"air_quality", ExposeType::Enum, Access::State, nullptr, "Measured air quality", kAirQualities,
     std::size(kAirQualities)},
    {"voc", ExposeType::Numeric, Access::State, "ppb", "Measured VOC value", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"display_unit", ExposeType::Enum, Access::StateSet, nullptr, "Units to show on the display", kDisplayUnits,
     std::size(kDisplayUnits), ExposeCategory::Config},
};
constexpr WhiteLabel kWhiteLabels_VOCKQJK11LM[] = {
    {"Aqara","AAQS-S01"},
};
extern const PreparedDefinition kDefVOCKQJK11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="VOCKQJK11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_VOCKQJK11LM, .white_labels_count=sizeof(kWhiteLabels_VOCKQJK11LM)/sizeof(kWhiteLabels_VOCKQJK11LM[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}
