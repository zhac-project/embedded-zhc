// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ZNJLBL01LM — Roller shade driver E1 (lumi.curtain.acn002), which sat
// on the ZNCLDJ14LM stub until z2m v26.125.0 parity (#13479 / #13362):
//   * position: genAnalogOutput presentValue, read and written as float32;
//     OPEN / CLOSE write 100 / 0, STOP writes genMultistateOutput
//     presentValue = 2 and reads the position back (the shared lumi curtain
//     converters, W1-T5).
//   * motor_state / running: genMultistateOutput presentValue {0 closing,
//     1 opening, 2 stopped, 3 blocked}; once the motor stops the position is
//     read back (z2m lumiReadPositionOnReport("genMultistateOutput")).
//   * manuSpecificLumi: reverse_direction (0x0400), motor_speed (0x0408),
//     charging_status (0x0409), battery (0x040A, also heartbeat tag 101).
// Not ported: invert_cover, hand_open / limits_calibration (not exposed
// upstream). z2m publishes no optimistic position for this model; ZHAC's
// command path does.
// z2m-source: lumi.ts #ZNJLBL01LM.
#include "definitions/lumi/_shared.hpp"
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::lumi {
namespace {

constexpr std::uint16_t kLumiManu = 0x115F;

constexpr ::zhc::generic::ZclWriteLookup kSpeeds[] = { {"low", 0}, {"medium", 1}, {"high", 2} };
constexpr ::zhc::generic::ZclAttrRow kOptionRows[] = {
    { 0x0400, "reverse_direction", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool },
    { 0x0408, "motor_speed", 1, kSpeeds, 3 },
    { 0x0409, "charging_status", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool },
    { 0x040A, "battery" },
};
constexpr ::zhc::generic::ZclAttrMap kOptionMap{
    kOptionRows, sizeof(kOptionRows)/sizeof(kOptionRows[0]), kLumiManu };
constexpr FzConverter kFzOptions = ::zhc::generic::zcl_attr_fz("manuSpecificLumi", &kOptionMap);

constexpr ::zhc::generic::ZclWriteSpec kReverseSpec{"reverse_direction", 0x0400, 0x10, kLumiManu, nullptr, 0, ::zhc::generic::kZclWriteTruthy};
constexpr ::zhc::generic::ZclWriteSpec kSpeedSpec{ "motor_speed", 0x0408, 0x20, kLumiManu, kSpeeds, 3 };
constexpr TzConverter kTzReverse = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kReverseSpec);
constexpr TzConverter kTzSpeed   = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kSpeedSpec);

const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiCurtainPosition,
    &::zhc::lumi::kFzLumiCurtainStatus,
    &kFzOptions,
    &::zhc::lumi::kFzLumiHeartbeat,
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiCurtainStopMultistate, &::zhc::lumi::kTzLumiCurtainState,
    &::zhc::lumi::kTzLumiCurtainPosition, &kTzReverse, &kTzSpeed,
};
constexpr const char* kModels[] = { "lumi.curtain.acn002" };
constexpr WhiteLabel kWhiteLabels[] = { {"Aqara", "RSD-M01"} };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kMotorStates[] = { "closing", "opening", "stopped", "blocked" };
constexpr const char* kSpeedOpts[] = { "low", "medium", "high" };

constexpr Expose kExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"charging_status", ExposeType::Binary, Access::State, nullptr, "The current charging status.", nullptr, 0},
    {"reverse_direction", ExposeType::Binary, Access::StateSet, nullptr,
     "Whether the curtain direction is inverted", nullptr, 0},
    {"motor_state", ExposeType::Enum, Access::State, nullptr, "The current state of the motor.", kMotorStates, 4},
    {"running", ExposeType::Binary, Access::State, nullptr, "Whether the motor is moving or not", nullptr, 0},
    {"motor_speed", ExposeType::Enum, Access::StateSet, nullptr, "Controls the motor speed", kSpeedOpts, 3,
     ExposeCategory::Config},
};

// z2m configure reads the battery (0x040A).
constexpr std::uint8_t kReadBattery[] = { 0x0A, 0x04 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0, kLumiManu },
};

}  // namespace

extern const PreparedDefinition kDefZNJLBL01LM{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model="ZNJLBL01LM", .vendor="Aqara",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_override = 0x03,   // ZCL Basic 0x0007 = Battery (z2m device.powerSource)
};

}  // namespace zhc::devices::lumi
