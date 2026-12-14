// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Wirenboard WB-MSW-ZIGBEE v.4 — hand-rewritten from z2m source.
// Wall-mounted multi sensor — modernExtend variant of v.3 that adds
// illuminance + an activity-indicator endpoint and grows the manuSpec
// attribute set on `genBasic` and `sprutDevice`.
// z2m-source: wirenboard.ts #WB-MSW-ZIGBEE v.4
//             + converters/fromZigbee.ts fz.occupancy / fz.co2.
//
// Parity fix (graduated from generated/): like v.3, the `occupancy`
// and `co2` exposes had no fz decoder wired. z2m wires fz.occupancy
// (msOccupancySensing 0x0406) + fz.co2 (msCO2 0x040D) — both standard
// clusters this device binds. Wired generic kFzOccupancy + new generic
// kFzCO2 (see kFz array). Illuminance was already decoded.
//
// Endpoints:
//   l1, l2, l3   — three on/off relays (cluster 0x0006).
//   indicator    — activity LED switch (cluster 0x0006 + manuSpec attr).
//
// Standard clusters reported on:
//   msTemperatureMeasurement 0x0402  (sprutTemperatureOffset 0x6600 manu)
//   msRelativeHumidity       0x0405  (sprutHeater 0x6600 manu)
//   msOccupancySensing       0x0406  (sprutOccupancyLevel/Sensitivity manu)
//   msCO2                    0x040D  (sprutCO2Calibration/Auto manu)
//   msIlluminanceMeasurement 0x0400  (no manu attrs, pure standard)
//
// Custom clusters: sprutVoc 0x6601, sprutNoise 0x6602,
//                  sprutIrBlaster 0x6603, sprutDevice 0x6600 (z2m: ID 26112).
//
// Access round 2026-12-14: the settings (noise_timeout, occupancy_timeout, occupancy_sensitivity,
// noise_detect_level, temperature_offset, th_heater, uart_baud_rate) decode and write now (wirenboard/wb_cfg.hpp,
// the generic ZCL attribute decoder / writer). z2m's v.4 list has no co2_autocalibration / co2_manual_calibration
// (the shell listed them, nothing decoded them): dropped. NOT decoded (listed, class C): occupancy_level, voc,
// noise, noise_detected, is_connected (z2m: uart_connection). The binding on 0x6680 below is a typo of 0x6600
// (z2m binds nothing on sprutDevice): left as it was.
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
constexpr FzConverter kFzTempOffset = g::zcl_attr_fz("msTemperatureMeasurement", &c::kTempOffsetMap);
constexpr FzConverter kFzHeater = g::zcl_attr_fz("msRelativeHumidity", &c::kHeaterBoolMap);
constexpr FzConverter kFzUart = g::zcl_attr_fz("sprutDevice", &c::kUartMap);
const FzConverter* const kFz_WB_MSW_ZIGBEE_v_4[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzIlluminance,
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzCO2,
    &kFzOccTimeout,
    &kFzOccSens,
    &kFzNoise,
    &kFzTempOffset,
    &kFzHeater,
    &kFzUart,
};
constexpr TzConverter kTzCfg_WB_MSW_ZIGBEE_v_4[] = {
    g::zcl_write_tz("sprutNoise", 0x6602, &c::kNoiseTimeoutSpec),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &c::kOccTimeoutSpec),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &c::kOccSensSpec),
    g::zcl_write_tz("sprutNoise", 0x6602, &c::kNoiseDetectLevelSpec),
    g::zcl_write_tz("msTemperatureMeasurement", 0x0402, &c::kTempOffsetSpec),
    g::zcl_write_tz("msRelativeHumidity", 0x0405, &c::kHeaterBoolSpec),
    g::zcl_write_tz("sprutDevice", 0x6600, &c::kUartSpec),
};
const TzConverter* const kTz_WB_MSW_ZIGBEE_v_4[] = {
    &::zhc::generic::kTzOnOff,
    &kTzCfg_WB_MSW_ZIGBEE_v_4[0],
    &kTzCfg_WB_MSW_ZIGBEE_v_4[1],
    &kTzCfg_WB_MSW_ZIGBEE_v_4[2],
    &kTzCfg_WB_MSW_ZIGBEE_v_4[3],
    &kTzCfg_WB_MSW_ZIGBEE_v_4[4],
    &kTzCfg_WB_MSW_ZIGBEE_v_4[5],
    &kTzCfg_WB_MSW_ZIGBEE_v_4[6],
};

constexpr const char* kModels_WB_MSW_ZIGBEE_v_4[] = { "WBMSW4" };

constexpr const char* kEnum_v4_uart_baud_rate[] = { "9600", "19200", "38400", "57600", "115200" };
constexpr Expose kExposes_WB_MSW_ZIGBEE_v_4[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Self-heating compensation. The compensation value is subtracted from the measured temperature (default: 0)", nullptr, 0, ExposeCategory::Config, -10, 10},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"th_heater", ExposeType::Binary, Access::StateSet, nullptr, "Turn on when working in conditions of high humidity (more than 70 %, RH) or condensation, if the sensor shows 0 or 100 %.", nullptr, 0, ExposeCategory::Config},
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0},
    {"occupancy_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "If the sensor is triggered by the slightest movement, reduce the sensitivity, otherwise increase it (default: 50)", nullptr, 0, ExposeCategory::Config, 0, 2000},
    {"occupancy_level", ExposeType::Numeric, Access::State, nullptr, "Measured occupancy level", nullptr, 0, ExposeCategory::Diagnostic},
    {"occupancy_timeout", ExposeType::Numeric, Access::StateSet, "s", "Time in seconds after which occupancy is cleared after detecting it (default: 60)", nullptr, 0, ExposeCategory::Config, 0, 2000},
    {"noise", ExposeType::Numeric, Access::State, "dBA", "Measured noise level", nullptr, 0, ExposeCategory::Diagnostic},
    {"noise_detect_level", ExposeType::Numeric, Access::StateSet, "dBA", "The minimum noise level at which the detector will work (default: 50)", nullptr, 0, ExposeCategory::Config, 0, 150},
    {"noise_detected", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected noise", nullptr, 0},
    {"noise_timeout", ExposeType::Numeric, Access::StateSet, "s", "Time in seconds after which noise is cleared after detecting it (default: 60)", nullptr, 0, ExposeCategory::Config, 0, 2000},
    {"voc", ExposeType::Numeric, Access::State, "\xc2\xb5""g/m\xc2\xb3", "Measured VOC level", nullptr, 0},
    {"uart_baud_rate", ExposeType::Enum, Access::StateSet, nullptr, "UART baud rate", kEnum_v4_uart_baud_rate, 5, ExposeCategory::Config},
    { "state_indicator",   ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0 },
    // Diagnostic — sprutDevice manuSpec attrs.
    { "is_connected",      ExposeType::Binary,  Access::State,    nullptr, nullptr, nullptr, 0,
      ExposeCategory::Diagnostic },
};

constexpr BindingSpec kBindings_WB_MSW_ZIGBEE_v_4[] = {
    // Relay endpoints + indicator.
    { 1, 0x0006 },
    { 2, 0x0006 },
    { 3, 0x0006 },
    { 4, 0x0006 },
    // Sensor clusters (single endpoint).
    { 1, 0x0402 },  // msTemperatureMeasurement
    { 1, 0x0405 },  // msRelativeHumidity
    { 1, 0x0400 },  // msIlluminanceMeasurement (new in v.4)
    { 1, 0x0406 },  // msOccupancySensing
    { 1, 0x040D },  // msCO2
    { 1, 0x6601 },  // sprutVoc
    { 1, 0x6602 },  // sprutNoise
    { 1, 0x6680 },  // sprutDevice (isConnected, UartBaudRate)
};

// z2m `{default: 1, l1: 2, ...}`: the default endpoint (1) is unsuffixed. The map used to list {"default", 1}, which published every endpoint-1 key as `temperature_default`,
// `occupancy_default` ... (the exposes name them bare); access round 2026-12-14.
constexpr ::zhc::EndpointLabel kEndpoints_WB_MSW_ZIGBEE_v_4[] = { {"l1", 2}, {"l2", 3}, {"l3", 4}, {"indicator", 5} };

}  // namespace

extern const PreparedDefinition kDef_WB_MSW_ZIGBEE_v_4{
    .zigbee_models=kModels_WB_MSW_ZIGBEE_v_4, .zigbee_models_count=sizeof(kModels_WB_MSW_ZIGBEE_v_4)/sizeof(kModels_WB_MSW_ZIGBEE_v_4[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WB-MSW-ZIGBEE v.4", .vendor="Wirenboard",
    .meta=nullptr, .exposes=kExposes_WB_MSW_ZIGBEE_v_4,
    .exposes_count=sizeof(kExposes_WB_MSW_ZIGBEE_v_4)/sizeof(kExposes_WB_MSW_ZIGBEE_v_4[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WB_MSW_ZIGBEE_v_4, .from_zigbee_count=sizeof(kFz_WB_MSW_ZIGBEE_v_4)/sizeof(kFz_WB_MSW_ZIGBEE_v_4[0]),
    .to_zigbee=kTz_WB_MSW_ZIGBEE_v_4, .to_zigbee_count=sizeof(kTz_WB_MSW_ZIGBEE_v_4)/sizeof(kTz_WB_MSW_ZIGBEE_v_4[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_WB_MSW_ZIGBEE_v_4,
    .bindings_count=sizeof(kBindings_WB_MSW_ZIGBEE_v_4)/sizeof(kBindings_WB_MSW_ZIGBEE_v_4[0]),
    .endpoint_map       = kEndpoints_WB_MSW_ZIGBEE_v_4,
    .endpoint_map_count = sizeof(kEndpoints_WB_MSW_ZIGBEE_v_4)/sizeof(kEndpoints_WB_MSW_ZIGBEE_v_4[0]),
};

}  // namespace zhc::devices::wirenboard
