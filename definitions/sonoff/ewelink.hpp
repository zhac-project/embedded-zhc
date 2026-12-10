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

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/json_text.hpp"   // JsonSpan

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
inline constexpr ::zhc::generic::ZclWriteSpec kEwNetworkIndicatorSpec{"network_indicator", 0x0001, 0x10, 0, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
inline constexpr ::zhc::generic::ZclWriteSpec kEwTurboModeSpec{"turbo_mode", 0x0012, 0x29, 0, kEwTurboValues, sizeof(kEwTurboValues) / sizeof(kEwTurboValues[0]), ::zhc::generic::kZclWriteBinaryBool};
inline constexpr ::zhc::generic::ZclWriteSpec kEwDelayedState1Spec{"delayed_power_on_state_channel_1", 0x0014, 0x10, 0, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
inline constexpr ::zhc::generic::ZclWriteSpec kEwDelayedState2Spec{"delayed_power_on_state_channel_2", 0x0014, 0x10, 0, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
// 0.5 .. 3599.5 s in half seconds.
inline constexpr ::zhc::generic::ZclWriteSpec kEwDelayedTimeSpec{"delayed_power_on_time", 0x0015, 0x21, 0, nullptr, 0, 0, 2};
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

// ── Composite writers (hoisted from Son_W5_T2.cpp's anonymous namespace; S60ZBTPF / S60ZBTPG round) ──
// A written composite: the set value's JSON text (a leading text mark, as the hub keeps it, is skipped).
bool object_of(const Value& v, JsonSpan& o);
// One buffer for the kept objects the composite writers merge (inching, power protector, seasonal adjustment, valve
// alarm: the hub prints them in at most ~320 bytes). A kept text that does not fit counts as none (z2m's defaults) —
// W6-T7c3 review M4: 4 x 1 KB -> 384 B of .bss. Leased (W6-H2, review M8): a writer that finds it in use on another
// task refuses its write instead of sharing the bytes (the hub sends from one task today, so it never waits).
inline constexpr std::size_t kKeptCap = 384;
struct KeptBuf {
    char* p;
    KeptBuf();
    ~KeptBuf();
    KeptBuf(const KeptBuf&) = delete;
    KeptBuf& operator=(const KeptBuf&) = delete;
};
// The kept object of a composite key (z2m's meta.state[key]), parsed in `buf`.
bool kept_object(const RuntimeContext& ctx, const char* key, char* buf, std::size_t cap, JsonSpan& o);
// A composite member: the written object's, else the kept object's.
bool member_of(JsonSpan w, const JsonSpan* kept, const char* name, JsonSpan& v);
// Number(v) of a JSON number or numeric text; null, bools and other text are refused (house rule: z2m would coerce
// them to 0 / 1 / NaN).
bool json_num_of(JsonSpan v, double& d);

// ── inching_control_set (z2m sonoffExtend.inchingControlSet, Set) ──
// One object {inching_control ENABLE / DISABLE, inching_time 0.5 s steps up to max_time, inching_mode ON / OFF; a Bool
// for either word}. A field left out comes from the kept object (z2m keeps the object sent as its state), else z2m's
// default: enabled, ON, time 0. Other words, a time outside 0.5..max_time refused. protocolData 0x01, sub 0x17, code
// 0x1286, the record [01 17 07 80 mode channel t_lo t_hi 00 00 xor].
// per_channel (z2m endpointNames ["l1", "l2"]): the write's endpoint (RuntimeContext::tz_endpoint) names its
// endpoint_map label; the object's members and the kept object are then inching_control_<label> / inching_time_<label>
// / inching_mode_<label> / inching_control_set_<label>, and the record's channel byte is 1 for "l2" (else 0).
struct EwInchingCfg {
    double max_time;     // seconds
    bool   per_channel;
};
bool tz_ewelink_inching(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition& def,
                        RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n);
constexpr TzConverter ewelink_inching_tz(const EwInchingCfg* cfg) {
    return TzConverter{ .key = "inching_control_set", .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11,
                        .command_id = 0x01, .fn = tz_ewelink_inching, .user_config = cfg };
}
inline constexpr EwInchingCfg kEwInching{ 3599.5, false };       // z2m's default maxTime
inline constexpr EwInchingCfg kEwInchingMini{ 86399.5, false };  // inchingControlSet({}, 86399.5)
inline constexpr TzConverter kTzEwInching = ewelink_inching_tz(&kEwInching);
inline constexpr TzConverter kTzEwInchingMini = ewelink_inching_tz(&kEwInchingMini);
#define ZHC_EW_INCHING_EXPOSE(max) {"inching_control_set", ExposeType::String, Access::Set, nullptr, \
    "Inching: the switch turns off (on) by itself a set time after each turn on (off): {inching_control ENABLE / " \
    "DISABLE, inching_time 0.5-" max " s (0.5 s steps), inching_mode ON / OFF}", nullptr, 0, ExposeCategory::Config}

// ── overload_protection (z2m sonoffExtend.overloadProtection(powerMaxLimit, currentMaxLimit), STATE_SET) ──
// Attribute 0x7003 of 0xFC11, a CHAR_STR record [type, sub-length, flags, u32 LE values in mA / mV / mW]; z2m's
// object {enable_max_voltage, enable_min_current, enable_min_power, enable_min_voltage: ENABLE / DISABLE, max_current,
// max_power, max_voltage, min_current, min_power, min_voltage}. The decoder reads the attribute's own value (z2m's
// fixed raw-frame offset only fits a single-record read response). The writer sends the whole record (Write
// Attributes, default response requested, no manufacturer code) and asks for 0x7003 back.
struct EwOverloadLimits {
    double max_power_w;     // powerMaxLimit: the default of max_power and the bound the expose names
    double max_current_a;   // currentMaxLimit
};
bool fz_ewelink_overload(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                         RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tz_ewelink_overload(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition& def,
                         RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n);
inline constexpr FzConverter kFzEwOverload{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificWoolley",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ewelink_overload },
    .user_config       = nullptr,
};
constexpr TzConverter ewelink_overload_tz(const EwOverloadLimits* limits) {
    return TzConverter{ .key = "overload_protection", .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11,
                        .command_id = 0x02, .fn = tz_ewelink_overload, .user_config = limits };
}
inline constexpr EwOverloadLimits kEwOverloadS60F{ 4000, 17 };   // S60ZBTPF
inline constexpr EwOverloadLimits kEwOverloadS60G{ 3250, 14 };   // S60ZBTPG
inline constexpr TzConverter kTzEwOverloadS60F = ewelink_overload_tz(&kEwOverloadS60F);
inline constexpr TzConverter kTzEwOverloadS60G = ewelink_overload_tz(&kEwOverloadS60G);
// The expose: z2m's composite (ALL), its members and bounds in the description; max_w / max_a are the model's limits.
#define ZHC_EW_OVERLOAD_EXPOSE(max_w, max_a) {"overload_protection", ExposeType::String, Access::StateSet, nullptr, \
    "Over load protection, max power and max current are required,other is optional: {max_power 0.1-" max_w " W, " \
    "enable_min_power ENABLE / DISABLE, min_power 0.1-" max_w " W, enable_max_voltage ENABLE / DISABLE, " \
    "max_voltage 165-277 V, enable_min_voltage ENABLE / DISABLE, min_voltage 165-277 V, max_current 0.1-" max_a " A, " \
    "enable_min_current ENABLE / DISABLE, min_current 0.1-" max_a " A}", nullptr, 0}


// ── Battery sensors and buttons (lib/ewelink.ts ewelinkBattery / m.battery): configure reads ──
// setupConfigureForReporting(..., access STATE_GET) reads each battery attribute after its reporting is set up.
inline constexpr std::uint8_t kEwReadPct[]  = { 0x21, 0x00 };   // batteryPercentageRemaining
inline constexpr std::uint8_t kEwReadVolt[] = { 0x20, 0x00 };   // batteryVoltage
inline constexpr ConfigStep kEwReadPctStep{ ConfigStepOp::Read, 1, 0x0001, 0, 0, kEwReadPct, sizeof(kEwReadPct), 0, 0 };
inline constexpr ConfigStep kEwReadVoltStep{ ConfigStepOp::Read, 1, 0x0001, 0, 0, kEwReadVolt, sizeof(kEwReadVolt), 0, 0 };

// ── eWeLink tamper (SNZB-04P / SNZB-04PR2: m.binary 0xFC11 attribute 0x2000 UINT8, valueOn [true, 1], STATE_GET) ──
// Only a raw 1 is true. z2m reads it with manufacturer code 0x1286 (COOLKIT) on a GET; the configure read here carries
// the code too (as the SNZT-04P's), and a report with or without the code decodes.
inline constexpr ::zhc::generic::ZclAttrRow kEwTamperRows[] = {
    { 0x2000, "tamper", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool | ::zhc::generic::kZclAttrFlagBoolExact } };
inline constexpr ::zhc::generic::ZclAttrMap kEwTamperMap{ kEwTamperRows, 1 };
inline constexpr FzConverter kFzEwTamper = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kEwTamperMap);
inline constexpr std::uint8_t kEwReadTamper[] = { 0x00, 0x20 };
inline constexpr ConfigStep kEwReadTamperStep{ ConfigStepOp::Read, 1, 0xFC11, 0, 0, kEwReadTamper, sizeof(kEwReadTamper), 0, 0x1286 };

// ── illumination (SNZB-03P, SNZB-06P: m.enumLookup {dim: 0, bright: 1}, 0xFC11 attribute 0x2001 UINT8, STATE) ──
inline constexpr ::zhc::generic::ZclWriteLookup kEwIlluminationLookup[] = { {"dim", 0}, {"bright", 1} };
inline constexpr const char* kEwIlluminationValues[] = { "dim", "bright" };
inline constexpr ::zhc::generic::ZclAttrRow kEwIlluminationRows[] = {
    { 0x2001, "illumination", 1, kEwIlluminationLookup, sizeof(kEwIlluminationLookup) / sizeof(kEwIlluminationLookup[0]) } };
inline constexpr ::zhc::generic::ZclAttrMap kEwIlluminationMap{ kEwIlluminationRows, 1 };
inline constexpr FzConverter kFzEwIllumination = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kEwIlluminationMap);

}  // namespace zhc::sonoff
