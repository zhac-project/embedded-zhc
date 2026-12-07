// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ZNCLDJ14LM curtain controller C2.
// z2m-source: lumi.ts #ZNCLDJ14LM (lumi.curtain.hagl07).
// z2m: lumi_basic, lumi_curtain_position, lumi_curtain_status, lumi_curtain_options
// (0xFCC0 curtainHandOpen 0x0401 inverted, curtainReverse 0x0400);
// lumi_curtain_position_state (stop = genMultistateOutput presentValue 2, position read
// back), lumi_curtain_hand_open, lumi_curtain_reverse. limits_calibration is a z2m
// option here (not exposed): not ported.
// lumi.curtain.acn002 is ZNJLBL01LM (its own def since z2m v26.125.0 parity).
#include <iterator>

#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiCurtainPosition,
    &::zhc::lumi::kFzLumiCurtainStatus,
    &::zhc::lumi::kFzLumiSettingRead,
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiCurtainStopMultistate,
    &::zhc::lumi::kTzLumiCurtainState,
    &::zhc::lumi::kTzLumiCurtainPosition,
    &::zhc::lumi::kTzLumiCurtainHandOpen,
    &::zhc::lumi::kTzLumiCurtainReverse,
};
constexpr const char* kModels[] = { "lumi.curtain.hagl07" };
constexpr const char* kMotorStates[] = { "closing", "opening", "stopped" };
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, ::zhc::lumi::kLumiCoverStates, std::size(::zhc::lumi::kLumiCoverStates)},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"reverse_direction", ExposeType::Binary, Access::StateSet, nullptr, "Whether the curtain direction is inverted", nullptr, 0},
    {"hand_open", ExposeType::Binary, Access::StateSet, nullptr, "Pulling curtains by hand starts the motor", nullptr, 0},
    {"running", ExposeType::Binary, Access::State, nullptr, "Whether the motor is moving or not", nullptr, 0},
    {"motor_state", ExposeType::Enum, Access::State, nullptr, "The current state of the motor.", kMotorStates, std::size(kMotorStates)},
};
}  // namespace

extern const PreparedDefinition kDefZNCLDJ14LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNCLDJ14LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
};
}  // namespace zhc::devices::lumi
