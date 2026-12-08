// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared eurotronic converters.
//
// z2m-source:
//   zigbee-herdsman-converters/src/converters/fromZigbee.ts eurotronic_thermostat
//   zigbee-herdsman-converters/src/converters/toZigbee.ts   eurotronic_*
//
// All Eurotronic manu-specific traffic goes on cluster `hvacThermostat`
// (0x0201) with manufacturer code 0x1037 (NXP_SEMICONDUCTORS).

#include "definitions/eurotronic/_shared.hpp"
#include "definitions/_generic/_shared.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>

#include "zhc/runtime/dispatch.hpp"

namespace zhc::eurotronic {

namespace {

// Decimal-string keys produced by the foundation parser for the
// Eurotronic manu-specific attribute IDs.
//
//   0x4000 = 16384  trv_mode
//   0x4001 = 16385  valve_position
//   0x4002 = 16386  error_status
//   0x4003 = 16387  current_heating_setpoint
//   0x4008 = 16392  host_flags
constexpr const char* kKey_TrvMode        = "16384";
constexpr const char* kKey_ValvePos       = "16385";
constexpr const char* kKey_ErrorStatus    = "16386";
constexpr const char* kKey_CurrentSP      = "16387";
constexpr const char* kKey_HostFlags      = "16392";

// host_flags bit layout (z2m eurotronic_host_flags / fromZigbee):
//   bit 0 always 1 (set by every encoder)
//   bit 1 (0x02) — mirror_display
//   bit 2 (0x04) — heat
//   bit 4 (0x10) — auto       (also reported as off on some devices)
//   bit 5 (0x20) — off
//   bit 7 (0x80) — child_lock
constexpr std::uint32_t kHostBit_Base         = 0x01;
constexpr std::uint32_t kHostBit_MirrorOn     = 0x02;
constexpr std::uint32_t kHostBit_Heat         = 0x04;
constexpr std::uint32_t kHostBit_Auto         = 0x10;
constexpr std::uint32_t kHostBit_Off          = 0x20;
constexpr std::uint32_t kHostBit_ChildLock    = 0x80;
constexpr std::uint32_t kHostBit_OffMask      = kHostBit_Auto | kHostBit_Off;

// Pull a Value's integer payload regardless of underlying type.
bool to_uint(const Value& in, std::uint32_t& out) {
    switch (in.type) {
        case ValueType::Int:   out = static_cast<std::uint32_t>(in.i); return true;
        case ValueType::Uint:  out = static_cast<std::uint32_t>(in.u); return true;
        case ValueType::Float: out = static_cast<std::uint32_t>(static_cast<std::int64_t>(in.f + 0.5f)); return true;
        case ValueType::Bool:  out = in.b ? 1u : 0u;                   return true;
        default: return false;
    }
}

// Encode a writeAttributes(0x02) frame with manu-specific fc=0x14 and
// `kEurotronicMfgCode`. `vlen` bytes of `val` are written little-endian.
bool emit_write(std::uint16_t attr_id,
                 std::uint8_t  attr_type,
                 std::uint32_t val,
                 std::size_t   vlen,
                 std::span<std::uint8_t> out_frame,
                 std::size_t&  out_size) {
    const std::size_t total = 1 + 2 + 1 + 1 + 2 + 1 + vlen;  // fc+mfg+tsn+cmd+attr+type+val
    if (out_frame.size() < total) return false;
    std::size_t p = 0;
    out_frame[p++] = 0x14;                                                  // fc
    out_frame[p++] = static_cast<std::uint8_t>(kEurotronicMfgCode & 0xFF);
    out_frame[p++] = static_cast<std::uint8_t>((kEurotronicMfgCode >> 8) & 0xFF);
    out_frame[p++] = 0x00;                                                  // tsn placeholder
    out_frame[p++] = 0x02;                                                  // cmd = writeAttributes
    out_frame[p++] = static_cast<std::uint8_t>(attr_id & 0xFF);
    out_frame[p++] = static_cast<std::uint8_t>((attr_id >> 8) & 0xFF);
    out_frame[p++] = attr_type;
    for (std::size_t i = 0; i < vlen; ++i) {
        out_frame[p++] = static_cast<std::uint8_t>((val >> (i * 8)) & 0xFF);
    }
    out_size = total;
    return true;
}

// Compose the 24-bit host_flags value as tzLocal.eurotronic_host_flags / _child_lock / _mirror_display do: bit 0,
// then mirror_display ON, system_mode off / heat / else auto, child_lock LOCK — the written key from its value, the
// other two from the kept state (z2m meta.state; none kept = OFF / auto / UNLOCK). z2m's read of 0x4008 before the
// write only refreshes the state and is not sent. A number for mirror_display / child_lock (rule `=1` / `=0`) counts
// as ON / LOCK when non-zero.
std::uint32_t compose_host_flags(RuntimeContext& ctx, const char* key, const Value& in) {
    if (std::strcmp(key, "eurotronic_host_flags") == 0) {   // already composed: pass through with bit 0 high
        std::uint32_t scalar = 0;
        (void)to_uint(in, scalar);
        return (scalar | kHostBit_Base) & 0x00FFFFFFu;
    }
    auto is = [&](const char* k, const char* want) {
        if (std::strcmp(key, k) != 0) {
            // The kept text is the word z2m keeps ("LOCK" / "ON"), or what the hub's shadow holds after its own Bool /
            // rule `=1` write ("1" / "true"); every other text ("0", "false", "UNLOCK", "OFF", none) leaves the bit off.
            if (std::strcmp(k, "system_mode") == 0) {
                const char* const labels[] = {want};
                return ctx.state_index(k, labels, sizeof(labels) / sizeof(labels[0])) == 0;
            }
            const char* const labels[] = {want, "1", "true", "ON", "LOCK"};
            return ctx.state_index(k, labels, sizeof(labels) / sizeof(labels[0])) >= 0;
        }
        if (in.type == ValueType::StringRef) return in.str && std::strcmp(in.str, want) == 0;
        std::uint32_t scalar = 0;
        return std::strcmp(k, "system_mode") != 0 && to_uint(in, scalar) && scalar != 0;
    };
    std::uint32_t v = kHostBit_Base;
    if (is("mirror_display", "ON")) v |= kHostBit_MirrorOn;
    if (is("system_mode", "off")) v |= kHostBit_Off;
    else if (is("system_mode", "heat")) v |= kHostBit_Heat;
    else v |= kHostBit_Auto;
    if (is("child_lock", "LOCK")) v |= kHostBit_ChildLock;
    return v;
}

// ── tz_eurotronic_trv_mode (attr 0x4000, enum8) ────────────────────
bool tz_trv_mode(std::string_view key, const Value& input,
                  const TzConverter&, const PreparedDefinition&,
                  RuntimeContext&,
                  std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "trv_mode" && key != "eurotronic_trv_mode") return false;
    std::uint32_t v;
    if (!to_uint(input, v)) return false;
    return emit_write(0x4000, 0x30, v & 0xFF, 1, out_frame, out_size);
}

// ── tz_eurotronic_valve_position (attr 0x4001, u8) ─────────────────
bool tz_valve_pos(std::string_view key, const Value& input,
                   const TzConverter&, const PreparedDefinition&,
                   RuntimeContext&,
                   std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "valve_position" && key != "eurotronic_valve_position") return false;
    std::uint32_t v;
    if (!to_uint(input, v)) return false;
    return emit_write(0x4001, 0x20, v & 0xFF, 1, out_frame, out_size);
}

// ── tz_eurotronic_current_heating_setpoint (attr 0x4003, s16) ──────
//
// z2m: rounds value to nearest 0.5°C and multiplies by 100. We accept
// Int / Uint / Float °C and emit `round(input * 2) / 2 * 100` little-endian;
// a value outside the ZCL temperature range (NaN, inf, a reading already in
// 0.01 °C) is refused instead of wrapping into 16 bits.
bool tz_current_setpoint(std::string_view key, const Value& input,
                          const TzConverter&, const PreparedDefinition&,
                          RuntimeContext&,
                          std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "current_heating_setpoint") return false;
    double f;
    if      (input.type == ValueType::Float) f = input.f;
    else if (input.type == ValueType::Int)   f = static_cast<double>(input.i);
    else if (input.type == ValueType::Uint)  f = static_cast<double>(input.u);
    else return false;
    // Round to 0.5 °C — z2m's `Math.round(Number((value * 2).toFixed(1))) / 2`, as tz_thermostat_half_degree.
    const double raw = std::floor(std::round(f * 20.0) / 10.0 + 0.5) * 50.0;  // (halves / 2) * 100
    if (!(raw >= ::zhc::generic::kThermostatTempMin &&
          raw <= ::zhc::generic::kThermostatTempMax)) return false;
    return emit_write(0x4003, 0x29,
                       static_cast<std::uint32_t>(static_cast<std::int32_t>(raw)) & 0xFFFFu,
                       2, out_frame, out_size);
}

// ── tz_eurotronic_host_flags  (attr 0x4008, map24) ─────────────────
//
// One encoder serves "system_mode", "mirror_display", "child_lock",
// and the raw "eurotronic_host_flags" key. See compose_host_flags()
// for the read-modify-write caveat.
bool tz_host_flags(std::string_view key, const Value& input,
                    const TzConverter& self, const PreparedDefinition&,
                    RuntimeContext& ctx,
                    std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    // The TzConverter wires `user_config` to one of the static keys
    // below — that lets a single function back four converter objects
    // without each carrying its own body.
    const char* expected = static_cast<const char*>(self.user_config);
    if (!expected) return false;
    if (key != expected) return false;
    return emit_write(0x4008, 0x22, compose_host_flags(ctx, expected, input), 3, out_frame, out_size);
}

// Static keys handed to tz_host_flags via `user_config`.
constexpr char kKeyHostFlags[]    = "eurotronic_host_flags";
constexpr char kKeySystemMode[]   = "system_mode";
constexpr char kKeyMirror[]       = "mirror_display";
constexpr char kKeyChildLock[]    = "child_lock";

}  // namespace

// ── fz_eurotronic_thermostat ───────────────────────────────────────
//
// Decodes a hvacThermostat attribute report and emits both the
// generic thermostat keys (handled by the parent kFzThermostat at
// dispatch time) and the Eurotronic-specific extras.
// user_config of the COZB0001 instance: z2m meta.thermostat
// dontMapPIHeatingDemand — its pIHeatingDemand is already 0..100 %.
constexpr bool kDontMapPIHeatingDemand = true;

bool fz_eurotronic_thermostat(const DecodedMessage& msg,
                               const FzConverter& self,
                               const PreparedDefinition&,
                               RuntimeContext&,
                               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;

    // Standard thermostat attrs (mirror the kFzThermostat decoder so
    // a device can wire just kFzEurotronicThermostat), °C as z2m.
    using ::zhc::generic::put_thermostat_celsius;
    if (put_thermostat_celsius(out, "local_temperature",          // LocalTemperature
                               msg.payload.find("0"), 100, true)) emitted = true;
    if (put_thermostat_celsius(out, "occupied_heating_setpoint",  // OccupiedHeatingSetpoint
                               msg.payload.find("18"), 100, true)) emitted = true;
    // LocalTemperatureCalibration (int8, 0.1 °C) — W6-T6a: z2m fz.thermostat publishes it (exposed, writable).
    if (put_thermostat_celsius(out, "local_temperature_calibration", msg.payload.find("16"), 10, false)) emitted = true;
    if (const Value* v = msg.payload.find("28")) {       // SystemMode (enum8) → constants.thermostatSystemModes word
        static constexpr const char* kModes[] = { "off", "auto", nullptr, "cool", "heat", "emergency_heating",
                                                  "precooling", "fan_only", "dry", "sleep" };
        if (v->type == ValueType::Uint && v->u < sizeof(kModes) / sizeof(kModes[0]) && kModes[v->u]) {
            Value o{}; o.type = ValueType::StringRef; o.str = kModes[v->u];
            out.put("system_mode", o); emitted = true;
        }
    }
    if (const Value* v = msg.payload.find("8")) {        // PI Heating Demand
        if (v->type == ValueType::Uint) {
            // z2m fz.thermostat: the Spirit (SPZB0001) and CoZB_dha report
            // 0..255, mapped to round(raw x 100 / 255) %; no tie is possible.
            Value o{}; o.type = ValueType::Uint;
            o.u = self.user_config ? v->u : (v->u * 200 + 255) / 510;
            out.put("pi_heating_demand", o); emitted = true;
            // Mirror z2m: pIHeatingDemand >= 10 → "heat" else "idle".
            Value rs{}; rs.type = ValueType::StringRef;
            rs.str = (v->u >= 10) ? "heat" : "idle";
            out.put("running_state", rs);
        }
    }

    // Eurotronic manu-specific extras (0x4000..0x4008).
    if (const Value* v = msg.payload.find(kKey_TrvMode)) {
        if (v->type == ValueType::Uint) {
            Value o{}; o.type = ValueType::Uint; o.u = v->u;
            out.put("trv_mode", o); emitted = true;
        }
    }
    if (const Value* v = msg.payload.find(kKey_ValvePos)) {
        if (v->type == ValueType::Uint) {
            Value o{}; o.type = ValueType::Uint; o.u = v->u;
            out.put("valve_position", o); emitted = true;
        }
    }
    if (const Value* v = msg.payload.find(kKey_ErrorStatus)) {
        if (v->type == ValueType::Uint) {
            Value o{}; o.type = ValueType::Uint; o.u = v->u;
            out.put("error_status", o); emitted = true;
        }
    }
    // 0x4003 currentHeatingSetpoint — z2m precisionRound(v, 2) / 100 °C,
    // the unit tz_current_setpoint writes.
    if (put_thermostat_celsius(out, "current_heating_setpoint",
                               msg.payload.find(kKey_CurrentSP), 100, false)) emitted = true;
    if (const Value* v = msg.payload.find(kKey_HostFlags)) {
        if (v->type == ValueType::Uint) {
            const std::uint32_t hf = static_cast<std::uint32_t>(v->u);

            Value cl{}; cl.type = ValueType::StringRef;
            cl.str = (hf & kHostBit_ChildLock) ? "LOCK" : "UNLOCK";
            out.put("child_lock", cl);

            Value md{}; md.type = ValueType::StringRef;
            md.str = (hf & kHostBit_MirrorOn) ? "ON" : "OFF";
            out.put("mirror_display", md);

            // Match z2m heuristic: bit 4 or 5 set → reported as off.
            Value sm{}; sm.type = ValueType::StringRef;
            if      (hf & kHostBit_OffMask) sm.str = "off";
            else if (hf & kHostBit_Heat)    sm.str = "heat";
            else                            sm.str = "auto";
            out.put("system_mode", sm);

            emitted = true;
        }
    }
    return emitted;
}

extern const FzConverter kFzEurotronicThermostat{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_eurotronic_thermostat },
    .user_config       = nullptr,
};

extern const FzConverter kFzEurotronicThermostatRawDemand{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_eurotronic_thermostat },
    .user_config       = &kDontMapPIHeatingDemand,
};

// ── TzConverter descriptors ────────────────────────────────────────

extern const TzConverter kTzEurotronicTrvMode{
    .key         = "trv_mode",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = tz_trv_mode,
    .user_config = nullptr,
};

extern const TzConverter kTzEurotronicValvePosition{
    .key         = "valve_position",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = tz_valve_pos,
    .user_config = nullptr,
};

extern const TzConverter kTzEurotronicCurrentSetpoint{
    .key         = "current_heating_setpoint",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = tz_current_setpoint,
    .user_config = nullptr,
};

extern const TzConverter kTzEurotronicHostFlags{
    .key         = "eurotronic_host_flags",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = tz_host_flags,
    .user_config = kKeyHostFlags,
};

// tzLocal.eurotronic_host_flags for system_mode: the mode goes to hostFlags (0x4008, code 0x1037), never 0x001C.
extern const TzConverter kTzEurotronicSystemMode{
    .key         = "system_mode",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = tz_host_flags,
    .user_config = kKeySystemMode,
};

extern const TzConverter kTzEurotronicMirrorDisplay{
    .key         = "mirror_display",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = tz_host_flags,
    .user_config = kKeyMirror,
};

extern const TzConverter kTzEurotronicChildLock{
    .key         = "child_lock",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = tz_host_flags,
    .user_config = kKeyChildLock,
};

}  // namespace zhc::eurotronic
