// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Shared Legrand vendor converters. See `_shared.hpp` for cluster /
// attribute reference. All TZ writes use the generic
// `tz_zcl_write_attr` encoder with mfgcode=0x1021 to stamp out the
// fc=0x14 + manu-code + writeAttributes(0x02) wire frame.

#include "_shared.hpp"

#include <cstring>
#include <string_view>

namespace zhc::legrand {

using ::zhc::FixedPayload;
using ::zhc::FzConverter;
using ::zhc::TzConverter;
using ::zhc::Direction;
using ::zhc::FrameFamily;
using ::zhc::MessageType;
using ::zhc::Value;
using ::zhc::ValueType;
using ::zhc::DecodedMessage;
using ::zhc::PreparedDefinition;
using ::zhc::RuntimeContext;
using ::zhc::type_bit;

// ── fz_cluster_fc01 ─────────────────────────────────────────────────
//
// Payload shape matches the generic ZCL fz path: attribute IDs are
// the decimal-string keys of `msg.payload`. We decode 0x0001 and
// 0x0002 — both BOOLEAN — and emit them as Bool: ZHAC's value type for a
// Binary expose (the SPA toggle, ha_bridge state_on/off and rules read a
// bool); z2m's "ON"/"OFF" words are its presentation of the same binary.

bool fz_cluster_fc01(const DecodedMessage& msg,
                      const FzConverter&,
                      const PreparedDefinition&,
                      RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;

    auto emit_bool = [&](const char* dec_attr, const char* out_key) {
        const Value* v = msg.payload.find(dec_attr);
        if (!v) return;
        Value b{};
        b.type = ValueType::Bool;
        if (v->type == ValueType::Bool)      b.b = v->b;
        else if (v->type == ValueType::Uint) b.b = v->u != 0;
        else if (v->type == ValueType::Int)  b.b = v->i != 0;
        else return;
        out.put(out_key, b);
        emitted = true;
    };

    emit_bool("1", "led_in_dark");  // attr 0x0001
    emit_bool("2", "led_if_on");    // attr 0x0002
    return emitted;
}

extern const FzConverter kFzClusterFc01{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLegrandDevices",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                          type_bit(MessageType::ReadResponse),
    .command_id        = ::zhc::WILDCARD_CMD_ID,
    .attr_id           = ::zhc::WILDCARD_ATTR_ID,
    .endpoint          = ::zhc::WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_cluster_fc01 },
    .user_config       = nullptr,
};

// ── fz_pilot_wire_mode ──────────────────────────────────────────────

namespace {

constexpr const char* kPilotWireLabels[] = {
    "comfort",          // 0
    "comfort_-1",       // 1
    "comfort_-2",       // 2
    "eco",              // 3
    "frost_protection", // 4
    "off",              // 5
};

}  // namespace

bool fz_pilot_wire_mode(const DecodedMessage& msg,
                         const FzConverter&,
                         const PreparedDefinition&,
                         RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");  // attr 0x0000 pilotWireMode
    if (!v) return false;
    std::uint64_t raw = 0;
    if (v->type == ValueType::Uint)      raw = v->u;
    else if (v->type == ValueType::Int)  raw = static_cast<std::uint64_t>(v->i);
    else return false;
    if (raw >= sizeof(kPilotWireLabels) / sizeof(kPilotWireLabels[0])) {
        return false;
    }
    Value s{};
    s.type = ValueType::StringRef;
    s.str  = kPilotWireLabels[raw];
    out.put("pilot_wire_mode", s);
    return true;
}

extern const FzConverter kFzPilotWireMode{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLegrandDevices2",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                          type_bit(MessageType::ReadResponse),
    .command_id        = ::zhc::WILDCARD_CMD_ID,
    .attr_id           = ::zhc::WILDCARD_ATTR_ID,
    .endpoint          = ::zhc::WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_pilot_wire_mode },
    .user_config       = nullptr,
};

// ── tz writes on 0xFC01 ─────────────────────────────────────────────
//
// Both led_in_dark and led_if_on accept the "ON"/"OFF" strings z2m
// emits, plus raw bool. The lookup gets us string-coercion through
// the generic encoder; bool inputs short-circuit it.

namespace {

constexpr ::zhc::generic::ZclWriteLookup kOnOffLookup[] = {
    { "OFF", 0 },
    { "ON",  1 },
};

constexpr ::zhc::generic::ZclWriteSpec kSpecLedInDark{"led_in_dark", /*attr_id=*/0x0001, /*attr_type=*/0x10, // BOOLEAN
    /*manufacturer_code=*/kMfgLegrand, // 0x1021
    kOnOffLookup, static_cast<std::uint8_t>(sizeof(kOnOffLookup) / sizeof(kOnOffLookup[0])), ::zhc::generic::kZclWriteOnOffTruthy};

constexpr ::zhc::generic::ZclWriteSpec kSpecLedIfOn{"led_if_on", /*attr_id=*/0x0002, /*attr_type=*/0x10, kMfgLegrand, kOnOffLookup, static_cast<std::uint8_t>(sizeof(kOnOffLookup) / sizeof(kOnOffLookup[0])), ::zhc::generic::kZclWriteOnOffTruthy};

// device_mode → DATA16 (0x09) on attr 0x0000, as z2m's legrand_device_mode writes it (W6-H3: was UINT16 0x21,
// a different type byte on the wire). The binary expose's value_on / value_off are pilot_on / pilot_off: the
// house rule's true / false (and 1 / 0) map to them; the strings "true" / "false" do not (W6-H3 fix 1).
constexpr ::zhc::generic::ZclWriteLookup kDeviceModeLookup[] = {
    { "dimmer_off", 0x0100 },
    { "dimmer_on",  0x0101 },
    { "pilot_off",  0x0001 },
    { "pilot_on",   0x0002 },
    { "switch",     0x0003 },
    { "auto",       0x0004 },
    { "true",       0x0002 },
    { "false",      0x0001 },
};

constexpr ::zhc::generic::ZclWriteSpec kSpecDeviceMode{
    "device_mode",
    /*attr_id=*/0x0000,
    /*attr_type=*/0x09,  // DATA16
    kMfgLegrand,
    kDeviceModeLookup,
    static_cast<std::uint8_t>(sizeof(kDeviceModeLookup) / sizeof(kDeviceModeLookup[0])),
    ::zhc::generic::kZclWriteFlagBoolLabelsOnly,   // the string "true" / "false" is refused (z2m assertString + validateValue)
};

}  // namespace

#define ZHC_LEGRAND_TZ(var, spec_ref, key_str, cluster_str, cid)      \
    extern const TzConverter var{                                     \
        .key         = key_str,                                       \
        .cluster     = cluster_str,                                   \
        .cluster_id  = (cid),                                         \
        .command_id  = 0x02,                                          \
        .fn          = &::zhc::generic::tz_zcl_write_attr,            \
        .user_config = &spec_ref,                                     \
    };

ZHC_LEGRAND_TZ(kTzLedInDark,  kSpecLedInDark,  "led_in_dark",
                "manuSpecificLegrandDevices", 0xFC01)
ZHC_LEGRAND_TZ(kTzLedIfOn,    kSpecLedIfOn,    "led_if_on",
                "manuSpecificLegrandDevices", 0xFC01)
ZHC_LEGRAND_TZ(kTzDeviceMode, kSpecDeviceMode, "device_mode",
                "manuSpecificLegrandDevices", 0xFC01)

#undef ZHC_LEGRAND_TZ

// ── kFzCoverMovingState ──────────────────────────────────────────────

namespace {

bool fz_cover_moving_state(const DecodedMessage& msg,
                            const FzConverter&,
                            const PreparedDefinition&,
                            RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // tuyaMovingState = 0xF000 = 61440; the parser formats non-standard
    // attribute ids as decimal strings.
    const Value* mv = msg.payload.find("61440");
    if (!mv) return false;

    auto as_int = [](const Value* v, std::int64_t& dst) {
        if (!v) return false;
        if      (v->type == ValueType::Uint) dst = static_cast<std::int64_t>(v->u);
        else if (v->type == ValueType::Int)  dst = v->i;
        else if (v->type == ValueType::Bool) dst = v->b ? 1 : 0;
        else return false;
        return true;
    };

    std::int64_t raw_target = 0;
    if (!as_int(mv, raw_target)) return false;
    const std::int64_t target = 100 - raw_target;

    // currentPositionLiftPercentage = 0x0008 = 8.
    std::int64_t raw_lift = 0;
    if (!as_int(msg.payload.find("8"), raw_lift)) {
        // Target only. z2m guesses from previously published state here; a
        // stateless converter cannot, and guessing a direction would be wrong
        // half the time, so abstain. See the header note.
        return false;
    }
    const std::int64_t current = 100 - raw_lift;

    std::int64_t delta = target - current;
    if (delta < 0) delta = -delta;

    Value action{}; action.type = ValueType::StringRef;
    Value moving{}; moving.type = ValueType::Bool;

    if (delta <= 1) {
        action.str = "stopped";
        moving.b   = false;
        Value state{}; state.type = ValueType::StringRef;
        state.str = current > 0 ? "OPEN" : "CLOSE";
        out.put("state", state);
    } else {
        action.str = target > current ? "opening" : "closing";
        moving.b   = true;
        Value state{}; state.type = ValueType::StringRef;
        state.str = action.str;
        out.put("state", state);
    }
    out.put("action", action);
    out.put("moving", moving);
    return true;
}

}  // namespace

extern const FzConverter kFzCoverMovingState{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresWindowCovering",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_cover_moving_state },
    .user_config       = nullptr,
};

// ── fz battery % from voltage (3V_2100) ─────────────────────────────

namespace {

// z2m "3V_2100": piecewise linear, Math.round.
std::uint32_t pct_3v_2100(std::uint32_t mv) {
    double p = 100.0;
    if (mv < 2100)      p = 0.0;
    else if (mv < 2440) p = 6.0 - ((2440.0 - mv) * 6.0) / 340.0;
    else if (mv < 2740) p = 18.0 - ((2740.0 - mv) * 12.0) / 300.0;
    else if (mv < 2900) p = 42.0 - ((2900.0 - mv) * 24.0) / 160.0;
    else if (mv < 3000) p = 100.0 - ((3000.0 - mv) * 58.0) / 100.0;
    return static_cast<std::uint32_t>(p + 0.5);
}

bool fz_battery_3v_2100(const DecodedMessage& msg,
                        const FzConverter&,
                        const PreparedDefinition&,
                        RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("32");  // batteryVoltage
    if (!v || v->type != ValueType::Uint || v->u >= 255) return false;
    const std::uint32_t mv = static_cast<std::uint32_t>(v->u) * 100;
    Value volt{}; volt.type = ValueType::Uint; volt.u = mv;
    Value pct{};  pct.type  = ValueType::Uint; pct.u  = pct_3v_2100(mv);
    out.put("voltage", volt);
    out.put("battery", pct);
    return true;
}

}  // namespace

extern const FzConverter kFzBattery3V2100{
    .family            = FrameFamily::Zcl,
    .cluster           = "genPowerCfg",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                          type_bit(MessageType::ReadResponse),
    .command_id        = ::zhc::WILDCARD_CMD_ID,
    .attr_id           = ::zhc::WILDCARD_ATTR_ID,
    .endpoint          = ::zhc::WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_battery_3v_2100 },
    .user_config       = nullptr,
};

namespace {
constexpr ::zhc::generic::ZclAttrRow kBinaryInputRows[] = {
    {0x0055, "state", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool},
};
constexpr ::zhc::generic::ZclAttrMap kBinaryInputMap{kBinaryInputRows, 1};
}  // namespace

extern const FzConverter kFzBinaryInputOnOff = ::zhc::generic::zcl_attr_fz("genBinaryInput", &kBinaryInputMap);

// ── scenes / center (W6-T7a) ────────────────────────────────────────
namespace {
bool fz_legrand_scenes(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.raw_body.size() < 2) return false;   // recall body: groupid u16, sceneid u8
    const std::uint16_t group = static_cast<std::uint16_t>(
        msg.raw_body[0] | (static_cast<std::uint16_t>(msg.raw_body[1]) << 8));
    const char* label;
    switch (group) {
        case 65527: label = "enter";        break;
        case 65526: label = "leave";        break;
        case 65524: label = "sleep";        break;
        case 65525: label = "wakeup";       break;
        case 65518: label = "ambiance_I";   break;
        case 65519: label = "ambiance_II";  break;
        case 65520: label = "ambiance_III"; break;
        default:    label = "default";      break;
    }
    Value v{}; v.type = ValueType::StringRef; v.str = label;
    out.put("action", v);
    return true;
}
bool fz_legrand_center(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr std::uint8_t kSig[6] = {21, 33, 16, 0, 3, 255};
    if (msg.raw_data.size() != sizeof(kSig) || std::memcmp(msg.raw_data.data(), kSig, sizeof(kSig)) != 0) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = "center";
    out.put("action", v);
    return true;
}
}  // namespace

extern const FzConverter kFzLegrandScenes{
    .family = FrameFamily::Zcl, .cluster = "genScenes", .type_mask = type_bit(MessageType::Command),
    .command_id = 0x05, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ClientToServer, .fn = {.zcl_fn = fz_legrand_scenes},
    .user_config = nullptr};
extern const FzConverter kFzLegrandCenter{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificLegrandDevices", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ClientToServer, .fn = {.zcl_fn = fz_legrand_center},
    .user_config = nullptr};

}  // namespace zhc::legrand
