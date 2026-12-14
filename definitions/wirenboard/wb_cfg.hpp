// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Wiren Board WB-MSW-ZIGBEE settings: the ZCL attributes z2m (wirenboard.ts) reads and writes behind `noise_timeout`, `occupancy_timeout`, `occupancy_sensitivity`, `noise_detect_level`,
// `temperature_offset`, `co2_autocalibration` / `co2_manual_calibration`, `th_heater`, `uart_baud_rate`, `noise_threshold`, `status_led`: decode rows (`zcl_attr_fz`) and write specs
// (`zcl_write_tz`) of the generic ZCL attribute machinery. Access round 2026-12-14: they were exposed read-only and nothing decoded or wrote them.
//
// Two firmwares. WBMSW3 / WBMSW4 (Sprut.device): custom attributes on standard clusters and the custom clusters sprutNoise 0x6602 / sprutDevice 0x6600, manufacturer code 0x6666
// (Zcl.ManufacturerCode.CUSTOM_SPRUT_DEVICE = 26214): the attribute's own code (msOccupancySensing 0x6601, msTemperatureMeasurement 0x6600, msRelativeHumidity 0x6600, msCO2 0x6600 /
// 0x6601) or the cluster's (sprutNoise, sprutDevice), so a write of those carries it; the standard `pirOToUDelay` (msOccupancySensing 0x0010) does not. "WB-MSW-ZIGBEE v.4" (official
// firmware): attributes 0x1000.. of standard clusters, no manufacturer code.
// z2m's write paths (probed with its own converters, tests/test_parity_access_t10.inc): the number as is (the writer cuts a fraction, as herdsman), temperature_offset x 100 rounded
// (the v.3 converter does not round: 0.29 gives 28.999999999999996 and herdsman writes 28 — a slip not copied), a binary / enum as 0 / 1 (v.3 `indexOf` of a word z2m does not know
// writes -1: refused here), uart_baud_rate a word of the lookup as its number.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::wirenboard::cfg {

using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;

inline constexpr std::uint16_t kSprut = 0x6666;
inline constexpr std::uint8_t  kU16 = 0x21, kU32 = 0x23, kI16 = 0x29, kFloat = 0x39, kBool = 0x10;

inline constexpr ZclWriteLookup kOffOn[] = { {"OFF", 0}, {"ON", 1} };
inline constexpr ZclWriteLookup kBaud[]  = { {"9600", 9600}, {"19200", 19200}, {"38400", 38400}, {"57600", 57600}, {"115200", 115200} };

// ── Sprut firmware (WBMSW3 / WBMSW4) ──
// decode
inline constexpr ZclAttrRow kOccTimeoutRows[] = { {0x0010, "occupancy_timeout"} };                    // msOccupancySensing pirOToUDelay (standard)
inline constexpr ZclAttrRow kOccSensRows[]    = { {0x6601, "occupancy_sensitivity"} };                // msOccupancySensing sprutOccupancySensitivity
inline constexpr ZclAttrRow kNoiseRows[]      = { {0x6602, "noise_detect_level"}, {0x6603, "noise_timeout"} };   // sprutNoise noiseDetectLevel (float), noiseAfterDetectDelay
inline constexpr ZclAttrRow kCo2Rows[]        = { {0x6601, "co2_autocalibration", 1, kOffOn, 2}, {0x6600, "co2_manual_calibration", 1, kOffOn, 2} };   // msCO2 (v.3: enum words)
inline constexpr ZclAttrRow kHeaterEnumRows[] = { {0x6600, "th_heater", 1, kOffOn, 2} };              // msRelativeHumidity sprutHeater (v.3: enum words)
inline constexpr ZclAttrRow kHeaterBoolRows[] = { {0x6600, "th_heater", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool | ::zhc::generic::kZclAttrFlagBoolExact} };   // v.4: m.binary
inline constexpr ZclAttrRow kTempOffsetRows[] = { {0x6600, "temperature_offset", 100} };              // msTemperatureMeasurement sprutTemperatureOffset / 100 (v.4: m.numeric scale 100)
inline constexpr ZclAttrRow kUartRows[]       = { {0x6601, "uart_baud_rate", 1, kBaud, 5} };          // sprutDevice UartBaudRate (v.4)

inline constexpr ZclAttrMap kOccTimeoutMap{ kOccTimeoutRows, 1 };
inline constexpr ZclAttrMap kOccSensMap{ kOccSensRows, 1, kSprut };
inline constexpr ZclAttrMap kNoiseMap{ kNoiseRows, 2, kSprut };
inline constexpr ZclAttrMap kCo2Map{ kCo2Rows, 2, kSprut };
inline constexpr ZclAttrMap kHeaterEnumMap{ kHeaterEnumRows, 1, kSprut };
inline constexpr ZclAttrMap kHeaterBoolMap{ kHeaterBoolRows, 1, kSprut };
inline constexpr ZclAttrMap kTempOffsetMap{ kTempOffsetRows, 1, kSprut };
inline constexpr ZclAttrMap kUartMap{ kUartRows, 1, kSprut };

// write
inline constexpr ZclWriteSpec kNoiseTimeoutSpec{ "noise_timeout", 0x6603, kU16, kSprut, nullptr, 0, ::zhc::generic::kZclWriteNum };
inline constexpr ZclWriteSpec kNoiseDetectLevelSpec{ "noise_detect_level", 0x6602, kFloat, kSprut, nullptr, 0, ::zhc::generic::kZclWriteNum };
inline constexpr ZclWriteSpec kOccTimeoutSpec{ "occupancy_timeout", 0x0010, kU16, 0, nullptr, 0, ::zhc::generic::kZclWriteNum };
inline constexpr ZclWriteSpec kOccSensSpec{ "occupancy_sensitivity", 0x6601, kU16, kSprut, nullptr, 0, ::zhc::generic::kZclWriteNum };
inline constexpr ZclWriteSpec kTempOffsetSpec{ "temperature_offset", 0x6600, kI16, kSprut, nullptr, 0, ::zhc::generic::kZclWriteNum, 100 };
inline constexpr ZclWriteSpec kCo2AutoSpec{ "co2_autocalibration", 0x6601, kBool, kSprut, kOffOn, 2, ::zhc::generic::kZclWriteExact };
inline constexpr ZclWriteSpec kCo2ManualSpec{ "co2_manual_calibration", 0x6600, kBool, kSprut, kOffOn, 2, ::zhc::generic::kZclWriteExact };
inline constexpr ZclWriteSpec kHeaterEnumSpec{ "th_heater", 0x6600, kBool, kSprut, kOffOn, 2, ::zhc::generic::kZclWriteExact };
inline constexpr ZclWriteSpec kHeaterBoolSpec{ "th_heater", 0x6600, kBool, kSprut, nullptr, 0, ::zhc::generic::kZclWriteBinary };
inline constexpr ZclWriteSpec kUartSpec{ "uart_baud_rate", 0x6601, kU32, kSprut, kBaud, 5, ::zhc::generic::kZclWriteLookup };

// ── official firmware ("WB-MSW-ZIGBEE v.4"): no manufacturer code ──
inline constexpr ZclAttrRow kOfNoiseRows[]      = { {0x1001, "noise_threshold"}, {0x1002, "noise_timeout"} };          // genAnalogInput
inline constexpr ZclAttrRow kOfLedRows[]        = { {0x0055, "status_led", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool | ::zhc::generic::kZclAttrFlagBoolExact} };   // genBinaryOutput presentValue
inline constexpr ZclAttrRow kOfTempOffsetRows[] = { {0x1000, "temperature_offset", 100} };                             // msTemperatureMeasurement
inline constexpr ZclAttrRow kOfOccRows[]        = { {0x1001, "occupancy_sensitivity"}, {0x1002, "occupancy_timeout"} }; // msOccupancySensing
inline constexpr ZclAttrMap kOfNoiseMap{ kOfNoiseRows, 2 };
inline constexpr ZclAttrMap kOfLedMap{ kOfLedRows, 1 };
inline constexpr ZclAttrMap kOfTempOffsetMap{ kOfTempOffsetRows, 1 };
inline constexpr ZclAttrMap kOfOccMap{ kOfOccRows, 2 };

inline constexpr ZclWriteSpec kOfNoiseThresholdSpec{ "noise_threshold", 0x1001, kU16, 0, nullptr, 0, ::zhc::generic::kZclWriteNum };
inline constexpr ZclWriteSpec kOfNoiseTimeoutSpec{ "noise_timeout", 0x1002, kU16, 0, nullptr, 0, ::zhc::generic::kZclWriteNum };
inline constexpr ZclWriteSpec kOfLedSpec{ "status_led", 0x0055, kBool, 0, nullptr, 0, ::zhc::generic::kZclWriteBinary };
inline constexpr ZclWriteSpec kOfTempOffsetSpec{ "temperature_offset", 0x1000, kI16, 0, nullptr, 0, ::zhc::generic::kZclWriteNum, 100 };
inline constexpr ZclWriteSpec kOfOccSensSpec{ "occupancy_sensitivity", 0x1001, kU16, 0, nullptr, 0, ::zhc::generic::kZclWriteNum };
inline constexpr ZclWriteSpec kOfOccTimeoutSpec{ "occupancy_timeout", 0x1002, kU16, 0, nullptr, 0, ::zhc::generic::kZclWriteNum };

}  // namespace zhc::devices::wirenboard::cfg
