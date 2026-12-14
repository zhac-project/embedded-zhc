// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Wirenboard WB-MSW-ZIGBEE v.4 (official firmware) multi sensor (z2m v26.76.0 parity).
// z2m-source: wirenboard.ts #WB-MSW-ZIGBEE_v.4_official
//             + converters/fromZigbee.ts fz.occupancy / fz.co2.
//
// New device (z2m v26.76.0). Distinct fingerprint from the existing
// #WB-MSW-ZIGBEE v.4 (zigbeeModel "WBMSW4", sprutDevice-based): the
// "official Wiren Board firmware" build reports zigbeeModel
// "WB-MSW-ZIGBEE v.4" over STANDARD clusters plus a few vendor-custom
// ones. Same porting stance as its sibling Wir_WB_MSW_ZIGBEE_v_4.cpp:
// the primary multi-sensor readings live on standard clusters and get
// real generic decoders; the settings on the vendor attributes decode and write
// (see below), the noise / VOC / device-info readings are listed only.
//
// Endpoints (m.deviceEndpoints, multiEndpointSkip:["occupancy"]):
//   default 1  — all sensors report here.
//   buzzer 2, heater 3, led_red 4, led_green 5 — on/off (cluster 0x0006).
//
// Decoded (standard clusters, generic converters):
//   msTemperatureMeasurement 0x0402 -> temperature   (kFzTemperature)
//   msRelativeHumidity       0x0405 -> humidity       (kFzHumidity)
//   msIlluminanceMeasurement 0x0400 -> illuminance    (kFzIlluminance)
//   msOccupancySensing       0x0406 -> occupancy      (kFzOccupancy)
//   msCO2                    0x040D -> co2            (kFzCO2)
//   genOnOff                 0x0006 -> state_* relays (kFzOnOff/kTzOnOff)
//
// Decoded and written since the access round 2026-12-14 (wirenboard/wb_cfg.hpp, the generic ZCL attribute decoder / writer, no manufacturer code):
//   genAnalogInput   0x000C — noise_threshold 0x1001 / noise_timeout 0x1002 (u16)
//   genBinaryOutput  0x0010 — status_led presentValue
//   msTemperatureMeasurement 0x0402 — temperature_offset 0x1000 (int16 / 100)
//   msOccupancySensing 0x0406 — occupancy_sensitivity 0x1001 / occupancy_timeout 0x1002 (u16)
// Shadow-only (listed, class C: no decoder): genAnalogInput noise_level / noise, genMultistateInput connectivity + device info,
//   occupancy_level, wbVoc 0x042e — voc.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/wirenboard/wb_cfg.hpp"

namespace zhc::devices::wirenboard {
namespace {

namespace g = ::zhc::generic;
namespace c = cfg;
constexpr FzConverter kFzNoise = g::zcl_attr_fz("genAnalogInput", &c::kOfNoiseMap);
constexpr FzConverter kFzLed = g::zcl_attr_fz("genBinaryOutput", &c::kOfLedMap);
constexpr FzConverter kFzTempOffset = g::zcl_attr_fz("msTemperatureMeasurement", &c::kOfTempOffsetMap);
constexpr FzConverter kFzOcc = g::zcl_attr_fz("msOccupancySensing", &c::kOfOccMap);
const FzConverter* const kFz_WB_MSW_ZIGBEE_v_4_official[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzIlluminance,
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzCO2,
    &kFzNoise,
    &kFzLed,
    &kFzTempOffset,
    &kFzOcc,
};
constexpr TzConverter kTzCfg_WB_MSW_ZIGBEE_v_4_official[] = {
    g::zcl_write_tz("genAnalogInput", 0x000C, &c::kOfNoiseThresholdSpec),
    g::zcl_write_tz("genAnalogInput", 0x000C, &c::kOfNoiseTimeoutSpec),
    g::zcl_write_tz("genBinaryOutput", 0x0010, &c::kOfLedSpec),
    g::zcl_write_tz("msTemperatureMeasurement", 0x0402, &c::kOfTempOffsetSpec),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &c::kOfOccSensSpec),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &c::kOfOccTimeoutSpec),
};
const TzConverter* const kTz_WB_MSW_ZIGBEE_v_4_official[] = {
    &::zhc::generic::kTzOnOff,
    &kTzCfg_WB_MSW_ZIGBEE_v_4_official[0],
    &kTzCfg_WB_MSW_ZIGBEE_v_4_official[1],
    &kTzCfg_WB_MSW_ZIGBEE_v_4_official[2],
    &kTzCfg_WB_MSW_ZIGBEE_v_4_official[3],
    &kTzCfg_WB_MSW_ZIGBEE_v_4_official[4],
    &kTzCfg_WB_MSW_ZIGBEE_v_4_official[5],
};

constexpr const char* kModels_WB_MSW_ZIGBEE_v_4_official[] = { "WB-MSW-ZIGBEE v.4" };

constexpr const char* kEnum_of_connectivity[] = { "offline", "online", "firmware_update", "component_update" };
constexpr Expose kExposes_WB_MSW_ZIGBEE_v_4_official[] = {
    {"state_buzzer", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"state_heater", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"state_led_red", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"state_led_green", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0},
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0},
    {"noise_level", ExposeType::Numeric, Access::State, "dBA", "Current noise level", nullptr, 0, ExposeCategory::Diagnostic},
    {"noise", ExposeType::Binary, Access::State, nullptr, "Noise detected", nullptr, 0},
    {"noise_threshold", ExposeType::Numeric, Access::StateSet, "dBA", "Noise detection threshold", nullptr, 0, ExposeCategory::Config, 0, 150},
    {"noise_timeout", ExposeType::Numeric, Access::StateSet, "s", "Time in seconds after which noise is cleared", nullptr, 0, ExposeCategory::Config, 0, 2000},
    {"status_led", ExposeType::Binary, Access::StateSet, nullptr, "Status LED control", nullptr, 0},
    {"connectivity", ExposeType::Enum, Access::State, nullptr, "Device connectivity state", kEnum_of_connectivity, 4, ExposeCategory::Diagnostic},
    {"modbus_slave_id", ExposeType::Numeric, Access::State, nullptr, "Device Modbus slave ID", nullptr, 0, ExposeCategory::Diagnostic},
    {"serial_number", ExposeType::Numeric, Access::State, nullptr, "Device serial number", nullptr, 0, ExposeCategory::Diagnostic},
    {"fw_version", ExposeType::String, Access::State, nullptr, "Device firmware version", nullptr, 0, ExposeCategory::Diagnostic},
    {"fw_signature", ExposeType::String, Access::State, nullptr, "Device firmware signature", nullptr, 0, ExposeCategory::Diagnostic},
    {"boot_version", ExposeType::String, Access::State, nullptr, "Device bootloader version", nullptr, 0, ExposeCategory::Diagnostic},
    {"component_version", ExposeType::String, Access::State, nullptr, "Device component firmware version", nullptr, 0, ExposeCategory::Diagnostic},
    {"component_signature", ExposeType::String, Access::State, nullptr, "Device component firmware signature", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Offset added to the raw temperature reading", nullptr, 0, ExposeCategory::Config, -100, 100, 1, 1},
    {"occupancy_level", ExposeType::Numeric, Access::State, nullptr, "Raw occupancy level reported by the sensor", nullptr, 0, ExposeCategory::Diagnostic},
    {"occupancy_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Occupancy detection sensitivity", nullptr, 0, ExposeCategory::Config, 0, 2000},
    {"occupancy_timeout", ExposeType::Numeric, Access::StateSet, "s", "Time in seconds after which occupancy is cleared", nullptr, 0, ExposeCategory::Config, 0, 2000},
    {"voc", ExposeType::Numeric, Access::State, "\xc2\xb5""g/m\xc2\xb3", "Measured VOC concentration", nullptr, 0},
};

constexpr BindingSpec kBindings_WB_MSW_ZIGBEE_v_4_official[] = {
    // On/off relay endpoints.
    { 2, 0x0006 },  // buzzer
    { 3, 0x0006 },  // heater
    { 4, 0x0006 },  // led_red
    { 5, 0x0006 },  // led_green
    // Sensor / custom clusters (single endpoint, firmware-driven reporting).
    { 1, 0x0400 },  // msIlluminanceMeasurement
    { 1, 0x0402 },  // msTemperatureMeasurement
    { 1, 0x0405 },  // msRelativeHumidity
    { 1, 0x0406 },  // msOccupancySensing
    { 1, 0x040D },  // msCO2
    { 1, 0x000C },  // genAnalogInput (noise)
    { 1, 0x0010 },  // genBinaryOutput (status_led)
    { 1, 0x0012 },  // genMultistateInput (device info)
    { 1, 0x042E },  // wbVoc
};

// z2m `{default: 1, buzzer: 2, ...}`: the default endpoint (1) is unsuffixed. The map used to list {"default", 1}, which published every endpoint-1 key as `temperature_default`,
// `occupancy_default` ... (the exposes name them bare); access round 2026-12-14.
constexpr ::zhc::EndpointLabel kEndpoints_WB_MSW_ZIGBEE_v_4_official[] = {
    {"buzzer", 2}, {"heater", 3}, {"led_red", 4}, {"led_green", 5}
};

}  // namespace

extern const PreparedDefinition kDef_WB_MSW_ZIGBEE_v_4_official{
    .zigbee_models=kModels_WB_MSW_ZIGBEE_v_4_official, .zigbee_models_count=sizeof(kModels_WB_MSW_ZIGBEE_v_4_official)/sizeof(kModels_WB_MSW_ZIGBEE_v_4_official[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WB-MSW-ZIGBEE_v.4_official", .vendor="Wirenboard",
    .meta=nullptr, .exposes=kExposes_WB_MSW_ZIGBEE_v_4_official,
    .exposes_count=sizeof(kExposes_WB_MSW_ZIGBEE_v_4_official)/sizeof(kExposes_WB_MSW_ZIGBEE_v_4_official[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WB_MSW_ZIGBEE_v_4_official, .from_zigbee_count=sizeof(kFz_WB_MSW_ZIGBEE_v_4_official)/sizeof(kFz_WB_MSW_ZIGBEE_v_4_official[0]),
    .to_zigbee=kTz_WB_MSW_ZIGBEE_v_4_official, .to_zigbee_count=sizeof(kTz_WB_MSW_ZIGBEE_v_4_official)/sizeof(kTz_WB_MSW_ZIGBEE_v_4_official[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_WB_MSW_ZIGBEE_v_4_official,
    .bindings_count=sizeof(kBindings_WB_MSW_ZIGBEE_v_4_official)/sizeof(kBindings_WB_MSW_ZIGBEE_v_4_official[0]),
    .endpoint_map       = kEndpoints_WB_MSW_ZIGBEE_v_4_official,
    .endpoint_map_count = sizeof(kEndpoints_WB_MSW_ZIGBEE_v_4_official)/sizeof(kEndpoints_WB_MSW_ZIGBEE_v_4_official[0]),
};

}  // namespace zhc::devices::wirenboard
