// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ZNCLDJ12LM curtain controller B1.
// z2m-source: lumi.ts #ZNCLDJ12LM (lumi.curtain.hagl04).
// z2m: lumi_basic (battery = MI tag 101), lumi_curtain_position (attribute reports of
// 0 / 2 dropped, every report read back: lumiReadPositionOnReport("genAnalogOutput")),
// lumi_curtain_position_tilt, lumi_curtain_status (genMultistateOutput),
// lumi_curtain_position_state (stop + position read-back). lumi_curtain_options (the
// `options` composite, three genBasic writes) not ported.
#include <iterator>

#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasicVoltage,   // lumi_basic: tag 1 voltage only (no meta.battery)
    &::zhc::lumi::kFzLumiCurtainPosition,
    &::zhc::lumi::kFzLumiCoverLift,
    &::zhc::lumi::kFzLumiCurtainStatus,
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiCurtainStop,
    &::zhc::lumi::kTzLumiCurtainState,
    &::zhc::lumi::kTzLumiCurtainPosition,
};
constexpr const char* kModels[] = { "lumi.curtain.hagl04" };
constexpr const char* kMotorStates[] = { "closing", "opening", "stopped" };
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, ::zhc::lumi::kLumiCoverStates, std::size(::zhc::lumi::kLumiCoverStates)},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"running", ExposeType::Binary, Access::State, nullptr, "Whether the motor is moving or not", nullptr, 0},
    {"motor_state", ExposeType::Enum, Access::State, nullptr, "The current state of the motor.", kMotorStates, std::size(kMotorStates)},
};
}  // namespace

extern const PreparedDefinition kDefZNCLDJ12LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNCLDJ12LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
};
}  // namespace zhc::devices::lumi
