// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#include "definitions/terncy/_shared.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>

#include "definitions/_generic/_shared.hpp"

namespace zhc::terncy {

// ── kFzTerncyRaw ─────────────────────────────────────────────────────

extern const TerncyRawConfig kTerncyRawActionOnly{
    .emit_action = true, .emit_motion_occupancy = false,
};
extern const TerncyRawConfig kTerncyRawActionAndMotion{
    .emit_action = true, .emit_motion_occupancy = true,
};

namespace {

bool fz_terncy_raw(const DecodedMessage& msg,
                    const FzConverter& self,
                    const PreparedDefinition&,
                    RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // z2m's fzLocal.terncy_raw reads the WHOLE raw frame buffer
    // (msg.data, including the ZCL header). For the AduroSmart cluster
    // the header is manufacturer-specific = 5 bytes
    // [fc, mfg_lo, mfg_hi, tsn, cmd], so z2m's index→ZHC mapping is:
    //   z2m msg.data[4] (discriminator) == the command id  → msg.command_id
    //   z2m msg.data[6] (action value)  == raw_body[1]
    //   z2m msg.data[7] (motion side)   == raw_body[2]
    // ZHC strips the header into raw_body, so we must NOT re-index by
    // the full-frame offsets — that read past the body and the decoder
    // matched nothing on real (~3-byte body) frames.

    // Default config (action only) when no user_config is supplied.
    const auto* cfg = static_cast<const TerncyRawConfig*>(self.user_config);
    if (!cfg) cfg = &kTerncyRawActionOnly;

    const std::uint16_t discriminator = msg.command_id;

    if (discriminator == 0) {
        if (!cfg->emit_action) return false;
        if (msg.raw_body.size() < 2) return false;
        const std::uint8_t v = msg.raw_body[1];
        const char* label = nullptr;
        switch (v) {
            case 1: label = "single";    break;
            case 2: label = "double";    break;
            case 3: label = "triple";    break;
            case 4: label = "quadruple"; break;
            default: return false;
        }
        Value action{}; action.type = ValueType::StringRef;
        action.str = label;
        out.put("action", action);
        return true;
    }

    if (discriminator == 4) {
        if (!cfg->emit_motion_occupancy) return false;
        if (msg.raw_body.size() < 3) return false;
        const std::uint8_t v = msg.raw_body[2];
        const char* side = nullptr;
        switch (v) {
            case 5:  side = "right"; break;
            case 7:  side = "right"; break;
            case 40: side = "left";  break;
            case 56: side = "left";  break;
            default: return false;
        }
        // occupancy_with_timeout shape: emit boolean occupancy plus
        // the side label. The shadow layer / WebUI applies the
        // device's no-occupancy timeout from upstream config.
        Value occ{}; occ.type = ValueType::Bool; occ.b = true;
        out.put("occupancy", occ);

        Value sideRef{}; sideRef.type = ValueType::StringRef;
        sideRef.str = side;
        out.put("action_side", sideRef);
        out.put("side", sideRef);   // legacy alias retained by z2m
        return true;
    }

    return false;
}

}  // namespace

extern const FzConverter kFzTerncyRawAction{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificClusterAduroSmart",
    .type_mask         = type_bit(MessageType::Command) |
                         type_bit(MessageType::Raw),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    // Device-originated raw frames carry the server→client direction bit
    // (z2m wire byte fc=0x0D has bit3 set), like the Orvibo scene remotes.
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_terncy_raw },
    .user_config       = &kTerncyRawActionOnly,
};

extern const FzConverter kFzTerncyRawActionMotion{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificClusterAduroSmart",
    .type_mask         = type_bit(MessageType::Command) |
                         type_bit(MessageType::Raw),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    // Device-originated raw frames carry the server→client direction bit
    // (z2m wire byte fc=0x0D has bit3 set), like the Orvibo scene remotes.
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_terncy_raw },
    .user_config       = &kTerncyRawActionAndMotion,
};

// ── kFzTerncyKnob ────────────────────────────────────────────────────

namespace {

bool fz_terncy_knob(const DecodedMessage& msg,
                     const FzConverter&,
                     const PreparedDefinition&,
                     RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Attribute 0x001b == 27 in decimal-string form (parser convention).
    const Value* v = msg.payload.find("27");
    if (!v) return false;

    std::int64_t raw = 0;
    if      (v->type == ValueType::Int)  raw = v->i;
    else if (v->type == ValueType::Uint) raw = static_cast<std::int64_t>(v->u);
    else return false;

    Value action{}; action.type = ValueType::StringRef;
    action.str = "rotate";
    out.put("action", action);

    Value dir{}; dir.type = ValueType::StringRef;
    dir.str = (raw > 0) ? "clockwise" : "counterclockwise";
    out.put("action_direction", dir);

    const std::int64_t magnitude = (raw < 0) ? -raw : raw;
    Value num{}; num.type = ValueType::Float;
    num.f = static_cast<float>(magnitude) / 12.0f;
    out.put("action_number", num);
    return true;
}

}  // namespace

extern const FzConverter kFzTerncyKnob{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificClusterAduroSmart",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_terncy_knob },
    .user_config       = nullptr,
};

// ── kFzTerncyContact ─────────────────────────────────────────────────

namespace {

bool fz_terncy_contact(const DecodedMessage& msg,
                        const FzConverter&,
                        const PreparedDefinition&,
                        RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // genBinaryInput presentValue is attr 0x0055 → "85".
    const Value* v = msg.payload.find("85");
    if (!v) return false;

    bool b;
    if      (v->type == ValueType::Bool) b = v->b;
    else if (v->type == ValueType::Uint) b = (v->u != 0);
    else if (v->type == ValueType::Int)  b = (v->i != 0);
    else return false;

    Value c{}; c.type = ValueType::Bool; c.b = b;
    out.put("contact", c);
    return true;
}

}  // namespace

extern const FzConverter kFzTerncyContact{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBinaryInput",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_terncy_contact },
    .user_config       = nullptr,
};

// ── kFzTerncyTempScale10 ─────────────────────────────────────────────

namespace {

bool fz_terncy_temp_scale10(const DecodedMessage& msg,
                              const FzConverter&,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // msTemperatureMeasurement attr 0x0000 == "0".
    const Value* v = msg.payload.find("0");
    if (!v) return false;

    std::int64_t raw = 0;
    if      (v->type == ValueType::Int)  raw = v->i;
    else if (v->type == ValueType::Uint) raw = static_cast<std::int64_t>(v->u);
    else return false;

    Value t{}; t.type = ValueType::Float;
    t.f = static_cast<float>(raw) / 10.0f;
    out.put("temperature", t);
    return true;
}

}  // namespace

extern const FzConverter kFzTerncyTempScale10{
    .family            = FrameFamily::Zcl,
    .cluster           = "msTemperatureMeasurement",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_terncy_temp_scale10 },
    .user_config       = nullptr,
};

// ── kFzTerncyWs01Action ──────────────────────────────────────────────

namespace {

// Action strings are emitted as `StringRef`, so every value needs a
// pointer that outlives the payload. z2m builds `${action}_${ep}` at
// runtime; here the full cross-product is the static table
// kTerncyWs01Actions (_shared.hpp, also the expose's values), indexed
// [endpoint-slot * 9 + action].
constexpr std::uint8_t kWs01ActionCount = 9;   // 7 clicks + hold + release
constexpr std::uint8_t kWs01EpSlots     = 4;   // l1..l4
static_assert(sizeof(kTerncyWs01Actions) / sizeof(kTerncyWs01Actions[0]) == kWs01ActionCount * kWs01EpSlots);
const char* ws01_action(std::uint8_t slot, std::uint8_t idx) { return kTerncyWs01Actions[slot * kWs01ActionCount + idx]; }

constexpr std::uint8_t kWs01Hold    = 7;
constexpr std::uint8_t kWs01Release = 8;

// Map the frame's source endpoint to a row of the table above: z2m's
// WS01_ENDPOINTS {l1: 1 … l4: 4} on every gang count (ws01EndpointName), so
// a 1-gang switch decodes a press from endpoint 3 as `_l3` like z2m; any
// other endpoint is dropped.
bool ws01_ep_slot(std::uint8_t endpoint, std::uint8_t& slot) {
    if (endpoint < 1 || endpoint > kWs01EpSlots) return false;
    slot = static_cast<std::uint8_t>(endpoint - 1);
    return true;
}

bool fz_terncy_ws01_action(const DecodedMessage& msg,
                            const FzConverter&,
                            const PreparedDefinition&,
                            RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::uint8_t slot = 0;
    if (!ws01_ep_slot(msg.src_endpoint, slot)) return false;

    if (msg.command_id == 0x00) {
        // z2m guards `data.length >= 7`, i.e. two body bytes after the
        // 5-byte header.
        if (msg.raw_body.size() < 2) return false;
        const std::uint8_t click = msg.raw_body[1];
        if (click < 1 || click > 7) return false;   // table is 1-based
        Value action{}; action.type = ValueType::StringRef;
        action.str = ws01_action(slot, click - 1);
        out.put("action", action);
        return true;
    }

    if (msg.command_id == 0x29) {
        // z2m guards `data.length >= 9` -> four body bytes.
        if (msg.raw_body.size() < 4) return false;
        std::uint8_t idx = 0;
        if      (msg.raw_body[0] == 0x02) idx = kWs01Hold;
        else if (msg.raw_body[0] == 0x08) idx = kWs01Release;
        else return false;

        Value action{}; action.type = ValueType::StringRef;
        action.str = ws01_action(slot, idx);
        out.put("action", action);

        Value dur{}; dur.type = ValueType::Uint;
        dur.u = static_cast<std::uint64_t>(msg.raw_body[2]) |
                (static_cast<std::uint64_t>(msg.raw_body[3]) << 8);
        out.put("action_duration", dur);
        return true;
    }

    return false;
}

}  // namespace

extern const FzConverter kFzTerncyWs01Action{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificClusterAduroSmart",
    .type_mask         = type_bit(MessageType::Command) |
                         type_bit(MessageType::Raw),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_terncy_ws01_action },
    .user_config       = nullptr,
};

// ── WS01 switch configuration ────────────────────────────────────────

namespace {
namespace g = ::zhc::generic;
constexpr g::ZclWriteLookup kWs01OperationModes[] = { {"control_relay", 0}, {"wireless", 1} };
constexpr g::ZclWriteLookup kWs01LedStatus[] = { {"off", 0}, {"on", 1} };
constexpr g::ZclWriteLookup kWs01LedFeedback[] = { {"positive", 0}, {"negative", 1} };
constexpr g::ZclAttrRow kWs01ConfigRows[] = {
    { 0x001C, "operation_mode", 1, kWs01OperationModes, sizeof(kWs01OperationModes) / sizeof(kWs01OperationModes[0]) },
    { 0x0020, "wireless_led_status", 1, kWs01LedStatus, sizeof(kWs01LedStatus) / sizeof(kWs01LedStatus[0]) },
    { 0x001F, "led_feedback_mode", 1, kWs01LedFeedback, sizeof(kWs01LedFeedback) / sizeof(kWs01LedFeedback[0]) },
};
constexpr g::ZclAttrMap kWs01ConfigMap{ kWs01ConfigRows, sizeof(kWs01ConfigRows) / sizeof(kWs01ConfigRows[0]) };

struct Ws01Command { std::uint8_t cmd; const g::ZclWriteLookup* lookup; std::uint8_t count; };
constexpr Ws01Command kWs01PureInput{ 0x1D, kWs01OperationModes,
                                      sizeof(kWs01OperationModes) / sizeof(kWs01OperationModes[0]) };
constexpr Ws01Command kWs01ButtonLed{ 0x1F, kWs01LedStatus, sizeof(kWs01LedStatus) / sizeof(kWs01LedStatus[0]) };

// enablePureInput / setButtonLedStatus {value: uint8}, manufacturer code 0x1228, default response on.
bool tz_terncy_ws01_command(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition&,
                            RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* c = static_cast<const Ws01Command*>(self.user_config);
    if (!c || key != self.key || in.type != ValueType::StringRef || !in.str || out.size() < 6) return false;
    for (std::uint8_t i = 0; i < c->count; ++i) {
        if (std::strcmp(c->lookup[i].label, in.str) != 0) continue;
        out[0] = 0x05;   // cluster-specific, manufacturer-specific, client to server
        out[1] = 0x28;   // 0x1228 XIAOYAN
        out[2] = 0x12;
        out[3] = 0x00;   // tsn
        out[4] = c->cmd;
        out[5] = static_cast<std::uint8_t>(c->lookup[i].value);
        n = 6;
        return true;
    }
    return false;
}
// z2m tzLocal.ws01_led_feedback_mode: lookupNumber(value, WS07_LED_FEEDBACK_MODE {positive 0, negative 1}) (exactly a word), then write cfgButtonLedPolarity (0x001F, uint8) of the
// cluster with manufacturer code 0x1228 and the default response ON (frame control 0x04), sent from the hub's endpoint 110. The hub registers only its endpoints 1 and 11, so the
// exposes are read-only and nothing calls this yet (see _shared.hpp).
bool tz_terncy_ws01_led_feedback(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition&,
                                 RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (key != self.key || in.type != ValueType::StringRef || !in.str || out.size() < 9) return false;
    for (std::uint8_t i = 0; i < sizeof(kWs01LedFeedback) / sizeof(kWs01LedFeedback[0]); ++i) {
        if (std::strcmp(kWs01LedFeedback[i].label, in.str) != 0) continue;
        const std::uint8_t f[] = {0x04, 0x28, 0x12, 0x00, 0x02, 0x1F, 0x00, 0x20, static_cast<std::uint8_t>(kWs01LedFeedback[i].value)};
        std::memcpy(out.data(), f, sizeof(f));
        n = sizeof(f);
        return true;
    }
    return false;
}
}  // namespace

extern const FzConverter kFzTerncyWs01Config = g::zcl_attr_fz("manuSpecificClusterAduroSmart", &kWs01ConfigMap);
extern const TzConverter kTzTerncyWs01OperationMode{
    .key = "operation_mode", .cluster = "manuSpecificClusterAduroSmart", .cluster_id = 0xFCCC, .command_id = 0x1D,
    .fn = tz_terncy_ws01_command, .user_config = &kWs01PureInput,
};
extern const TzConverter kTzTerncyWs01LedFeedbackMode{
    .key = "led_feedback_mode", .cluster = "manuSpecificClusterAduroSmart", .cluster_id = 0xFCCC, .command_id = 0x02,
    .fn = tz_terncy_ws01_led_feedback, .user_config = nullptr, .endpoint = 0, .src_endpoint = 110,
};
extern const TzConverter kTzTerncyWs01WirelessLedStatus{
    .key = "wireless_led_status", .cluster = "manuSpecificClusterAduroSmart", .cluster_id = 0xFCCC,
    .command_id = 0x1F, .fn = tz_terncy_ws01_command, .user_config = &kWs01ButtonLed,
};

}  // namespace zhc::terncy
