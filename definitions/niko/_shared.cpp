// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Niko shared converters — cluster 0xFC00 (NikoConfig) + 0xFC01
// (NikoState). Cloned from the lumi `_shared.cpp` macro pattern;
// `tz_zcl_write_attr` is the generic encoder declared in
// `_generic/_shared.hpp`. Manufacturer code = NIKO_NV (0x125F).
//
// z2m-source: niko.ts `local.tz.*` / `local.fz.*`.
#include "definitions/niko/_shared.hpp"

#include <cstdio>
#include <cstring>
#include <string_view>

#include "zhc/runtime/dispatch.hpp"   // RuntimeContext::tz_endpoint / state_text

namespace zhc::devices::niko {

using ::zhc::DecodedMessage;
using ::zhc::Direction;
using ::zhc::FixedPayload;
using ::zhc::FrameFamily;
using ::zhc::MessageType;
using ::zhc::PreparedDefinition;
using ::zhc::RuntimeContext;
using ::zhc::Value;
using ::zhc::ValueType;
using ::zhc::WILDCARD_ATTR_ID;
using ::zhc::WILDCARD_CMD_ID;
using ::zhc::WILDCARD_ENDPOINT;
using ::zhc::type_bit;

// ── Tz lookup tables (string→uint) ─────────────────────────────────
namespace {

constexpr ::zhc::generic::ZclWriteLookup kLkOperationMode[] = {
    {"control_relay", 0x02},
    {"decoupled",     0x01},
};

constexpr ::zhc::generic::ZclWriteLookup kLkChildLock[] = {
    {"LOCK",   0x00},
    {"UNLOCK", 0x01},
    {"lock",   0x00},
    {"unlock", 0x01},
};

constexpr ::zhc::generic::ZclWriteLookup kLkLedColor[] = {
    {"OFF",    0x00000000},
    {"ON",     0x000000FF},
    {"Blue",   0x0000FF00},
    {"Red",    0x00FF0000},
    {"Purple", 0x00FFFFFF},
};

constexpr ::zhc::generic::ZclWriteLookup kLkLedState[] = {
    {"OFF", 0},
    {"ON",  1},
};

constexpr ::zhc::generic::ZclWriteLookup kLkActionReporting[] = {
    {"false", 0x01},
    {"true",  0x1F},
};

// ── ZclWriteSpec instances ─────────────────────────────────────────
// Manu code = 0x125F (NIKO_NV).

constexpr ::zhc::generic::ZclWriteSpec kSpecOperationMode{"operation_mode", 0x0000, 0x30 /*enum8*/, 0x125F, kLkOperationMode, sizeof(kLkOperationMode)/sizeof(kLkOperationMode[0]), ::zhc::generic::kZclWriteExact};

constexpr ::zhc::generic::ZclWriteSpec kSpecChildLock{"child_lock", 0x0101, 0x20 /*u8*/, 0x125F, kLkChildLock, sizeof(kLkChildLock)/sizeof(kLkChildLock[0]), ::zhc::generic::kZclWriteBinaryLower};

constexpr ::zhc::generic::ZclWriteSpec kSpecLedEnable{"led_enable", 0x0104, 0x20 /*u8*/, 0x125F, nullptr, 0, ::zhc::generic::kZclWriteTruthy};

constexpr ::zhc::generic::ZclWriteSpec kSpecLedColor{"led_color", 0x0100, 0x22 /*u24*/, 0x125F, kLkLedColor, sizeof(kLkLedColor)/sizeof(kLkLedColor[0]), ::zhc::generic::kZclWriteExact};

constexpr ::zhc::generic::ZclWriteSpec kSpecLedState{"led_state", 0x0105, 0x18 /*bitmap8*/, 0x125F, kLkLedState, sizeof(kLkLedState)/sizeof(kLkLedState[0]), ::zhc::generic::kZclWriteExact};

constexpr ::zhc::generic::ZclWriteSpec kSpecActionReporting{"action_reporting", 0x0001, 0x18 /*bitmap8*/, 0x125F, kLkActionReporting, sizeof(kLkActionReporting)/sizeof(kLkActionReporting[0]), ::zhc::generic::kZclWriteExact};

}  // namespace

// ── Tz macros — cluster 0xFC00 (NikoConfig) ────────────────────────
#define ZHC_NIKO_TZ_FC00(var, spec_ref, key_str)                      \
    extern const TzConverter var{                                     \
        .key         = key_str,                                       \
        .cluster     = "manuSpecificNikoConfig",                      \
        .cluster_id  = 0xFC00,                                        \
        .command_id  = 0x02,                                          \
        .fn          = &::zhc::generic::tz_zcl_write_attr,            \
        .user_config = &spec_ref,                                     \
    };

ZHC_NIKO_TZ_FC00(kTzNikoOperationMode, kSpecOperationMode, "operation_mode")
ZHC_NIKO_TZ_FC00(kTzNikoChildLock,     kSpecChildLock,     "child_lock")
ZHC_NIKO_TZ_FC00(kTzNikoLedEnable,     kSpecLedEnable,     "led_enable")
ZHC_NIKO_TZ_FC00(kTzNikoLedColor,      kSpecLedColor,      "led_color")
ZHC_NIKO_TZ_FC00(kTzNikoLedState,      kSpecLedState,      "led_state")
#undef ZHC_NIKO_TZ_FC00

// ── Tz: switch LED state / sync mode by channel (cluster 0xFC00) ───
//
// niko.ts local.tz.switch_led_state / switch_led_sync_mode. ledState (bitmap8,
// l1 bit 0, l2 bit 1) and ledSyncMode (bitmap32, l1 bits 0-3, l2 bits 4-7)
// carry both channels of a two-channel switch. A write to a channel (the
// endpoint the send path picked, ctx.tz_endpoint, whose endpoint_map label is
// l1 / l2 = z2m's meta.endpoint_name) sends its value merged with the other
// channel's from the state (ctx.state_text: what the hub last published or
// wrote for led_state_<l> / led_sync_mode_<l>, = z2m's meta.state); a channel
// the state does not know takes the written value, as z2m does. Without a
// channel the value is written as it is. A value outside z2m's map is refused.
namespace {

struct NikoLedField {
    std::uint16_t      attr;
    std::uint8_t       type;
    std::uint8_t       bits;     // per channel
    const char* const* labels;   // value = index
    std::uint8_t       count;
};
constexpr const char* kLedStateLabels[] = {"OFF", "ON"};
constexpr const char* kLedSyncLabels[]  = {"Off", "On", "Inverted"};
constexpr NikoLedField kLedStateField{0x0105, 0x18 /*bitmap8*/, 1, kLedStateLabels,
                                      sizeof(kLedStateLabels) / sizeof(kLedStateLabels[0])};
constexpr NikoLedField kLedSyncField{0x0107, 0x1B /*bitmap32*/, 4, kLedSyncLabels,
                                     sizeof(kLedSyncLabels) / sizeof(kLedSyncLabels[0])};
constexpr const char* kChannels[] = {"l1", "l2"};   // z2m endpointOffsetMap

int led_label_index(const NikoLedField& f, const char* s) {
    for (std::uint8_t i = 0; s && i < f.count; ++i)
        if (std::strcmp(s, f.labels[i]) == 0) return i;
    return -1;
}
// A channel's kept text: its label, or the hub's "1" / "0" for a published Bool.
int led_kept(const NikoLedField& f, const char* s) {
    const int i = led_label_index(f, s);
    if (i >= 0 || f.count != 2) return i;
    return std::strcmp(s, "1") == 0 ? 1 : std::strcmp(s, "0") == 0 ? 0 : -1;
}

bool tz_niko_led_channel(std::string_view key, const Value& input, const TzConverter& self,
                         const PreparedDefinition& def, RuntimeContext& ctx,
                         std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    const auto* f = static_cast<const NikoLedField*>(self.user_config);
    if (!f) return false;
    int value = -1;
    if (input.type == ValueType::Bool && f->count == 2) value = input.b ? 1 : 0;
    else if (input.type == ValueType::StringRef) value = led_label_index(*f, input.str);
    if (value < 0) return false;

    int channel = -1;
    for (std::uint8_t k = 0; ctx.tz_endpoint && k < def.endpoint_map_count; ++k) {
        const ::zhc::EndpointLabel& l = def.endpoint_map[k];
        if (l.endpoint != ctx.tz_endpoint || !l.label) continue;
        for (int c = 0; c < 2; ++c)
            if (std::strcmp(l.label, kChannels[c]) == 0) channel = c;
    }
    std::uint32_t result = static_cast<std::uint32_t>(value);
    if (channel >= 0) {
        result = 0;
        for (int c = 0; c < 2; ++c) {
            int v = value;
            char k[32], kept[48];
            std::snprintf(k, sizeof(k), "%.*s_%s", static_cast<int>(key.size()), key.data(), kChannels[c]);
            if (c != channel && ctx.state_text && ctx.state_text(ctx.device_index, k, kept, sizeof(kept))) {
                kept[sizeof(kept) - 1] = '\0';
                if (const int known = led_kept(*f, kept); known >= 0) v = known;
            }
            result |= static_cast<std::uint32_t>(v) << (c * f->bits);
        }
    }
    const ::zhc::generic::ZclWriteSpec spec{nullptr, f->attr, f->type, 0x125F, nullptr, 0};
    TzConverter t = self;
    t.user_config = &spec;
    Value w{}; w.type = ValueType::Uint; w.u = result;
    return ::zhc::generic::tz_zcl_write_attr(key, w, t, def, ctx, out_frame, out_size);
}

}  // namespace

extern const TzConverter kTzNikoSwitchLedState{
    .key = "led_state", .cluster = "manuSpecificNikoConfig", .cluster_id = 0xFC00, .command_id = 0x02,
    .fn = &tz_niko_led_channel, .user_config = &kLedStateField,
};
extern const TzConverter kTzNikoSwitchLedSyncMode{
    .key = "led_sync_mode", .cluster = "manuSpecificNikoConfig", .cluster_id = 0xFC00, .command_id = 0x02,
    .fn = &tz_niko_led_channel, .user_config = &kLedSyncField,
};

// ── Tz macros — cluster 0xFC01 (NikoState) ─────────────────────────
extern const TzConverter kTzNikoActionReporting{
    .key         = "action_reporting",
    .cluster     = "manuSpecificNikoState",
    .cluster_id  = 0xFC01,
    .command_id  = 0x02,
    .fn          = &::zhc::generic::tz_zcl_write_attr,
    .user_config = &kSpecActionReporting,
};

// ── Fz: NikoConfig (cluster 0xFC00) ────────────────────────────────
//
// Decodes whatever attributes are present in `msg.payload` (keyed by
// decimal attr id string per the existing convention). A two-channel
// switch (user_config set) gets the LED state / sync mode per channel.

namespace {

bool fz_niko_config(const DecodedMessage& msg,
                     const FzConverter& self,
                     const PreparedDefinition&,
                     RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;

    // 0x0000 switchOperationMode — enum8.
    if (const Value* v = msg.payload.find("0"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::StringRef;
        switch (v->u) {
            case 2: o.str = "control_relay"; break;
            case 1: o.str = "decoupled";     break;
            default: o.str = "unknown";      break;
        }
        out.put("operation_mode", o);
        emitted = true;
    }

    // 0x0101 outletChildLock — u8 (0=lock, 1=unlock).
    if (const Value* v = msg.payload.find("257"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::StringRef;
        o.str = (v->u == 0) ? "LOCK" : "UNLOCK";
        out.put("child_lock", o);
        emitted = true;
    }

    // 0x0104 ledEnable — u8 (0/1).
    if (const Value* v = msg.payload.find("260"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::Bool; o.b = (v->u == 1);
        out.put("led_enable", o);
        emitted = true;
    }

    // 0x0100 outletLedColor — u24.
    if (const Value* v = msg.payload.find("256"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::StringRef;
        switch (v->u) {
            case 0x00000000: o.str = "OFF";    break;
            case 0x000000FF: o.str = "ON";     break;
            case 0x0000FF00: o.str = "Blue";   break;
            case 0x00FF0000: o.str = "Red";    break;
            case 0x00FFFFFF: o.str = "Purple"; break;
            default:         o.str = "unknown"; break;
        }
        out.put("led_color", o);
        emitted = true;
    }

    // 0x0105 ledState — bitmap8, one bit per endpoint on a two-channel switch
    // (z2m model.meta.multiEndpoint: led_state_l1 = bit 0, led_state_l2 = bit 1).
    const bool two_ep = self.user_config != nullptr;
    // Published as the Binary expose's Bool (true = z2m "ON"), as the hub's binary keys.
    if (const Value* v = msg.payload.find("261"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::Bool;
        if (two_ep) {
            o.b = (v->u & 0x01) != 0; out.put("led_state_l1", o);
            o.b = (v->u & 0x02) != 0; out.put("led_state_l2", o);
        } else {
            o.b = (v->u & 0x01) != 0;
            out.put("led_state", o);
        }
        emitted = true;
    }

    // 0x0107 ledSyncMode — bitmap32, {0 Off, 1 On, 2 Inverted}; four bits per
    // endpoint on a two-channel switch (l1 bits 0-3, l2 bits 4-7).
    if (const Value* v = msg.payload.find("263"); v && v->type == ValueType::Uint) {
        constexpr const char* kSync[] = {"Off", "On", "Inverted"};
        auto put_sync = [&](const char* key, std::uint64_t raw) {
            if (raw >= sizeof(kSync) / sizeof(kSync[0])) return;
            Value o{}; o.type = ValueType::StringRef; o.str = kSync[raw];
            emitted |= out.put(key, o);
        };
        if (two_ep) {
            put_sync("led_sync_mode_l1", v->u & 0xF);
            put_sync("led_sync_mode_l2", (v->u >> 4) & 0xF);
        } else {
            put_sync("led_sync_mode", v->u);
        }
    }

    return emitted;
}

// ── Fz: NikoState switchAction (cluster 0xFC01) ────────────────────
//
// niko.ts local.fz.switch_action: `action_reporting` from bits 1-4 of 0x0001,
// and `action` from 0x0002: per button, the nibble at its shift is 4 single,
// 2 hold, 3 release (a press reports 16 then 64, a hold 16, 32, 48). The
// button table (user_config) is the model's: 552-721X1 {"" 4, ext 8},
// 552-721X2 {left 4, left_ext 8, right 12, right_ext 16}.
struct NikoButton { std::uint8_t shift; const char* single; const char* hold; const char* release; };
struct NikoButtons { const NikoButton* rows; std::uint8_t count; };
constexpr NikoButton kButtons1[] = {
    {4, "single", "hold", "release"}, {8, "single_ext", "hold_ext", "release_ext"},
};
constexpr NikoButton kButtons2[] = {
    {4, "single_left", "hold_left", "release_left"},
    {8, "single_left_ext", "hold_left_ext", "release_left_ext"},
    {12, "single_right", "hold_right", "release_right"},
    {16, "single_right_ext", "hold_right_ext", "release_right_ext"},
};
constexpr NikoButtons kButtonsX1{kButtons1, sizeof(kButtons1) / sizeof(kButtons1[0])};
constexpr NikoButtons kButtonsX2{kButtons2, sizeof(kButtons2) / sizeof(kButtons2[0])};

bool fz_niko_state(const DecodedMessage& msg,
                    const FzConverter& self,
                    const PreparedDefinition&,
                    RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;

    // 0x0001 switchActionReporting — bitmap8 (any of bits 1..4 set).
    if (const Value* v = msg.payload.find("1"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::Bool; o.b = (v->u & 0x1E) != 0;
        out.put("action_reporting", o);
        emitted = true;
    }

    // 0x0002 switchAction — bitmap32. z2m publishes one action per matching
    // button; one frame carries one button's nibble in practice, so the last wins.
    const auto* buttons = static_cast<const NikoButtons*>(self.user_config);
    if (const Value* v = msg.payload.find("2"); buttons && v && v->type == ValueType::Uint) {
        for (std::uint8_t i = 0; i < buttons->count; ++i) {
            const NikoButton& b = buttons->rows[i];
            const char* a = nullptr;
            switch ((v->u >> b.shift) & 0xF) {
                case 4: a = b.single; break;
                case 2: a = b.hold; break;
                case 3: a = b.release; break;
                default: break;
            }
            if (!a) continue;
            Value o{}; o.type = ValueType::StringRef; o.str = a;
            emitted |= out.put("action", o);
        }
    }

    return emitted;
}

constexpr bool kTwoEndpoints = true;

}  // namespace

extern const FzConverter kFzNikoConfig{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificNikoConfig",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_niko_config },
    .user_config       = nullptr,
};

extern const FzConverter kFzNikoConfig2Ep{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificNikoConfig",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_niko_config },
    .user_config       = &kTwoEndpoints,
};

extern const FzConverter kFzNikoSwitchAction1Btn{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificNikoState",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_niko_state },
    .user_config       = &kButtonsX1,
};

extern const FzConverter kFzNikoSwitchAction2Btn{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificNikoState",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_niko_state },
    .user_config       = &kButtonsX2,
};

}  // namespace zhc::devices::niko
