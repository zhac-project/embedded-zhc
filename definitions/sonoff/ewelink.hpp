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
// Bool keys). A write sends the whole bitmap, and an outlet the object leaves out is cleared: z2m's
// convertSet tests value[outlet] === "ENABLE" for each of the three (sonoff.ts:5204-5218) and writes 0
// for every other (2026-12-10, SONOFF + MiBoxer parity task 6; it used to keep the last reported bit).
// Device-wide keys (network_indicator, turbo_mode, device_work_mode, detach_relay_mode) belong in
// the definition's endpoint_skip_keys; the per-channel ones are suffixed by its endpoint_map.

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/attr_store.hpp"   // kStepFlagEveryEndpoint
#include "zhc/runtime/json_text.hpp"   // JsonSpan

namespace zhc::sonoff {

inline constexpr std::uint8_t kEwNetworkIndicator = 0x01;
inline constexpr std::uint8_t kEwTurboMode        = 0x02;
inline constexpr std::uint8_t kEwDelayedPowerOn   = 0x04;   // state per channel (0x0014) + time (0x0015)
inline constexpr std::uint8_t kEwExternalTrigger  = 0x08;
inline constexpr std::uint8_t kEwDeviceWorkMode   = 0x10;
inline constexpr std::uint8_t kEwDetachRelay      = 0x20;
// ZBMicro rf_turbo_mode: 0xFC11 0x0012 (radioPowerWithManuCode), only in frames carrying manufacturer code 0x1286; 0x14 is true.
inline constexpr std::uint8_t kEwRfTurboMode      = 0x40;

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
// externalSwitchTriggerMode's convertSet writes with defaultResponseOptions (sonoff.ts:5110): the write asks for a default response.
inline constexpr ::zhc::generic::ZclWriteSpec kEwTriggerModeSpec{ "external_trigger_mode", 0x0016, 0x20, 0,
                                                                   kEwTriggerModes,
                                                                   sizeof(kEwTriggerModes) / sizeof(kEwTriggerModes[0]),
                                                                   ::zhc::generic::kZclWriteFlagDefaultResponse };
inline constexpr TzConverter kTzEwNetworkIndicator =
    ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwNetworkIndicatorSpec);
inline constexpr TzConverter kTzEwTurboMode = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwTurboModeSpec);
inline constexpr TzConverter kTzEwDelayedState1 =
    ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwDelayedState1Spec);
inline constexpr TzConverter kTzEwDelayedState2 =
    ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwDelayedState2Spec);
inline constexpr TzConverter kTzEwDelayedTime = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwDelayedTimeSpec);
inline constexpr TzConverter kTzEwTriggerMode = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwTriggerModeSpec);

// ── Single-attribute rows of the one-relay devices (Task 6): plain keys, one attribute each ──
// m.binary delayed_power_on_state (0x0014 BOOLEAN) and m.numeric delayed_power_on_time (0x0015 UINT16, scale 2): ZBMINIR2, MINI-ZBDIM.
inline constexpr ::zhc::generic::ZclAttrRow kEwRowDelayedState{ 0x0014, "delayed_power_on_state", 1, nullptr, 0,
    ::zhc::generic::kZclAttrFlagBool | ::zhc::generic::kZclAttrFlagBoolExact };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowDelayedTime{ 0x0015, "delayed_power_on_time", 2 };
// ZBMINIR2 detach_relay_mode: a plain m.binary on detachRelayMode 0x0017 BOOLEAN (not the 0x0019 composite).
inline constexpr ::zhc::generic::ZclAttrRow kEwRowDetachBinary{ 0x0017, "detach_relay_mode", 1, nullptr, 0,
    ::zhc::generic::kZclAttrFlagBool | ::zhc::generic::kZclAttrFlagBoolExact };
// MINI-ZBRBS single_switch_mode: m.binary on singleSwitchMode 0x6038 BOOLEAN.
inline constexpr ::zhc::generic::ZclAttrRow kEwRowSingleSwitch{ 0x6038, "single_switch_mode", 1, nullptr, 0,
    ::zhc::generic::kZclAttrFlagBool | ::zhc::generic::kZclAttrFlagBoolExact };
// MINI-ZBRBS motor calibration: m.enumLookup over UINT8 0x5001 (ALL), 0x5012 and 0x5013 (STATE_GET).
inline constexpr ::zhc::generic::ZclWriteLookup kEwMotorActionLookup[] = {
    {"none", 0}, {"start_automatic", 2}, {"start_manual", 3}, {"clear", 4}, {"manual_2_fully_opened", 7}, {"manual_3_fully_closed", 8} };
inline constexpr ::zhc::generic::ZclWriteLookup kEwMotorStatusLookup[] = { {"Uncalibrated", 0}, {"Calibrated", 1} };
inline constexpr ::zhc::generic::ZclWriteLookup kEwMovingLookup[] = { {"stop", 0}, {"forward", 1}, {"reverse", 2} };
inline constexpr const char* kEwMotorActionValues[] = { "none", "start_automatic", "start_manual", "clear", "manual_2_fully_opened", "manual_3_fully_closed" };
inline constexpr const char* kEwMotorStatusValues[] = { "Uncalibrated", "Calibrated" };
inline constexpr const char* kEwMovingValues[] = { "stop", "forward", "reverse" };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowMotorAction{ 0x5001, "motor_travel_calibration_action", 1, kEwMotorActionLookup,
    sizeof(kEwMotorActionLookup) / sizeof(kEwMotorActionLookup[0]) };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowMotorStatus{ 0x5012, "motor_travel_calibration_status", 1, kEwMotorStatusLookup,
    sizeof(kEwMotorStatusLookup) / sizeof(kEwMotorStatusLookup[0]) };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowMoving{ 0x5013, "moving", 1, kEwMovingLookup, sizeof(kEwMovingLookup) / sizeof(kEwMovingLookup[0]) };

inline constexpr ::zhc::generic::ZclWriteSpec kEwDelayedStateSpec{"delayed_power_on_state", 0x0014, 0x10, 0, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
inline constexpr ::zhc::generic::ZclWriteSpec kEwDetachBinarySpec{"detach_relay_mode", 0x0017, 0x10, 0, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
inline constexpr ::zhc::generic::ZclWriteSpec kEwSingleSwitchSpec{"single_switch_mode", 0x6038, 0x10, 0, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
inline constexpr ::zhc::generic::ZclWriteSpec kEwMotorActionSpec{"motor_travel_calibration_action", 0x5001, 0x20, 0, kEwMotorActionLookup,
    sizeof(kEwMotorActionLookup) / sizeof(kEwMotorActionLookup[0])};
// ZBMicro rf_turbo_mode: radioPowerWithManuCode (0x0012 INT16) with manufacturer code 0x1286, written with manufacturerOptions
// (sonoff.ts:53: code 0x1286, default responses on): fc 0x04.
inline constexpr ::zhc::generic::ZclWriteSpec kEwRfTurboSpec{"rf_turbo_mode", 0x0012, 0x29, 0x1286, kEwTurboValues,
    sizeof(kEwTurboValues) / sizeof(kEwTurboValues[0]),
    ::zhc::generic::kZclWriteBinaryBool | ::zhc::generic::kZclWriteFlagDefaultResponse};
inline constexpr TzConverter kTzEwDelayedState = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwDelayedStateSpec);
inline constexpr TzConverter kTzEwDetachBinary = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwDetachBinarySpec);
inline constexpr TzConverter kTzEwSingleSwitch = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwSingleSwitchSpec);
inline constexpr TzConverter kTzEwMotorAction = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwMotorActionSpec);
inline constexpr TzConverter kTzEwRfTurbo = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwRfTurboSpec);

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
// externalSwitchTriggerMode's description (sonoff.ts:5073).
#define ZHC_EW_DESC_TRIGGER "External trigger mode, which can be one of edge, pulse, following(off), following(on). " \
    "The appropriate triggering mode can be selected according to the type of external switch to achieve a better use experience."
inline constexpr Expose kEwExposeExternalTrigger{ "external_trigger_mode", ExposeType::Enum, Access::StateSet, nullptr, ZHC_EW_DESC_TRIGGER,
                                                  kEwTriggerModeValues, sizeof(kEwTriggerModeValues) / sizeof(kEwTriggerModeValues[0]),
                                                  ExposeCategory::Config };
// m.binary delayed_power_on_state / m.numeric delayed_power_on_time (ZBMINIR2, MINI-ZBDIM): 0.5 .. 3599.5 s in half seconds.
inline constexpr Expose kEwExposeDelayedState{ "delayed_power_on_state", ExposeType::Binary, Access::StateSet, nullptr, "Delayed Power-on State",
                                               nullptr, 0, ExposeCategory::Config };
inline constexpr Expose kEwExposeDelayedTime{ "delayed_power_on_time", ExposeType::Numeric, Access::StateSet, "seconds", "Delayed Power-on time",
                                              nullptr, 0, ExposeCategory::Config, 5, 35995, 5, 1 };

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
inline constexpr EwInchingCfg kEwInchingChannels{ 3599.5, true };  // inchingControlSet({endpointNames: ["l1", "l2"]}): MINI-ZB2GS
inline constexpr TzConverter kTzEwInching = ewelink_inching_tz(&kEwInching);
inline constexpr TzConverter kTzEwInchingMini = ewelink_inching_tz(&kEwInchingMini);
inline constexpr TzConverter kTzEwInchingChannels = ewelink_inching_tz(&kEwInchingChannels);
// `sfx` is the endpoint suffix of a two-channel switch ("_l1"): z2m's withEndpoint suffixes the composite's features too, so the
// writer takes inching_control_l1 / inching_time_l1 / inching_mode_l1 and the description names them so.
#define ZHC_EW_INCHING_EXPOSE_SFX(name, max, sfx) {name, ExposeType::String, Access::Set, nullptr, \
    "Inching: the switch turns off (on) by itself a set time after each turn on (off): {inching_control" sfx " ENABLE / " \
    "DISABLE, inching_time" sfx " 0.5-" max " s (0.5 s steps), inching_mode" sfx " ON / OFF}", nullptr, 0, ExposeCategory::Config}
#define ZHC_EW_INCHING_EXPOSE_AS(name, max) ZHC_EW_INCHING_EXPOSE_SFX(name, max, "")
#define ZHC_EW_INCHING_EXPOSE(max) ZHC_EW_INCHING_EXPOSE_AS("inching_control_set", max)

// ── programmable_stepper_seq1..4 (z2m sonoffExtend.programmableStepperSequence, sonoff.ts:2544; MINI-ZB2GS) ──
// Attribute 0x0022 of 0xFC11, an ARRAY of UINT8: [0x01, length, count, then 8 bytes per sequence: (enable_stepper << 7) | (seq - 1),
// switch_outlet - 1, (enable_double_press << 7) | (interval >> 8), interval & 0xFF, four step bytes (enable_step 0x80 | relay_outlet_1
// 0x01 | relay_outlet_2 0x02)]. The report becomes one composite object per sequence it carries (z2m: attributeReport only); a write
// sends one sequence as the 11-byte record [0x01, 9, 1, ...]. z2m's convertSet does not look at the values; here switch_outlet must be
// 1..2 and double_press_interval 0..32767 (the expose bounds), the flags JSON Bools, a step left out is all clear (`?? {}`).
// The keys are device-wide: list them in the definition's endpoint_skip_keys.
bool fz_ewelink_stepper(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                        RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool tz_ewelink_stepper(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition& def,
                        RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n);
inline constexpr FzConverter kFzEwStepper{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificWoolley",
    .type_mask         = type_bit(MessageType::AttributeReport),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ewelink_stepper },
    .user_config       = nullptr,
};
#define ZHC_EW_STEPPER_TZ(n) TzConverter{ .key = "programmable_stepper_seq" n, .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11, \
                                          .command_id = 0x02, .fn = tz_ewelink_stepper, .user_config = nullptr }
inline constexpr TzConverter kTzEwStepper[4] = { ZHC_EW_STEPPER_TZ("1"), ZHC_EW_STEPPER_TZ("2"), ZHC_EW_STEPPER_TZ("3"), ZHC_EW_STEPPER_TZ("4") };
#undef ZHC_EW_STEPPER_TZ
#define ZHC_EW_STEPPER_EXPOSE(n) {"programmable_stepper_seq" n, ExposeType::String, Access::StateSet, nullptr, \
    "Configure programmable stepper sequence " n ". {enable_stepper, switch_outlet 1-2, enable_double_press, " \
    "double_press_interval 0-32767 ms, step_1..step_4: {enable_step, relay_outlet_1, relay_outlet_2}}", nullptr, 0, ExposeCategory::Config}
inline constexpr const char* kEwStepperKeys[] = { "programmable_stepper_seq1", "programmable_stepper_seq2", "programmable_stepper_seq3",
                                                  "programmable_stepper_seq4" };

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

// ── Temperature / humidity sensors: SNZB-02D / 02DR2 / 02P / 02LD / 02WD / 02B / 02M / 02UL and SS-Z2N (Task 5) ──
// One table of the 0xFC11 settings z2m gives them (sonoff.ts: m.numeric scale 100 over INT16 / UINT16, m.enumLookup over
// UINT16, no manufacturer code): a definition lists the rows, write converters and exposes it has. Decode is value / 100
// with no rounding (m.numeric without `precision`); a write is Math.round(value * 100), refused when it does not fit the
// attribute's type. Every one of them is `ALL` in z2m: readable, writable, and read at configure (ew_read below).
inline constexpr ::zhc::generic::ZclWriteLookup kEwUnitsLookup[] = { {"celsius", 0}, {"fahrenheit", 1} };
inline constexpr const char* kEwUnitsValues[] = { "celsius", "fahrenheit" };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowComfortTMax{ 0x0003, "comfort_temperature_max", 100 };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowComfortTMin{ 0x0004, "comfort_temperature_min", 100 };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowComfortHMin{ 0x0005, "comfort_humidity_min", 100 };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowComfortHMax{ 0x0006, "comfort_humidity_max", 100 };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowUnits{ 0x0007, "temperature_units", 1, kEwUnitsLookup, 2 };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowTempCal{ 0x2003, "temperature_calibration", 100 };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowHumCal{ 0x2004, "humidity_calibration", 100 };
inline constexpr ::zhc::generic::ZclAttrRow kEwRowPressCal{ 0x2007, "pressure_calibration", 100 };

inline constexpr ::zhc::generic::ZclWriteSpec kEwSpecComfortTMax{ "comfort_temperature_max", 0x0003, 0x29, 0, nullptr, 0, 0, 100 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwSpecComfortTMin{ "comfort_temperature_min", 0x0004, 0x29, 0, nullptr, 0, 0, 100 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwSpecComfortHMin{ "comfort_humidity_min", 0x0005, 0x21, 0, nullptr, 0, 0, 100 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwSpecComfortHMax{ "comfort_humidity_max", 0x0006, 0x21, 0, nullptr, 0, 0, 100 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwSpecUnits{ "temperature_units", 0x0007, 0x21, 0, kEwUnitsLookup, 2 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwSpecTempCal{ "temperature_calibration", 0x2003, 0x29, 0, nullptr, 0, 0, 100 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwSpecHumCal{ "humidity_calibration", 0x2004, 0x29, 0, nullptr, 0, 0, 100 };
inline constexpr ::zhc::generic::ZclWriteSpec kEwSpecPressCal{ "pressure_calibration", 0x2007, 0x29, 0, nullptr, 0, 0, 100 };

inline constexpr TzConverter kTzEwComfortTMax = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwSpecComfortTMax);
inline constexpr TzConverter kTzEwComfortTMin = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwSpecComfortTMin);
inline constexpr TzConverter kTzEwComfortHMin = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwSpecComfortHMin);
inline constexpr TzConverter kTzEwComfortHMax = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwSpecComfortHMax);
inline constexpr TzConverter kTzEwUnits = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwSpecUnits);
inline constexpr TzConverter kTzEwTempCal = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwSpecTempCal);
inline constexpr TzConverter kTzEwHumCal = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwSpecHumCal);
inline constexpr TzConverter kTzEwPressCal = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kEwSpecPressCal);

// A config expose of these (z2m: numeric ALL, category config, valueStep 0.1): bounds in °C / % / hPa, tenths as steps.
constexpr Expose ew_setting(const char* name, const char* unit, const char* description, double min, double max) {
    const auto tenths = [](double v) { return static_cast<std::int32_t>(v * 10 + (v < 0 ? -0.5 : 0.5)); };
    return Expose{ name, ExposeType::Numeric, Access::StateSet, unit, description, nullptr, 0, ExposeCategory::Config,
                   tenths(min), tenths(max), 1, 1 };
}
// The enum (z2m m.enumLookup {celsius: 0, fahrenheit: 1}, config).
inline constexpr Expose kEwUnitsExpose{ "temperature_units", ExposeType::Enum, Access::StateSet, nullptr,
    "The unit of the temperature displayed on the device screen. Note: wake up the device by pressing the button on the back "
    "before changing this value.", kEwUnitsValues, 2, ExposeCategory::Config };
inline constexpr Expose kEwDewPointExpose{ "dew_point", ExposeType::Numeric, Access::State, "°C", "Calculated dew point temperature",
                                           nullptr, 0 };
inline constexpr Expose kEwVpdExpose{ "vpd", ExposeType::Numeric, Access::State, "kPa", "Calculated vapor pressure deficit", nullptr, 0 };
// m.battery() / m.temperature() / m.humidity() exposes (modernExtend.ts:393 / 978 / 1020; the humidity one is z2m's
// {valueMin: 0, valueMax: 100} on SNZB-02B / 02M).
inline constexpr Expose kEwBatteryExpose{ "battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
                                          ExposeCategory::Diagnostic, 0, 100, 0 };
inline constexpr Expose kEwVoltageExpose{ "voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts",
                                          nullptr, 0, ExposeCategory::Diagnostic };
inline constexpr Expose kEwTemperatureExpose{ "temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value",
                                              nullptr, 0 };
inline constexpr Expose kEwHumidityExpose{ "humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0 };
inline constexpr Expose kEwHumidity100Expose{ "humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0,
                                              ExposeCategory::State, 0, 100, 0 };
// The words z2m repeats on these rows.
#define ZHC_EW_WAKE_BACK " Note: wake up the device by pressing the button on the back before changing this value."
// SNZB-02D / 02DR2 comfort rows (sonoff.ts:9380-9440).
#define ZHC_EW_DESC_TMIN_02D "Minimum temperature that is considered comfortable. The device will display \u2744\uFE0F when the temperature is lower than this value." ZHC_EW_WAKE_BACK
#define ZHC_EW_DESC_TMAX_02D "Maximum temperature that is considered comfortable. The device will display \U0001F525 when the temperature is higher than this value." ZHC_EW_WAKE_BACK
#define ZHC_EW_DESC_HMIN_02D "Minimum relative humidity that is considered comfortable. The device will display \u2600\uFE0F when the humidity is lower than this value." ZHC_EW_WAKE_BACK
#define ZHC_EW_DESC_HMAX_02D "Maximum relative humidity that is considered comfortable. The device will display \U0001F4A7 when the humidity is higher than this value." ZHC_EW_WAKE_BACK
inline constexpr const char* kEwDescTempCal = "Offset to add/subtract to the reported temperature";
inline constexpr const char* kEwDescHumCal = "Offset to add/subtract to the reported relative humidity";

// ── Decoders ──
// m.battery() without `voltage`: the percentage only (batteryPercentageRemaining / 2, 255 invalid); no voltage, no
// battery_low (its lowStatus is off). With voltage it is fz.battery's, kFzBattery.
bool fz_ewelink_battery_pct(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                            RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// SNZB-02 (fzLocal.SNZB02_temperature, sonoff.ts:1671; fz.humidity, fromZigbee.ts:498): the sensor sometimes reports
// strange values, so temperature is published only when -33 < t < 100 and humidity only when 0 <= h <= 100.
bool fz_ewelink_temperature_sane(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                                 RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool fz_ewelink_humidity_sane(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                              RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
// sonoffExtend.temperatureHumidityCalculatedValues (sonoff.ts:8228): dew_point (1 dp) and vpd (2 dp) from the frame's value
// and the other one the device published last (z2m: meta.state; here ctx.state_text: the hub's kept state). A frame without
// the other value, or with a kept text that is no number, calculates nothing; humidity <= 0 gives vpd only.
bool fz_ewelink_dew_temperature(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                                RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool fz_ewelink_dew_humidity(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                             RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
constexpr FzConverter ewelink_zcl_fz(const char* cluster, FromZigbeeFn fn) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = cluster,
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fn },
        .user_config       = nullptr,
    };
}
inline constexpr FzConverter kFzEwBatteryPct = ewelink_zcl_fz("genPowerCfg", fz_ewelink_battery_pct);
inline constexpr FzConverter kFzEwTemperatureSane = ewelink_zcl_fz("msTemperatureMeasurement", fz_ewelink_temperature_sane);
inline constexpr FzConverter kFzEwHumiditySane = ewelink_zcl_fz("msRelativeHumidity", fz_ewelink_humidity_sane);
inline constexpr FzConverter kFzEwDewTemperature = ewelink_zcl_fz("msTemperatureMeasurement", fz_ewelink_dew_temperature);
inline constexpr FzConverter kFzEwDewHumidity = ewelink_zcl_fz("msRelativeHumidity", fz_ewelink_dew_humidity);

// ── Shared helpers of the temperature / humidity sensors' composite writers ──
// The hub's kept text of a key (z2m: meta.state[key]); false when nothing is kept, or the text does not fit `cap`.
bool ew_kept_text(const RuntimeContext& ctx, const char* key, char* buf, std::size_t cap);
// The kept number: the text must spell a finite number as a whole (z2m: utils.isNumber(meta.state[key])).
bool ew_kept_number(const RuntimeContext& ctx, const char* key, double& d);
// Write Attributes of one ARRAY of UINT8 attribute (z2m {value: {elementType: UINT8, elements}, type: ARRAY}; the hub's
// decoder reads the same layout): fc 0x10 (no default response), tsn, 0x02, attribute, 0x48, element type 0x20, count, elements.
bool ew_array_write(std::span<std::uint8_t> out, std::size_t& n, std::uint16_t attr, const std::uint8_t* elements, std::size_t len);

// ── Configure reads ──
// setupConfigureForReporting reads every GET attribute (modernExtend.ts:237) in chunks of four; a step is one read of up to
// four attributes of one cluster on endpoint 1: `ew_read<0x0004, 0x0003>()` (0xFC11) or `ew_read<0x0000>(0x0402)`.
template <std::uint16_t... Ids>
inline constexpr std::array<std::uint8_t, 2 * sizeof...(Ids)> kEwAttrBytes = [] {
    constexpr std::uint16_t ids[] = { Ids... };
    std::array<std::uint8_t, 2 * sizeof...(Ids)> a{};
    for (std::size_t i = 0; i < sizeof...(Ids); ++i) {
        a[2 * i]     = static_cast<std::uint8_t>(ids[i] & 0xFF);
        a[2 * i + 1] = static_cast<std::uint8_t>(ids[i] >> 8);
    }
    return a;
}();
// `manu` is a manufacturer code (z2m's manufacturerOptions); `ep` 0 with kStepFlagEveryEndpoint reads on every endpoint that lists the
// cluster (z2m's getEndpointsWithCluster(device, cluster, "input")), `ew_read_every` below.
template <std::uint16_t... Ids>
constexpr ConfigStep ew_read(std::uint16_t cluster = 0xFC11, std::uint16_t manu = 0, std::uint8_t ep = 1, std::uint8_t flags = 0) {
    static_assert(sizeof...(Ids) >= 1 && sizeof...(Ids) <= 4, "z2m reads at most four attributes at a time");
    return ConfigStep{ ConfigStepOp::Read, ep, cluster, 0, flags, kEwAttrBytes<Ids...>.data(),
                       static_cast<std::uint8_t>(2 * sizeof...(Ids)), 0, manu };
}
template <std::uint16_t... Ids>
constexpr ConfigStep ew_read_every(std::uint16_t cluster = 0xFC11) { return ew_read<Ids...>(cluster, 0, 0, kStepFlagEveryEndpoint); }
inline constexpr ConfigStep kEwReadTempStep = ew_read<0x0000>(0x0402);       // m.temperature access STATE_GET
inline constexpr ConfigStep kEwReadHumStep  = ew_read<0x0000>(0x0405);       // m.humidity
inline constexpr ConfigStep kEwReadSoilStep = ew_read<0x0000>(0x0408);       // m.soilMoisture

// m.onOff() with configureReporting (modernExtend.ts:633-646): bind genOnOff, report onOff {MIN, MAX, 1} = {0, 65000, 1}
// (it runs after the definition's own configure, so it is the final entry on the device), read onOff, and with
// power_on_behavior read startUpOnOff too. The plain relays of Task 7 share these.
inline constexpr ReportingSpec kEwOnOffReport[] = { {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0} };
inline constexpr ConfigStep kEwOnOffReads[] = { ew_read<0x0000>(0x0006) };
inline constexpr ConfigStep kEwOnOffStartUpReads[] = { ew_read<0x0000, 0x4003>(0x0006) };

}  // namespace zhc::sonoff
