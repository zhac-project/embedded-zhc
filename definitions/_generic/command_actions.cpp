// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: generic command decoders z2m's commandsColorCtrl / commandsScenes extends use that _shared.cpp lacks (W6-T7a).
// z2m-source: fromZigbee.ts command_step_hue / command_step_saturation / command_move_to_saturation /
// command_move_to_hue / command_stop_move_step / identify; modernExtend.ts commandsScenes; devices/tuya.ts
// fzLocal.command_stop_move_raw. Every command converter here drops a re-sent frame (command_dedupe.hpp), as z2m's do.
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_generic/command_dedupe.hpp"

namespace zhc::generic {
namespace {

void put_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value v{}; v.type = ValueType::StringRef; v.str = s; out.put(key, v);
}
void put_uint(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::uint64_t n) {
    Value v{}; v.type = ValueType::Uint; v.u = n; out.put(key, v);
}
void put_float(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, float f) {
    Value v{}; v.type = ValueType::Float; v.f = f; out.put(key, v);
}
std::uint16_t le16(std::span<const std::uint8_t> b, std::size_t i) {
    return static_cast<std::uint16_t>(b[i] | (b[i + 1] << 8));
}

// stepHue / stepSaturation: stepmode u8, stepsize u8, transtime u8 (tenths). z2m: stepmode 1 = up, else down.
bool step(const DecodedMessage& msg, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* up, const char* down) {
    const auto b = msg.raw_body;
    put_str(out, "action", b.size() >= 1 && b[0] == 1 ? up : down);
    if (b.size() >= 2) put_uint(out, "action_step_size", b[1]);
    if (b.size() >= 3) put_float(out, "action_transition_time", static_cast<float>(b[2]) / 10.0f);
    return true;
}
bool fz_step_hue(const DecodedMessage& m, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return step(m, out, "color_hue_step_up", "color_hue_step_down");
}
bool fz_step_saturation(const DecodedMessage& m, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return step(m, out, "color_saturation_step_up", "color_saturation_step_down");
}
// moveToSaturation: saturation u8, transtime u16 (z2m publishes it unscaled).
bool fz_move_to_saturation(const DecodedMessage& m, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto b = m.raw_body;
    put_str(out, "action", "move_to_saturation");
    if (b.size() >= 1) put_uint(out, "action_saturation", b[0]);
    if (b.size() >= 3) put_uint(out, "action_transition_time", le16(b, 1));
    return true;
}
// moveToHue: hue u8, direction u8, transtime u16 (tenths).
bool fz_move_to_hue(const DecodedMessage& m, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto b = m.raw_body;
    put_str(out, "action", "move_to_hue");
    if (b.size() >= 1) put_uint(out, "action_hue", b[0]);
    if (b.size() >= 4) put_float(out, "action_transition_time", static_cast<float>(le16(b, 2)) / 10.0f);
    if (b.size() >= 2) put_str(out, "action_direction", b[1] == 0 ? "decrement" : "increment");
    return true;
}
bool fz_stop_move_step(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    put_str(out, "action", "stop_move_step");
    return true;
}
// fzLocal.command_stop_move_raw (devices/tuya.ts:2460-2473, devices/hobeian.ts:117-127; ERS-10TZBVK-AA, ZG-101ZD): the knob's
// lightingColorCtrl commandStopMove without parameters (command 0x47) reaches z2m as a `raw` frame, which publishes `hue_stop`.
bool fz_stop_move_raw(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    put_str(out, "action", "hue_stop");
    return true;
}
bool fz_scene_add(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    put_str(out, "action", "add");
    return true;
}
bool fz_scene_remove(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    put_str(out, "action", "remove");
    return true;
}
bool fz_scene_remove_all(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    put_str(out, "action", "remove_all");
    return true;
}

bool fz_identify_action(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    put_str(out, "action", "identify");
    return true;
}

constexpr FzConverter cmd(const char* cluster, std::uint16_t id, FromZigbeeFn fn) {
    return FzConverter{.family = FrameFamily::Zcl, .cluster = cluster, .type_mask = type_bit(MessageType::Command),
                       .command_id = id, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
                       .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ClientToServer,
                       .fn = {.zcl_fn = fn}, .user_config = nullptr};
}

}  // namespace

extern const FzConverter kFzCommandStepHue = cmd("lightingColorCtrl", 0x02, &tsn_deduped<fz_step_hue>);
extern const FzConverter kFzCommandStepSaturation = cmd("lightingColorCtrl", 0x05, &tsn_deduped<fz_step_saturation>);
extern const FzConverter kFzCommandMoveToSaturation = cmd("lightingColorCtrl", 0x03, &tsn_deduped<fz_move_to_saturation>);
extern const FzConverter kFzCommandMoveToHue = cmd("lightingColorCtrl", 0x00, &tsn_deduped<fz_move_to_hue>);
extern const FzConverter kFzCommandStopMoveStep = cmd("lightingColorCtrl", 0x47, &tsn_deduped<fz_stop_move_step>);
extern const FzConverter kFzCommandStopMoveRaw = cmd("lightingColorCtrl", 0x47, &tsn_deduped<fz_stop_move_raw>);
extern const FzConverter kFzCommandSceneAdd = cmd("genScenes", 0x00, &tsn_deduped<fz_scene_add>);
extern const FzConverter kFzCommandSceneRemove = cmd("genScenes", 0x02, &tsn_deduped<fz_scene_remove>);
extern const FzConverter kFzCommandSceneRemoveAll = cmd("genScenes", 0x03, &tsn_deduped<fz_scene_remove_all>);

extern const FzConverter kFzIdentifyAction{
    .family = FrameFamily::Zcl, .cluster = "genIdentify",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ServerToClient, .fn = {.zcl_fn = &fz_identify_action},
    .user_config = nullptr};

}  // namespace zhc::generic
