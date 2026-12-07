// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WXKG05LM wireless remote switch T1 (single rocker).
// z2m-source: lumi.ts #WXKG05LM (lumi.remote.b186acn03)
// lumi_action (genOnOff report {0, 1} → single), lumi_action_multistate (default
// actionLookup, no buttonLookup, re-sends dropped), fz.battery and lumi_specific
// (0x00F7 heartbeat). Split off WXKG15LM, which carried this zigbeeModel (W1-T3).
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
constexpr ::zhc::lumi::LumiOnOffActionOpts kOnOffAction{nullptr, 0, false};
constexpr FzConverter kFzOnOffAction{
    .family            = FrameFamily::Zcl,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::AttributeReport),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &::zhc::lumi::fz_lumi_onoff_action },
    .user_config       = &kOnOffAction,
};
const FzConverter* const kFz[] = {
    &kFzOnOffAction,
    &::zhc::lumi::kFzLumiSwitchAction,
    &::zhc::lumi::kFzLumiBatteryVoltage,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
};
constexpr const char* kModels[] = { "lumi.remote.b186acn03" };
}
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiSwitchActionsDefault,
     std::size(::zhc::lumi::kLumiSwitchActionsDefault)},
};
extern const PreparedDefinition kDefWXKG05LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "WXKG05LM", .vendor = "Xiaomi",
    .meta = nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = nullptr, .to_zigbee_count = 0,
    .configure = nullptr, .on_event = nullptr,
};
}
