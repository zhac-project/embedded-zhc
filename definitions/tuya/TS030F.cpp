// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS030F smart blind controller (Lidl HG09648 Livarno roller blinds).
// z2m-source: tuya.ts #TS030F (:18925-18951)
//   extend [tuyaBase()]; fromZigbee [fz.cover_position_tilt (NOT coverInverted: position = 100 - lift, CLOSE at lift 100), tuya.fz.cover_options_2
//   (moesCalibrationTime / 100, tuyaMotorReversal)]; toZigbee [tz.cover_position_tilt (sends 100 - position), tz.cover_state, tzLocal.TS030F_border
//   (manuSpecificTuya3 0xE001 attribute 0xE001, enum8 {up 0, down 1, up_delete 2, down_delete 3}), tuya.tz.moes_cover_calibration (x 10),
//   tuya.tz.cover_reversal]; exposes cover (state + position), border (Set), calibration_time 0..100, motor_reversal.
//   configure: bind genPowerCfg + closuresWindowCovering, batteryPercentageRemaining report {1 h, MAX, 0} + read, currentPositionLiftPercentage report
//   {1 s, MAX, 1}, then tuyaBase's magic packet (the extend's configure runs after the definition's own).
// The registered definition was a v1 on / off stub (fz / tz genOnOff, one `state` Binary, bind genOnOff): the blind showed as a switch.
// z2m configures the battery report and decodes none (no m.battery, no expose): the hub binds and reports it as z2m does and decodes it, so the battery
// of this blind keeps showing (a bound genPowerCfg takes the hub supplement's own battery decode away).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// tzLocal.TS030F_border: entity.write(0xe001, {57345: {value, type: 0x30}}) (no state echo, no manufacturer code).
constexpr ::zhc::generic::ZclWriteLookup kBorderLut[] = { {"up", 0}, {"down", 1}, {"up_delete", 2}, {"down_delete", 3} };
constexpr ::zhc::generic::ZclWriteSpec kBorderSpec{"border", 0xE001, 0x30, 0, kBorderLut, sizeof(kBorderLut) / sizeof(kBorderLut[0])};
constexpr TzConverter kTzBorder = ::zhc::generic::zcl_write_tz("manuSpecificTuya3", 0xE001, &kBorderSpec);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m,
    &::zhc::tuya::kFzTuyaCoverOptions2,
    &::zhc::generic::kFzBattery,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzCoverPositionZ2m,
    &::zhc::generic::kTzCoverState,
    &kTzBorder,
    &::zhc::tuya::kTzTuyaCoverCalibrationTime,
    &::zhc::tuya::kTzTuyaCoverReversal,
};
constexpr const char* kModels[] = { "TS030F" };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kBorders[] = { "up", "down", "up_delete", "down_delete" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, sizeof(kCoverStates) / sizeof(kCoverStates[0]), ExposeCategory::State},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"border", ExposeType::Enum, Access::Set, nullptr, nullptr, kBorders, sizeof(kBorders) / sizeof(kBorders[0]), ExposeCategory::State},
    {"calibration_time", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"motor_reversal", ExposeType::Binary, Access::StateSet, nullptr,
     "Reverse the motor, resets all endpoints! Also the upper border after hardware initialisation. Be careful!After this you have to turn off and turn on "
     "the roller so that it can drive into the uppest position.", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
// reporting.bind(genPowerCfg, closuresWindowCovering); reporting.batteryPercentageRemaining {HOUR, MAX, 0}; reporting.currentPositionLiftPercentage {1 s, MAX, 1}.
constexpr BindingSpec kBindings[] = { {1, 0x0001}, {1, 0x0102} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0},
    {1, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0},
};
// reporting.batteryPercentageRemaining reads the attribute back; then the magic packet (tuyaBase's configure).
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0001, 0, 0, kReadBattery, sizeof(kReadBattery), 0 },
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
};
}

constexpr WhiteLabel kWhiteLabels_TS030F[] = {
    {"Lidl","HG09648"},
};
extern const PreparedDefinition kDefTS030F{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS030F",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS030F, .white_labels_count=sizeof(kWhiteLabels_TS030F)/sizeof(kWhiteLabels_TS030F[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps,.config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};
}
