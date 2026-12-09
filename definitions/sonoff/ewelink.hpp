// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// SONOFF eWeLink custom cluster 0xFC11 (z2m sonoffExtend.addCustomClusterEwelink; the hub names
// 0xFC11 "manuSpecificWoolley") — the relay settings of the multi-channel switches.
//
// z2m-source: sonoff.ts — m.binary network_indicator (networkLed 0x0001 BOOLEAN), turbo_mode
// (radioPower 0x0012 INT16, on 0x14 / off 0x09), delayed_power_on_state_channel_N (0x0014 BOOLEAN,
// endpointName lN), m.numeric delayed_power_on_time (0x0015 UINT16, scale 2),
// sonoffExtend.externalSwitchTriggerMode (externalTriggerMode 0x0016 UINT8: edge 0, pulse 1,
// following(off) 2, following(on) 130; unknown values read as edge), m.enumLookup device_work_mode
// (deviceWorkMode 0x0018 UINT8) and sonoffExtend.detachRelayModeControl (detachRelayMode2 0x0019
// BITMAP8, bit N-1 = outlet N).
//
// One decoder per definition, its features picked by an EwelinkCfg. z2m's composite
// detach_relay_mode is one object {detach_relay_outlet1..3: ENABLE / DISABLE} (W6-T7c3; was flat
// Bool keys). A write sends the whole bitmap: an outlet the object leaves out keeps the last bitmap
// the device reported or the hub wrote (DeviceRuntimeState::scratch[0], lost on restart), 0 before
// any — z2m's own value for an outlet its composite leaves out (it reads nothing first).
// Device-wide keys (network_indicator, turbo_mode, device_work_mode, detach_relay_mode) belong in
// the definition's endpoint_skip_keys; the per-channel ones are suffixed by its endpoint_map.

#include <cstdint>

#include "definitions/_generic/_shared.hpp"

namespace zhc::sonoff {

inline constexpr std::uint8_t kEwNetworkIndicator = 0x01;
inline constexpr std::uint8_t kEwTurboMode        = 0x02;
inline constexpr std::uint8_t kEwDelayedPowerOn   = 0x04;   // state per channel (0x0014) + time (0x0015)
inline constexpr std::uint8_t kEwExternalTrigger  = 0x08;
inline constexpr std::uint8_t kEwDeviceWorkMode   = 0x10;
inline constexpr std::uint8_t kEwDetachRelay      = 0x20;

struct EwelinkCfg { std::uint8_t features; };

bool fz_ewelink_switch(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                       RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

constexpr FzConverter ewelink_fz(const EwelinkCfg* cfg) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "manuSpecificWoolley",
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fz_ewelink_switch },
        .user_config       = cfg,
    };
}

inline constexpr EwelinkCfg kEwZbm5{ kEwNetworkIndicator | kEwDeviceWorkMode | kEwDetachRelay };
inline constexpr EwelinkCfg kEwMiniZb2gs{ kEwNetworkIndicator | kEwTurboMode | kEwDelayedPowerOn | kEwExternalTrigger |
                                          kEwDetachRelay };
inline constexpr EwelinkCfg kEwMiniZb2gsL{ kEwDelayedPowerOn | kEwExternalTrigger | kEwDetachRelay };
inline constexpr FzConverter kFzEwelinkZbm5 = ewelink_fz(&kEwZbm5);
inline constexpr FzConverter kFzEwelinkMiniZb2gs = ewelink_fz(&kEwMiniZb2gs);
inline constexpr FzConverter kFzEwelinkMiniZb2gsL = ewelink_fz(&kEwMiniZb2gsL);

// Writes (z2m m.binary / m.numeric / externalSwitchTriggerMode tz).
inline constexpr ::zhc::generic::ZclWriteLookup kEwTurboValues[] = { {"true", 0x14}, {"false", 0x09} };
inline constexpr ::zhc::generic::ZclWriteLookup kEwTriggerModes[] = {
    {"edge", 0}, {"pulse", 1}, {"following(off)", 2}, {"following(on)", 130} };
inline constexpr ::zhc::generic::ZclWriteSpec kEwNetworkIndicatorSpec{ "network_indicator", 0x0001, 0x10, 0, nullptr, 0 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwTurboModeSpec{ "turbo_mode", 0x0012, 0x29, 0, kEwTurboValues,
                                                                sizeof(kEwTurboValues) / sizeof(kEwTurboValues[0]) };
inline constexpr ::zhc::generic::ZclWriteSpec kEwDelayedState1Spec{ "delayed_power_on_state_channel_1", 0x0014, 0x10, 0,
                                                                     nullptr, 0 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwDelayedState2Spec{ "delayed_power_on_state_channel_2", 0x0014, 0x10, 0,
                                                                     nullptr, 0 };
// 0.5 .. 3599.5 s in half seconds.
inline constexpr ::zhc::generic::ZclWriteSpec kEwDelayedTimeSpec{ "delayed_power_on_time", 0x0015, 0x21, 0, nullptr, 0,
                                                                   0, 2, 1, 7199 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwTriggerModeSpec{ "external_trigger_mode", 0x0016, 0x20, 0,
                                                                   kEwTriggerModes,
                                                                   sizeof(kEwTriggerModes) / sizeof(kEwTriggerModes[0]) };
inline constexpr TzConverter kTzEwNetworkIndicator =
    ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwNetworkIndicatorSpec);
inline constexpr TzConverter kTzEwTurboMode = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwTurboModeSpec);
inline constexpr TzConverter kTzEwDelayedState1 =
    ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwDelayedState1Spec);
inline constexpr TzConverter kTzEwDelayedState2 =
    ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwDelayedState2Spec);
inline constexpr TzConverter kTzEwDelayedTime = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwDelayedTimeSpec);
inline constexpr TzConverter kTzEwTriggerMode = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwTriggerModeSpec);

// detach_relay_mode {detach_relay_outlet1..3: ENABLE / DISABLE or a Bool}: detachRelayMode2 0x0019
// BITMAP8 (bit N-1 = outlet N, as z2m whatever the relay count), written whole with default responses
// on (z2m defaultResponseOptions). Other words, arrays and plain text are refused.
bool tz_ewelink_detach(std::string_view key, const Value& input, const TzConverter& self,
                       const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out_frame,
                       std::size_t& out_size);
inline constexpr TzConverter kTzEwDetach{ .key = "detach_relay_mode", .cluster = "manuSpecificWoolley",
                                          .cluster_id = 0xFC11, .command_id = 0x02, .fn = tz_ewelink_detach,
                                          .user_config = nullptr };
// The detach_relay_mode expose (z2m: composite, ALL, config; the outlets it names in its description).
#define ZHC_EW_DETACH_EXPOSE(outlets) {"detach_relay_mode", ExposeType::String, Access::StateSet, nullptr, \
    "Relay separation mode: {" outlets ": ENABLE / DISABLE}", nullptr, 0, ExposeCategory::Config}

// Expose value lists.
inline constexpr const char* kEwTriggerModeValues[] = { "edge", "pulse", "following(off)", "following(on)" };
inline constexpr const char* kEwDeviceWorkModeValues[] = { "Zigbee end device", "Zigbee router" };

}  // namespace zhc::sonoff
