// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared lumi converters.
//
// z2m-source: zigbee-herdsman-converters/src/lib/lumi.ts

#include "definitions/lumi/_shared.hpp"
#include "definitions/_generic/_shared.hpp"   // ZclWriteSpec / tz_zcl_write_attr

#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <iterator>
#include <utility>

#include "zhc/runtime/dispatch.hpp"
#include "zhc/zcl/foundation.hpp"

namespace zhc::lumi {

namespace {

constexpr std::uint16_t ATTR_LUMI_BASIC = 0xFF01;

// `3000 - 2850` mV range — z2m's default CR2032 curve.
constexpr std::uint32_t BATT_MV_LO = 2850;
constexpr std::uint32_t BATT_MV_HI = 3000;

std::uint8_t voltage_to_pct(std::uint64_t mv) {
    if (mv >= BATT_MV_HI) return 100;
    if (mv <= BATT_MV_LO) return 0;
    return static_cast<std::uint8_t>(
        ((mv - BATT_MV_LO) * 100) / (BATT_MV_HI - BATT_MV_LO));
}

// The MI-struct converters parse into `msg.mi_struct_arena` with keys in a
// scratch on their own stack: empty the arena on every return, so nothing
// after them can read a key from a dead frame (review ZR-07).
struct ArenaKeysScope {
    FixedPayload<ZHC_MI_STRUCT_CAP>& arena;
    ~ArenaKeysScope() { arena.count = 0; }
};

// z2m numericAttributes2Payload cases "100" / "101" / "102" (lumi_basic and
// lumi_specific alike) on the switches and relays it lists: a relay's state,
// value === 1 ? ON : OFF. Null for any other model or tag.
const char* relay_state_key(const char* model, const char* tag) {
    if (!model) return nullptr;
    auto any = [model](std::initializer_list<const char*> ms) {
        for (const char* m : ms)
            if (std::strcmp(model, m) == 0) return true;
        return false;
    };
    if (std::strcmp(tag, "100") == 0) {
        // The default branch (a model none of the cases names): `state`. Taken for
        // the single-relay plugs and the lights, whose tag 100 is the relay / light.
        if (any({"QBCZ11LM", "ZNCZ02LM", "ZNCZ04LM", "ZNCZ11LM", "ZNCZ12LM", "ZNCZ15LM", "QBCZ14LM", "SP-EUC01",
                 "WP-P01D", "SP-P06E", "SP-P05D", "SP-P06D", "ZNLDP12LM", "ZNLDP13LM", "SSWQD03LM", "SSWQD22LM",
                 "ZNDDQDQ11LM", "ZNDDQDQ12LM", "ZNDDQDQ13LM", "T2_E27", "T2_E27_CCT", "LGYCDD01LM",
                 "XDD11LM", "XDD12LM", "XDD13LM", "SSWQDYH02", "TDL01LM", "SSM-U02", "DLKZMK12LM"}))
            return "state";
        if (any({"QBCZ15LM"})) return "state_relay";
        if (any({"LLKZMK11LM"})) return "state_l1";
        if (any({"QBKG18LM", "QBKG20LM", "QBKG31LM", "QBKG39LM", "QBKG41LM", "QBKG12LM", "QBKG03LM", "QBKG25LM"}))
            return "state_left";
    } else if (std::strcmp(tag, "101") == 0) {
        if (any({"QBCZ15LM"})) return "state_usb";
        if (any({"QBKG25LM", "QBKG33LM", "QBKG34LM"})) return "state_center";
        if (any({"LLKZMK11LM"})) return "state_l2";
        if (any({"QBKG18LM", "QBKG20LM", "QBKG31LM", "QBKG39LM", "QBKG41LM", "QBKG12LM", "QBKG03LM"}))
            return "state_right";
    } else if (std::strcmp(tag, "102") == 0) {
        if (any({"QBKG25LM", "QBKG33LM", "QBKG34LM"})) return "state_right";
    }
    return nullptr;
}

// Publish `key` = (value == 1) for a relay-state tag; false for a non-number.
bool put_relay_state(const char* key, const Value& v, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value s{};
    s.type = ValueType::Bool;
    if (v.type == ValueType::Bool)      s.b = v.b;
    else if (v.type == ValueType::Uint) s.b = v.u == 1;
    else if (v.type == ValueType::Int)  s.b = v.i == 1;
    else return false;
    return out.put(key, s);
}

bool model_in(const char* model, std::initializer_list<const char*> ms) {
    for (const char* m : ms)
        if (std::strcmp(model, m) == 0) return true;
    return false;
}

// z2m numericAttributes2Payload's per-model sensor cases, for an MI-struct tag
// (lumi_basic) or a 0x00F7 heartbeat tag (lumi_specific; `heartbeat`):
//   6    trigger_count = (low 16 bits) - 1        MCCGQ11LM, SJCGQ11LM
//   10   switch_type {1 toggle, 2 momentary}, other values nothing
//                                                 SSM-U01, DLKZMK11LM, SSM-U02, DLKZMK12LM
//   100  click_mode {1 fast, 2 multi}             WXKG14LM, WXKG16LM, WXKG17LM
//        occupancy                                RTCGQ15LM
//        temperature / 100 (-65..65)              VOCKQJK11LM
//        contact = (value == 0)                   MCCGQ11LM, MCCGQ14LM
//        water_leak = (value == 1)                SJCGQ13LM
//   101  illuminance (0 above 65000)              RTCGQ12LM, RTCGQ14LM, RTCGQ15LM
//        humidity / 100 (0..100)                  VOCKQJK11LM
//        presence {0 false, 1 true, 255 none}     RTCZCGQ11LM
//        battery (MI struct only)                 ZNCLDJ12LM
//   SRTS-A01 heartbeat (lumi_trv's trv.decodeHeartbeat): 101 setup (== 3) +
//        preset {0 manual, 1 auto, 2 away}, 102 local_temperature / 100,
//        104 valve_alarm (== 1), 105 battery
//   103  monitoring_mode {0 undirected, 1 left_right}             RTCZCGQ11LM
//   105  motion_sensitivity {1 low, 2 medium, 3 high}            RTCGQ13LM
//        approach_distance {0 far, 1 medium, 2 near}             RTCZCGQ11LM
//        detection_interval                                       RTCGQ14LM
//   106  motion_sensitivity, 107 trigger_indicator = (value == 1) RTCGQ14LM
//   155  operation_mode {0 action_mode, 1 scene_mode}  CTP-R01, heartbeat only
// (FP1's tag 102 is presence_event or motion_sensitivity by its firmware's
// applicationVersion, which converters do not see: not read.)
bool lumi_model_tag(const char* model, const char* tag, const Value& v, bool heartbeat,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!model) return false;
    double d = 0;
    if (v.type == ValueType::Uint)       d = static_cast<double>(v.u);
    else if (v.type == ValueType::Int)   d = static_cast<double>(v.i);
    else if (v.type == ValueType::Float) d = v.f;
    else if (v.type == ValueType::Bool)  d = v.b ? 1 : 0;
    else return false;
    const auto n = static_cast<std::int64_t>(d);
    Value o{};
    auto put_bool = [&](const char* key, bool b) { o.type = ValueType::Bool; o.b = b; return out.put(key, o); };
    auto put_num = [&](const char* key, double x) { o.type = ValueType::Float; o.f = static_cast<float>(x); return out.put(key, o); };
    auto put_int = [&](const char* key, std::int64_t x) { o.type = ValueType::Int; o.i = x; return out.put(key, o); };
    auto put_enum = [&](const char* key, std::initializer_list<const char*> labels, std::int64_t first) {
        const std::int64_t i = n - first;
        if (i < 0 || i >= static_cast<std::int64_t>(labels.size())) return false;
        o.type = ValueType::StringRef;
        o.str = labels.begin()[i];
        return out.put(key, o);
    };
    const int t = std::atoi(tag);
    switch (t) {
        case 6:
            if (model_in(model, {"MCCGQ11LM", "SJCGQ11LM"})) return put_int("trigger_count", (n & 0xFFFF) - 1);
            break;
        case 10:
            // z2m #17961: SSM-U02 sends 29146 here sometimes.
            if (model_in(model, {"SSM-U01", "DLKZMK11LM", "SSM-U02", "DLKZMK12LM"}) && (n == 1 || n == 2))
                return put_enum("switch_type", {"toggle", "momentary"}, 1);
            break;
        case 100:
            if (model_in(model, {"WXKG14LM", "WXKG16LM", "WXKG17LM"})) return put_enum("click_mode", {"fast", "multi"}, 1);
            if (model_in(model, {"RTCGQ15LM"})) return put_bool("occupancy", n != 0);
            if (model_in(model, {"VOCKQJK11LM"})) return d / 100 > -65 && d / 100 < 65 && put_num("temperature", d / 100);
            if (model_in(model, {"MCCGQ11LM", "MCCGQ14LM"})) return put_bool("contact", n == 0);
            if (model_in(model, {"SJCGQ13LM"})) return put_bool("water_leak", n == 1);
            break;
        case 101:
            if (model_in(model, {"RTCGQ12LM", "RTCGQ14LM", "RTCGQ15LM"})) return put_int("illuminance", n > 65000 ? 0 : n);
            if (model_in(model, {"VOCKQJK11LM"})) return d / 100 >= 0 && d / 100 <= 100 && put_num("humidity", d / 100);
            if (model_in(model, {"RTCZCGQ11LM"})) return (n == 0 || n == 1) && put_bool("presence", n == 1);
            // The heartbeat's own battery cases cover 101 there.
            if (!heartbeat && model_in(model, {"ZNCLDJ12LM"})) return put_int("battery", n);
            // SRTS-A01 lumi_trv heartbeat (trv.decodeHeartbeat): trv.decodePreset.
            if (heartbeat && model_in(model, {"SRTS-A01"})) {
                put_bool("setup", n == 3);
                return n > 2 || put_enum("preset", {"manual", "auto", "away"}, 0);
            }
            break;
        case 102:
            if (heartbeat && model_in(model, {"SRTS-A01"})) return put_num("local_temperature", d / 100);
            break;
        case 104:
            if (heartbeat && model_in(model, {"SRTS-A01"})) return put_bool("valve_alarm", n == 1);
            break;
        case 103:
            if (model_in(model, {"RTCZCGQ11LM"})) return put_enum("monitoring_mode", {"undirected", "left_right"}, 0);
            break;
        case 105:
            if (heartbeat && model_in(model, {"SRTS-A01"})) return put_int("battery", n);
            if (model_in(model, {"RTCGQ13LM"})) return put_enum("motion_sensitivity", {"low", "medium", "high"}, 1);
            if (model_in(model, {"RTCZCGQ11LM"})) return put_enum("approach_distance", {"far", "medium", "near"}, 0);
            if (model_in(model, {"RTCGQ14LM"})) return put_int("detection_interval", n);
            break;
        case 106:
            if (model_in(model, {"RTCGQ14LM"})) return put_enum("motion_sensitivity", {"low", "medium", "high"}, 1);
            break;
        case 107:
            if (model_in(model, {"RTCGQ14LM"})) return put_bool("trigger_indicator", n == 1);
            break;
        case 155:
            if (heartbeat && model_in(model, {"CTP-R01"}))
                return put_enum("operation_mode", {"action_mode", "scene_mode"}, 0);
            break;
        default:
            break;
    }
    return false;
}

}  // namespace

bool fz_lumi_basic(const DecodedMessage& msg,
                    const FzConverter& self,
                    const PreparedDefinition& def,
                    RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // z2m numericAttributes2Payload case "1028" (genBasic 0x0404 on the curtain
    // motors): motor_state {0 stopped, 1 opening, 2 closing}, running = value != 0.
    bool motor = false;
    if (const Value* m = msg.payload.find("1028"); m && m->type == ValueType::Uint) {
        static constexpr const char* kMotor[] = {"stopped", "opening", "closing"};
        if (m->u < std::size(kMotor)) {
            Value s{}; s.type = ValueType::StringRef; s.str = kMotor[m->u];
            out.put("motor_state", s);
        }
        Value r{}; r.type = ValueType::Bool; r.b = m->u != 0;
        out.put("running", r);
        motor = true;
        // lumiReadPositionOnReport("genBasic") (ZNCLDJ11LM): read the position once
        // the motor stops.
        if (m->u == 0 && msg.type == MessageType::AttributeReport && def.model &&
            std::strcmp(def.model, "ZNCLDJ11LM") == 0 && ctx.configure_read) {
            static constexpr std::uint8_t kPresentValue[] = {0x55, 0x00};
            ctx.configure_read(ctx.device_index, 1, 0x000D, kPresentValue, 1, 0);
        }
    }
    // Xiaomi packs everything into attr 0xFF01 (= "65281" decimal key
    // when no static map was supplied to the decoder).
    const Value* v = msg.payload.find("65281");
    if (!v || v->type != ValueType::BytesRef) return motor;

    // Parse into `msg.mi_struct_arena` (mutable) to keep this function
    // off the hot task-stack path. The keys go into a local scratch
    // (~192 B), so the arena is emptied again on every return.
    auto& tlv = msg.mi_struct_arena;
    tlv = FixedPayload<ZHC_MI_STRUCT_CAP>{};
    const ArenaKeysScope keys_scope{tlv};
    char key_scratch[8 * ZHC_MI_STRUCT_CAP];
    if (!parse_mi_struct(v->bytes, key_scratch, sizeof(key_scratch), tlv)) {
        return motor;
    }

    const auto* opts = static_cast<const LumiBasicOpts*>(self.user_config);
    bool emitted_anything = motor;
    for (std::uint8_t i = 0; i < tlv.count; ++i) {
        const auto& kv = tlv.items[i];

        if (const char* rk = relay_state_key(def.model, kv.key); rk && put_relay_state(rk, kv.value, out)) {
            emitted_anything = true;
            continue;
        }
        if (lumi_model_tag(def.model, kv.key, kv.value, false, out)) {
            emitted_anything = true;
            continue;
        }

        // Opt-in tags (LumiBasicOpts). Raw pass-through, like z2m.
        if (opts && kv.value.type != ValueType::BytesRef) {
            const char* key = nullptr;
            if (opts->energy && std::strcmp(kv.key, "149") == 0) key = "energy";
            else if (opts->tag100_key && std::strcmp(kv.key, "100") == 0) key = opts->tag100_key;
            if (key) {
                out.put(key, kv.value);
                emitted_anything = true;
                continue;
            }
            // z2m numericAttributes2Payload cases 150 / 151 / 152.
            const bool num = kv.value.type == ValueType::Uint || kv.value.type == ValueType::Int ||
                             kv.value.type == ValueType::Float;
            const char* mkey = !opts->meter || !num           ? nullptr
                             : std::strcmp(kv.key, "150") == 0 ? "voltage"
                             : std::strcmp(kv.key, "151") == 0 ? "current"
                             : std::strcmp(kv.key, "152") == 0 ? "power" : nullptr;
            if (mkey) {
                const bool raw_current = def.model && std::strcmp(def.model, "LLKZMK11LM") == 0;
                const double scale = mkey[0] == 'v' ? 0.1 : (mkey[0] == 'c' && !raw_current) ? 0.001 : 1.0;
                Value o = kv.value;
                if (scale != 1.0) {
                    const double d = kv.value.type == ValueType::Uint ? static_cast<double>(kv.value.u)
                                   : kv.value.type == ValueType::Int  ? static_cast<double>(kv.value.i)
                                                                      : static_cast<double>(kv.value.f);
                    o = Value{};
                    o.type = ValueType::Float;
                    o.f = static_cast<float>(d * scale);
                }
                out.put(mkey, o);
                emitted_anything = true;
                continue;
            }
        }

        // Tag 0x01 — battery voltage in millivolts (u16). z2m adds `battery` only for
        // a model with meta.battery; the meter's mains devices have none (their tag 150
        // overwrites `voltage` in V).
        if (std::strcmp(kv.key, "1") == 0 &&
            kv.value.type == ValueType::Uint) {
            Value voltage{}; voltage.type = ValueType::Uint;
            voltage.u = kv.value.u;
            out.put("voltage", voltage);
            emitted_anything = true;
            if (opts && (opts->meter || opts->tag1_voltage_only)) continue;

            Value battery{}; battery.type = ValueType::Uint;
            if (opts && opts->max_mv > opts->min_mv) {
                // z2m batteryVoltageToPercentage {min, max}: rounded, clamped.
                const double lo = opts->min_mv, hi = opts->max_mv;
                const double c = std::fmin(std::fmax(static_cast<double>(kv.value.u), lo), hi);
                battery.u = static_cast<std::uint64_t>(std::floor((c - lo) / (hi - lo) * 100.0 + 0.5));
            } else {
                battery.u = voltage_to_pct(kv.value.u);
            }
            out.put("battery", battery);
            emitted_anything = true;
            continue;
        }

        // Tag 0x03 — device temperature in °C (i8).
        if (std::strcmp(kv.key, "3") == 0 &&
            kv.value.type == ValueType::Int) {
            Value tv{}; tv.type = ValueType::Int; tv.i = kv.value.i;
            out.put("device_temperature", tv);
            emitted_anything = true;
            continue;
        }

        // Tag 0x05 — power outage counter (u16). z2m reports `value - 1`
        // (lib/lumi.ts numericAttributes2Payload, case "5"). Tag 0x04 is
        // mode_switch and only on wall-switch models — it yields nothing for
        // WXKG01LM — so the old tag-4-no-offset read was both the wrong tag and
        // missing the -1. Guard the unsigned subtraction against a 0 input.
        if (std::strcmp(kv.key, "5") == 0 &&
            kv.value.type == ValueType::Uint) {
            Value cv{}; cv.type = ValueType::Uint;
            cv.u = (kv.value.u > 0) ? (kv.value.u - 1) : 0;
            out.put("power_outage_count", cv);
            emitted_anything = true;
            continue;
        }
    }
    return emitted_anything;
}

extern const FzConverter kFzLumiBasic{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_basic },
    .user_config       = nullptr,
};

namespace {
// z2m lumi_bulb_interval (lumiLight): {state: data["100"] === 1 ? "ON" : "OFF",
// brightness: data["101"], color_temp: data["102"]} from the 0xFF01 struct.
bool fz_lumi_bulb_interval(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                           RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("65281");
    if (!v || v->type != ValueType::BytesRef) return false;
    auto& tlv = msg.mi_struct_arena;
    tlv = FixedPayload<ZHC_MI_STRUCT_CAP>{};
    const ArenaKeysScope keys_scope{tlv};
    char key_scratch[8 * ZHC_MI_STRUCT_CAP];
    if (!parse_mi_struct(v->bytes, key_scratch, sizeof(key_scratch), tlv)) return false;
    const Value* s = tlv.find("100");
    Value st{};
    st.type = ValueType::Bool;
    st.b = s && ((s->type == ValueType::Bool && s->b) || (s->type == ValueType::Uint && s->u == 1));
    out.put("state", st);
    if (const Value* b = tlv.find("101"); b && b->type != ValueType::BytesRef) out.put("brightness", *b);
    if (const Value* c = tlv.find("102"); c && c->type != ValueType::BytesRef) out.put("color_temp", *c);
    return true;
}

constexpr LumiBasicOpts kLumiBasicEnergyOpts{ .energy = true, .tag100_key = nullptr };
}  // namespace

extern const FzConverter kFzLumiBulbInterval{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_bulb_interval },
    .user_config       = nullptr,
};

extern const FzConverter kFzLumiBasicEnergy{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_basic },
    .user_config       = &kLumiBasicEnergyOpts,
};

namespace {
constexpr LumiBasicOpts kLumiBasicMeterOpts{ .energy = true, .tag100_key = nullptr, .meter = true };
}  // namespace

extern const FzConverter kFzLumiBasicMeter{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_basic },
    .user_config       = &kLumiBasicMeterOpts,
};

namespace {
constexpr LumiBasicOpts kLumiBasicVoltageOpts{ .energy = false, .tag100_key = nullptr, .tag1_voltage_only = true };
}  // namespace

extern const FzConverter kFzLumiBasicVoltage{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_basic },
    .user_config       = &kLumiBasicVoltageOpts,
};

// ── Multistate action mapper ────────────────────────────────────────

namespace {
constexpr LumiActionEntry kDefaultLumiActionEntries[] = {
    {0,   "hold"},
    {1,   "single"},
    {2,   "double"},
    {3,   "triple"},
    {255, "release"},
};
}  // namespace

extern const LumiActionMap kDefaultLumiActionMap{
    .entries = kDefaultLumiActionEntries,
    .count   = sizeof(kDefaultLumiActionEntries) /
               sizeof(kDefaultLumiActionEntries[0]),
};

bool fz_lumi_action_multistate(const DecodedMessage& msg,
                                const FzConverter& self,
                                const PreparedDefinition&,
                                RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");  // 0x0055 → "85"
    if (!v || v->type != ValueType::Uint) return false;

    // Per-device action map lives in user_config; fallback to the
    // canonical 5-entry map when a device doesn't supply one.
    const auto* map = static_cast<const LumiActionMap*>(self.user_config);
    if (!map || !map->entries || map->count == 0) map = &kDefaultLumiActionMap;

    const char* label = nullptr;
    for (std::uint8_t i = 0; i < map->count; ++i) {
        if (map->entries[i].value == v->u) {
            label = map->entries[i].action;
            break;
        }
    }
    if (!label) return false;

    Value action{}; action.type = ValueType::StringRef; action.str = label;
    out.put("action", action);

    if (auto* st = ctx.device_state()) {
        st->counter += 1;
        Value clicks{}; clicks.type = ValueType::Uint; clicks.u = st->counter;
        out.put("click_count", clicks);
    }
    return true;
}

bool fz_lumi_action_WXKG01LM(const DecodedMessage& msg,
                               const FzConverter&,
                               const PreparedDefinition&,
                               RuntimeContext& ctx,
                               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Click-count variant: attr 0x8000 present → map directly.
    if (const Value* count = msg.payload.find("32768")) {
        std::uint64_t n = 0;
        if (count->type == ValueType::Uint)      n = count->u;
        else if (count->type == ValueType::Int)  n = static_cast<std::uint64_t>(count->i);
        else return false;

        const char* label;
        switch (n) {
            case 1:  label = "single";    break;
            case 2:  label = "double";    break;
            case 3:  label = "triple";    break;
            case 4:  label = "quadruple"; break;
            default: label = "many";      break;
        }
        Value a{}; a.type = ValueType::StringRef; a.str = label;
        out.put("action", a);
        return true;
    }

    // Press / release state machine on attr 0x0000.
    const Value* onoff = msg.payload.find("0");
    if (!onoff) return false;
    std::uint64_t state;
    if (onoff->type == ValueType::Bool)      state = onoff->b ? 1 : 0;
    else if (onoff->type == ValueType::Uint) state = onoff->u;
    else return false;

    auto* st = ctx.device_state();
    const std::uint32_t now = ctx.now();
    // Reserve 0 as "no press recorded"; bias all timestamps by 1 so a
    // wall-clock of 0 still counts as an active press.
    const std::uint32_t press_mark = now == 0 ? 1 : now;

    if (state == 0) {
        if (st) st->press_start_ms = press_mark;
        // Claim the frame even though we emit nothing — the press-down
        // edge is part of our state machine, not an unhandled event.
        // Returning true keeps the dispatch layer from logging
        // `(no match)` for the half of each press we intentionally
        // consume silently.
        return true;
    }
    if (state == 1) {
        if (!st || st->press_start_ms == 0) return false;
        const std::uint32_t dur = press_mark - st->press_start_ms;
        st->press_start_ms = 0;

        Value action{}; action.type = ValueType::StringRef;
        action.str = (dur >= 1000) ? "hold" : "single";
        out.put("action", action);

        Value duration{}; duration.type = ValueType::Uint; duration.u = dur;
        out.put("duration", duration);
        return true;
    }
    // state outside {0,1} without a click-count attr — bad frame.
    return false;
}

extern const FzConverter kFzLumiActionWXKG01LM{
    .family            = FrameFamily::Zcl,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_action_WXKG01LM },
    .user_config       = nullptr,
};

extern const FzConverter kFzLumiActionMultistate{
    .family            = FrameFamily::Zcl,
    .cluster           = "genMultistateInput",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_action_multistate },
    .user_config       = nullptr,
};

namespace {
// z2m hasAlreadyProcessedMessage: a transaction number the same endpoint sent in
// the last 10 s is a re-send. Per button (its place in the lookup, 0 without one)
// DeviceRuntimeState::scratch[2..15] keeps {tsn, 0x80 | seconds & 0x7F}.
// ponytail: the last number per button in whole seconds, not z2m's five per
// endpoint in ms; a re-send behind another press of the same button gets through.
constexpr std::size_t  kTsnSlot    = 2;
constexpr std::uint8_t kTsnButtons = 7;
bool already_processed(RuntimeContext& ctx, std::uint8_t button, std::uint8_t tsn) {
    DeviceRuntimeState* st = ctx.device_state();
    if (!st || button >= kTsnButtons) return false;
    std::uint8_t* s = &st->scratch[kTsnSlot + 2u * button];
    const auto tick = static_cast<std::uint8_t>((ctx.now() / 1000u) & 0x7Fu);
    if ((s[1] & 0x80) && s[0] == tsn && ((tick - s[1]) & 0x7F) < 10) return true;
    s[0] = tsn;
    s[1] = static_cast<std::uint8_t>(0x80 | tick);
    return false;
}
}  // namespace

// z2m lumi_action_multistate, wall-switch branch (see the header).
bool fz_lumi_switch_action(const DecodedMessage& msg, const FzConverter& self,
                           const PreparedDefinition&, RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");   // presentValue 0x0055
    if (!v || v->type != ValueType::Uint) return false;
    const auto* lookup = static_cast<const LumiButtons*>(self.user_config);
    const LumiActionMap& actions = lookup && lookup->actions ? *lookup->actions : kDefaultLumiActionMap;
    const char* action = nullptr;
    for (std::uint8_t i = 0; i < actions.count && !action; ++i)
        if (actions.entries[i].value == v->u) action = actions.entries[i].action;
    if (!action) return false;

    const char* button = nullptr;
    std::uint8_t slot = 0;
    for (std::uint8_t i = 0; lookup && i < lookup->count && !button; ++i)
        if (lookup->buttons[i].endpoint == msg.src_endpoint) { button = lookup->buttons[i].name; slot = i; }
    if (lookup && lookup->count && !button) return false;
    // A re-send: claimed, nothing published.
    if (lookup && lookup->dedup && already_processed(ctx, slot, msg.transaction_sequence)) return true;

    if (button) {
        char buf[32];
        const int n = std::snprintf(buf, sizeof(buf), "%s_%s", action, button);
        if (n <= 0 || static_cast<std::size_t>(n) >= sizeof(buf)) return false;
        action = ctx.alloc_str(buf, static_cast<std::size_t>(n));
        if (!action) return false;
    }
    Value a{};
    a.type = ValueType::StringRef;
    a.str  = action;
    out.put("action", a);
    return true;
}

namespace {
constexpr LumiActionEntry kT1ActionEntries[] = {{1, "single"}, {2, "double"}};
constexpr LumiActionMap kT1Actions{kT1ActionEntries, sizeof(kT1ActionEntries) / sizeof(kT1ActionEntries[0])};
constexpr LumiButton kButtonsLR5[] = {{5, "left"}, {6, "right"}, {7, "both"}};
constexpr LumiButton kButtonsLR[]  = {{41, "left"}, {42, "right"}, {51, "both"}};
constexpr LumiButton kButtonsLCR[] = {{41, "left"},        {42, "center"},     {43, "right"},       {51, "left_center"},
                                      {52, "left_right"},  {53, "center_right"}, {61, "all"}};
constexpr LumiButton kButtonsOnOff[] = {{4, "left"}, {5, "right"}, {6, "both"}};
// lumi_action_multistate: de-duplicated (see already_processed).
constexpr LumiButtons kMapPlain{nullptr, 0, nullptr, true};
constexpr LumiButtons kMapLR5{kButtonsLR5, sizeof(kButtonsLR5) / sizeof(kButtonsLR5[0]), nullptr, true};
constexpr LumiButtons kMapLR{kButtonsLR, sizeof(kButtonsLR) / sizeof(kButtonsLR[0]), nullptr, true};
constexpr LumiButtons kMapLCR{kButtonsLCR, sizeof(kButtonsLCR) / sizeof(kButtonsLCR[0]), nullptr, true};
// lumiAction (actionEnumLookup): no de-dup in z2m.
constexpr LumiButtons kMapT1{nullptr, 0, &kT1Actions};
constexpr LumiButtons kMapT1LR{kButtonsLR, sizeof(kButtonsLR) / sizeof(kButtonsLR[0]), &kT1Actions};
constexpr LumiButtons kMapT1LCR{kButtonsLCR, sizeof(kButtonsLCR) / sizeof(kButtonsLCR[0]), &kT1Actions};
constexpr LumiButtons kMapOnOff{kButtonsOnOff, sizeof(kButtonsOnOff) / sizeof(kButtonsOnOff[0])};
}  // namespace

extern const FzConverter kFzLumiSwitchAction      = lumi_switch_action_converter(&kMapPlain);
extern const FzConverter kFzLumiSwitchActionLR5   = lumi_switch_action_converter(&kMapLR5);
extern const FzConverter kFzLumiSwitchActionLR    = lumi_switch_action_converter(&kMapLR);
extern const FzConverter kFzLumiSwitchActionLCR   = lumi_switch_action_converter(&kMapLCR);
extern const FzConverter kFzLumiSwitchActionT1    = lumi_switch_action_converter(&kMapT1);
extern const FzConverter kFzLumiSwitchActionT1LR  = lumi_switch_action_converter(&kMapT1LR);
extern const FzConverter kFzLumiSwitchActionT1LCR = lumi_switch_action_converter(&kMapT1LCR);

namespace {
constexpr LumiButton kButtonsLRB[] = {{1, "left"}, {2, "right"}, {3, "both"}};
constexpr LumiButtons kMapLRB{kButtonsLRB, sizeof(kButtonsLRB) / sizeof(kButtonsLRB[0]), nullptr, true};
}  // namespace
extern const FzConverter kFzLumiSwitchActionLRB = lumi_switch_action_converter(&kMapLRB);

// z2m fz.command_toggle on the H1 wireless switches in command mode (see the header).
namespace {
constexpr bool kToggleEp = true;
bool fz_lumi_command_toggle(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                            RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::uint8_t ep = msg.src_endpoint;
    // hasAlreadyProcessedMessage, per endpoint: the slot lumi_action_multistate uses there.
    if (ep >= 1 && already_processed(ctx, static_cast<std::uint8_t>(ep - 1), msg.transaction_sequence)) return true;
    Value a{};
    a.type = ValueType::StringRef;
    a.str  = "toggle";
    if (self.user_config) {   // meta.multiEndpoint: postfixWithEndpointName → toggle_<endpoint ID>
        char b[16];
        const int n = std::snprintf(b, sizeof(b), "toggle_%u", unsigned(ep));
        a.str = ctx.alloc_str(b, static_cast<std::size_t>(n));
        if (!a.str) return false;
    }
    return out.put("action", a);
}
constexpr FzConverter command_toggle_fz(const void* opts) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "genOnOff",
        .type_mask         = type_bit(MessageType::Command),
        .command_id        = 0x02,   // toggle
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ClientToServer,
        .fn                = { .zcl_fn = fz_lumi_command_toggle },
        .user_config       = opts,
    };
}
}  // namespace
extern const FzConverter kFzLumiCommandToggle   = command_toggle_fz(nullptr);
extern const FzConverter kFzLumiCommandToggleEp = command_toggle_fz(&kToggleEp);

// z2m lumiAction (see the header).
namespace {
constexpr LumiActionEntry kHSDREntries[] = {{0, "hold"}, {1, "single"}, {2, "double"}, {255, "release"}};
constexpr LumiActionEntry kSingleEntries[] = {{1, "single"}};
}  // namespace
extern const LumiActionMap kLumiActionsHSDR{kHSDREntries, sizeof(kHSDREntries) / sizeof(kHSDREntries[0])};
extern const LumiActionMap kLumiActionsSingle{kSingleEntries, sizeof(kSingleEntries) / sizeof(kSingleEntries[0])};
namespace {
constexpr LumiButton kButtonsTB41[] = {{41, "top"}, {42, "bottom"}, {51, "both"}};
constexpr LumiButton kButtonsTCBW[] = {{1, "top"}, {2, "center"}, {3, "bottom"}, {4, "wireless"}};
constexpr LumiButton kButtonsTCB[]  = {{1, "top"}, {2, "center"}, {3, "bottom"}};
constexpr LumiButton kButtonsTB[]   = {{1, "top"}, {2, "bottom"}};
constexpr LumiButtons kMapTB41{kButtonsTB41, sizeof(kButtonsTB41) / sizeof(kButtonsTB41[0]), nullptr,
                               true};   // lumi_action_multistate: de-duplicated
constexpr LumiButtons kMapHSDR{nullptr, 0, &kLumiActionsHSDR};
constexpr LumiButtons kMapSingle{nullptr, 0, &kLumiActionsSingle};
constexpr LumiButtons kMapHSDRTB{kButtonsTB, sizeof(kButtonsTB) / sizeof(kButtonsTB[0]), &kLumiActionsHSDR};
constexpr LumiButtons kMapHSDRTCB{kButtonsTCB, sizeof(kButtonsTCB) / sizeof(kButtonsTCB[0]), &kLumiActionsHSDR};
constexpr LumiButtons kMapHSDRTCBW{kButtonsTCBW, sizeof(kButtonsTCBW) / sizeof(kButtonsTCBW[0]), &kLumiActionsHSDR};
}  // namespace
extern const FzConverter kFzLumiSwitchActionTB                    = lumi_switch_action_converter(&kMapTB41);
extern const FzConverter kFzLumiActionHSDR                        = lumi_switch_action_converter(&kMapHSDR);
extern const FzConverter kFzLumiActionSingle                      = lumi_switch_action_converter(&kMapSingle);
extern const FzConverter kFzLumiActionHSDRTopBottom               = lumi_switch_action_converter(&kMapHSDRTB);
extern const FzConverter kFzLumiActionHSDRTopCenterBottom         = lumi_switch_action_converter(&kMapHSDRTCB);
extern const FzConverter kFzLumiActionHSDRTopCenterBottomWireless = lumi_switch_action_converter(&kMapHSDRTCBW);

// z2m lumiSlider (see the header).
namespace {
bool fz_lumi_slider(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* a = msg.payload.find("652");
    if (!a) return false;
    if (a->type == ValueType::Uint && a->u >= 1 &&
        a->u <= sizeof(kLumiSliderActions) / sizeof(kLumiSliderActions[0])) {
        Value s{};
        s.type = ValueType::StringRef;
        s.str  = kLumiSliderActions[a->u - 1];
        out.put("action", s);
    }
    const std::pair<const char*, const char*> figures[] = {
        {"561", "action_slide_time"}, {"562", "action_slide_speed"},
        {"563", "action_slide_relative_displacement"}, {"769", "action_slide_time_delta"}};
    for (const auto& [attr, key] : figures)
        if (const Value* v = msg.payload.find(attr)) out.put(key, *v);
    return out.count != 0;
}
}  // namespace

extern const FzConverter kFzLumiSlider{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_slider },
    .user_config       = nullptr,
};

// z2m lumi_action, wall-switch branch (see the header).
namespace {
// JavaScript truthiness of a reported value.
bool truthy(const Value& v) {
    switch (v.type) {
        case ValueType::None:  return false;
        case ValueType::Bool:  return v.b;
        case ValueType::Uint:  return v.u != 0;
        case ValueType::Int:   return v.i != 0;
        case ValueType::Float: return v.f != 0.0f;
        default:               return true;
    }
}
// onOff (0x0000) as the report carries it: a boolean's raw byte, -1 if absent.
int onoff_raw(const DecodedMessage& msg) {
    const std::span<const std::uint8_t> b = msg.raw_body;
    for (std::size_t i = 0; i + 3 < b.size();) {
        const std::uint16_t attr = static_cast<std::uint16_t>(b[i] | (b[i + 1] << 8));
        const std::uint8_t type = b[i + 2];
        if (attr == 0x0000 && (type == 0x10 || type == 0x20)) return b[i + 3];
        Value skip{};
        const int n = parse_zcl_value(b.subspan(i + 3), type, skip);
        if (n < 0) break;
        i += 3 + static_cast<std::size_t>(n);
    }
    const Value* v = msg.payload.find("0");
    if (v && v->type == ValueType::Bool) return v->b ? 1 : 0;
    if (v && v->type == ValueType::Uint && v->u <= 0xFF) return static_cast<int>(v->u);
    return -1;
}
constexpr std::size_t kHoldSlot = 0;   // DeviceRuntimeState::scratch: held rockers, a bit per endpoint
}  // namespace

bool fz_lumi_onoff_action(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                          RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* o = static_cast<const LumiOnOffActionOpts*>(self.user_config);
    if (!o) return false;
    if (const Value* f = msg.payload.find("61440"); f && truthy(*f)) return false;
    if (o->only_endpoint && msg.src_endpoint != o->only_endpoint) return false;
    const int raw = onoff_raw(msg);
    const char* action = nullptr;
    if (o->hold_release) action = raw == 0 ? "hold" : raw == 1 ? "release" : raw == 2 ? "double" : nullptr;
    else if (raw == 0 || raw == 1) action = "single";
    if (!action) return false;

    const char* button = nullptr;
    for (std::uint8_t i = 0; o->buttons && i < o->buttons->count && !button; ++i)
        if (o->buttons->buttons[i].endpoint == msg.src_endpoint) button = o->buttons->buttons[i].name;

    // z2m globalStore "hold", per endpoint.
    const std::uint8_t bit = static_cast<std::uint8_t>(1u << (msg.src_endpoint & 7));
    auto* st = ctx.device_state();
    if (std::strcmp(action, "release") == 0)
        action = st && (st->scratch[kHoldSlot] & bit) ? "hold_release" : "single";
    if (st) {
        if (std::strcmp(action, "hold") == 0) st->scratch[kHoldSlot] |= bit;
        else st->scratch[kHoldSlot] &= static_cast<std::uint8_t>(~bit);
    }

    if (button) {
        char buf[32];
        const int n = std::snprintf(buf, sizeof(buf), "%s_%s", action, button);
        if (n <= 0 || static_cast<std::size_t>(n) >= sizeof(buf)) return false;
        action = ctx.alloc_str(buf, static_cast<std::size_t>(n));
        if (!action) return false;
    }
    Value a{};
    a.type = ValueType::StringRef;
    a.str  = action;
    out.put("action", a);
    return true;
}

namespace {
constexpr LumiOnOffActionOpts kOnOffHold{nullptr, 4, true};
constexpr LumiOnOffActionOpts kOnOffHoldLR{&kMapOnOff, 0, true};
constexpr LumiOnOffActionOpts kOnOffLR{&kMapOnOff, 0, false};
constexpr FzConverter lumi_onoff_action_converter(const LumiOnOffActionOpts* opts) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .no_action_group   = true,
        .cluster           = "genOnOff",
        .type_mask         = type_bit(MessageType::AttributeReport),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = &fz_lumi_onoff_action },
        .user_config       = opts,
    };
}
}  // namespace

extern const FzConverter kFzLumiOnOffActionHold   = lumi_onoff_action_converter(&kOnOffHold);
extern const FzConverter kFzLumiOnOffActionHoldLR = lumi_onoff_action_converter(&kOnOffHoldLR);
extern const FzConverter kFzLumiOnOffActionLR     = lumi_onoff_action_converter(&kOnOffLR);

// z2m lumiKnobRotation (see the header).
bool fz_lumi_knob_rotation(const DecodedMessage& msg, const FzConverter& self,
                           const PreparedDefinition&, RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* ev = msg.payload.find("570");
    if (!ev || ev->type != ValueType::Uint) return false;
    static constexpr const char* kActions[] = {"start_rotating", "rotation", "stop_rotating"};
    const std::uint64_t code = ev->u & 0x7F;
    if (code < 1 || code > 3) return false;
    Value a{};
    a.type = ValueType::StringRef;
    a.str  = kActions[code - 1];
    out.put("action", a);
    const auto* opts = static_cast<const LumiKnobOpts*>(self.user_config);
    const bool pressed = (ev->u & 0x80) != 0 ||
                         (opts && opts->pressed_endpoint && msg.src_endpoint == opts->pressed_endpoint);
    Value b{};
    b.type = ValueType::StringRef;
    b.str  = kLumiKnobButtonStates[pressed ? 1 : 0];
    out.put("action_rotation_button_state", b);
    static constexpr struct { const char* attr; const char* key; } kFigures[] = {
        {"558", "action_rotation_angle"},   {"560", "action_rotation_angle_speed"},
        {"563", "action_rotation_percent"}, {"562", "action_rotation_percent_speed"},
        {"561", "action_rotation_time"},
    };
    for (const auto& f : kFigures)
        if (const Value* v = msg.payload.find(f.attr)) out.put(f.key, *v);
    return true;
}

extern const FzConverter kFzLumiKnobRotation = lumi_knob_rotation_converter(nullptr);

// ── Xiaomi Mi Cube (MFKZQ01LM) action decoders ─────────────────────
//
// z2m-source: lumi.ts `lumi_action_multistate` + `lumi_action_analog`.

bool fz_lumi_cube_multistate(const DecodedMessage& msg,
                              const FzConverter&,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");    // attr 0x0055
    if (!v || v->type != ValueType::Uint) return false;
    const std::uint64_t value = v->u;

    const char* label = nullptr;
    std::int64_t side_v = -1;
    std::int64_t from_v = -1;
    std::int64_t to_v   = -1;

    if      (value == 0) label = "shake";
    else if (value == 1) label = "throw";
    else if (value == 2) label = "wakeup";
    else if (value == 3) label = "fall";
    else if (value >= 512) { label = "tap";     side_v = value - 512; }
    else if (value >= 256) { label = "slide";   side_v = value - 256; }
    else if (value >= 128) { label = "flip180"; side_v = value - 128; }
    else if (value >= 64) {
        label  = "flip90";
        from_v = (value - 64) / 8;
        to_v   = value % 8;
        side_v = to_v;
    }
    if (!label) return false;

    Value a{}; a.type = ValueType::StringRef; a.str = label;
    out.put("action", a);
    if (side_v >= 0) {
        Value s{}; s.type = ValueType::Int; s.i = side_v;
        out.put("side", s);
    }
    if (from_v >= 0) {
        Value f{}; f.type = ValueType::Int; f.i = from_v;
        out.put("action_from_side", f);
        out.put("from_side", f);
    }
    if (to_v >= 0) {
        Value t{}; t.type = ValueType::Int; t.i = to_v;
        out.put("action_to_side", t);
        out.put("to_side", t);
        out.put("action_side", t);
    }
    return true;
}

extern const FzConverter kFzLumiCubeMultistate{
    .family            = FrameFamily::Zcl,
    .cluster           = "genMultistateInput",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_cube_multistate },
    .user_config       = nullptr,
};

bool fz_lumi_cube_analog(const DecodedMessage& msg,
                          const FzConverter&,
                          const PreparedDefinition&,
                          RuntimeContext&,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");    // attr 0x0055 (float)
    if (!v || v->type != ValueType::Float) return false;

    // Quantise to 1/100° so downstream key matches z2m (Math.floor * 100).
    const float raw = v->f;
    const float quant = static_cast<float>(
        static_cast<std::int64_t>(raw * 100.0f)) / 100.0f;

    Value a{}; a.type = ValueType::StringRef;
    a.str = (raw < 0.0f) ? "rotate_left" : "rotate_right";
    out.put("action", a);

    Value angle{}; angle.type = ValueType::Float; angle.f = quant;
    out.put("angle", angle);
    out.put("action_angle", angle);
    return true;
}

bool fz_lumi_ctpr01_multistate(const DecodedMessage& msg,
                                const FzConverter&,
                                const PreparedDefinition&,
                                RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");    // attr 0x0055
    if (!v || v->type != ValueType::Uint) return false;
    const std::uint64_t value = v->u;

    const char* label = nullptr;
    std::int64_t side_v = -1;
    std::int64_t from_v = -1;

    if      (value == 0) label = "shake";
    else if (value == 1) label = "throw";
    else if (value == 2) label = "1_min_inactivity";
    else if (value == 4) label = "hold";
    else if (value >= 1024) { label = "flip_to_side"; side_v = value - 1023; }
    else if (value >= 512)  { label = "tap";          side_v = value - 511;  }
    else if (value >= 256)  { label = "slide";        side_v = value - 255;  }
    else if (value >= 128)  {
        label  = "flip180";
        side_v = static_cast<std::int64_t>(value) - 127;
        from_v = 7 - static_cast<std::int64_t>(value) + 127;
    } else if (value >= 64) {
        label  = "flip90";
        side_v = (value % 8) + 1;
        from_v = ((value - 64) / 8) + 1;
    }
    if (!label) return false;

    Value a{}; a.type = ValueType::StringRef; a.str = label;
    out.put("action", a);
    if (side_v >= 0) {
        Value s{}; s.type = ValueType::Int; s.i = side_v;
        out.put("side", s);
    }
    if (from_v >= 0) {
        Value f{}; f.type = ValueType::Int; f.i = from_v;
        out.put("action_from_side", f);
    }
    return true;
}

extern const FzConverter kFzLumiCTPR01Multistate{
    .family            = FrameFamily::Zcl,
    .cluster           = "genMultistateInput",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_ctpr01_multistate },
    .user_config       = nullptr,
};

// Opple per-endpoint action. Uses a single-task static scratch for the
// composed `button_<ep>_<label>` key since FixedPayload stores string
// pointers. The zcl_attr task is the only caller, so reentrancy is
// guaranteed.
namespace {
constexpr std::size_t kOppleScratchCount = 4;
constexpr std::size_t kOppleScratchLen   = 32;
ZHC_PSRAM_BSS char g_opple_scratch[kOppleScratchCount][kOppleScratchLen];
std::uint8_t g_opple_scratch_head = 0;

const char* opple_compose(std::uint8_t endpoint, const char* label) {
    char* dst = g_opple_scratch[g_opple_scratch_head];
    g_opple_scratch_head = (g_opple_scratch_head + 1) % kOppleScratchCount;
    std::snprintf(dst, kOppleScratchLen, "button_%u_%s",
                  static_cast<unsigned>(endpoint), label);
    return dst;
}
}  // namespace

bool fz_lumi_action_opple(const DecodedMessage& msg,
                           const FzConverter& self,
                           const PreparedDefinition&,
                           RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");
    if (!v || v->type != ValueType::Uint) return false;

    const auto* map = static_cast<const LumiActionMap*>(self.user_config);
    if (!map || !map->entries || map->count == 0) map = &kDefaultLumiActionMap;

    const char* label = nullptr;
    for (std::uint8_t i = 0; i < map->count; ++i) {
        if (map->entries[i].value == v->u) {
            label = map->entries[i].action;
            break;
        }
    }
    if (!label) return false;

    const char* composed = opple_compose(msg.src_endpoint, label);
    Value a{}; a.type = ValueType::StringRef; a.str = composed;
    out.put("action", a);
    return true;
}

// ── Opple remotes in command mode ────────────────────────────────────
namespace {
constexpr std::size_t kOppleHeldSlot = 1;   // DeviceRuntimeState::scratch: held button, 0 = none

bool opple_put(RuntimeContext& ctx, unsigned button, const char* what, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    char b[24];
    const int n = std::snprintf(b, sizeof(b), "button_%u_%s", button, what);
    Value a{}; a.type = ValueType::StringRef; a.str = ctx.alloc_str(b, static_cast<std::size_t>(n));
    return a.str && out.put("action", a);
}
bool opple_hold(RuntimeContext& ctx, unsigned button, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (auto* st = ctx.device_state()) {
        st->scratch[kOppleHeldSlot] = static_cast<std::uint8_t>(button);
        st->hold_start_ms = ctx.now();
    }
    return opple_put(ctx, button, "hold", out);
}
bool opple_release(RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    auto* st = ctx.device_state();
    if (!st || !st->scratch[kOppleHeldSlot]) return false;
    Value d{}; d.type = ValueType::Uint; d.u = ctx.now() - st->hold_start_ms;
    out.put("action_duration", d);
    return opple_put(ctx, st->scratch[kOppleHeldSlot], "release", out);
}

bool fz_lumi_opple_command(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                           RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto& b = msg.raw_body;
    const std::uint8_t mode = b.empty() ? 0 : b[0];
    const std::string_view cluster = msg.cluster ? msg.cluster : "";
    if (cluster == "genOnOff") {
        if (msg.command_id == 0x01) return opple_put(ctx, 2, "single", out);
        if (msg.command_id == 0x00) return opple_put(ctx, 1, "single", out);
        return false;
    }
    if (cluster == "genLevelCtrl") {
        if (msg.command_id == 0x02 && !b.empty()) return opple_put(ctx, mode == 0 ? 4 : 3, "single", out);
        if (msg.command_id == 0x01 && !b.empty()) return opple_hold(ctx, mode == 0 ? 4 : 3, out);
        if (msg.command_id == 0x03) return opple_release(ctx, out);
        return false;
    }
    if (b.empty()) return false;
    if (msg.command_id == 0x4C) {   // stepColorTemp
        if (self.user_config) return opple_put(ctx, mode == 1 ? 3 : 4, "double", out);
        return opple_put(ctx, mode == 1 ? 5 : 6, "single", out);
    }
    if (msg.command_id == 0x4B) {   // moveColorTemp
        if (mode == 0) return opple_release(ctx, out);
        return opple_hold(ctx, mode == 3 ? 6 : 5, out);
    }
    return false;
}

constexpr bool kOpple12 = true;
constexpr FzConverter opple_command_fz(const char* cluster, const void* opts) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = cluster,
        .type_mask         = type_bit(MessageType::Command),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ClientToServer,
        .fn                = { .zcl_fn = fz_lumi_opple_command },
        .user_config       = opts,
    };
}
}  // namespace
extern const FzConverter kFzLumiOppleOnOff   = opple_command_fz("genOnOff", nullptr);
extern const FzConverter kFzLumiOppleLevel   = opple_command_fz("genLevelCtrl", nullptr);
extern const FzConverter kFzLumiOppleColor   = opple_command_fz("lightingColorCtrl", nullptr);
extern const FzConverter kFzLumiOppleColor12 = opple_command_fz("lightingColorCtrl", &kOpple12);

// ── lumi_power_analog — z2m `lumi_power` ──────────────────────────
//
// `kFzLumiPower` (above in this file — pre-existing) decodes the
// Aqara haElectricalMeasurement path (voltage/current/power). z2m's
// own `lumi_power` is a different beast — just presentValue on
// genAnalogInput → `power`. Wire this alongside for devices that
// report via that cluster too.

bool fz_lumi_power_analog(const DecodedMessage& msg,
                           const FzConverter&,
                           const PreparedDefinition&,
                           RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");   // 0x0055 presentValue
    if (!v) return false;
    Value o{};
    if (v->type == ValueType::Float) {
        o.type = ValueType::Float; o.f = v->f;
    } else if (v->type == ValueType::Int) {
        o.type = ValueType::Int;   o.i = v->i;
    } else if (v->type == ValueType::Uint) {
        o.type = ValueType::Uint;  o.u = v->u;
    } else {
        return false;
    }
    out.put("power", o);
    return true;
}

extern const FzConverter kFzLumiPowerAnalog{
    .family            = FrameFamily::Zcl,
    .cluster           = "genAnalogInput",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_power_analog },
    .user_config       = nullptr,
};

// ── lumi_manu — manuSpecificLumi (0xFCC0) attr dispatcher ────────
//
// Named `kFzLumiManuSpecific` to avoid clashing with the historical
// `kFzLumiSpecific` in this file (which decodes the 0xFF01 MI-struct
// on genBasic — legacy naming). This one matches z2m's actual
// `lumi_specific` converter on cluster manuSpecificLumi (0xFCC0).

bool fz_lumi_manu_specific(const DecodedMessage& msg,
                            const FzConverter& self,
                            const PreparedDefinition&,
                            RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* map = static_cast<const LumiSpecificMap*>(self.user_config);
    if (!map || !map->entries || map->count == 0) return false;

    bool emitted = false;
    for (std::uint8_t i = 0; i < map->count; ++i) {
        const auto& e = map->entries[i];
        char keybuf[8];
        std::snprintf(keybuf, sizeof(keybuf), "%u",
                      static_cast<unsigned>(e.attr_id));
        const Value* v = msg.payload.find(keybuf);
        if (!v) continue;

        Value o{};
        switch (e.type) {
            case LumiSpecificType::Raw:
                o = *v;
                break;
            case LumiSpecificType::Bool: {
                bool b = false;
                if      (v->type == ValueType::Bool) b = v->b;
                else if (v->type == ValueType::Uint) b = v->u != 0;
                else if (v->type == ValueType::Int)  b = v->i != 0;
                else continue;
                o.type = ValueType::Bool; o.b = b;
                break;
            }
            case LumiSpecificType::Enum: {
                if (v->type != ValueType::Uint || !e.enum_table) continue;
                const char* label = nullptr;
                for (std::uint8_t j = 0; j < e.enum_count; ++j) {
                    if (e.enum_table[j].value == v->u) {
                        label = e.enum_table[j].label; break;
                    }
                }
                if (!label) continue;
                o.type = ValueType::StringRef; o.str = label;
                break;
            }
        }
        out.put(e.out_key, o);
        emitted = true;
    }
    return emitted;
}

// ── tz_lumi_manu_write ────────────────────────────────────────────

namespace {

std::size_t attr_type_value_len(std::uint8_t t) {
    switch (t) {
        case 0x10: return 1;   // boolean
        case 0x20: return 1;   // u8
        case 0x21: return 2;   // u16
        case 0x22: return 3;   // u24
        case 0x23: return 4;   // u32
        case 0x28: return 1;   // s8
        case 0x29: return 2;   // s16
        default:   return 0;   // unsupported in v1
    }
}

bool coerce_input(const Value& in,
                   const LumiManuWriteSpec& s,
                   std::uint32_t& out) {
    if (in.type == ValueType::Bool) { out = in.b ? 1 : 0; return true; }
    if (in.type == ValueType::Uint) { out = static_cast<std::uint32_t>(in.u); return true; }
    if (in.type == ValueType::Int)  { out = static_cast<std::uint32_t>(in.i); return true; }
    if (in.type == ValueType::Float) {   // wire unit as-is: round, never truncate
        if (in.f != in.f) return false;
        out = static_cast<std::uint32_t>(static_cast<std::int64_t>(
                  in.f + (in.f >= 0.0f ? 0.5f : -0.5f)));
        return true;
    }
    if (in.type == ValueType::StringRef && in.str && s.lookup) {
        for (std::uint8_t i = 0; i < s.lookup_count; ++i) {
            if (s.lookup[i].label &&
                std::strcmp(s.lookup[i].label, in.str) == 0) {
                out = s.lookup[i].value; return true;
            }
        }
    }
    return false;
}

}  // namespace

bool tz_lumi_manu_write(std::string_view key,
                         const Value& input,
                         const TzConverter& self,
                         const PreparedDefinition&,
                         RuntimeContext&,
                         std::span<std::uint8_t> out,
                         std::size_t& out_size) {
    out_size = 0;
    const auto* spec = static_cast<const LumiManuWriteSpec*>(self.user_config);
    if (!spec) return false;
    if (spec->key && key != spec->key) return false;

    std::uint32_t v = 0;
    if (!coerce_input(input, *spec, v)) return false;

    const std::size_t vlen = attr_type_value_len(spec->attr_type);
    if (vlen == 0) return false;

    // fc=0x14 + manu_code:2 + tsn + cmd:1 + attr_id:2 + type:1 + value:vlen
    const std::size_t total = 1 + 2 + 1 + 1 + 2 + 1 + vlen;
    if (out.size() < total) return false;

    std::size_t p = 0;
    out[p++] = 0x14;                                    // fc
    out[p++] = static_cast<std::uint8_t>(spec->manufacturer_code & 0xFF);
    out[p++] = static_cast<std::uint8_t>((spec->manufacturer_code >> 8) & 0xFF);
    out[p++] = 0x00;                                    // tsn placeholder
    out[p++] = 0x02;                                    // cmd writeAttributes
    out[p++] = static_cast<std::uint8_t>(spec->attr_id & 0xFF);
    out[p++] = static_cast<std::uint8_t>((spec->attr_id >> 8) & 0xFF);
    out[p++] = spec->attr_type;
    for (std::size_t i = 0; i < vlen; ++i) {
        out[p++] = static_cast<std::uint8_t>((v >> (i * 8)) & 0xFF);
    }
    out_size = total;
    return true;
}

// ── Canonical manu-specific maps per sensor family ───────────────

namespace {

// Shared across RTCGQ13/14/15/16LM (and siblings). z2m:
//   0x010C (268) motion_sensitivity enum {low:1, medium:2, high:3}
//   0x0102 (258) detection_period seconds
//   0x0152 (338) trigger_indicator bool (LED feedback)
//   0x0144 (324) motion_sensitivity_alt (some variants mirror 0x010C)
constexpr LumiSpecificEnumEntry kManuMotionSensitivityLut[] = {
    { 1, "low" }, { 2, "medium" }, { 3, "high" },
};
constexpr LumiSpecificEntry kManuMotionEntries[] = {
    { 0x010C, "motion_sensitivity", LumiSpecificType::Enum,
      kManuMotionSensitivityLut, 3 },
    { 0x0102, "detection_period",   LumiSpecificType::Raw,  nullptr, 0 },
    { 0x0152, "trigger_indicator",  LumiSpecificType::Bool, nullptr, 0 },
};

// Shared across MCCGQ13..19LM contact sensors. z2m:
//   0x00FF (255) contact bool (some variants)
//   0x0142 (322) power_outage_count
//   0x0120 (288) detect_time / buffer
constexpr LumiSpecificEntry kManuContactEntries[] = {
    { 0x00FF, "contact",            LumiSpecificType::Bool, nullptr, 0 },
    { 0x0142, "power_outage_count", LumiSpecificType::Raw,  nullptr, 0 },
    { 0x0120, "detection_delay",    LumiSpecificType::Raw,  nullptr, 0 },
};

// Shared across WSDCGQ11/12/14LM temp/humidity (T1 E1). z2m:
//   0x010C (268) sensitivity_calibration (some variants)
//   0x014B (331) humidity_alarm_threshold
constexpr LumiSpecificEntry kManuTempHumEntries[] = {
    { 0x014B, "humidity_alarm_threshold", LumiSpecificType::Raw, nullptr, 0 },
};

// Shared across SJCGQ12/13LM water leak. z2m emits `temperature`
// diagnostic + flood bool on the modern cluster.
constexpr LumiSpecificEntry kManuWaterLeakEntries[] = {
    { 0x010C, "flood_event", LumiSpecificType::Bool, nullptr, 0 },
};

}  // namespace

extern const LumiSpecificMap kLumiManuMapMotion{
    kManuMotionEntries,
    sizeof(kManuMotionEntries) / sizeof(kManuMotionEntries[0]),
};
extern const LumiSpecificMap kLumiManuMapContact{
    kManuContactEntries,
    sizeof(kManuContactEntries) / sizeof(kManuContactEntries[0]),
};
extern const LumiSpecificMap kLumiManuMapTempHum{
    kManuTempHumEntries,
    sizeof(kManuTempHumEntries) / sizeof(kManuTempHumEntries[0]),
};
extern const LumiSpecificMap kLumiManuMapWaterLeak{
    kManuWaterLeakEntries,
    sizeof(kManuWaterLeakEntries) / sizeof(kManuWaterLeakEntries[0]),
};

// Macro to stamp out canonical converters over each family map.
#define ZHC_LUMI_MANU_CONVERTER(var, map_ref)                         \
    extern const FzConverter var{                                     \
        .family            = FrameFamily::Zcl,                        \
        .cluster           = "manuSpecificLumi",                      \
        .type_mask         = type_bit(MessageType::AttributeReport) | \
                             type_bit(MessageType::ReadResponse),     \
        .command_id        = WILDCARD_CMD_ID,                         \
        .attr_id           = WILDCARD_ATTR_ID,                        \
        .endpoint          = WILDCARD_ENDPOINT,                       \
        .frame_flags_mask  = 0, .frame_flags_value = 0,               \
        .direction         = Direction::ServerToClient,               \
        .fn                = { .zcl_fn = &fz_lumi_manu_specific },    \
        .user_config       = &map_ref,                                \
    };
ZHC_LUMI_MANU_CONVERTER(kFzLumiManuMotion,    kLumiManuMapMotion)
ZHC_LUMI_MANU_CONVERTER(kFzLumiManuContact,   kLumiManuMapContact)
ZHC_LUMI_MANU_CONVERTER(kFzLumiManuTempHum,   kLumiManuMapTempHum)
ZHC_LUMI_MANU_CONVERTER(kFzLumiManuWaterLeak, kLumiManuMapWaterLeak)
#undef ZHC_LUMI_MANU_CONVERTER

// Canonical tz specs + TzConverters for Lumi manu-specific writes.
namespace {
constexpr ::zhc::generic::ZclWriteSpec kSpecPowerOutageMemory{"power_outage_memory", 0x0201, 0x10, 0x115F, nullptr, 0, ::zhc::generic::kZclWriteTruthy};
constexpr ::zhc::generic::ZclWriteSpec kSpecLedDisabledNight{"led_disabled_night", 0x0203, 0x10, 0x115F, nullptr, 0, ::zhc::generic::kZclWriteTruthy};
// z2m lumi_socket_button_lock / lumiButtonLock: ON = 0, OFF = 1 (a boolean
// true is ON).
constexpr ::zhc::generic::ZclWriteLookup kButtonLockLut[] = {{"ON", 0}, {"OFF", 1}};
constexpr ::zhc::generic::ZclWriteSpec kSpecButtonLock{
    "button_lock",         0x0200, 0x20, 0x115F, kButtonLockLut, 2,
    ::zhc::generic::kZclWriteFlagInvertBool,
};
// z2m lumiFlipIndicatorLight.
constexpr ::zhc::generic::ZclWriteLookup kFlipIndicatorLut[] = {{"ON", 1}, {"OFF", 0}};
constexpr ::zhc::generic::ZclWriteSpec kSpecFlipIndicator{
    "flip_indicator_light", 0x00F0, 0x20, 0x115F, kFlipIndicatorLut, 2,
};
// W6-H3: devices whose z2m flip_indicator_light / button_lock is m.binary (lumiFlipIndicatorLight /
// lumiButtonLock modern extends) take the expose words only: a number or a stray word is refused.
constexpr ::zhc::generic::ZclWriteSpec kSpecFlipIndicatorBinary{
    "flip_indicator_light", 0x00F0, 0x20, 0x115F, kFlipIndicatorLut, sizeof(kFlipIndicatorLut) / sizeof(kFlipIndicatorLut[0]),
    ::zhc::generic::kZclWriteBinary,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecButtonLockBinary{
    "button_lock",         0x0200, 0x20, 0x115F, kButtonLockLut, sizeof(kButtonLockLut) / sizeof(kButtonLockLut[0]),
    ::zhc::generic::kZclWriteBinary,
};
// z2m lumi_switch_mode_switch.
constexpr ::zhc::generic::ZclWriteLookup kModeSwitchLut[] = {{"anti_flicker_mode", 4}, {"quick_mode", 1}};
constexpr ::zhc::generic::ZclWriteSpec kSpecModeSwitch{
    "mode_switch", 0x0004, 0x21, 0x115F, kModeSwitchLut, 2,
};
// z2m lumiPowerOnBehavior(): 0x0517 u8 {on 0, previous 1, off 2, inverted 3};
// lumiLight passes the 3-value lookup.
constexpr ::zhc::generic::ZclWriteLookup kPowerOnBehaviorLut[] = {
    {"on", 0}, {"previous", 1}, {"off", 2}, {"inverted", 3}};
constexpr ::zhc::generic::ZclWriteSpec kSpecPowerOnBehavior{
    "power_on_behavior", 0x0517, 0x20, 0x115F, kPowerOnBehaviorLut, 4,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecPowerOnBehaviorLight{
    "power_on_behavior", 0x0517, 0x20, 0x115F, kPowerOnBehaviorLut, 3,
};
}  // namespace

#define ZHC_LUMI_TZ(var, spec_ref, key_str)                           \
    extern const TzConverter var{                                     \
        .key         = key_str,                                       \
        .cluster     = "manuSpecificLumi",                            \
        .cluster_id  = 0xFCC0,                                        \
        .command_id  = 0x02,                                          \
        .fn          = &::zhc::generic::tz_zcl_write_attr,            \
        .user_config = &spec_ref,                                     \
    };
ZHC_LUMI_TZ(kTzLumiPowerOutageMemory,  kSpecPowerOutageMemory,  "power_outage_memory")
ZHC_LUMI_TZ(kTzLumiLedDisabledNight,   kSpecLedDisabledNight,   "led_disabled_night")
ZHC_LUMI_TZ(kTzLumiButtonLock,         kSpecButtonLock,         "button_lock")
ZHC_LUMI_TZ(kTzLumiFlipIndicatorLight, kSpecFlipIndicator,      "flip_indicator_light")
ZHC_LUMI_TZ(kTzLumiFlipIndicatorLightBinary, kSpecFlipIndicatorBinary, "flip_indicator_light")
ZHC_LUMI_TZ(kTzLumiButtonLockBinary,   kSpecButtonLockBinary,   "button_lock")
ZHC_LUMI_TZ(kTzLumiModeSwitch,         kSpecModeSwitch,         "mode_switch")
ZHC_LUMI_TZ(kTzLumiPowerOnBehavior,    kSpecPowerOnBehavior,    "power_on_behavior")
ZHC_LUMI_TZ(kTzLumiPowerOnBehaviorLight, kSpecPowerOnBehaviorLight, "power_on_behavior")
#undef ZHC_LUMI_TZ

// tz.on_off for one rocker: its own key, its own endpoint, the plain on/off frame.
namespace {
bool tz_lumi_state_endpoint(std::string_view, const Value& input, const TzConverter& self,
                            const PreparedDefinition& def, RuntimeContext& ctx,
                            std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    return ::zhc::generic::tz_on_off("state", input, self, def, ctx, out_frame, out_size);
}
}  // namespace

#define ZHC_LUMI_STATE_TZ(var, key_str, ep)                              \
    extern const TzConverter var{                                        \
        .key         = key_str,                                          \
        .cluster     = "genOnOff",                                       \
        .cluster_id  = 0x0006,                                           \
        .command_id  = 0x00,                                             \
        .fn          = &tz_lumi_state_endpoint,                          \
        .user_config = nullptr,                                          \
        .endpoint    = ep,                                               \
    };
ZHC_LUMI_STATE_TZ(kTzLumiStateTop,    "state_top",    1)
ZHC_LUMI_STATE_TZ(kTzLumiStateBottom, "state_bottom", 2)
ZHC_LUMI_STATE_TZ(kTzLumiStateLeft,   "state_left",   1)
ZHC_LUMI_STATE_TZ(kTzLumiStateRight,  "state_right",  2)
ZHC_LUMI_STATE_TZ(kTzLumiStateLeft2,  "state_left",   2)
ZHC_LUMI_STATE_TZ(kTzLumiStateCenter, "state_center", 2)
ZHC_LUMI_STATE_TZ(kTzLumiStateRight3, "state_right",  3)
ZHC_LUMI_STATE_TZ(kTzLumiStateBottom3, "state_bottom", 3)
ZHC_LUMI_STATE_TZ(kTzLumiStateUp,     "state_up",     1)
ZHC_LUMI_STATE_TZ(kTzLumiStateDown,   "state_down",   2)
ZHC_LUMI_STATE_TZ(kTzLumiStateL1,     "state_l1",     1)
ZHC_LUMI_STATE_TZ(kTzLumiStateL2,     "state_l2",     2)
ZHC_LUMI_STATE_TZ(kTzLumiStateRelay,  "state_relay",  1)
ZHC_LUMI_STATE_TZ(kTzLumiStateUsb,    "state_usb",    2)
#undef ZHC_LUMI_STATE_TZ

// ── manuSpecificLumi settings (LumiSetting, see the header) ─────────

bool tz_lumi_setting(std::string_view key, const Value& input, const TzConverter& self,
                     const PreparedDefinition& def, RuntimeContext& ctx,
                     std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    const auto* s = static_cast<const LumiSetting*>(self.user_config);
    if (!s) return false;
    Value v = input;
    if (s->kind == LumiSettingKind::Command) {
        v = Value{};
        v.type = ValueType::Uint;
        v.u = s->on;
    } else if (s->kind == LumiSettingKind::Binary) {
        bool b = false;
        const bool str = input.type == ValueType::StringRef && input.str;
        if (input.type == ValueType::Bool) b = input.b;
        else if (str && (std::strcmp(input.str, "ON") == 0 || std::strcmp(input.str, "LOCK") == 0)) b = true;
        else if (str && (std::strcmp(input.str, "OFF") == 0 || std::strcmp(input.str, "UNLOCK") == 0)) b = false;
        else return false;
        v = Value{};
        v.type = ValueType::Uint;
        v.u = b ? s->on : s->off;
    } else if (s->kind == LumiSettingKind::Enum && input.type != ValueType::StringRef) {
        return false;
    }
    const ::zhc::generic::ZclWriteSpec spec{nullptr, s->attr_id, s->attr_type, 0x115F, s->lookup, s->lookup_count,
                                            0, s->kind == LumiSettingKind::Numeric ? s->scale : std::int32_t{1}};
    TzConverter t = self;
    t.user_config = &spec;
    return ::zhc::generic::tz_zcl_write_attr(key, v, t, def, ctx, out_frame, out_size);
}

namespace {
// One setting's report, decoded into `out` as the setting says.
bool lumi_setting_value(const LumiSetting& s, const Value& v, Value& o) {
    if (s.kind == LumiSettingKind::Command) return false;
    if (s.kind == LumiSettingKind::Numeric) {
        if (s.scale <= 1) { o = v; return true; }
        double d = 0;
        if (v.type == ValueType::Uint)       d = static_cast<double>(v.u);
        else if (v.type == ValueType::Int)   d = static_cast<double>(v.i);
        else if (v.type == ValueType::Float) d = v.f;
        else return false;
        o = Value{};
        o.type = ValueType::Float;
        o.f = static_cast<float>(d / s.scale);
        return true;
    }
    std::uint64_t n = 0;
    if (v.type == ValueType::Bool)      n = v.b ? 1 : 0;   // herdsman reads 0x10 as a number
    else if (v.type == ValueType::Uint) n = v.u;
    else return false;
    o = Value{};
    if (s.kind == LumiSettingKind::Binary) {
        if (s.strict && n != s.on && n != s.off) return false;
        o.type = ValueType::Bool;
        o.b    = n == s.on;
        return true;
    }
    for (std::uint8_t k = 0; k < s.lookup_count; ++k) {
        if (s.lookup[k].value != n) continue;
        o.type = ValueType::StringRef;
        o.str  = s.lookup[k].label;
        return true;
    }
    return false;
}

bool put_setting(const char* key, const LumiSetting& s, const DecodedMessage& msg,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    char id[8];
    std::snprintf(id, sizeof(id), "%u", static_cast<unsigned>(s.attr_id));
    const Value* v = msg.payload.find(id);
    Value o{};
    return v && lumi_setting_value(s, *v, o) && out.put(key, o);
}

constexpr ::zhc::generic::ZclWriteLookup kClickModeLut[] = {{"fast", 1}, {"multi", 2}};
constexpr ::zhc::generic::ZclWriteLookup kSwitchTypeLut[] = {{"toggle", 1}, {"momentary", 2}};
}  // namespace

bool fz_lumi_setting_read(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                          RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    for (std::uint8_t i = 0; i < def.to_zigbee_count; ++i) {
        const TzConverter* t = def.to_zigbee[i];
        if (!t || t->fn != &tz_lumi_setting || !t->user_config) continue;
        if (t->endpoint && t->endpoint != msg.src_endpoint) continue;
        if (put_setting(t->key, *static_cast<const LumiSetting*>(t->user_config), msg, out)) any = true;
    }
    if (const auto* reads = static_cast<const LumiStateReads*>(self.user_config)) {
        for (std::uint8_t i = 0; i < reads->count; ++i)
            if (put_setting(reads->entries[i].key, *reads->entries[i].setting, msg, out)) any = true;
    }
    return any;
}

extern const FzConverter kFzLumiSettingRead{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_setting_read },
    .user_config       = nullptr,
};

extern const LumiSetting kLumiSettingLockRelay{0x0285, 0x20, LumiSettingKind::Binary};
extern const TzConverter kTzLumiLockRelay        = lumi_setting_tz("lock_relay", &kLumiSettingLockRelay);
extern const TzConverter kTzLumiLockRelayTop     = lumi_setting_tz("lock_relay_top", &kLumiSettingLockRelay, 1);
extern const TzConverter kTzLumiLockRelayCenter  = lumi_setting_tz("lock_relay_center", &kLumiSettingLockRelay, 2);
extern const TzConverter kTzLumiLockRelayBottom2 = lumi_setting_tz("lock_relay_bottom", &kLumiSettingLockRelay, 2);
extern const TzConverter kTzLumiLockRelayBottom3 = lumi_setting_tz("lock_relay_bottom", &kLumiSettingLockRelay, 3);
extern const TzConverter kTzLumiLockRelayUp      = lumi_setting_tz("lock_relay_up", &kLumiSettingLockRelay, 1);
extern const TzConverter kTzLumiLockRelayDown    = lumi_setting_tz("lock_relay_down", &kLumiSettingLockRelay, 2);
extern const LumiSetting kLumiSettingClickMode{0x0286, 0x20, LumiSettingKind::Enum, 1, 0, kClickModeLut,
                                               sizeof(kClickModeLut) / sizeof(kClickModeLut[0])};
extern const TzConverter kTzLumiClickMode = lumi_setting_tz("click_mode", &kLumiSettingClickMode);
extern const LumiSetting kLumiSettingMultiClick{0x0286, 0x20, LumiSettingKind::Binary, 2, 1};
extern const TzConverter kTzLumiMultiClickWireless = lumi_setting_tz("multi_click_wireless", &kLumiSettingMultiClick, 4);
extern const LumiSetting kLumiSettingLedIndicator{0x0203, 0x10, LumiSettingKind::Binary};
extern const TzConverter kTzLumiLedIndicator = lumi_setting_tz("led_indicator", &kLumiSettingLedIndicator);
extern const LumiSetting kLumiSettingSwitchType{0x000A, 0x20, LumiSettingKind::Enum, 1, 0, kSwitchTypeLut,
                                                sizeof(kSwitchTypeLut) / sizeof(kSwitchTypeLut[0])};
extern const TzConverter kTzLumiSwitchType = lumi_setting_tz("switch_type", &kLumiSettingSwitchType);
extern const TzConverter kTzLumiMultiClick = lumi_setting_tz("multi_click", &kLumiSettingMultiClick);

// The sensors', dimmers' and presence sensors' settings (see the header).
namespace {
constexpr ::zhc::generic::ZclWriteLookup kSensitivityLut[] = {{"low", 1}, {"medium", 2}, {"high", 3}};
constexpr ::zhc::generic::ZclWriteLookup kPhaseLut[] = {{"forward", 0}, {"reverse", 1}};
constexpr ::zhc::generic::ZclWriteLookup kRotationSensitivityLut[] = {{"low", 720}, {"medium", 360}, {"high", 180}};
constexpr ::zhc::generic::ZclWriteLookup kSamplingLut[] = {
    {"off", 0}, {"low", 1}, {"medium", 2}, {"high", 3}, {"custom", 4}};
constexpr ::zhc::generic::ZclWriteLookup kReportModeLut[] = {
    {"threshold", 1}, {"reporting interval", 2}, {"threshold and interval", 3}};
template <std::size_t N>
constexpr LumiSetting lumi_enum(std::uint16_t attr, std::uint8_t type, const ::zhc::generic::ZclWriteLookup (&lut)[N]) {
    return LumiSetting{attr, type, LumiSettingKind::Enum, 1, 0, lut, static_cast<std::uint8_t>(N)};
}
constexpr LumiSetting lumi_numeric(std::uint16_t attr, std::uint8_t type, std::uint16_t scale = 1) {
    return LumiSetting{attr, type, LumiSettingKind::Numeric, 1, 0, nullptr, 0, scale};
}
constexpr LumiSetting kDetectionInterval = lumi_numeric(0x0102, 0x20);
constexpr LumiSetting kDetectionPeriod   = lumi_numeric(0x0000, 0x21);
constexpr LumiSetting kTriggerIndicator{0x0152, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kSwitchClickMode   = lumi_enum(0x0125, 0x20, kClickModeLut);
constexpr LumiSetting kPhase             = lumi_enum(0x030A, 0x20, kPhaseLut);
constexpr LumiSetting kMinBrightness     = lumi_numeric(0x0515, 0x20);
constexpr LumiSetting kMaxBrightness     = lumi_numeric(0x0516, 0x20);
constexpr LumiSetting kRotationSensitivity = lumi_enum(0x0234, 0x21, kRotationSensitivityLut);
constexpr LumiSetting kAiInterference{0x015E, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kAiAdaptive{0x015D, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kSpatialLearning{0x0157, 0x20, LumiSettingKind::Command, 1};
constexpr LumiSetting kRestartDevice{0x00E8, 0x10, LumiSettingKind::Command, 0};
constexpr LumiSetting kTrackTargetDistance{0x0198, 0x20, LumiSettingKind::Command, 1};
constexpr LumiSetting kAbsenceDelayTimer       = lumi_numeric(0x0197, 0x23);
constexpr LumiSetting kTempHumSampling         = lumi_enum(0x0170, 0x20, kSamplingLut);
constexpr LumiSetting kTempHumSamplingPeriod   = lumi_numeric(0x0162, 0x23, 1000);
constexpr LumiSetting kTempReportingInterval   = lumi_numeric(0x0163, 0x23, 1000);
constexpr LumiSetting kTempReportingThreshold  = lumi_numeric(0x0164, 0x21, 100);
constexpr LumiSetting kTempReportingMode       = lumi_enum(0x0165, 0x20, kReportModeLut);
constexpr LumiSetting kHumReportingInterval    = lumi_numeric(0x016A, 0x23, 1000);
constexpr LumiSetting kHumReportingThreshold   = lumi_numeric(0x016B, 0x21, 100);
constexpr LumiSetting kHumReportMode           = lumi_enum(0x016C, 0x20, kReportModeLut);
constexpr LumiSetting kLightSampling           = lumi_enum(0x0192, 0x20, kSamplingLut);
constexpr LumiSetting kLightSamplingPeriod     = lumi_numeric(0x0193, 0x23, 1000);
constexpr LumiSetting kLightReportingInterval  = lumi_numeric(0x0194, 0x23, 1000);
constexpr LumiSetting kLightReportingThreshold = lumi_numeric(0x0195, 0x21, 100);
constexpr LumiSetting kLightReportMode         = lumi_enum(0x0196, 0x20, kReportModeLut);
}  // namespace
extern const LumiSetting kLumiSettingMotionSensitivity = lumi_enum(0x010C, 0x20, kSensitivityLut);
extern const LumiSetting kLumiSettingPresence{0x0142, 0x20, LumiSettingKind::Binary};
extern const LumiSetting kLumiSettingTargetDistance = lumi_numeric(0x015F, 0x23, 100);
extern const TzConverter kTzLumiDetectionInterval   = lumi_setting_tz("detection_interval", &kDetectionInterval);
extern const TzConverter kTzLumiDetectionPeriod     = lumi_setting_tz("detection_period", &kDetectionPeriod);
extern const TzConverter kTzLumiMotionSensitivity   = lumi_setting_tz("motion_sensitivity", &kLumiSettingMotionSensitivity);
extern const TzConverter kTzLumiTriggerIndicator    = lumi_setting_tz("trigger_indicator", &kTriggerIndicator);
extern const TzConverter kTzLumiSwitchClickMode     = lumi_setting_tz("click_mode", &kSwitchClickMode);
extern const TzConverter kTzLumiPhase               = lumi_setting_tz("phase", &kPhase);
extern const TzConverter kTzLumiMinBrightness       = lumi_setting_tz("min_brightness", &kMinBrightness);
extern const TzConverter kTzLumiMaxBrightness       = lumi_setting_tz("max_brightness", &kMaxBrightness);
extern const TzConverter kTzLumiRotationSensitivity = lumi_setting_tz("sensitivity", &kRotationSensitivity);
extern const TzConverter kTzLumiAiInterference =
    lumi_setting_tz("ai_interference_source_selfidentification", &kAiInterference);
extern const TzConverter kTzLumiAiAdaptiveSensitivity = lumi_setting_tz("ai_sensitivity_adaptive", &kAiAdaptive);
extern const TzConverter kTzLumiSpatialLearning     = lumi_setting_tz("spatial_learning", &kSpatialLearning);
extern const TzConverter kTzLumiRestartDevice       = lumi_setting_tz("restart_device", &kRestartDevice);
extern const TzConverter kTzLumiTrackTargetDistance = lumi_setting_tz("track_target_distance", &kTrackTargetDistance);
extern const TzConverter kTzLumiAbsenceDelayTimer   = lumi_setting_tz("absence_delay_timer", &kAbsenceDelayTimer);
extern const TzConverter kTzLumiTempHumSampling     = lumi_setting_tz("temp_and_humidity_sampling", &kTempHumSampling);
extern const TzConverter kTzLumiTempHumSamplingPeriod =
    lumi_setting_tz("temp_and_humidity_sampling_period", &kTempHumSamplingPeriod);
extern const TzConverter kTzLumiTempReportingInterval = lumi_setting_tz("temp_reporting_interval", &kTempReportingInterval);
extern const TzConverter kTzLumiTempReportingThreshold =
    lumi_setting_tz("temp_reporting_threshold", &kTempReportingThreshold);
extern const TzConverter kTzLumiTempReportingMode   = lumi_setting_tz("temp_reporting_mode", &kTempReportingMode);
extern const TzConverter kTzLumiHumidityReportingInterval =
    lumi_setting_tz("humidity_reporting_interval", &kHumReportingInterval);
extern const TzConverter kTzLumiHumidityReportingThreshold =
    lumi_setting_tz("humidity_reporting_threshold", &kHumReportingThreshold);
extern const TzConverter kTzLumiHumidityReportMode  = lumi_setting_tz("humidity_report_mode", &kHumReportMode);
extern const TzConverter kTzLumiLightSampling       = lumi_setting_tz("light_sampling", &kLightSampling);
extern const TzConverter kTzLumiLightSamplingPeriod = lumi_setting_tz("light_sampling_period", &kLightSamplingPeriod);
extern const TzConverter kTzLumiLightReportingInterval =
    lumi_setting_tz("light_reporting_interval", &kLightReportingInterval);
extern const TzConverter kTzLumiLightReportingThreshold =
    lumi_setting_tz("light_reporting_threshold", &kLightReportingThreshold);
extern const TzConverter kTzLumiLightReportMode     = lumi_setting_tz("light_report_mode", &kLightReportMode);

// The plugs' and the T1 / T2 lights' settings (see the header).
namespace {
constexpr ::zhc::generic::ZclWriteLookup kButtonSwitchModeLut[] = {{"relay", 0}, {"relay_and_usb", 1}};
constexpr ::zhc::generic::ZclWriteLookup kPowerOnBehaviorT2Lut[] = {{"off", 0}, {"on", 1}, {"reverse", 2}, {"restore", 3}};
constexpr LumiSetting kBool0202{0x0202, 0x10, LumiSettingKind::Binary};   // auto_off, charging_protection
constexpr LumiSetting kOverloadProtection = lumi_numeric(0x020B, 0x39);
constexpr LumiSetting kButtonSwitchMode   = lumi_enum(0x0226, 0x20, kButtonSwitchModeLut);
constexpr LumiSetting kConsumerConnected{0x0207, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kCurveCurvature     = lumi_numeric(0x0528, 0x39);
constexpr LumiSetting kInitialBrightness  = lumi_numeric(0x052C, 0x20);
constexpr LumiSetting kEffectSpeed        = lumi_numeric(0x0520, 0x20);
constexpr LumiSetting kPowerOnBehaviorT2  = lumi_enum(0x0517, 0x20, kPowerOnBehaviorT2Lut);
constexpr LumiStateRead kConsumerConnectedRead[] = {{"consumer_connected", &kConsumerConnected}};
constexpr LumiStateReads kConsumerConnectedReads{
    kConsumerConnectedRead, sizeof(kConsumerConnectedRead) / sizeof(kConsumerConnectedRead[0])};
constexpr ::zhc::generic::ZclAttrRow kDurationRows[] = {{0x0012, "off_on_duration", 10}, {0x0013, "on_off_duration", 10}};
constexpr ::zhc::generic::ZclAttrMap kDurationMap{kDurationRows, sizeof(kDurationRows) / sizeof(kDurationRows[0])};
constexpr ::zhc::generic::ZclWriteSpec kSpecOffOnDuration{"off_on_duration", 0x0012, 0x21, 0, nullptr, 0, 0, 10};
constexpr ::zhc::generic::ZclWriteSpec kSpecOnOffDuration{"on_off_duration", 0x0013, 0x21, 0, nullptr, 0, 0, 10};
constexpr ::zhc::generic::ZclWriteSpec kSpecLightPowerOutageMemory{"power_outage_memory", 0xFF19, 0x10, 0x115F, nullptr, 0, ::zhc::generic::kZclWriteTruthy};

// One genBasic 0xFFF0 octet-string write: aa 80 05 d1 47 {00 true, 01 false}
// <setting> 10 <value>, where true's value byte is `on_value` and false's the other.
struct LumiBasicFff0 {
    std::uint8_t setting;
    std::uint8_t on_value;
};
constexpr LumiBasicFff0 kFff0PowerOutageMemory{0x01, 0x01};
constexpr LumiBasicFff0 kFff0LedDisabledNight{0x03, 0x00};
constexpr LumiBasicFff0 kFff0AutoOff{0x02, 0x01};
bool tz_lumi_basic_fff0(std::string_view, const Value& input, const TzConverter& self, const PreparedDefinition&,
                        RuntimeContext&, std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    const auto* c = static_cast<const LumiBasicFff0*>(self.user_config);
    bool b = false;
    if (input.type == ValueType::Bool) b = input.b;
    else if (input.type == ValueType::StringRef && input.str && std::strcmp(input.str, "ON") == 0) b = true;
    else if (!(input.type == ValueType::StringRef && input.str && std::strcmp(input.str, "OFF") == 0)) return false;
    const std::uint8_t value = b ? c->on_value : static_cast<std::uint8_t>(c->on_value ^ 1);
    // fc 0x14 (manufacturer-specific, no default response), code 0x115F, TSN, writeAttributes,
    // attr 0xFFF0, octet string of 9.
    const std::uint8_t frame[] = {0x14, 0x5F, 0x11, 0x00, 0x02, 0xF0, 0xFF, 0x41, 0x09,
                                  0xAA, 0x80, 0x05, 0xD1, 0x47, static_cast<std::uint8_t>(b ? 0x00 : 0x01),
                                  c->setting, 0x10, value};
    if (out_frame.size() < sizeof(frame)) return false;
    std::memcpy(out_frame.data(), frame, sizeof(frame));
    out_size = sizeof(frame);
    return true;
}
constexpr TzConverter lumi_basic_fff0_tz(const char* key, const LumiBasicFff0* c) {
    return TzConverter{.key = key, .cluster = "genBasic", .cluster_id = 0x0000, .command_id = 0x02,
                       .fn = &tz_lumi_basic_fff0, .user_config = c};
}

// lumi_switch_power_outage_memory on ZNCZ02LM / QBCZ11LM / LLKZMK11LM / QBKG11LM: two genBasic 0xFFF0 writes
// (code 0x115F, no default response), z2m's order:
//   aa 80 05 d1 47 {07 true, 09 false} 01 10 {01, 00}, then aa 80 03 d3 07 {08 true, 0a false} 01.
// The first is the main frame, the second goes after it (RuntimeContext::tz_frame).
bool tz_lumi_pom_two_writes(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                            RuntimeContext& ctx, std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    bool b = false;
    if (input.type == ValueType::Bool) b = input.b;
    else if (input.type == ValueType::StringRef && input.str && std::strcmp(input.str, "ON") == 0) b = true;
    else if (!(input.type == ValueType::StringRef && input.str && std::strcmp(input.str, "OFF") == 0)) return false;
    const std::uint8_t first[]  = {0xAA, 0x80, 0x05, 0xD1, 0x47, static_cast<std::uint8_t>(b ? 0x07 : 0x09), 0x01, 0x10,
                                   static_cast<std::uint8_t>(b ? 0x01 : 0x00)};
    const std::uint8_t second[] = {0xAA, 0x80, 0x03, 0xD3, 0x07, static_cast<std::uint8_t>(b ? 0x08 : 0x0A), 0x01};
    const bool main = ctx.tz_frame == 0;
    const std::uint8_t* v = main ? first : second;
    const std::uint8_t len = main ? sizeof(first) : sizeof(second);
    if (out_frame.size() < 9u + len) return false;
    const std::uint8_t hdr[] = {0x14, 0x5F, 0x11, 0x00, 0x02, 0xF0, 0xFF, 0x41, len};
    std::memcpy(out_frame.data(), hdr, sizeof(hdr));
    std::memcpy(out_frame.data() + sizeof(hdr), v, len);
    out_size = sizeof(hdr) + len;
    if (main) ctx.tz_frames_after = 1;
    return true;
}
}  // namespace
extern const TzConverter kTzLumiPowerOutageMemoryBasic2{
    .key = "power_outage_memory", .cluster = "genBasic", .cluster_id = 0x0000, .command_id = 0x02,
    .fn = &tz_lumi_pom_two_writes, .user_config = nullptr};
extern const TzConverter kTzLumiAutoOff             = lumi_setting_tz("auto_off", &kBool0202);
extern const TzConverter kTzLumiChargingProtection  = lumi_setting_tz("charging_protection", &kBool0202);
extern const TzConverter kTzLumiOverloadProtection  = lumi_setting_tz("overload_protection", &kOverloadProtection);
extern const TzConverter kTzLumiButtonSwitchMode    = lumi_setting_tz("button_switch_mode", &kButtonSwitchMode);
extern const FzConverter kFzLumiConsumerConnected   = lumi_setting_read_converter(&kConsumerConnectedReads);
extern const TzConverter kTzLumiPowerOutageMemoryBasic = lumi_basic_fff0_tz("power_outage_memory", &kFff0PowerOutageMemory);
extern const TzConverter kTzLumiLedDisabledNightBasic  = lumi_basic_fff0_tz("led_disabled_night", &kFff0LedDisabledNight);
extern const TzConverter kTzLumiAutoOffBasic           = lumi_basic_fff0_tz("auto_off", &kFff0AutoOff);
extern const TzConverter kTzLumiLightPowerOutageMemory =
    ::zhc::generic::zcl_write_tz("genBasic", 0x0000, &kSpecLightPowerOutageMemory);
extern const TzConverter kTzLumiDimmingRangeMin     = lumi_setting_tz("dimming_range_minimum", &kMinBrightness);
extern const TzConverter kTzLumiDimmingRangeMax     = lumi_setting_tz("dimming_range_maximum", &kMaxBrightness);
extern const TzConverter kTzLumiTransitionCurveCurvature = lumi_setting_tz("transition_curve_curvature", &kCurveCurvature);
extern const TzConverter kTzLumiTransitionInitialBrightness =
    lumi_setting_tz("transition_initial_brightness", &kInitialBrightness);
extern const TzConverter kTzLumiEffectSpeed         = lumi_setting_tz("effect_speed", &kEffectSpeed);
extern const TzConverter kTzLumiPowerOnBehaviorT2   = lumi_setting_tz("power_on_behavior", &kPowerOnBehaviorT2);
extern const FzConverter kFzLumiLightDurations      = ::zhc::generic::zcl_attr_fz("genLevelCtrl", &kDurationMap);
extern const TzConverter kTzLumiOffOnDuration = ::zhc::generic::zcl_write_tz("genLevelCtrl", 0x0008, &kSpecOffOnDuration);
extern const TzConverter kTzLumiOnOffDuration = ::zhc::generic::zcl_write_tz("genLevelCtrl", 0x0008, &kSpecOnOffDuration);

// ── lumiLedDisabledNightTime: 0x023E u32 (0xMMHHmmhh) ──────────────────
namespace {
constexpr std::uint16_t kLedNightAttr = 0x023E;

// "H:MM" / "HH:MM" → minutes; -1 when it is not a time z2m's parseTime takes.
int lumi_parse_time(const char* s) {
    if (!s) return -1;
    while (*s == ' ') ++s;
    int h = 0, m = 0, hd = 0, md = 0;
    for (; *s >= '0' && *s <= '9'; ++s, ++hd) h = h * 10 + (*s - '0');
    if (*s++ != ':') return -1;
    for (; *s >= '0' && *s <= '9'; ++s, ++md) m = m * 10 + (*s - '0');
    while (*s == ' ') ++s;
    if (*s || hd < 1 || hd > 2 || md < 1 || md > 2 || h > 23 || m > 59) return -1;
    return h * 60 + m;
}

bool fz_lumi_led_night_time(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                            RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("574");   // 0x023E
    if (!v || v->type != ValueType::Uint) return false;
    const std::uint32_t raw = static_cast<std::uint32_t>(v->u);
    const unsigned sh = raw & 0xFF, sm = (raw >> 8) & 0xFF, eh = (raw >> 16) & 0xFF, em = raw >> 24;
    const bool ok = sh <= 23 && sm <= 59 && eh <= 23 && em <= 59;
    char b[6];
    Value s{}; s.type = ValueType::StringRef;
    std::snprintf(b, sizeof(b), "%02u:%02u", sh % 100, sm % 100);
    s.str = ok ? ctx.alloc_str(b, 5) : "--:--";
    Value e{}; e.type = ValueType::StringRef;
    std::snprintf(b, sizeof(b), "%02u:%02u", eh % 100, em % 100);
    e.str = ok ? ctx.alloc_str(b, 5) : "--:--";
    if (!s.str || !e.str) return false;
    Value r{}; r.type = ValueType::Uint; r.u = raw;
    out.put("schedule_start_time", s);
    out.put("schedule_end_time", e);
    out.put("schedule_time_raw", r);
    return true;
}

// Writes both ends: the converter's key from the input, the other from the state.
bool tz_lumi_led_night_time(std::string_view key, const Value& input, const TzConverter& self,
                            const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out_frame,
                            std::size_t& out_size) {
    if (input.type != ValueType::StringRef) return false;
    const bool start = key == "schedule_start_time";
    char other[48];
    const char* other_key = start ? "schedule_end_time" : "schedule_start_time";
    const bool known = ctx.state_text && ctx.state_text(ctx.device_index, other_key, other, sizeof(other));
    const int mine = lumi_parse_time(input.str);
    int theirs = known ? lumi_parse_time(other) : 0;
    if (mine < 0) return false;
    if (theirs < 0) theirs = 0;   // "--:--" in the state: as z2m's parse of it would not, take 00:00
    const int s = start ? mine : theirs, e = start ? theirs : mine;
    Value v{};
    v.type = ValueType::Uint;
    v.u = static_cast<std::uint32_t>(s / 60) | (static_cast<std::uint32_t>(s % 60) << 8) |
          (static_cast<std::uint32_t>(e / 60) << 16) | (static_cast<std::uint32_t>(e % 60) << 24);
    const ::zhc::generic::ZclWriteSpec spec{nullptr, kLedNightAttr, 0x23, 0x115F, nullptr, 0};
    TzConverter t = self;
    t.user_config = &spec;
    return ::zhc::generic::tz_zcl_write_attr(key, v, t, def, ctx, out_frame, out_size);
}

constexpr TzConverter lumi_led_night_tz(const char* key) {
    return TzConverter{
        .key = key, .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
        .fn = &tz_lumi_led_night_time, .user_config = nullptr,
    };
}
}  // namespace
extern const FzConverter kFzLumiLedNightTime{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_led_night_time },
    .user_config       = nullptr,
};
extern const TzConverter kTzLumiLedNightStart = lumi_led_night_tz("schedule_start_time");
extern const TzConverter kTzLumiLedNightEnd   = lumi_led_night_tz("schedule_end_time");

// ── fp300DetectionRange / fp310DetectionRange: 0x019A octet string ────
namespace {
constexpr std::uint32_t kRangePrefixDefault = 0x0300;
constexpr std::uint8_t  kRangeBands = 24;

bool fz_lumi_detection_range(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                             RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* o = static_cast<const LumiDetectionRangeOpts*>(self.user_config);
    const Value* v = msg.payload.find("410");   // 0x019A
    if (!o || !v || v->type != ValueType::BytesRef || v->bytes.empty()) return false;
    const auto& b = v->bytes;
    // z2m readUIntLE(2, 3) / readUIntLE(0, 2): a shorter buffer throws there.
    if (b.size() < 5) return false;
    const std::uint32_t mask = b[2] | (std::uint32_t{b[3]} << 8) | (std::uint32_t{b[4]} << 16);
    Value r{};
    if (o->zones) {   // 1 zone = 0.25 m, as many zones as the mask has bits up to its highest
        unsigned zones = 0;
        for (std::uint32_t m = mask; m; m >>= 1) ++zones;
        r.type = ValueType::Float;
        r.f = static_cast<float>(zones) * 0.25f;
        return out.put("detection_range", r);
    }
    r.type = ValueType::Uint;
    r.u = mask;
    Value p{};
    p.type = ValueType::Uint;
    p.u = b[0] | (std::uint32_t{b[1]} << 8);
    out.put("detection_range_prefix", p);
    return out.put("detection_range", r);
}

// A number the host kept for `key` (z2m's meta.state), or `fallback`.
std::uint32_t state_number(RuntimeContext& ctx, const char* key, std::uint32_t fallback) {
    char b[24];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, b, sizeof(b))) return fallback;
    b[sizeof(b) - 1] = '\0';
    char* end = nullptr;
    const unsigned long n = std::strtoul(b, &end, 10);
    return end != b && *end == '\0' ? static_cast<std::uint32_t>(n) : fallback;
}

bool number_of(const Value& v, double& d) {
    if (v.type == ValueType::Uint)       d = static_cast<double>(v.u);
    else if (v.type == ValueType::Int)   d = static_cast<double>(v.i);
    else if (v.type == ValueType::Float) d = v.f;
    else return false;
    return d == d;
}

bool tz_lumi_detection_range(std::string_view key, const Value& input, const TzConverter& self,
                             const PreparedDefinition&, RuntimeContext& ctx, std::span<std::uint8_t> out_frame,
                             std::size_t& out_size) {
    const auto* o = static_cast<const LumiDetectionRangeOpts*>(self.user_config);
    if (!o) return false;
    std::uint32_t prefix = kRangePrefixDefault, mask = 0;
    double d = 0;
    if (key == "detection_range") {
        if (!number_of(input, d)) return false;
        if (o->zones) {
            const double metres = d < 0 ? 0 : d > 6 ? 6 : d;
            const unsigned zones = static_cast<unsigned>(std::floor(metres / 0.25 + 0.5));
            mask = zones ? (1u << zones) - 1 : 0;
        } else {
            if (d < 0 || d > 0xFFFFFF) return false;
            mask = static_cast<std::uint32_t>(d);
        }
    } else if (!o->zones && key.size() > 16 && key.substr(0, 16) == "detection_range_") {
        // detection_range_<n>: band n of the stored range.
        unsigned band = 0;
        for (char c : key.substr(16)) {
            if (c < '0' || c > '9') return false;
            band = band * 10 + static_cast<unsigned>(c - '0');
        }
        if (band >= kRangeBands) return false;
        bool on = false;
        if (input.type == ValueType::Bool) on = input.b;
        else if (input.type == ValueType::StringRef && input.str) on = std::strcmp(input.str, "ON") == 0;
        else return false;
        mask = state_number(ctx, "detection_range", 0) & 0xFFFFFF;
        mask = on ? (mask | (1u << band)) : (mask & ~(1u << band));
    } else {
        return false;
    }
    if (!o->zones) prefix = state_number(ctx, "detection_range_prefix", kRangePrefixDefault) & 0xFFFF;
    // fc · manu · tsn · writeAttributes · 0x019A · octet string(5)
    const std::uint8_t frame[] = {0x14, 0x5F, 0x11, 0x00, 0x02, 0x9A, 0x01, 0x41, 0x05,
                                  static_cast<std::uint8_t>(prefix & 0xFF), static_cast<std::uint8_t>(prefix >> 8),
                                  static_cast<std::uint8_t>(mask & 0xFF), static_cast<std::uint8_t>((mask >> 8) & 0xFF),
                                  static_cast<std::uint8_t>((mask >> 16) & 0xFF)};
    if (out_frame.size() < sizeof(frame)) return false;
    std::memcpy(out_frame.data(), frame, sizeof(frame));
    out_size = sizeof(frame);
    return true;
}

constexpr LumiDetectionRangeOpts kRangeFp300{false};
constexpr LumiDetectionRangeOpts kRangeFp310{true};
constexpr FzConverter lumi_detection_range_fz(const LumiDetectionRangeOpts* o) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = "manuSpecificLumi",
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fz_lumi_detection_range },
        .user_config       = o,
    };
}
}  // namespace
extern const FzConverter kFzLumiFp300DetectionRange = lumi_detection_range_fz(&kRangeFp300);
extern const FzConverter kFzLumiFp310DetectionRange = lumi_detection_range_fz(&kRangeFp310);
// FP300: one converter for detection_range and every detection_range_<n> (no key = any key).
extern const TzConverter kTzLumiFp300DetectionRange{
    .key = nullptr, .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
    .fn = &tz_lumi_detection_range, .user_config = &kRangeFp300,
};
extern const TzConverter kTzLumiFp310DetectionRange{
    .key = "detection_range", .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
    .fn = &tz_lumi_detection_range, .user_config = &kRangeFp310,
};

// ── lumi_occupancy_illuminance: 0x0112 = 65536 + lux ─────────────────
namespace {
bool fz_lumi_occupancy_illuminance(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                                   RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("274");   // 0x0112 "illuminance"
    if (!v || v->type != ValueType::Uint) return false;
    Value occ{}; occ.type = ValueType::Bool; occ.b = true;
    Value lux{}; lux.type = ValueType::Int;
    lux.i = v->u > 130536 ? 0 : static_cast<std::int64_t>(v->u) - 65536;
    out.put("occupancy", occ);
    return out.put("illuminance", lux);
}
}  // namespace
extern const FzConverter kFzLumiOccupancyIlluminance{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_occupancy_illuminance },
    .user_config       = nullptr,
};

// ── lumi_sensitivity / lumi_selftest: ssIasZone 0xFFF1 (u32) ─────────
namespace {
constexpr ::zhc::generic::ZclWriteLookup kIasSensitivityLut[] = {
    {"low", 0x04010000}, {"medium", 0x04020000}, {"high", 0x04030000}};
constexpr ::zhc::generic::ZclWriteSpec kIasSensitivityWrite{
    "sensitivity", 0xFFF1, 0x23, 0x115F, kIasSensitivityLut,
    sizeof(kIasSensitivityLut) / sizeof(kIasSensitivityLut[0])};
constexpr ::zhc::generic::ZclWriteSpec kIasSelftestWrite{"selftest", 0xFFF1, 0x23, 0x115F, nullptr, 0};
bool tz_lumi_ias_selftest(std::string_view key, const Value&, const TzConverter& self, const PreparedDefinition& def,
                          RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    Value v{}; v.type = ValueType::Uint; v.u = 0x03010000;
    return ::zhc::generic::tz_zcl_write_attr(key, v, self, def, ctx, out, out_size);
}
}  // namespace
extern const TzConverter kTzLumiIasSensitivity{
    .key = "sensitivity", .cluster = "ssIasZone", .cluster_id = 0x0500, .command_id = 0x02,
    .fn = &::zhc::generic::tz_zcl_write_attr, .user_config = &kIasSensitivityWrite,
};
extern const TzConverter kTzLumiIasSelftest{
    .key = "selftest", .cluster = "ssIasZone", .cluster_id = 0x0500, .command_id = 0x02,
    .fn = &tz_lumi_ias_selftest, .user_config = &kIasSelftestWrite,
};

// ── Aqara's own requests: "may I reset?" and "leave" ────────────────
//
// z2m lumiPreventReset / lumiPreventLeave (lib/lumi.ts). The answer goes out
// through the configure write hook, which the adapter also hands the RX path.

namespace {

bool fz_lumi_prevent_reset(const DecodedMessage& msg, const FzConverter&,
                           const PreparedDefinition&, RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    static constexpr std::uint8_t kAsk[] = {0xAA, 0x10, 0x05, 0x41, 0x87};
    const Value* v = msg.payload.find("65520");   // genBasic 0xFFF0
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < sizeof(kAsk) ||
        std::memcmp(v->bytes.data(), kAsk, sizeof(kAsk)) != 0) {
        return false;
    }
    // Octet string on the wire: its length, then aa 10 05 41 47 01 01 10 01.
    static constexpr std::uint8_t kStay[] = {0x09, 0xAA, 0x10, 0x05, 0x41,
                                             0x47, 0x01, 0x01, 0x10, 0x01};
    return ctx.configure_write &&
           ctx.configure_write(ctx.device_index, 1, 0x0000, 0xFFF0, 0x41,
                               kStay, sizeof(kStay), 0x115F);
}

bool fz_lumi_prevent_leave(const DecodedMessage& msg, const FzConverter&,
                           const PreparedDefinition&, RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    const Value* v = msg.payload.find("252");     // 0xFCC0 0x00FC
    if (!v || v->type != ValueType::Bool || v->b) return false;
    static constexpr std::uint8_t kStay[] = {0x01};
    return ctx.configure_write &&
           ctx.configure_write(ctx.device_index, 1, 0xFCC0, 0x00FC, 0x10,
                               kStay, sizeof(kStay), 0x115F);
}

}  // namespace

extern const FzConverter kFzLumiPreventReset{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_prevent_reset },
    .user_config       = nullptr,
};

extern const FzConverter kFzLumiPreventLeave{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_prevent_leave },
    .user_config       = nullptr,
};

// ── Modern heartbeat: manuSpecificLumi 0x00F7 ───────────────────────

namespace {

// The 0x00F7 tags the heartbeat reads, ascending. z2m walks the decoded struct
// as a JS object, whose integer keys come out in ascending order; that decides
// who wins when two tags feed one key (voltage: 150 after 1).
constexpr std::uint8_t kHbTags[] = {1, 2, 3, 5, 6, 10, 23, 24, 100, 101, 102, 103, 104, 105, 106, 107, 149, 150, 151, 152, 155};
constexpr const char* kHbKeys[] = {"1", "2", "3", "5", "6", "10", "23", "24", "100", "101", "102", "103",
                                   "104", "105", "106", "107", "149", "150", "151", "152", "155"};
static_assert(sizeof(kHbTags) == sizeof(kHbKeys) / sizeof(kHbKeys[0]));

const char* hb_key(std::uint8_t tag) {
    for (std::size_t k = 0; k < sizeof(kHbTags); ++k)
        if (kHbTags[k] == tag) return kHbKeys[k];
    return nullptr;
}

// z2m buffer2DataObject: tag · type · value records, walked while more than
// one byte is left, so a trailing byte is never read as a tag. Integers are
// little-endian except the 64-bit ones, which z2m reads big-endian. 0x42 and
// 0x5F carry 1 and 4 bytes nobody reads; any other unknown type moves one byte
// on and reads the next tag from there; a double (0x3A) is read whole but only
// 4 of its bytes are stepped over. The last record of a tag wins. Where z2m's
// Buffer read would throw on a record cut short, this stops and keeps the rest.
void lumi_buffer_to_data(std::span<const std::uint8_t> b,
                         FixedPayload<ZHC_MI_STRUCT_CAP>& out) {
    std::size_t i = 0;
    while (i + 1 < b.size()) {
        const std::uint8_t tag = b[i], type = b[i + 1];
        std::size_t len = 0;    // value bytes read
        std::size_t step = 0;   // bytes to the next tag, when not 2 + len
        switch (type) {
            case 0x10: case 0x20: case 0x28: len = 1; break;
            case 0x21: case 0x29: len = 2; break;
            case 0x22: case 0x2A: len = 3; break;
            case 0x23: case 0x2B: case 0x39: len = 4; break;
            case 0x24: case 0x2C: len = 5; break;
            case 0x25: case 0x2D: len = 6; break;
            case 0x26: case 0x2E: len = 7; break;
            case 0x27: case 0x2F: len = 8; break;
            case 0x3A: len = 8; step = 6; break;
            case 0x42: step = 3; break;
            case 0x5F: step = 6; break;
            default:   step = 1; break;
        }
        if (len) {
            if (i + 2 + len > b.size()) break;
            const std::uint8_t* p = b.data() + i + 2;
            const bool big_endian = type == 0x27 || type == 0x2F;
            std::uint64_t u = 0;
            for (std::size_t k = 0; k < len; ++k)
                u |= static_cast<std::uint64_t>(p[big_endian ? len - 1 - k : k]) << (8 * k);
            Value v{};
            if (type == 0x39) {
                const auto bits = static_cast<std::uint32_t>(u);
                float f;
                std::memcpy(&f, &bits, sizeof(f));
                v.type = ValueType::Float; v.f = f;
            } else if (type == 0x3A) {
                double d;
                std::memcpy(&d, &u, sizeof(d));
                v.type = ValueType::Float; v.f = static_cast<float>(d);
            } else if (type >= 0x28 && type <= 0x2F) {
                std::int64_t s = static_cast<std::int64_t>(u);
                if (len < 8 && (u >> (8 * len - 1)) & 1) s -= std::int64_t{1} << (8 * len);
                v.type = ValueType::Int; v.i = s;
            } else {
                v.type = ValueType::Uint; v.u = u;   // 0x10 too: z2m reads it as a number
            }
            if (const char* k = hb_key(tag)) {
                bool replaced = false;
                for (std::uint8_t j = 0; j < out.count; ++j)
                    if (out.items[j].key == k) { out.items[j].value = v; replaced = true; }
                if (!replaced) out.put(k, v);
            }
            if (!step) step = 2 + len;
        }
        i += step;
    }
}

double hb_num(const Value& v) {
    switch (v.type) {
        case ValueType::Uint:  return static_cast<double>(v.u);
        case ValueType::Int:   return static_cast<double>(v.i);
        case ValueType::Float: return v.f;
        default:               return 0.0;
    }
}

bool model_is(const char* model, std::initializer_list<const char*> models) {
    for (const char* m : models)
        if (std::strcmp(model, m) == 0) return true;
    return false;
}

// z2m batteryVoltageToPercentage with {min, max}: toPercentage, a rounded
// linear map clamped to 0-100.
Value hb_percent(double mv, const LumiHeartbeatOpts& o) {
    const double lo = o.min_mv, hi = o.max_mv;
    const double c = mv > hi ? hi : (mv < lo ? lo : mv);
    Value v{};
    v.type = ValueType::Uint;
    v.u = static_cast<std::uint64_t>(std::floor((c - lo) / (hi - lo) * 100.0 + 0.5));
    return v;
}

Value hb_float(double d) { Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(d); return v; }
Value hb_int(double d)   { Value v{}; v.type = ValueType::Int;   v.i = static_cast<std::int64_t>(d); return v; }

}  // namespace

bool fz_lumi_heartbeat(const DecodedMessage& msg, const FzConverter& self,
                       const PreparedDefinition& def, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* o = static_cast<const LumiHeartbeatOpts*>(self.user_config);
    const Value* raw = msg.payload.find("247");   // 0x00F7
    if (!o || !raw || raw->type != ValueType::BytesRef) return false;

    auto& tags = msg.mi_struct_arena;
    tags = FixedPayload<ZHC_MI_STRUCT_CAP>{};
    lumi_buffer_to_data(raw->bytes, tags);

    const char* model = def.model ? def.model : "";
    // One slot per published key; a later tag overwrites, as in z2m's payload.
    Value voltage{}, battery{}, temperature{}, outage{}, energy{}, power{}, current{};

    // z2m lumi_trv's trv.decodeHeartbeat (SRTS-A01) reads 3, 5 and its own 101-105
    // only (lumi_model_tag): no tag 1 voltage, no 149-152 metering.
    const bool trv = model_is(model, {"SRTS-A01"});
    if (o->specific) {
        for (std::size_t k = 0; k < sizeof(kHbTags); ++k) {
            const Value* v = tags.find(kHbKeys[k]);
            if (!v) continue;
            const double d = hb_num(*v);
            if (trv && kHbTags[k] != 3 && kHbTags[k] != 5) continue;
            switch (kHbTags[k]) {
                case 1:
                    voltage = *v;
                    if (o->tag1_battery) battery = hb_percent(d, *o);
                    break;
                case 2:
                    if (model_is(model, {"JT-BZ-01AQ/A", "JTBZ01AQ"})) outage = hb_int(d - 1);
                    break;
                case 3:
                    // A constant 25 °C on these (z2m issues 11126, 13253).
                    if (!model_is(model, {"WXCJKG11LM", "WXCJKG12LM", "WXCJKG13LM", "MCCGQ13LM",
                                          "MCCGQ14LM", "GZCGQ01LM", "JY-GZ-01AQ", "JYGZ01AQ", "CTP-R01"}))
                        temperature = *v;
                    break;
                case 5:
                    outage = hb_int(d - 1);
                    break;
                case 101:
                    if (model_is(model, {"ZNJLBL01LM", "ZNCLDJ12LM"})) battery = *v;
                    else if (model_is(model, {"ZNCLBL01LM"}))
                        battery = hb_float(std::floor(d / 2 * 100 + 0.5) / 100);
                    break;
                case 102:
                    if (model_is(model, {"TH-S04D"})) battery = *v;
                    break;
                case 149:
                    // z2m divides LLKZMK12LM's by 1000 below firmware 33 / date code
                    // 20250917 (llkzmk12lmReportsEnergyInKwh). Converters see neither:
                    // current firmware's kWh, as reported.
                    energy = *v;
                    break;
                case 150:
                    if (model_is(model, {"KD-R01D", "WS-K05E"})) voltage = hb_float(d * 0.01);
                    else if (!model_is(model, {"JTYJ-GD-01LM/BW", "JTYJGD01LM"})) voltage = hb_float(d * 0.1);
                    break;
                case 151:
                    current = model_is(model, {"LLKZMK11LM"}) ? *v : hb_float(d * 0.001);
                    break;
                case 152:
                    if (!model_is(model, {"DJT11LM"})) power = *v;
                    break;
            }
        }
    }
    // Relay state on the switches z2m lists (cases 100 / 101 / 102).
    bool any = false;
    if (o->specific) {
        for (const char* t : {"100", "101", "102"}) {
            const char* rk = relay_state_key(model, t);
            const Value* v = rk ? tags.find(t) : nullptr;
            if (v && put_relay_state(rk, *v, out)) any = true;
        }
        // The sensors' per-model tags (lumi_model_tag).
        for (std::size_t k = 0; k < sizeof(kHbTags); ++k) {
            const Value* v = tags.find(kHbKeys[k]);
            if (v && lumi_model_tag(model, kHbKeys[k], *v, true, out)) any = true;
        }
    }
    // z2m lumiBattery: a separate converter after lumi_specific, so it wins.
    // It only takes truthy values.
    if (o->lb_volt_tag) {
        if (!o->lb_curve) {
            const char* pk = hb_key(o->lb_pct_tag);
            const Value* p = pk ? tags.find(pk) : nullptr;
            if (p && hb_num(*p) != 0) battery = *p;
        }
        const char* vk = hb_key(o->lb_volt_tag);
        const Value* v = vk ? tags.find(vk) : nullptr;
        if (v && hb_num(*v) != 0) {
            voltage = *v;
            if (o->lb_curve) battery = hb_percent(hb_num(*v), *o);
        }
    }

    const std::pair<const char*, const Value*> keys[] = {
        {"voltage", &voltage}, {"battery", &battery}, {"device_temperature", &temperature},
        {"power_outage_count", &outage}, {"energy", &energy}, {"power", &power},
        {"current", &current},
    };
    for (const auto& [key, v] : keys) {
        if (v->type == ValueType::None) continue;
        out.put(key, *v);
        any = true;
    }
    return any;
}

namespace {
constexpr LumiHeartbeatOpts kHeartbeatMains{
    .specific = true, .tag1_battery = false, .lb_volt_tag = 0, .lb_pct_tag = 0,
    .lb_curve = false, .min_mv = 0, .max_mv = 0,
};
constexpr LumiHeartbeatOpts kHeartbeatBattery{
    .specific = true, .tag1_battery = true, .lb_volt_tag = 0, .lb_pct_tag = 0,
    .lb_curve = false, .min_mv = 2850, .max_mv = 3000,
};
constexpr LumiHeartbeatOpts kBatteryOnly{   // lumiBattery({voltageToPercentage: {min: 2850, max: 3000}})
    .specific = false, .tag1_battery = false, .lb_volt_tag = 1, .lb_pct_tag = 1,
    .lb_curve = true, .min_mv = 2850, .max_mv = 3000,
};
}  // namespace

extern const FzConverter kFzLumiHeartbeat        = lumi_heartbeat_converter(&kHeartbeatMains);
extern const FzConverter kFzLumiHeartbeatBattery = lumi_heartbeat_converter(&kHeartbeatBattery);
extern const FzConverter kFzLumiBattery          = lumi_heartbeat_converter(&kBatteryOnly);

// ── operation_mode ──────────────────────────────────────────────────

namespace {
constexpr ::zhc::generic::ZclWriteLookup kOpModeLut[] = {
    {"control_relay", 1}, {"decoupled", 0}};
constexpr ::zhc::generic::ZclWriteLookup kOpModeBasicLut[] = {
    {"control_relay", 0x12}, {"decoupled", 0xFE}};
// control_relay on a rocker's key is that rocker's own relay; the value names
// come first so a read-back finds them.
constexpr ::zhc::generic::ZclWriteLookup kOpModeLeftLut[] = {
    {"control_left_relay", 0x12}, {"control_right_relay", 0x22}, {"decoupled", 0xFE},
    {"control_relay", 0x12}};
constexpr ::zhc::generic::ZclWriteLookup kOpModeRightLut[] = {
    {"control_left_relay", 0x12}, {"control_right_relay", 0x22}, {"decoupled", 0xFE},
    {"control_relay", 0x22}};
constexpr ::zhc::generic::ZclWriteLookup kCommandModeLut[] = {{"command", 0}, {"event", 1}};

constexpr ::zhc::generic::ZclWriteSpec kSpecOpMode{nullptr, 0x0200, 0x20, 0x115F, kOpModeLut, 2};
constexpr ::zhc::generic::ZclWriteSpec kSpecOpModeBasic{nullptr, 0xFF22, 0x20, 0x115F, kOpModeBasicLut, 2};
constexpr ::zhc::generic::ZclWriteSpec kSpecOpModeLeft{nullptr, 0xFF22, 0x20, 0x115F, kOpModeLeftLut, 4};
constexpr ::zhc::generic::ZclWriteSpec kSpecOpModeRight{nullptr, 0xFF23, 0x20, 0x115F, kOpModeRightLut, 4};
constexpr ::zhc::generic::ZclWriteSpec kSpecCommandMode{nullptr, 0x0009, 0x20, 0x115F, kCommandModeLut, 2};

constexpr const ::zhc::generic::ZclWriteSpec* kOpModeSpecs[] = {
    &kSpecOpMode, &kSpecOpModeBasic, &kSpecOpModeLeft, &kSpecOpModeRight, &kSpecCommandMode};
}  // namespace

#define ZHC_LUMI_OPMODE_TZ(var, key_str, cl_name, cl_id, spec, ep)     \
    extern const TzConverter var{                                        \
        .key         = key_str,                                          \
        .cluster     = cl_name,                                          \
        .cluster_id  = cl_id,                                            \
        .command_id  = 0x02,                                             \
        .fn          = &::zhc::generic::tz_zcl_write_attr,               \
        .user_config = &spec,                                            \
        .endpoint    = ep,                                               \
    };
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationMode,           "operation_mode",        "manuSpecificLumi", 0xFCC0, kSpecOpMode, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeLeft,       "operation_mode_left",   "manuSpecificLumi", 0xFCC0, kSpecOpMode, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeCenter,     "operation_mode_center", "manuSpecificLumi", 0xFCC0, kSpecOpMode, 2)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeRight2,     "operation_mode_right",  "manuSpecificLumi", 0xFCC0, kSpecOpMode, 2)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeRight3,     "operation_mode_right",  "manuSpecificLumi", 0xFCC0, kSpecOpMode, 3)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeTop,        "operation_mode_top",    "manuSpecificLumi", 0xFCC0, kSpecOpMode, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeBottom2,    "operation_mode_bottom", "manuSpecificLumi", 0xFCC0, kSpecOpMode, 2)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeBottom3,    "operation_mode_bottom", "manuSpecificLumi", 0xFCC0, kSpecOpMode, 3)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeUp,         "operation_mode_up",     "manuSpecificLumi", 0xFCC0, kSpecOpMode, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeDown,       "operation_mode_down",   "manuSpecificLumi", 0xFCC0, kSpecOpMode, 2)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeL1,         "operation_mode_l1",     "manuSpecificLumi", 0xFCC0, kSpecOpMode, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeL2,         "operation_mode_l2",     "manuSpecificLumi", 0xFCC0, kSpecOpMode, 2)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModePower,      "operation_mode_power",  "manuSpecificLumi", 0xFCC0, kSpecOpMode, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeBright,     "operation_mode_bright", "manuSpecificLumi", 0xFCC0, kSpecOpMode, 2)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeDim,        "operation_mode_dim",    "manuSpecificLumi", 0xFCC0, kSpecOpMode, 3)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeBasic,      "operation_mode",        "genBasic", 0x0000, kSpecOpModeBasic, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeBasicLeft,  "operation_mode_left",   "genBasic", 0x0000, kSpecOpModeLeft, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiOperationModeBasicRight, "operation_mode_right",  "genBasic", 0x0000, kSpecOpModeRight, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiCommandMode,             "operation_mode",        "manuSpecificLumi", 0xFCC0, kSpecCommandMode, 1)
ZHC_LUMI_OPMODE_TZ(kTzLumiEventMode,               "event_mode",            "manuSpecificLumi", 0xFCC0, kSpecCommandMode, 1)
#undef ZHC_LUMI_OPMODE_TZ

// A report is published under the key of the definition's own writer for its
// attribute, so a read-back lands where the write came from: 0x0200 per button
// (z2m postfixWithEndpointName / enumLookup endpointName), the others from any
// endpoint. Aqara sends these manufacturer-specific, which leaves the frame
// without a cluster name; when there is one it must be the writer's.
namespace {
// z2m lumi_specific's direct cases for a setting: 240 flip_indicator_light =
// value === 1 ? "ON" : "OFF", 513 power_outage_memory and 515 led_disabled_night
// = value === 1, "4" mode_switch by lookup, 512 on a plug button_lock =
// value === 1 ? "OFF" : "ON", 1303 power_on_behavior by lookup (enumLookup).
// The binary ones are Bool here, as ZHAC's exposes take them (ON = true).
bool fz_lumi_setting(const DecodedMessage& msg, const TzConverter& t,
                     const ::zhc::generic::ZclWriteSpec* s,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const bool by_lookup = s == &kSpecModeSwitch || s == &kSpecPowerOnBehavior || s == &kSpecPowerOnBehaviorLight;
    if (s != &kSpecPowerOutageMemory && s != &kSpecLedDisabledNight && s != &kSpecFlipIndicator &&
        s != &kSpecButtonLock && s != &kSpecFlipIndicatorBinary && s != &kSpecButtonLockBinary && !by_lookup) {
        return false;
    }
    if (msg.cluster && std::strcmp(msg.cluster, t.cluster) != 0) return false;
    char id[8];
    std::snprintf(id, sizeof(id), "%u", static_cast<unsigned>(s->attr_id));
    const Value* v = msg.payload.find(id);
    if (!v) return false;
    std::uint64_t n;
    if (v->type == ValueType::Bool)      n = v->b ? 1 : 0;   // herdsman reads 0x10 as a number
    else if (v->type == ValueType::Uint) n = v->u;
    else return false;
    Value o{};
    if (by_lookup) {
        const char* label = nullptr;
        for (std::uint8_t k = 0; k < s->lookup_count && !label; ++k)
            if (s->lookup[k].value == n) label = s->lookup[k].label;
        if (!label) return false;
        o.type = ValueType::StringRef;
        o.str  = label;
    } else {
        o.type = ValueType::Bool;
        o.b    = s == &kSpecButtonLock || s == &kSpecButtonLockBinary ? n != 1 : n == 1;
    }
    out.put(t.key, o);
    return true;
}

// user_config non-null: kFzLumiSettings, the settings too.
bool fz_lumi_operation_mode(const DecodedMessage& msg, const FzConverter& self,
                            const PreparedDefinition& def, RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    for (std::uint8_t i = 0; i < def.to_zigbee_count; ++i) {
        const TzConverter* t = def.to_zigbee[i];
        if (!t) continue;
        const auto* s = static_cast<const ::zhc::generic::ZclWriteSpec*>(t->user_config);
        bool ours = false;
        for (const auto* k : kOpModeSpecs) ours = ours || k == s;
        if (!ours) {
            if (self.user_config && fz_lumi_setting(msg, *t, s, out)) any = true;
            continue;
        }
        if (msg.cluster && std::strcmp(msg.cluster, t->cluster) != 0) continue;
        if (s == &kSpecOpMode && std::strcmp(t->key, "operation_mode") != 0 &&
            t->endpoint != msg.src_endpoint) {
            continue;
        }
        char id[8];
        std::snprintf(id, sizeof(id), "%u", static_cast<unsigned>(s->attr_id));
        const Value* v = msg.payload.find(id);
        if (!v || v->type != ValueType::Uint) continue;
        for (std::uint8_t k = 0; k < s->lookup_count; ++k) {
            if (s->lookup[k].value != v->u) continue;
            Value o{};
            o.type = ValueType::StringRef;
            o.str  = s->lookup[k].label;
            out.put(t->key, o);
            any = true;
            break;
        }
    }
    return any;
}
}  // namespace

extern const FzConverter kFzLumiOperationMode{
    .family            = FrameFamily::Zcl,
    .cluster           = nullptr,   // genBasic and manuSpecificLumi; checked per writer
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_operation_mode },
    .user_config       = nullptr,
};

namespace {
constexpr bool kWithSettings = true;
}  // namespace

extern const FzConverter kFzLumiSettings{
    .family            = FrameFamily::Zcl,
    .cluster           = nullptr,   // genBasic and manuSpecificLumi; checked per writer
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_operation_mode },
    .user_config       = &kWithSettings,
};

// (fz_lumi_curtain_position already exists lower in this file with
// the ZHC_LUMI_ATTRREPORT_CONVERTER macro — don't duplicate.)

// IAS Zone — attr 0x0002 zoneStatus. Bit 0 = alarm. Output key is
// passed via `user_config` as `const char*` (e.g. "water_leak").
bool fz_lumi_ias_alarm(const DecodedMessage& msg,
                        const FzConverter& self,
                        const PreparedDefinition&,
                        RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const char* key = static_cast<const char*>(self.user_config);
    if (!key) return false;
    const Value* v = msg.payload.find("2");   // 0x0002 zoneStatus
    if (!v) return false;
    std::uint64_t status = 0;
    if      (v->type == ValueType::Uint) status = v->u;
    else if (v->type == ValueType::Int)  status = static_cast<std::uint64_t>(v->i);
    else return false;
    Value o{}; o.type = ValueType::Bool; o.b = (status & 1) != 0;
    out.put(key, o);
    return true;
}

#define ZHC_LUMI_IAS(var, key_str)                                    \
    extern const FzConverter var{                                     \
        .family            = FrameFamily::Zcl,                        \
        .cluster           = "ssIasZone",                             \
        .type_mask         = type_bit(MessageType::AttributeReport) | \
                             type_bit(MessageType::ReadResponse),     \
        .command_id        = WILDCARD_CMD_ID,                         \
        .attr_id           = WILDCARD_ATTR_ID,                        \
        .endpoint          = WILDCARD_ENDPOINT,                       \
        .frame_flags_mask  = 0, .frame_flags_value = 0,               \
        .direction         = Direction::ServerToClient,               \
        .fn                = { .zcl_fn = &fz_lumi_ias_alarm },        \
        .user_config       = const_cast<char*>(key_str),              \
    };
ZHC_LUMI_IAS(kFzLumiWaterLeak, "water_leak")
ZHC_LUMI_IAS(kFzLumiSmoke,     "smoke")
ZHC_LUMI_IAS(kFzLumiGas,       "gas")
#undef ZHC_LUMI_IAS

extern const FzConverter kFzLumiManuSpecific{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_manu_specific },
    .user_config       = nullptr,
};

extern const FzConverter kFzLumiCubeAnalog{
    .family            = FrameFamily::Zcl,
    .cluster           = "genAnalogInput",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_cube_analog },
    .user_config       = nullptr,
};

// ── Occupancy mapper ────────────────────────────────────────────────

bool fz_occupancy(const DecodedMessage& msg,
                   const FzConverter&,
                   const PreparedDefinition&,
                   RuntimeContext&,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");  // attr 0x0000 → "0"
    if (!v) return false;
    bool occupied = false;
    if (v->type == ValueType::Bool) occupied = v->b;
    else if (v->type == ValueType::Uint) occupied = v->u != 0;
    else return false;
    Value o{}; o.type = ValueType::Bool; o.b = occupied;
    out.put("occupancy", o);
    return true;
}

extern const FzConverter kFzOccupancy{
    .family            = FrameFamily::Zcl,
    .cluster           = "msOccupancySensing",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_occupancy },
    .user_config       = nullptr,
};

// z2m lumi_illuminance: raw lux, and motion -- the sensor sends it only when
// it sees someone. The definition's occupancy_timeout clears it again.
bool fz_lumi_illuminance(const DecodedMessage& msg,
                         const FzConverter&,
                         const PreparedDefinition&,
                         RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");  // measuredValue
    if (!v || v->type != ValueType::Uint) return false;
    Value lux{}; lux.type = ValueType::Uint; lux.u = v->u;
    out.put("illuminance", lux);
    Value o{}; o.type = ValueType::Bool; o.b = true;
    out.put("occupancy", o);
    return true;
}

extern const FzConverter kFzLumiIlluminance{
    .family            = FrameFamily::Zcl,
    .cluster           = "msIlluminanceMeasurement",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_illuminance },
    .user_config       = nullptr,
};

// ── fz_lumi_specific ────────────────────────────────────────────────

namespace {

bool parse_decimal(const char* s, std::uint32_t& out) {
    if (!s || !*s) return false;
    std::uint32_t n = 0;
    for (; *s; ++s) {
        if (*s < '0' || *s > '9') return false;
        n = n * 10 + static_cast<std::uint32_t>(*s - '0');
    }
    out = n;
    return true;
}

}  // namespace

bool fz_lumi_specific(const DecodedMessage& msg,
                       const FzConverter&,
                       const PreparedDefinition& def,
                       RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Without a TagMap we can't resolve any tag — bail. Loudly: this
    // state is a porter bug and should be caught at review, not
    // silently tolerated.
    const auto* map = static_cast<const LumiTagMap*>(def.meta);
    if (!map || !map->entries || map->count == 0) return false;

    const Value* v = msg.payload.find("65281");         // attr 0xFF01
    if (!v || v->type != ValueType::BytesRef) return false;

    auto& tlv = msg.mi_struct_arena;
    tlv = FixedPayload<ZHC_MI_STRUCT_CAP>{};
    const ArenaKeysScope keys_scope{tlv};
    char key_scratch[8 * ZHC_MI_STRUCT_CAP];
    if (!parse_mi_struct(v->bytes, key_scratch, sizeof(key_scratch), tlv)) {
        return false;
    }

    bool emitted = false;
    for (std::uint8_t i = 0; i < tlv.count; ++i) {
        const auto& kv = tlv.items[i];

        std::uint32_t tag{};
        if (!parse_decimal(kv.key, tag)) continue;

        for (std::uint8_t j = 0; j < map->count; ++j) {
            if (map->entries[j].tag != tag) continue;

            std::int64_t raw;
            if      (kv.value.type == ValueType::Uint) raw = static_cast<std::int64_t>(kv.value.u);
            else if (kv.value.type == ValueType::Int)  raw = kv.value.i;
            else if (kv.value.type == ValueType::Bool) raw = kv.value.b ? 1 : 0;
            else break;

            const std::uint32_t d = map->entries[j].divisor == 0
                ? 1 : map->entries[j].divisor;
            if (d == 1) {
                Value o{}; o.type = ValueType::Int; o.i = raw;
                out.put(map->entries[j].key, o);
            } else {
                Value o{}; o.type = ValueType::Float;
                o.f = static_cast<float>(raw) / static_cast<float>(d);
                out.put(map->entries[j].key, o);
            }
            emitted = true;
            break;
        }
    }
    return emitted;
}

extern const FzConverter kFzLumiSpecific{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_specific },
    .user_config       = nullptr,
};

// ── fz_lumi_power ───────────────────────────────────────────────────

namespace {

bool read_raw(const Value* v, std::int64_t& out) {
    if (!v) return false;
    if      (v->type == ValueType::Uint) { out = static_cast<std::int64_t>(v->u); return true; }
    else if (v->type == ValueType::Int)  { out = v->i;                            return true; }
    return false;
}

void emit_scaled(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out,
                  const char* key, std::int64_t raw, std::uint32_t div) {
    const std::uint32_t d = div == 0 ? 1 : div;
    if (d == 1) {
        Value o{}; o.type = ValueType::Int; o.i = raw;
        out.put(key, o);
    } else {
        Value o{}; o.type = ValueType::Float;
        o.f = static_cast<float>(raw) / static_cast<float>(d);
        out.put(key, o);
    }
}

}  // namespace

bool fz_lumi_power(const DecodedMessage& msg,
                    const FzConverter& self,
                    const PreparedDefinition&,
                    RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Null user_config → fall back to pass-through across every field.
    static constexpr LumiPowerCalibration kPassThrough{1, 1, 1};
    const auto* cal = static_cast<const LumiPowerCalibration*>(self.user_config);
    if (!cal) cal = &kPassThrough;

    bool emitted = false;
    std::int64_t raw;

    if (read_raw(msg.payload.find("1285"), raw)) {         // 0x0505
        emit_scaled(out, "voltage", raw, cal->voltage_div);
        emitted = true;
    }
    if (read_raw(msg.payload.find("1288"), raw)) {         // 0x0508
        emit_scaled(out, "current", raw, cal->current_div);
        emitted = true;
    }
    if (read_raw(msg.payload.find("1291"), raw)) {         // 0x050B
        emit_scaled(out, "power",   raw, cal->power_div);
        emitted = true;
    }
    return emitted;
}

extern const FzConverter kFzLumiPower{
    .family            = FrameFamily::Zcl,
    .cluster           = "haElectricalMeasurement",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_power },
    .user_config       = nullptr,
};

// ── fz_lumi_electricity_meter ───────────────────────────────────────

bool fz_lumi_electricity_meter(const DecodedMessage& msg,
                                 const FzConverter& self,
                                 const PreparedDefinition&,
                                 RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr LumiMeterCalibration kPassThrough{1};
    const auto* cal = static_cast<const LumiMeterCalibration*>(self.user_config);
    if (!cal) cal = &kPassThrough;

    std::int64_t raw;
    if (!read_raw(msg.payload.find("0"), raw)) return false;  // attr 0x0000
    emit_scaled(out, "energy", raw, cal->energy_div);
    return true;
}

extern const FzConverter kFzLumiElectricityMeter{
    .family            = FrameFamily::Zcl,
    .cluster           = "seMetering",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_electricity_meter },
    .user_config       = nullptr,
};

// ── Remaining shared converters ────────────────────────────────────

// Shared selector for ServerToClient attribute reports on a named cluster.
#define ZHC_LUMI_ATTRREPORT_CONVERTER(varname, cluster_str, fn_ref)      \
    extern const FzConverter varname{                                     \
        .family            = FrameFamily::Zcl,                            \
        .cluster           = cluster_str,                                 \
        .type_mask         = type_bit(MessageType::AttributeReport) |     \
                             type_bit(MessageType::ReadResponse),         \
        .command_id        = WILDCARD_CMD_ID,                             \
        .attr_id           = WILDCARD_ATTR_ID,                            \
        .endpoint          = WILDCARD_ENDPOINT,                           \
        .frame_flags_mask  = 0,                                           \
        .frame_flags_value = 0,                                           \
        .direction         = Direction::ServerToClient,                   \
        .fn                = { .zcl_fn = fn_ref },                        \
        .user_config       = nullptr,                                     \
    }

// ── fz_lumi_contact ────────────────────────────────────────────────

bool fz_lumi_contact(const DecodedMessage& msg,
                      const FzConverter&,
                      const PreparedDefinition&,
                      RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000
    if (!v) return false;

    // z2m lumi_contact: `contact: msg.data.onOff === 0` — the sensor reports 1
    // when the door opens (the magnet leaves), 0 when it closes.
    bool closed;
    if      (v->type == ValueType::Bool) closed = !v->b;
    else if (v->type == ValueType::Uint) closed = v->u == 0;
    else return false;

    Value contact{}; contact.type = ValueType::Bool; contact.b = closed;
    out.put("contact", contact);
    return true;
}

ZHC_LUMI_ATTRREPORT_CONVERTER(kFzLumiContact, "genOnOff", fz_lumi_contact);

// ── fz_lumi_on_off ─────────────────────────────────────────────────

bool fz_lumi_on_off(const DecodedMessage& msg,
                     const FzConverter& self,
                     const PreparedDefinition&,
                     RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // z2m lumi_on_off: wall switches report button presses as genOnOff
    // on endpoints 4/5/6 — that is not relay state, skip it.
    if (msg.src_endpoint >= 4 && msg.src_endpoint <= 6) return false;

    const Value* v = msg.payload.find("0");   // attr 0x0000
    if (!v) return false;

    bool state;
    if      (v->type == ValueType::Bool) state = v->b;
    else if (v->type == ValueType::Uint) state = v->u != 0;
    else return false;

    // `label` in each DeviceEndpointLabel is the full output key
    // (e.g. "state_left"). Avoids heap / stack-buffer lifetime issues
    // because FixedPayload stores the pointer as-is.
    const char* key = "state";
    if (const auto* map = static_cast<const DeviceEndpointLabels*>(self.user_config)) {
        for (std::uint8_t i = 0; i < map->count; ++i) {
            if (map->entries[i].endpoint == msg.src_endpoint) {
                key = map->entries[i].label;
                break;
            }
        }
    }
    Value s{}; s.type = ValueType::Bool; s.b = state;
    out.put(key, s);
    return true;
}

ZHC_LUMI_ATTRREPORT_CONVERTER(kFzLumiOnOff, "genOnOff", fz_lumi_on_off);

// ── fz_lumi_action ─────────────────────────────────────────────────

bool fz_lumi_action(const DecodedMessage& msg,
                     const FzConverter& self,
                     const PreparedDefinition&,
                     RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // attr 0x8000 (decimal 32768) u8 click count.
    const Value* v = msg.payload.find("32768");
    if (!v) return false;

    std::uint64_t raw;
    if      (v->type == ValueType::Uint) raw = v->u;
    else if (v->type == ValueType::Int)  raw = static_cast<std::uint64_t>(v->i);
    else return false;

    const auto* map = static_cast<const LumiActionMap*>(self.user_config);
    if (!map || !map->entries || map->count == 0) map = &kDefaultLumiActionMap;

    const char* label = nullptr;
    for (std::uint8_t i = 0; i < map->count; ++i) {
        if (map->entries[i].value == raw) {
            label = map->entries[i].action;
            break;
        }
    }
    if (!label) return false;

    Value action{}; action.type = ValueType::StringRef; action.str = label;
    out.put("action", action);
    return true;
}

ZHC_LUMI_ATTRREPORT_CONVERTER(kFzLumiAction, "genOnOff", fz_lumi_action);

// ── fz_lumi_operation_mode_basic ────────────────────────────────────

bool fz_lumi_operation_mode_basic(const DecodedMessage& msg,
                                    const FzConverter& self,
                                    const PreparedDefinition&,
                                    RuntimeContext&,
                                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // attr 0xFF22 (decimal 65314) u8 — matches z2m `fp1e` / switches.
    const Value* v = msg.payload.find("65314");
    if (!v) return false;

    std::uint64_t raw;
    if      (v->type == ValueType::Uint) raw = v->u;
    else if (v->type == ValueType::Int)  raw = static_cast<std::uint64_t>(v->i);
    else return false;

    const auto* map = static_cast<const LumiActionMap*>(self.user_config);
    if (!map || !map->entries || map->count == 0) return false;

    for (std::uint8_t i = 0; i < map->count; ++i) {
        if (map->entries[i].value == raw) {
            Value o{}; o.type = ValueType::StringRef;
            o.str = map->entries[i].action;
            out.put("operation_mode", o);
            return true;
        }
    }
    return false;
}

ZHC_LUMI_ATTRREPORT_CONVERTER(kFzLumiOperationModeBasic, "genBasic",
                              fz_lumi_operation_mode_basic);

// ── fz_lumi_curtain_position ────────────────────────────────────────

namespace {
// lumiReadPositionOnReport: read genAnalogOutput presentValue from endpoint 1.
void read_curtain_position(RuntimeContext& ctx) {
    static constexpr std::uint8_t kPresentValue[] = {0x55, 0x00};
    if (ctx.configure_read) ctx.configure_read(ctx.device_index, 1, 0x000D, kPresentValue, 1, 0);
}
bool put_cover(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const Value& position, bool closed) {
    Value st{}; st.type = ValueType::StringRef; st.str = closed ? "CLOSE" : "OPEN";
    out.put("position", position);
    return out.put("state", st);
}
}  // namespace

bool fz_lumi_curtain_position(const DecodedMessage& msg,
                                const FzConverter&,
                                const PreparedDefinition& def,
                                RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // attr 0x0055 (decimal 85) — presentValue on genAnalogOutput: a single
    // float, or an integer. z2m precisionRound(value, 2); kept within 0..100.
    const Value* v = msg.payload.find("85");
    if (!v) return false;

    float pct;
    if      (v->type == ValueType::Float) pct = v->f;
    else if (v->type == ValueType::Uint)  pct = static_cast<float>(v->u);
    else if (v->type == ValueType::Int)   pct = static_cast<float>(v->i);
    else return false;

    if (def.model && std::strcmp(def.model, "ZNCLDJ12LM") == 0 && msg.type == MessageType::AttributeReport) {
        read_curtain_position(ctx);   // lumiReadPositionOnReport("genAnalogOutput")
        if (pct == 0.0f || pct == 2.0f) return true;   // wrong values, re-read
    }
    pct = std::round(pct * 100.0f) / 100.0f;
    if (pct < 0.0f)   pct = 0.0f;
    if (pct > 100.0f) pct = 100.0f;

    Value o{}; o.type = ValueType::Float; o.f = pct;
    return put_cover(out, o, pct == 0.0f);
}

ZHC_LUMI_ATTRREPORT_CONVERTER(kFzLumiCurtainPosition, "genAnalogOutput",
                              fz_lumi_curtain_position);

namespace {
bool fz_lumi_cover_lift(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("8");   // currentPositionLiftPercentage
    if (!v || v->type != ValueType::Uint || v->u > 100) return false;
    Value p{}; p.type = ValueType::Uint; p.u = v->u;
    return put_cover(out, p, v->u == 0);
}

bool fz_lumi_curtain_status(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition& def,
                            RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");   // presentValue
    if (!v || v->type != ValueType::Uint) return false;
    static constexpr const char* kStates[] = {"closing", "opening", "stopped", "blocked"};
    const bool znjlbl = def.model && std::strcmp(def.model, "ZNJLBL01LM") == 0;
    if (v->u < (znjlbl ? 4u : 3u)) {
        Value s{}; s.type = ValueType::StringRef; s.str = kStates[v->u];
        out.put("motor_state", s);
    }
    Value r{}; r.type = ValueType::Bool; r.b = v->u < 2;
    out.put("running", r);
    if (znjlbl && v->u > 1) read_curtain_position(ctx);   // lumiReadPositionOnReport("genMultistateOutput")
    return true;
}

bool ieq(const char* s, const char* target) {
    for (; *s && *target; ++s, ++target)
        if (std::tolower(static_cast<unsigned char>(*s)) != *target) return false;
    return *s == *target;
}

// z2m lumi_curtain_position_state; which part a converter does follows its
// cluster and command id (see the header).
bool tz_lumi_curtain(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition&,
                     RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    const bool is_str = in.type == ValueType::StringRef && in.str;
    // Owner ruling: on `state` the numbers 0 / 1 / 2 are open / close / stop (z2m would take them as positions).
    const bool ruling = key == "state" && in.type == ValueType::Uint && in.u <= 2;
    const bool stop = key == "state" && ((is_str && ieq(in.str, "stop")) || (ruling && in.u == 2));
    const bool lift = self.cluster_id == 0x0102 && self.command_id == 0x05;
    if (self.cluster_id == 0x0013 || (self.cluster_id == 0x0102 && !lift)) {   // STOP only
        if (!stop || out.size() < 8) return false;
        if (self.cluster_id == 0x0013) {
            const std::uint8_t f[] = {0x10, 0x00, 0x02, 0x55, 0x00, 0x21, 0x02, 0x00};
            std::memcpy(out.data(), f, sizeof(f));
            out_size = sizeof(f);
        } else {
            const std::uint8_t f[] = {0x11, 0x00, 0x02};
            std::memcpy(out.data(), f, sizeof(f));
            out_size = sizeof(f);
        }
        if (self.user_config) {   // read the position back after the stop
            ctx.read_back.cluster[0] = 0x000D;
            ctx.read_back.attr[0]    = 0x0055;
            ctx.read_back.count      = 1;
        }
        return true;
    }
    if (stop) return false;
    // z2m: both keys take a word (lower-cased, getFromLookup {open 100, close 0, on 100, off 0}) or a number
    // (assertNumber), unclamped; invert_cover off (W6-H3 fix 5: a number on `state` was refused, a position outside
    // 0..100 was clamped, a fraction rounded on goToLiftPercentage).
    double pos = 0.0;
    if (ruling) {
        pos = in.u == 0 ? 100.0 : 0.0;
    } else if (is_str) {
        if (ieq(in.str, "open") || ieq(in.str, "on"))        pos = 100.0;
        else if (ieq(in.str, "close") || ieq(in.str, "off")) pos = 0.0;
        else return false;
    } else if (in.type == ValueType::Float) {
        pos = in.f;
    } else if (in.type == ValueType::Uint) {
        pos = static_cast<double>(in.u);
    } else if (in.type == ValueType::Int) {
        pos = static_cast<double>(in.i);
    } else {
        return false;
    }
    if (lift) {   // goToLiftPercentage: herdsman's uint8 max 100; writeUInt8 refuses a negative, cuts a fraction
        if (!(pos >= 0.0 && pos <= 100.0) || out.size() < 4) return false;
        const std::uint8_t f[] = {0x11, 0x00, 0x05, static_cast<std::uint8_t>(pos)};
        std::memcpy(out.data(), f, sizeof(f));
        out_size = sizeof(f);
        return true;
    }
    if (out.size() < 10 || !std::isfinite(pos)) return false;
    const float pf = static_cast<float>(pos);   // presentValue: single precision
    std::uint32_t bits = 0;
    std::memcpy(&bits, &pf, sizeof(bits));
    const std::uint8_t f[] = {0x10, 0x00, 0x02, 0x55, 0x00, 0x39,
                              std::uint8_t(bits), std::uint8_t(bits >> 8), std::uint8_t(bits >> 16),
                              std::uint8_t(bits >> 24)};
    std::memcpy(out.data(), f, sizeof(f));
    out_size = sizeof(f);
    return true;
}
constexpr TzConverter curtain_tz(const char* key, const char* cluster, std::uint16_t cluster_id,
                                 std::uint16_t command_id, const void* read_back = nullptr) {
    return TzConverter{ .key = key, .cluster = cluster, .cluster_id = cluster_id, .command_id = command_id,
                        .fn = tz_lumi_curtain, .user_config = read_back };
}
constexpr bool kReadBack = true;

constexpr LumiSetting kCurtainHandOpen{0x0401, 0x10, LumiSettingKind::Binary, 0, 1};
constexpr LumiSetting kCurtainReverse{0x0400, 0x10, LumiSettingKind::Binary};
constexpr ::zhc::generic::ZclWriteLookup kLimitsCalibrationLut[] = {{"start", 1}, {"end", 2}, {"reset", 0}};
constexpr ::zhc::generic::ZclWriteSpec kLimitsCalibrationSpec{
    "limits_calibration", 0x0407, 0x20, 0x115F, kLimitsCalibrationLut,
    sizeof(kLimitsCalibrationLut) / sizeof(kLimitsCalibrationLut[0])};
}  // namespace

ZHC_LUMI_ATTRREPORT_CONVERTER(kFzLumiCoverLift, "closuresWindowCovering", fz_lumi_cover_lift);
extern const FzConverter kFzLumiCurtainStatus{
    .family            = FrameFamily::Zcl,
    .cluster           = "genMultistateOutput",
    .type_mask         = type_bit(MessageType::AttributeReport),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lumi_curtain_status },
    .user_config       = nullptr,
};
extern const TzConverter kTzLumiCurtainState    = curtain_tz("state", "genAnalogOutput", 0x000D, 0x02);
extern const TzConverter kTzLumiCurtainPosition = curtain_tz("position", "genAnalogOutput", 0x000D, 0x02);
extern const TzConverter kTzLumiCurtainStop     = curtain_tz("state", "closuresWindowCovering", 0x0102, 0x02, &kReadBack);
extern const TzConverter kTzLumiCurtainStopNoRead = curtain_tz("state", "closuresWindowCovering", 0x0102, 0x02);
extern const TzConverter kTzLumiCurtainStopMultistate =
    curtain_tz("state", "genMultistateOutput", 0x0013, 0x02, &kReadBack);
extern const TzConverter kTzLumiCurtainLiftState    = curtain_tz("state", "closuresWindowCovering", 0x0102, 0x05);
extern const TzConverter kTzLumiCurtainLiftPosition = curtain_tz("position", "closuresWindowCovering", 0x0102, 0x05);
extern const TzConverter kTzLumiCurtainHandOpen  = lumi_setting_tz("hand_open", &kCurtainHandOpen);
extern const TzConverter kTzLumiCurtainReverse   = lumi_setting_tz("reverse_direction", &kCurtainReverse);
extern const TzConverter kTzLumiCurtainLimitsCalibration =
    ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kLimitsCalibrationSpec);

// The lumiCurtain* extends (see the header).
namespace {
constexpr ::zhc::generic::ZclWriteLookup kCurtainStatusLut[] = {{"closing", 0}, {"opening", 1}, {"stopped", 2}, {"blocked", 3}};
constexpr ::zhc::generic::ZclWriteLookup kCurtainLastManualLut[] = {{"open", 1}, {"close", 2}, {"stop", 3}};
constexpr ::zhc::generic::ZclWriteLookup kCurtainCalibrationLut[] = {
    {"not_calibrated", 0}, {"half_calibrated", 1}, {"fully_calibrated", 2}};
constexpr ::zhc::generic::ZclWriteLookup kCurtainIdentifyBeepLut[] = {{"short", 0}, {"1_sec", 1}, {"2_sec", 2}};
constexpr LumiSetting kCurtainSpeed{0x043B, 0x20, LumiSettingKind::Numeric};
constexpr LumiSetting kCurtainManualOpenClose{0x0401, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kCurtainAdaptivePullingSpeed{0x0442, 0x20, LumiSettingKind::Binary};
constexpr LumiSetting kCurtainManualStop{0x043A, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kCurtainIdentifyBeep{0x0404, 0x20, LumiSettingKind::Enum, 1, 0, kCurtainIdentifyBeepLut,
                                           std::size(kCurtainIdentifyBeepLut)};
constexpr LumiSetting kCurtainStatus{0x0421, 0x20, LumiSettingKind::Enum, 1, 0, kCurtainStatusLut, std::size(kCurtainStatusLut)};
constexpr LumiSetting kCurtainLastManual{0x0425, 0x20, LumiSettingKind::Enum, 1, 0, kCurtainLastManualLut,
                                         std::size(kCurtainLastManualLut)};
constexpr LumiSetting kCurtainPositionManu{0x041F, 0x20, LumiSettingKind::Numeric};
constexpr LumiSetting kCurtainTraverseTime{0x0403, 0x20, LumiSettingKind::Numeric};
constexpr LumiSetting kCurtainCalibrationStatus{0x0426, 0x20, LumiSettingKind::Enum, 1, 0, kCurtainCalibrationLut,
                                                std::size(kCurtainCalibrationLut)};
constexpr LumiSetting kCurtainCalibrated{0x0402, 0x10, LumiSettingKind::Binary};
constexpr LumiStateRead kCurtainStateRows[] = {
    {"status", &kCurtainStatus}, {"last_manual_operation", &kCurtainLastManual},
    {"curtain_position", &kCurtainPositionManu}, {"traverse_time", &kCurtainTraverseTime},
    {"calibration_status", &kCurtainCalibrationStatus}, {"calibrated", &kCurtainCalibrated}};
constexpr LumiStateReads kCurtainStateReads{kCurtainStateRows, std::size(kCurtainStateRows)};
constexpr ::zhc::generic::ZclAttrRow kCoverModeRows[] = {
    {0x0017, "reverse_direction", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool}};
constexpr ::zhc::generic::ZclAttrMap kCoverModeMap{kCoverModeRows, std::size(kCoverModeRows)};
constexpr ::zhc::generic::ZclWriteSpec kCoverModeSpec{"reverse_direction", 0x0017, 0x18, 0, nullptr, 0, ::zhc::generic::kZclWriteBinaryBool};
}  // namespace

extern const TzConverter kTzLumiCurtainSpeed = lumi_setting_tz("curtain_speed", &kCurtainSpeed);
extern const TzConverter kTzLumiCurtainManualOpenClose = lumi_setting_tz("manual_open_close", &kCurtainManualOpenClose);
extern const TzConverter kTzLumiCurtainAdaptivePullingSpeed =
    lumi_setting_tz("adaptive_pulling_speed", &kCurtainAdaptivePullingSpeed);
extern const TzConverter kTzLumiCurtainManualStop = lumi_setting_tz("manual_stop", &kCurtainManualStop);
extern const TzConverter kTzLumiCurtainIdentifyBeep = lumi_setting_tz("identify_beep", &kCurtainIdentifyBeep);
extern const FzConverter kFzLumiCurtainStates = lumi_setting_read_converter(&kCurtainStateReads);
extern const FzConverter kFzLumiCurtainModeReverse = ::zhc::generic::zcl_attr_fz("closuresWindowCovering", &kCoverModeMap);
extern const TzConverter kTzLumiCurtainModeReverse =
    ::zhc::generic::zcl_write_tz("closuresWindowCovering", 0x0102, &kCoverModeSpec);

// ── fz_lumi_door_lock_report ────────────────────────────────────────

namespace {
constexpr const char* kLockStatus[] = {
    nullptr, "finger_not_match", "password_not_match", "reverse_lock", "reverse_lock_cancel", "locked",
    "lock_opened", "finger_add", "finger_delete", "password_add", "password_delete", "lock_opened_inside",
    "lock_opened_outside", "ring_bell", "change_language_to", "finger_open", "password_open", "door_closed"};
const char* lock_status(unsigned i) { return i < std::size(kLockStatus) ? kLockStatus[i] : nullptr; }

// One hex digit pair of the attribute's lowercase hex text (z2m's substr on it) as
// a number; -1 when the text is too short.
int hex_at(const char* hex, std::size_t len, std::size_t pos, std::size_t n) {
    if (pos + n > len) return -1;
    int v = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const char c = hex[pos + i];
        v = v * 16 + (c <= '9' ? c - '0' : c - 'a' + 10);
    }
    return v;
}
// z2m's text of the value: a string's bytes as hex, a number's unpadded hex.
std::size_t to_hex(const Value& v, char* buf, std::size_t cap) {
    if (v.type == ValueType::BytesRef) {
        std::size_t n = 0;
        for (std::uint8_t b : v.bytes) {
            if (n + 3 > cap) break;
            std::snprintf(buf + n, 3, "%02x", b);
            n += 2;
        }
        return n;
    }
    if (v.type == ValueType::Uint) {
        const int n = std::snprintf(buf, cap, "%llx", static_cast<unsigned long long>(v.u));
        return n > 0 ? static_cast<std::size_t>(n) : 0;
    }
    return 0;
}
bool put_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    if (!s) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put(key, o);
}
bool put_count(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, int n) {
    if (n < 0) return false;
    Value o{}; o.type = ValueType::Uint; o.u = static_cast<std::uint64_t>(n);
    return out.put(key, o);
}
// `<finger_open | password_open>_<admin | user>_id<n>`, from the per-dispatch arena.
bool put_open_action(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, RuntimeContext& ctx, int command, bool admin, int user) {
    const char* base = command >= 0 ? lock_status(14u + static_cast<unsigned>(command)) : nullptr;
    if (!base || user < 0) return false;
    char b[48];
    const int n = std::snprintf(b, sizeof(b), "%s_%s_id%d", base, admin ? "admin" : "user", user);
    if (n <= 0) return false;
    put_str(out, "action", ctx.alloc_str(b, static_cast<std::size_t>(n)));
    return put_count(out, "action_user", user);
}
}  // namespace

bool fz_lumi_door_lock_report(const DecodedMessage& msg,
                                const FzConverter&,
                                const PreparedDefinition& def,
                                RuntimeContext& ctx,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const char* model = def.model ? def.model : "";
    char hex[64];
    if (std::strcmp(model, "ZNMS11LM") == 0) {
        if (const Value* v = msg.payload.find("65296"); v && v->type == ValueType::Uint && v->u) {
            // finger / password success: digit 0 command, 1 user type, 5-6 user id
            const std::size_t n = to_hex(*v, hex, sizeof(hex));
            return put_open_action(out, ctx, hex_at(hex, n, 0, 1), hex_at(hex, n, 1, 1) == 1, hex_at(hex, n, 5, 2));
        }
        if (const Value* v = msg.payload.find("65297"); v && v->type == ValueType::Uint && v->u) {
            // finger, password failed or bell: digit 0 times, 5-6 type
            const std::size_t n = to_hex(*v, hex, sizeof(hex));
            const int type = hex_at(hex, n, 5, 2);
            // (z2m publishes the finger case as `action_action`, a typo: published as action.)
            if (type == 0x40 || type == 0x02) {
                put_str(out, "action", lock_status(type == 0x40 ? 1 : 2));
                return put_count(out, "action_repeat", hex_at(hex, n, 0, 1));
            }
            return type == 0x00 && put_str(out, "action", lock_status(13));
        }
        if (const Value* v = msg.payload.find("65281"); v && v->type == ValueType::BytesRef) {
            // user added / deleted: MI struct tag 1, digit 0 command, 5-6 user id
            auto& tlv = msg.mi_struct_arena;
            tlv = FixedPayload<ZHC_MI_STRUCT_CAP>{};
            const ArenaKeysScope keys_scope{tlv};
            char key_scratch[8 * ZHC_MI_STRUCT_CAP];
            if (!parse_mi_struct(v->bytes, key_scratch, sizeof(key_scratch), tlv)) return false;
            const Value* t = tlv.find("1");
            if (!t || t->type != ValueType::Uint || !t->u) return false;
            const std::size_t n = to_hex(*t, hex, sizeof(hex));
            const int command = hex_at(hex, n, 0, 1);
            return command >= 0 && put_str(out, "action", lock_status(6u + static_cast<unsigned>(command))) &&
                   put_count(out, "action_user", hex_at(hex, n, 5, 2));
        }
        return false;
    }
    if (std::strcmp(model, "ZNMS12LM") != 0 && std::strcmp(model, "ZNMS13LM") != 0) return false;
    if (const Value* v = msg.payload.find("65526"); v && v->type == ValueType::BytesRef && !v->bytes.empty()) {
        // lock final status: hex digits 6-9 (bytes 3-4)
        const std::size_t n = to_hex(*v, hex, sizeof(hex));
        const int c = hex_at(hex, n, 6, 4);
        // state / reverse: z2m "UNLOCK" / "LOCK" under e.binary(name, STATE, "UNLOCK", "LOCK"),
        // so published as the binary's value: true = UNLOCK (value_on), false = LOCK.
        struct Row { std::initializer_list<int> commands; unsigned action; bool state_unlock; bool reverse_unlock; };
        const Row rows[] = {
            {{0x0301, 0x0341}, 4, true, true},
            {{0x0311, 0x0351}, 4, false, true},
            {{0x0205, 0x0245}, 3, true, false},
            {{0x0215, 0x0255, 0x1355}, 3, false, false},
            {{0x0111, 0x1351, 0x1451}, 5, false, true},
            {{0x0B00, 0x0640, 0x0600}, 12, true, true},
            {{0x0C00, 0x2300, 0x0540, 0x0440}, 11, true, true},
            {{0x2400, 0x2401}, 17, true, true},
        };
        for (const Row& r : rows) {
            for (int k : r.commands) {
                if (k != c) continue;
                put_str(out, "action", lock_status(r.action));
                Value b{}; b.type = ValueType::Bool;
                b.b = r.state_unlock;
                out.put("state", b);
                b.b = r.reverse_unlock;
                return out.put("reverse", b);
            }
        }
        return false;
    }
    if (const Value* v = msg.payload.find("65296"); v && v->type == ValueType::BytesRef && !v->bytes.empty()) {
        // finger / password success: hex 6-7 command, 8 user type, 12-13 user id
        const std::size_t n = to_hex(*v, hex, sizeof(hex));
        return put_open_action(out, ctx, hex_at(hex, n, 6, 2), hex_at(hex, n, 8, 1) == 1, hex_at(hex, n, 12, 2));
    }
    if (const Value* v = msg.payload.find("65297"); v && v->type == ValueType::BytesRef && !v->bytes.empty()) {
        // finger, password failed or bell: hex 6-7 times, 12-13 type
        const std::size_t n = to_hex(*v, hex, sizeof(hex));
        const int type = hex_at(hex, n, 12, 2);
        if (type == 0x40 || type == 0x02) {
            put_str(out, "action", lock_status(type == 0x40 ? 1 : 2));
            return put_count(out, "action_repeat", hex_at(hex, n, 6, 2));
        }
        return type == 0x00 && put_str(out, "action", lock_status(13));
    }
    // 65281 (password added / deleted): not decoded. z2m reads it as a string at hex
    // 18-19 / 12-13, but herdsman parses 0xFF01 as an MI struct, so z2m's Buffer.from
    // throws and nothing is published; the offsets have no traceable source.
    if (const Value* v = msg.payload.find("65522"); v && v->type == ValueType::BytesRef && !v->bytes.empty()) {
        // language: hex 6-7. z2m compares that pair with "2", which never matches
        // ("02"), so it always reports chinese; 2 here is english.
        const std::size_t n = to_hex(*v, hex, sizeof(hex));
        return put_str(out, "action", hex_at(hex, n, 6, 2) == 2 ? "change_language_to_english"
                                                                : "change_language_to_chinese");
    }
    return false;
}

ZHC_LUMI_ATTRREPORT_CONVERTER(kFzLumiDoorLockReport, "closuresDoorLock",
                              fz_lumi_door_lock_report);

#undef ZHC_LUMI_ATTRREPORT_CONVERTER

// ── Shared attribute-reporting templates ───────────────────────────
//
// See _shared.hpp for the per-array z2m provenance. Field order:
//   { endpoint, cluster_id, attr_id, attr_type, min_s, max_s,
//     reportable_change, manufacturer_code }

// reporting.onOff → genOnOff 0x0006 / onOff 0x0000, bool, 0..3600s, rc 0.
const ReportingSpec kReportsLumiOnOff[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
static_assert(kReportsLumiOnOffCount == std::size(kReportsLumiOnOff));

// reporting.onOff + reporting.deviceTemperature.
//   genOnOff         0x0006 / 0x0000  bool  0..3600s   rc 0
//   genDeviceTempCfg 0x0002 / 0x0000  s16   300..3600s rc 1
const ReportingSpec kReportsLumiOnOffDevTemp[] = {
    {1, 0x0006, 0x0000, 0x10,   0, 3600, 0, 0},
    {1, 0x0002, 0x0000, 0x29, 300, 3600, 1, 0},
};
static_assert(kReportsLumiOnOffDevTempCount == std::size(kReportsLumiOnOffDevTemp));

// reporting.onOff + reporting.currentSummDelivered(endpoint, {change: 0}) (SP-EUC01; energy only — no V/I/P).
//   genOnOff   0x0006 / 0x0000  bool  0..3600s  rc 0
//   seMetering 0x0702 / 0x0000  u48   5..3600s  rc 0, optional: z2m's try/catch (W6-T3b)
const ReportingSpec kReportsLumiOnOffEnergy[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 0, 0, kReportFlagOptional},
};
static_assert(kReportsLumiOnOffEnergyCount == std::size(kReportsLumiOnOffEnergy));


// genPowerCfg batteryVoltage (100 mV units) -> voltage (mV) + battery %, z2m
// toPercentage on 2850-3000 mV (rounded), through the generic helper.
// P1 contact (MCCGQ13LM), WSDCGQ12LM.
namespace {
constexpr ::zhc::generic::BatteryVoltageRange kLumiBatteryRange{2850, 3000};
}  // namespace
extern const FzConverter kFzLumiBatteryVoltage = ::zhc::generic::battery_voltage_pct_fz(&kLumiBatteryRange);

}  // namespace zhc::lumi
