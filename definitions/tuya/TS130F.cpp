// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS130F curtain / blind switch (any manufacturer no other definition names).
// z2m-source: tuya.ts #TS130F (:7295-7388)
//   meta {coverInverted: true}; extend [tuyaBase(), addTuyaClosuresWindowCoveringCluster(), ts130fCoverSwitchType (tuyaCoverSwitchType, 0x8000)]
//   fromZigbee [TS130F_cover_position_tilt (fz.cover_position_tilt; position as reported, CLOSE at lift 0), tuya.fz.indicator_mode, tuya.fz.cover_options
//     (moving, calibration, motor_reversal, calibration_time / 10), tuya.fz.backlight_mode_off_on, tuya.fz.switch_type_curtain]
//   toZigbee [tz.cover_state, TS130F_cover_position_tilt (the value as given), tuya.tz.cover_calibration, tuya.tz.cover_reversal,
//     tuya.tz.backlight_indicator_mode_2 (backlight_mode, genOnOff 0x5000), tuya.tz.backlight_indicator_mode_1 (indicator_mode, genOnOff 0x8001),
//     tuya.tz.switch_type_curtain (manuSpecificTuya3 0xD030)]
//   configure: tuyaBase's magic packet, then the read of switch_type (closuresWindowCovering 0x8000); no bind, no report.
// The registered definition was a v1 on / off stub (fz / tz genOnOff, one `state` Binary, bind genOnOff): a curtain module was a plain switch.
// z2m's exposes are a function of the manufacturer (tuya.ts:7345-7388), a hub definition has one list: the superset is kept, so `switch_type_curtain` (z2m: only
// `_TZ3000_5iixzdo7`, Moes ZM-108-M, `_TZ3000_yruungrl`) is listed with its four words and `calibration_time` is writable (z2m lists it State for most
// manufacturers, ALL for four, and its tz writes it for all).
// Not ported: the calibration_to_open / _to_close and calibration_time_to_open / _to_close family of `_TZ3000_cet6ch1r` / `_TZ3000_5iixzdo7` (the second
// half is endpoint 2: fz splits moesCalibrationTime by endpoint, tz writes endpoint 2), and the stale-position fix of `_TZ3000_yruungrl` (Nous B4Z,
// fzLocal / tzLocal TS130F_cover_position_tilt, tuya.ts:1720, :2478: needs the start of the movement and a write-back of 0x0008). z2m options (invert_cover) are
// not offered by the hub (default off).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure: tuyaBase's magic packet (read on endpoint 1), then tuyaCoverSwitchType (m.enumLookup, GET access) reads closuresWindowCovering 0x8000.
constexpr std::uint8_t kSwitchTypeAttr[] = { 0x00, 0x80 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Read, 1, 0x0102, 0, 0, kSwitchTypeAttr, sizeof(kSwitchTypeAttr), 0 },
};
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2mInverted,   // meta.coverInverted
    &::zhc::tuya::kFzTuyaCoverOptions,
    &::zhc::tuya::kFzTuyaCoverSwitchType,
    &::zhc::tuya::kFzTuyaIndicatorMode,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaSwitchTypeCurtain,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzCoverPosition,                  // state + position, as given (coverInverted)
    &::zhc::tuya::kTzTuyaCoverCalibration,
    &::zhc::tuya::kTzTuyaCoverCalibrationTime,
    &::zhc::tuya::kTzTuyaCoverReversal,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    &::zhc::tuya::kTzTuyaCoverSwitchType,
    &::zhc::tuya::kTzTuyaSwitchTypeCurtain,
};
constexpr const char* kEnumState[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kEnumMoving[] = { "UP", "STOP", "DOWN" };
constexpr const char* kEnumIndicator[] = { "off", "off/on", "on/off", "on" };
constexpr const char* kEnumSwitchType[] = { "momentary", "toggle" };
constexpr const char* kEnumSwitchTypeCurtain[] = { "flip-switch", "sync-switch", "button-switch", "button2-switch" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnumState, sizeof(kEnumState) / sizeof(kEnumState[0]), ExposeCategory::State},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"moving", ExposeType::Enum, Access::State, nullptr, nullptr, kEnumMoving, sizeof(kEnumMoving) / sizeof(kEnumMoving[0]), ExposeCategory::State},
    {"motor_reversal", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State},
    {"calibration", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State},
    {"calibration_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnumIndicator, sizeof(kEnumIndicator) / sizeof(kEnumIndicator[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the installed switch", kEnumSwitchType, sizeof(kEnumSwitchType) / sizeof(kEnumSwitchType[0]), ExposeCategory::Config},
    {"switch_type_curtain", ExposeType::Enum, Access::StateSet, nullptr, "External switch type", kEnumSwitchTypeCurtain, sizeof(kEnumSwitchTypeCurtain) / sizeof(kEnumSwitchTypeCurtain[0]), ExposeCategory::Config},
};
constexpr const char* kModels[] = { "TS130F" };
}

static constexpr const auto& kWL_kDefTS130F = ::zhc::tuya::z2m_white_labels::kTS130F;
extern const PreparedDefinition kDefTS130F{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS130F",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWL_kDefTS130F, .white_labels_count=sizeof(kWL_kDefTS130F)/sizeof(kWL_kDefTS130F[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=kSteps,.config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};
}
