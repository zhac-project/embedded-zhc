// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ZNGZDJ11LM roller shade controller.
// z2m-source: lumi.ts #ZNGZDJ11LM (lumi.curtain.aq2).
// z2m: lumi_basic (genBasic 0x0404 running), lumi_curtain_position,
// lumi_curtain_position_tilt, lumi_curtain_position_state (stop + position read-back).
// lumi_curtain_options (the `options` composite) not ported.
#include <iterator>

#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiCurtainPosition,
    &::zhc::lumi::kFzLumiCoverLift,
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiCurtainStop,
    &::zhc::lumi::kTzLumiCurtainState,
    &::zhc::lumi::kTzLumiCurtainPosition,
};
constexpr const char* kModels[] = { "lumi.curtain.aq2" };
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, ::zhc::lumi::kLumiCoverStates, std::size(::zhc::lumi::kLumiCoverStates)},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"running", ExposeType::Binary, Access::State, nullptr, "Whether the motor is moving or not", nullptr, 0},
};
constexpr WhiteLabel kWhiteLabels[] = { {"Aqara","SRSC-M01"} };
}  // namespace

extern const PreparedDefinition kDefZNGZDJ11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNGZDJ11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels,.white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
};
}  // namespace zhc::devices::lumi
