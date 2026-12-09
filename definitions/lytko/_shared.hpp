// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Lytko thermostat converters (W6-T5b), from z2m v26.139.0 lytko.ts.
//
// Legacy L101Z-* (fzLocal / tzLocal): hvacThermostat 0x7700 sensor_type (enum8, sensorTypes index), 0x7701
// target_temp_first (bool), minSetpointDeadBand 0x0019 (×10); hvacUserInterfaceCfg keypadLockout, 0x7700 brightness /
// 0x7701 brightness_standby (enum8). Writes carry code 0x7777 (manufacturerOptions); decodes take the ids whatever
// the frame carries (z2m reads msg.data["30464"], no custom cluster there).
//
// L101Ze-* (lytkoExtend): custom hvacThermostat attributes occupiedSetback 0x0034 (uint8, scale 10, precision 1),
// lytkoSensor 0xFF00 (enum8) and lytkoTargetFirst 0xFF01 (bool) with code 0x7777, remoteSensing 0x001A (bitmap8);
// custom hvacUserInterfaceCfg brightnessActive 0xFF00 / brightnessStandby 0xFF01 (enum8, code 0x7777) and
// m.binary child_lock on keypadLockout. Herdsman resolves an attribute with a code only from a frame carrying that
// code, and takes the code for writes / reporting from the custom cluster: the maps of those rows are gated on 0x7777.
// Endpoint-named extends (endpointName / endpointNames "3" / "4") decode only frames from their endpoint.
//
// z2m-source: lytko.ts (fzLocal, tzLocal, lytkoExtend).
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/thermostat_extra.hpp"

namespace zhc::devices::lytko {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::zcl_write_tz;

#define ZHC_LYTKO_N(a) static_cast<std::uint8_t>(sizeof(a) / sizeof(a[0]))

inline constexpr std::uint16_t kManuLytko = 0x7777;   // Zcl.ManufacturerCode.CUSTOM_LYTKO

// ── legacy L101Z-* ──
inline constexpr ZclWriteLookup kLkSensorTypes[] = {   // lytko.ts sensorTypes (index on the wire)
    {"3.3", 0}, {"5", 1}, {"6.8", 2}, {"10", 3}, {"12", 4}, {"14.8", 5}, {"15", 6}, {"20", 7}, {"33", 8}, {"47", 9}};
inline constexpr ZclAttrRow kRowsLegacyThermostat[] = {
    {0x0019, "min_setpoint_deadband", 10},   // precisionRound(raw, 2) / 10
    {0x7700, "sensor_type", 1, kLkSensorTypes, ZHC_LYTKO_N(kLkSensorTypes)},
    {0x7701, "target_temp_first", 1, nullptr, 0, kZclAttrFlagBool},
};
inline constexpr ZclAttrMap kMapLegacyThermostat{kRowsLegacyThermostat,
                                                 ZHC_LYTKO_N(kRowsLegacyThermostat)};
inline constexpr FzConverter kFzLytkoThermostat = zcl_attr_fz("hvacThermostat", &kMapLegacyThermostat);
inline constexpr ZclAttrRow kRowsLegacyUi[] = {
    {0x0001, "keypad_lockout", 1, ::zhc::generic::kKeypadLockoutModes,
     ZHC_LYTKO_N(::zhc::generic::kKeypadLockoutModes)},
    {0x7700, "brightness"},
    {0x7701, "brightness_standby"},
};
inline constexpr ZclAttrMap kMapLegacyUi{kRowsLegacyUi, ZHC_LYTKO_N(kRowsLegacyUi)};
inline constexpr FzConverter kFzLytkoThermostatUi = zcl_attr_fz("hvacUserInterfaceCfg", &kMapLegacyUi);

inline constexpr ZclWriteSpec kSpecSensorType{"sensor_type", 0x7700, 0x30, kManuLytko, kLkSensorTypes, ZHC_LYTKO_N(kLkSensorTypes), ::zhc::generic::kZclWriteExact};
inline constexpr ZclWriteSpec kSpecTargetTempFirst{"target_temp_first", 0x7701, 0x10, kManuLytko, nullptr, 0, ::zhc::generic::kZclWriteRaw};
// Math.round(value * 10) into the int8 minSetpointDeadBand.
inline constexpr ZclWriteSpec kSpecMinSetpointDeadband{"min_setpoint_deadband", 0x0019, 0x28, 0, nullptr, 0, ::zhc::generic::kZclWriteParseFloatRound, 10, 10, 25};
inline constexpr ZclWriteSpec kSpecBrightness{"brightness", 0x7700, 0x30, kManuLytko, nullptr, 0};
inline constexpr ZclWriteSpec kSpecBrightnessStandby{"brightness_standby", 0x7701, 0x30, kManuLytko, nullptr, 0};
inline constexpr TzConverter kTzLytkoSensorType = zcl_write_tz("hvacThermostat", 0x0201, &kSpecSensorType);
inline constexpr TzConverter kTzLytkoTargetTempFirst = zcl_write_tz("hvacThermostat", 0x0201, &kSpecTargetTempFirst);
inline constexpr TzConverter kTzLytkoMinSetpointDeadband = zcl_write_tz("hvacThermostat", 0x0201, &kSpecMinSetpointDeadband);
inline constexpr TzConverter kTzLytkoBrightness = ::zhc::generic::type_range_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpecBrightness);
inline constexpr TzConverter kTzLytkoBrightnessStandby = ::zhc::generic::type_range_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpecBrightnessStandby);

// ── L101Ze-* (lytkoExtend) ──
inline constexpr ZclWriteLookup kLkSensorK[] = {
    {"3.3K", 0}, {"5.0K", 1}, {"6.8K", 2}, {"10.0K", 3}, {"12.0K", 4}, {"14.8K", 5}, {"15.0K", 6}, {"20.0K", 7},
    {"33.0K", 8}, {"47.0K", 9}};
inline constexpr ZclWriteLookup kLkRemoteSensing[] = {{"internally", 0}, {"remotely", 1}};
inline constexpr ZclWriteLookup kLkTargetFirst[] = {{"Target", 0}, {"Current", 1}};
inline constexpr ZclWriteLookup kLkChildLock[] = {{"lock", 1}, {"unlock", 0}};

// occupied_setback (+ remote_sensing on the models that have it), per thermostat endpoint.
inline constexpr ZclAttrRow kRowsSetback[] = {{0x0034, "occupied_setback", 10, nullptr, 0, 0, 1}};
inline constexpr ZclAttrRow kRowsSetbackRemote[] = {
    {0x0034, "occupied_setback", 10, nullptr, 0, 0, 1},
    {0x001A, "remote_sensing", 1, kLkRemoteSensing, ZHC_LYTKO_N(kLkRemoteSensing)},
};
inline constexpr ZclAttrMap kMapSetback{kRowsSetback, ZHC_LYTKO_N(kRowsSetback)};
inline constexpr ZclAttrMap kMapSetbackRemote{kRowsSetbackRemote, ZHC_LYTKO_N(kRowsSetbackRemote)};
inline constexpr FzConverter kFzLytkoSetbackEp3 = on_endpoint(zcl_attr_fz("hvacThermostat", &kMapSetback), 3);
inline constexpr FzConverter kFzLytkoSetbackEp4 = on_endpoint(zcl_attr_fz("hvacThermostat", &kMapSetback), 4);
inline constexpr FzConverter kFzLytkoSetbackRemoteEp3 = on_endpoint(zcl_attr_fz("hvacThermostat", &kMapSetbackRemote), 3);
inline constexpr FzConverter kFzLytkoSetbackRemoteEp4 = on_endpoint(zcl_attr_fz("hvacThermostat", &kMapSetbackRemote), 4);

// lytkoSensor (+ lytkoTargetFirst), code 0x7777, per thermostat endpoint. L101Ze-DBN names its target_first extends
// target_first_3 / target_first_4 (published as target_first_3_3 / target_first_4_4 once the endpoint is added).
inline constexpr ZclAttrRow kRowsSensor[] = {{0xFF00, "sensor_type", 1, kLkSensorK, ZHC_LYTKO_N(kLkSensorK)}};
inline constexpr ZclAttrRow kRowsSensorTarget[] = {
    {0xFF00, "sensor_type", 1, kLkSensorK, ZHC_LYTKO_N(kLkSensorK)},
    {0xFF01, "target_first", 1, kLkTargetFirst, ZHC_LYTKO_N(kLkTargetFirst)},
};
inline constexpr ZclAttrRow kRowsSensorTarget3[] = {
    {0xFF00, "sensor_type", 1, kLkSensorK, ZHC_LYTKO_N(kLkSensorK)},
    {0xFF01, "target_first_3", 1, kLkTargetFirst, ZHC_LYTKO_N(kLkTargetFirst)},
};
inline constexpr ZclAttrRow kRowsSensorTarget4[] = {
    {0xFF00, "sensor_type", 1, kLkSensorK, ZHC_LYTKO_N(kLkSensorK)},
    {0xFF01, "target_first_4", 1, kLkTargetFirst, ZHC_LYTKO_N(kLkTargetFirst)},
};
inline constexpr ZclAttrMap kMapSensor{kRowsSensor, ZHC_LYTKO_N(kRowsSensor), kManuLytko};
inline constexpr ZclAttrMap kMapSensorTarget{kRowsSensorTarget, ZHC_LYTKO_N(kRowsSensorTarget), kManuLytko};
inline constexpr ZclAttrMap kMapSensorTarget3{kRowsSensorTarget3, ZHC_LYTKO_N(kRowsSensorTarget3), kManuLytko};
inline constexpr ZclAttrMap kMapSensorTarget4{kRowsSensorTarget4, ZHC_LYTKO_N(kRowsSensorTarget4), kManuLytko};
inline constexpr FzConverter kFzLytkoSensorEp3 = on_endpoint(zcl_attr_fz("hvacThermostat", &kMapSensor), 3);
inline constexpr FzConverter kFzLytkoSensorEp4 = on_endpoint(zcl_attr_fz("hvacThermostat", &kMapSensor), 4);
inline constexpr FzConverter kFzLytkoSensorTargetEp3 = on_endpoint(zcl_attr_fz("hvacThermostat", &kMapSensorTarget), 3);
inline constexpr FzConverter kFzLytkoSensorTarget3Ep3 = on_endpoint(zcl_attr_fz("hvacThermostat", &kMapSensorTarget3), 3);
inline constexpr FzConverter kFzLytkoSensorTarget4Ep4 = on_endpoint(zcl_attr_fz("hvacThermostat", &kMapSensorTarget4), 4);

// child_lock (m.binary, any endpoint) and the display brightnesses (code 0x7777, any endpoint).
inline constexpr ZclAttrRow kRowsChildLock[] = {{0x0001, "child_lock", 1, nullptr, 0, kZclAttrFlagBool}};
inline constexpr ZclAttrMap kMapChildLock{kRowsChildLock, ZHC_LYTKO_N(kRowsChildLock)};
inline constexpr FzConverter kFzLytkoChildLock = zcl_attr_fz("hvacUserInterfaceCfg", &kMapChildLock);
inline constexpr ZclAttrRow kRowsUiBrightness[] = {{0xFF00, "brigness_Active"}, {0xFF01, "brigness_Standby"}};
inline constexpr ZclAttrMap kMapUiBrightness{kRowsUiBrightness, ZHC_LYTKO_N(kRowsUiBrightness), kManuLytko};
inline constexpr FzConverter kFzLytkoUiBrightness = zcl_attr_fz("hvacUserInterfaceCfg", &kMapUiBrightness);

inline constexpr ZclWriteSpec kSpecOccupiedSetback{"occupied_setback", 0x0034, 0x20, 0, nullptr, 0, 0, 10, 0, 255};
inline constexpr ZclWriteSpec kSpecRemoteSensing{"remote_sensing", 0x001A, 0x18, 0, kLkRemoteSensing, ZHC_LYTKO_N(kLkRemoteSensing)};
inline constexpr ZclWriteSpec kSpecSensorK{"sensor_type", 0xFF00, 0x30, kManuLytko, kLkSensorK, ZHC_LYTKO_N(kLkSensorK)};
inline constexpr ZclWriteSpec kSpecTargetFirst{"target_first", 0xFF01, 0x10, kManuLytko, kLkTargetFirst, ZHC_LYTKO_N(kLkTargetFirst)};
inline constexpr ZclWriteSpec kSpecTargetFirst3{"target_first_3", 0xFF01, 0x10, kManuLytko, kLkTargetFirst, ZHC_LYTKO_N(kLkTargetFirst)};
inline constexpr ZclWriteSpec kSpecTargetFirst4{"target_first_4", 0xFF01, 0x10, kManuLytko, kLkTargetFirst, ZHC_LYTKO_N(kLkTargetFirst)};
inline constexpr ZclWriteSpec kSpecChildLock{"child_lock", 0x0001, 0x30, 0, kLkChildLock, ZHC_LYTKO_N(kLkChildLock), ::zhc::generic::kZclWriteBinary};
inline constexpr ZclWriteSpec kSpecBrignessActive{"brigness_Active", 0xFF00, 0x30, kManuLytko, nullptr, 0};
inline constexpr ZclWriteSpec kSpecBrignessStandby{"brigness_Standby", 0xFF01, 0x30, kManuLytko, nullptr, 0};
inline constexpr TzConverter kTzLytkoOccupiedSetback = zcl_write_tz("hvacThermostat", 0x0201, &kSpecOccupiedSetback);
inline constexpr TzConverter kTzLytkoRemoteSensing = zcl_write_tz("hvacThermostat", 0x0201, &kSpecRemoteSensing);
inline constexpr TzConverter kTzLytkoSensorK = zcl_write_tz("hvacThermostat", 0x0201, &kSpecSensorK);
inline constexpr TzConverter kTzLytkoTargetFirst = zcl_write_tz("hvacThermostat", 0x0201, &kSpecTargetFirst);
inline constexpr TzConverter kTzLytkoTargetFirst3 = zcl_write_tz("hvacThermostat", 0x0201, &kSpecTargetFirst3);
inline constexpr TzConverter kTzLytkoTargetFirst4 = zcl_write_tz("hvacThermostat", 0x0201, &kSpecTargetFirst4);
inline constexpr TzConverter kTzLytkoChildLock = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpecChildLock);
inline constexpr TzConverter kTzLytkoBrignessActive = ::zhc::generic::type_range_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpecBrignessActive);
inline constexpr TzConverter kTzLytkoBrignessStandby = ::zhc::generic::type_range_write_tz("hvacUserInterfaceCfg", 0x0204, &kSpecBrignessStandby);

#undef ZHC_LYTKO_N

}  // namespace zhc::devices::lytko
