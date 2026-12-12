// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_nj7sfid2).
// z2m-source: tuya.ts #TS0601_smart_scene_knob
// Edited by hand for z2m parity (Tuya round 2026-12-11); the generator is retired.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "zhc/runtime/state_only.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <span>
#include <string_view>
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_nj7sfid2[] = {
    ::zhc::tuya::dp::static_label(1, "action", "scene_1"),
    ::zhc::tuya::dp::static_label(2, "action", "scene_2"),
    ::zhc::tuya::dp::static_label(3, "action", "scene_3"),
    ::zhc::tuya::dp::static_label(4, "action", "scene_4"),
    { 52, "binding_confirmation", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "binding_config", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_nj7sfid2{ kEntries__TZE284_nj7sfid2, 6 };
constexpr FzConverter kFzDp__TZE284_nj7sfid2{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZE284_nj7sfid2,
};
const FzConverter* const kFz__TZE284_nj7sfid2[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_nj7sfid2,
};
constexpr TzConverter kTzDp__TZE284_nj7sfid2{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_nj7sfid2,
};
// z2m tzLocal.TS0601_smart_scene_knob_bind_all (tuya.ts:1606-1639, bindSlotTS0601SmartSceneKnob :596-606): four Raw DP102 writes, one per slot 1..4, 500 ms
// apart, transaction number 0x10 + slot - 1, payload [0x01, 0x01, mode, 12-byte name "<Scene|Light|Curtain> <slot>" (zero padded), 4-byte suffix: ff ff ff ff
// with the slot number at index slot - 1]. Frame 0 is slot 1, frames 1..3 the others (tz_frames_after = 3, tz_gap_ms = 500 before each of them).
// The value written is not read (z2m: any). z2m's extra state `assignment_status` = waiting_button_1 after a light / curtain bind is not published (the
// hub keeps the written key only).
bool tz_knob_bind_all(std::string_view, const Value&, const TzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                      std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    constexpr std::size_t kPayload = 3 + 12 + 4, kTotal = 3 + 2 + 4 + kPayload;
    if (!self.user_config || out.size() < kTotal || ctx.tz_frame > 3) return false;
    const std::uint8_t mode = *static_cast<const std::uint8_t*>(self.user_config);
    const std::uint8_t slot = static_cast<std::uint8_t>(ctx.tz_frame + 1);
    const char* mode_name = mode == 0x01 ? "Scene" : mode == 0x03 ? "Light" : "Curtain";
    char name[13] = {};
    std::snprintf(name, sizeof name, "%s %u", mode_name, static_cast<unsigned>(slot));
    std::memset(out.data(), 0, kTotal);
    out[0] = 0x01;                                    // fc: cluster-specific c -> s
    out[1] = 0x00;                                    // tsn: the platform patches
    out[2] = 0x00;                                    // cmd: setData
    out[3] = 0x00;                                    // status
    out[4] = static_cast<std::uint8_t>(0x10 + (slot - 1));   // z2m seq
    out[5] = 102;                                     // dp
    out[6] = 0x00;                                    // type raw
    out[7] = 0x00; out[8] = static_cast<std::uint8_t>(kPayload);
    out[9] = 0x01; out[10] = 0x01; out[11] = mode;
    std::memcpy(out.data() + 12, name, std::strlen(name));   // 12-byte name field, zero padded (the names are at most 9 bytes)
    for (int i = 0; i < 4; ++i) out[24 + i] = 0xFF;
    out[24 + (slot - 1)] = slot;
    out_size = kTotal;
    if (ctx.tz_frame == 0) ctx.tz_frames_after = 3;
    if (ctx.tz_frame > 0) ctx.tz_gap_ms = 500;
    return true;
}
constexpr std::uint8_t kModeScene = 0x01, kModeLight = 0x03, kModeCurtain = 0x04;
constexpr TzConverter kTzBindScene{ .key = "bind_all_scene", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_knob_bind_all, .user_config = &kModeScene };
constexpr TzConverter kTzBindLight{ .key = "bind_all_light", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_knob_bind_all, .user_config = &kModeLight };
constexpr TzConverter kTzBindCurtain{ .key = "bind_all_curtain", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_knob_bind_all, .user_config = &kModeCurtain };
// z2m assign_button_1 (tuya.ts:1640-1647): a state-only write (assignment_status = waiting_button_1); set_base_group_id (:1648-1659): base_group_id 1..65000
// (anything else is dropped without an error), state only.
bool tz_knob_state_only(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                        std::span<std::uint8_t>, std::size_t& out_size) {
    if (key == "set_base_group_id") {
        std::int64_t n = 0;
        if (in.type == ValueType::Int) n = in.i;
        else if (in.type == ValueType::Uint && in.u <= 65000) n = static_cast<std::int64_t>(in.u);
        else if (in.type == ValueType::Float) n = static_cast<std::int64_t>(in.f);
        else if (in.type == ValueType::StringRef && in.str) n = std::strtol(in.str, nullptr, 10);
        else return false;
        if (n < 1 || n > 65000) return false;
    }
    return ::zhc::state_only(out_size);
}
constexpr TzConverter kTzAssign{ .key = "assign_button_1", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_knob_state_only };
constexpr TzConverter kTzBaseGroup{ .key = "set_base_group_id", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_knob_state_only };
const TzConverter* const kTz__TZE284_nj7sfid2[] = { &kTzBindScene, &kTzBindLight, &kTzBindCurtain, &kTzAssign, &kTzBaseGroup, &kTzDp__TZE284_nj7sfid2 };
constexpr const char* kM__TZE284_nj7sfid2[] = { "TS0601" };
constexpr const char* kN__TZE284_nj7sfid2[] = { "_TZE284_nj7sfid2" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_nj7sfid2_3[] = {"unassigned", "waiting_button_1", "ready"};
constexpr const char* kAutoOpts__TZE284_nj7sfid2_7[] = {"bind"};
constexpr const char* kAutoOpts__TZE284_nj7sfid2_8[] = {"bind"};
constexpr const char* kAutoOpts__TZE284_nj7sfid2_9[] = {"bind"};
constexpr const char* kAutoOpts__TZE284_nj7sfid2_10[] = {"assign"};
constexpr const char* kAutoOpts__TZE284_nj7sfid2_12[] = {"scene_1", "scene_2", "scene_3", "scene_4", "light_1_on", "light_1_off", "light_1_brightness_up", "light_1_brightness_down", "light_1_colortemp_up", "light_1_colortemp_down", "light_2_on", "light_2_off", "light_2_brightness_up", "light_2_brightness_down", "light_2_colortemp_up", "light_2_colortemp_down", "light_3_on", "light_3_off", "light_3_brightness_up", "light_3_brightness_down", "light_3_colortemp_up", "light_3_colortemp_down", "light_4_on", "light_4_off", "light_4_brightness_up", "light_4_brightness_down", "light_4_colortemp_up", "light_4_colortemp_down", "curtain_1_start", "curtain_1_stop", "curtain_1_position_open", "curtain_1_position_close", "curtain_2_start", "curtain_2_stop", "curtain_2_position_open", "curtain_2_position_close", "curtain_3_start", "curtain_3_stop", "curtain_3_position_open", "curtain_3_position_close", "curtain_4_start", "curtain_4_stop", "curtain_4_position_open", "curtain_4_position_close"};
constexpr Expose kAutoExposes__TZE284_nj7sfid2[] = {
    {"brightness", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"color_temp", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 153, 523, 0},
    {"curtain_position", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"assignment_status", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_nj7sfid2_3, 3, ExposeCategory::Diagnostic},
    {"base_group_id", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"action_button", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic, 1, 4, 0},
    {"action_group", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"bind_all_scene", ExposeType::Enum, Access::Set, nullptr, nullptr, kAutoOpts__TZE284_nj7sfid2_7, 1, ExposeCategory::Config},
    {"bind_all_light", ExposeType::Enum, Access::Set, nullptr, nullptr, kAutoOpts__TZE284_nj7sfid2_8, 1, ExposeCategory::Config},
    {"bind_all_curtain", ExposeType::Enum, Access::Set, nullptr, nullptr, kAutoOpts__TZE284_nj7sfid2_9, 1, ExposeCategory::Config},
    {"assign_button_1", ExposeType::Enum, Access::Set, nullptr, nullptr, kAutoOpts__TZE284_nj7sfid2_10, 1, ExposeCategory::Config},
    {"set_base_group_id", ExposeType::Numeric, Access::Set, nullptr, nullptr, nullptr, 0, ExposeCategory::Config, 1, 65000, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_nj7sfid2_12, 44, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_nj7sfid2{
    .zigbee_models=kM__TZE284_nj7sfid2,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_nj7sfid2,.manufacturer_names_count=1,
    .model="TS0601_smart_scene_knob",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_nj7sfid2,.exposes_count=sizeof(kAutoExposes__TZE284_nj7sfid2)/sizeof(kAutoExposes__TZE284_nj7sfid2[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_nj7sfid2,
    .from_zigbee_count=sizeof(kFz__TZE284_nj7sfid2)/sizeof(kFz__TZE284_nj7sfid2[0]),
    .to_zigbee=kTz__TZE284_nj7sfid2,
    .to_zigbee_count=sizeof(kTz__TZE284_nj7sfid2)/sizeof(kTz__TZE284_nj7sfid2[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
