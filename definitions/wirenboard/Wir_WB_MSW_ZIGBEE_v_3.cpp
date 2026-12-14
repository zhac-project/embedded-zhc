// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Wirenboard WB-MSW-ZIGBEE v.3 — hand-rewritten from z2m source.
// Wall-mounted multi sensor (temperature, humidity, occupancy, CO2,
// VOC, noise + 3 on/off relays on endpoints l1/l2/l3).
// z2m-source: wirenboard.ts #WB-MSW-ZIGBEE v.3
//             + converters/fromZigbee.ts fz.occupancy / fz.co2.
//
// Parity fix (graduated from generated/): the `occupancy` and `co2`
// exposes were declared but no fz converter decoded them. z2m wires
// fz.occupancy (msOccupancySensing 0x0406) and fz.co2 (msCO2 0x040D);
// both are standard clusters this device already binds + reports on.
// Wired the generic kFzOccupancy + the new generic kFzCO2 — see the
// kFz array below.
//
// Manufacturer code: 0x6666 (CUSTOM_SPRUT_DEVICE).
// Custom clusters used by the device:
//   sprutVoc      0x6601  (attr 0x6600 = voc           uint16)
//   sprutNoise    0x6602  (attr 0x6600 = noise         single
//                          attr 0x6601 = noiseDetected bitmap8
//                          attr 0x6602 = noiseDetectLevel single
//                          attr 0x6603 = noiseAfterDetectDelay uint16)
//   sprutIrBlaster 0x6603 (commands only — IR remote)
//   sprutDevice   0x6600  (attr 0x6604 = isConnected   bool
//                          attr 0x6601 = UartBaudRate  u32; WBMSW4 only)
// Plus manuSpec attrs piggy-backed onto standard clusters
// (msTemperatureMeasurement.sprutTemperatureOffset, etc.).
//
// Access round 2026-12-14: the settings z2m reads and writes through those attributes (noise_timeout,
// occupancy_timeout, occupancy_sensitivity, noise_detect_level, temperature_offset, co2_autocalibration /
// co2_manual_calibration, th_heater) decode and write now (wirenboard/wb_cfg.hpp, the generic ZCL attribute
// decoder / writer; a write carries the manufacturer code where z2m's does). temperature_offset is write-only
// as in z2m (access SET). NOT decoded (listed, class C): occupancy_level, voc, noise, noise_detected.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/wirenboard/wb_cfg.hpp"

namespace zhc::devices::wirenboard {
namespace {

namespace g = ::zhc::generic;
namespace c = cfg;
constexpr FzConverter kFzOccTimeout = g::zcl_attr_fz("msOccupancySensing", &c::kOccTimeoutMap);
constexpr FzConverter kFzOccSens = g::zcl_attr_fz("msOccupancySensing", &c::kOccSensMap);
constexpr FzConverter kFzNoise = g::zcl_attr_fz("sprutNoise", &c::kNoiseMap);
constexpr FzConverter kFzCo2Cfg = g::zcl_attr_fz("msCO2", &c::kCo2Map);
constexpr FzConverter kFzHeater = g::zcl_attr_fz("msRelativeHumidity", &c::kHeaterEnumMap);
const FzConverter* const kFz_WB_MSW_ZIGBEE_v_3[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzCO2,
    &kFzOccTimeout,
    &kFzOccSens,
    &kFzNoise,
    &kFzCo2Cfg,
    &kFzHeater,
};
constexpr TzConverter kTzCfg_WB_MSW_ZIGBEE_v_3[] = {
    g::zcl_write_tz("sprutNoise", 0x6602, &c::kNoiseTimeoutSpec),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &c::kOccTimeoutSpec),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &c::kOccSensSpec),
    g::zcl_write_tz("sprutNoise", 0x6602, &c::kNoiseDetectLevelSpec),
    g::zcl_write_tz("msTemperatureMeasurement", 0x0402, &c::kTempOffsetSpec),
    g::zcl_write_tz("msCO2", 0x040D, &c::kCo2AutoSpec),
    g::zcl_write_tz("msCO2", 0x040D, &c::kCo2ManualSpec),
    g::zcl_write_tz("msRelativeHumidity", 0x0405, &c::kHeaterEnumSpec),
};
const TzConverter* const kTz_WB_MSW_ZIGBEE_v_3[] = {
    &::zhc::generic::kTzOnOff,
    &kTzCfg_WB_MSW_ZIGBEE_v_3[0],
    &kTzCfg_WB_MSW_ZIGBEE_v_3[1],
    &kTzCfg_WB_MSW_ZIGBEE_v_3[2],
    &kTzCfg_WB_MSW_ZIGBEE_v_3[3],
    &kTzCfg_WB_MSW_ZIGBEE_v_3[4],
    &kTzCfg_WB_MSW_ZIGBEE_v_3[5],
    &kTzCfg_WB_MSW_ZIGBEE_v_3[6],
    &kTzCfg_WB_MSW_ZIGBEE_v_3[7],
};

constexpr const char* kModels_WB_MSW_ZIGBEE_v_3[] = { "WBMSW3" };

constexpr const char* kEnum_v3_co2_autocalibration[] = { "OFF", "ON" };
constexpr const char* kEnum_v3_co2_manual_calibration[] = { "OFF", "ON" };
constexpr const char* kEnum_v3_th_heater[] = { "OFF", "ON" };
constexpr Expose kExposes_WB_MSW_ZIGBEE_v_3[] = {
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0},
    {"occupancy_level", ExposeType::Numeric, Access::State, nullptr, "The measured occupancy value", nullptr, 0},
    {"co2", ExposeType::Numeric, Access::State, "ppm", "The measured CO2 (carbon dioxide) value", nullptr, 0},
    {"voc", ExposeType::Numeric, Access::State, "\xc2\xb5""g/m\xc2\xb3", "Measured VOC value", nullptr, 0},
    {"noise", ExposeType::Numeric, Access::State, "dBA", "The measured noise value", nullptr, 0},
    {"noise_detected", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected noise", nullptr, 0},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"noise_timeout", ExposeType::Numeric, Access::StateSet, "s", "Time in seconds after which noise is cleared after detecting it (default: 60)", nullptr, 0, ExposeCategory::Config, 0, 2000},
    {"occupancy_timeout", ExposeType::Numeric, Access::StateSet, "s", "Time in seconds after which occupancy is cleared after detecting it (default: 60)", nullptr, 0, ExposeCategory::Config, 0, 2000},
    {"temperature_offset", ExposeType::Numeric, Access::Set, "\xc2\xb0""C", "Self-heating compensation. The compensation value is subtracted from the measured temperature", nullptr, 0, ExposeCategory::Config, -10, 10},
    {"occupancy_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "If the sensor is triggered by the slightest movement, reduce the sensitivity, otherwise increase it (default: 50)", nullptr, 0, ExposeCategory::Config, 0, 2000},
    {"noise_detect_level", ExposeType::Numeric, Access::StateSet, "dBA", "The minimum noise level at which the detector will work (default: 50)", nullptr, 0, ExposeCategory::Config, 0, 150},
    {"co2_autocalibration", ExposeType::Enum, Access::StateSet, nullptr, "Automatic calibration of the CO2 sensor. If ON, the CO2 sensor will automatically calibrate every 7 days. (MH-Z19B sensor)", kEnum_v3_co2_autocalibration, 2, ExposeCategory::Config},
    {"co2_manual_calibration", ExposeType::Enum, Access::StateSet, nullptr, "Ventilate the room for 20 minutes, turn on manual calibration, and turn it off after one second. After about 5 minutes the CO2 sensor will show 400ppm. Calibration completed. (MH-Z19B sensor)", kEnum_v3_co2_manual_calibration, 2, ExposeCategory::Config},
    {"th_heater", ExposeType::Enum, Access::StateSet, nullptr, "Turn on when working in conditions of high humidity (more than 70 %, RH) or condensation, if the sensor shows 0 or 100 %.", kEnum_v3_th_heater, 2, ExposeCategory::Config},
};

constexpr BindingSpec kBindings_WB_MSW_ZIGBEE_v_3[] = {
    // Three on/off endpoints (l1/l2/l3 = ep 1/2/3 per z2m configure).
    { 1, 0x0006 },
    { 2, 0x0006 },
    { 3, 0x0006 },
    // Sensor reporting (single endpoint per z2m configure).
    { 1, 0x0402 },  // msTemperatureMeasurement
    { 1, 0x0405 },  // msRelativeHumidity
    { 1, 0x0406 },  // msOccupancySensing
    { 1, 0x040D },  // msCO2
    { 1, 0x6601 },  // sprutVoc
    { 1, 0x6602 },  // sprutNoise
};

}  // namespace

extern const PreparedDefinition kDef_WB_MSW_ZIGBEE_v_3{
    .zigbee_models=kModels_WB_MSW_ZIGBEE_v_3, .zigbee_models_count=sizeof(kModels_WB_MSW_ZIGBEE_v_3)/sizeof(kModels_WB_MSW_ZIGBEE_v_3[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WB-MSW-ZIGBEE v.3", .vendor="Wirenboard",
    .meta=nullptr, .exposes=kExposes_WB_MSW_ZIGBEE_v_3,
    .exposes_count=sizeof(kExposes_WB_MSW_ZIGBEE_v_3)/sizeof(kExposes_WB_MSW_ZIGBEE_v_3[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WB_MSW_ZIGBEE_v_3, .from_zigbee_count=sizeof(kFz_WB_MSW_ZIGBEE_v_3)/sizeof(kFz_WB_MSW_ZIGBEE_v_3[0]),
    .to_zigbee=kTz_WB_MSW_ZIGBEE_v_3, .to_zigbee_count=sizeof(kTz_WB_MSW_ZIGBEE_v_3)/sizeof(kTz_WB_MSW_ZIGBEE_v_3[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_WB_MSW_ZIGBEE_v_3,
    .bindings_count=sizeof(kBindings_WB_MSW_ZIGBEE_v_3)/sizeof(kBindings_WB_MSW_ZIGBEE_v_3[0]),
};

}  // namespace zhc::devices::wirenboard
