// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: generic vendor-neutral converters.
//
// z2m-source: zigbee-herdsman-converters/src/converters/fromZigbee.ts

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/zcl_extend.hpp"   // precision_round

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <string>

#include "zhc/color_hex.hpp"
#include "zhc/runtime/dispatch.hpp"   // RuntimeContext::alloc_str
#include "zhc/runtime/json_text.hpp"
#include "zhc/runtime/expose_range.hpp"   // default_numeric_range
#include "zhc/runtime/store.hpp"          // already_processed (kFzOnOffSkipDuplicate)
#include "definitions/_generic/on_off_skip_duplicate.hpp"
#include "definitions/_generic/command_dedupe.hpp"       // tsn_deduped (every kFzCommand*)

namespace zhc::generic {

// ── fz_on_off ───────────────────────────────────────────────────────

bool fz_on_off(const DecodedMessage& msg,
                const FzConverter&,
                const PreparedDefinition&,
                RuntimeContext&,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // attr 0x0000 (onOff) — decimal-string fallback key when the
    // decoder doesn't have an attr_keys table.
    const Value* v = msg.payload.find("0");
    if (!v) return false;

    bool state;
    if (v->type == ValueType::Bool)      state = v->b;
    else if (v->type == ValueType::Uint) state = v->u != 0;
    else return false;

    Value o{}; o.type = ValueType::Bool; o.b = state;
    out.put("state", o);
    return true;
}

extern const FzConverter kFzOnOff{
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
    .fn                = { .zcl_fn = fz_on_off },
    .user_config       = nullptr,
};

// ── fz_on_off_skip_duplicate ────────────────────────────────────────

bool fz_on_off_skip_duplicate(const DecodedMessage& msg,
                              const FzConverter& self,
                              const PreparedDefinition& def,
                              RuntimeContext& ctx,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // z2m tests msg.data.onOff first, so a frame without it (startUpOnOff only) never touches the TSN store.
    const Value* v = msg.payload.find("0");
    if (!v || (v->type != ValueType::Bool && v->type != ValueType::Uint)) return false;
    if (!def.publish_duplicate_transaction)
        if (DeviceRuntimeState* st = ctx.device_state())
            if (already_processed(*st, msg.src_endpoint, msg.transaction_sequence, ctx.now())) return true;
    return fz_on_off(msg, self, def, ctx, out);
}

extern const FzConverter kFzOnOffSkipDuplicate{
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
    .fn                = { .zcl_fn = fz_on_off_skip_duplicate },
    .user_config       = nullptr,
};

// ── fz_battery ──────────────────────────────────────────────────────

bool fz_battery(const DecodedMessage& msg,
                 const FzConverter&,
                 const PreparedDefinition&,
                 RuntimeContext&,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;

    // attr 0x0020 — batteryVoltage (u8 in units of 100 mV → emit in mV).
    // 0xFF on either u8 attribute is ZCL "invalid"; z2m fz.battery and
    // m.battery skip it (`< 255`).
    if (const Value* v = msg.payload.find("32")) {
        if (v->type == ValueType::Uint && v->u < 255) {
            Value volt{}; volt.type = ValueType::Uint; volt.u = v->u * 100;
            out.put("voltage", volt);
            emitted = true;
        }
    }

    // attr 0x0021 — batteryPercentageRemaining. Zigbee spec: u8 in
    // half-percent units, 0x00 = 0 %, 0xC8 = 100 %. z2m: raw / 2,
    // precisionRound 2 → 151 = 75.5 (Float), an even raw stays a whole Uint.
    if (const Value* v = msg.payload.find("33")) {
        if (v->type == ValueType::Uint && v->u < 255) {
            Value bat{};
            if (v->u % 2) { bat.type = ValueType::Float; bat.f = static_cast<float>(v->u) / 2.0f; }
            else          { bat.type = ValueType::Uint;  bat.u = v->u / 2; }
            out.put("battery", bat);
            emitted = true;
        }
    }

    // attr 0x003E — batteryAlarmState (bitmap32; 0x0035 is batteryAlarmMask). z2m fz.battery raises
    // `battery_low` when any of the per-cell "low" bits is set across the
    // three battery banks: bank-1 bits 0..3, bank-2 bits 10..13, bank-3
    // bits 20..23. Mirrors converters/fromZigbee.ts `fz.battery`.
    if (const Value* v = msg.payload.find("62")) {
        if (v->type == ValueType::Uint) {
            const std::uint32_t st = static_cast<std::uint32_t>(v->u);
            const bool low = (st & 0x0000000Fu) || (st & 0x00003C00u) ||
                             (st & 0x00F00000u);
            Value bl{}; bl.type = ValueType::Bool; bl.b = low;
            out.put("battery_low", bl);
            emitted = true;
        }
    }

    return emitted;
}

extern const FzConverter kFzBattery{
    .family            = FrameFamily::Zcl,
    .cluster           = "genPowerCfg",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_battery },
    .user_config       = nullptr,
};

// ── fz_battery_no_divide ────────────────────────────────────────────
//
// Same as fz_battery, but does NOT halve batteryPercentageRemaining
// (attr 0x0021). Mirrors z2m `fz.battery` when a device declares
// meta {battery:{dontDividePercentage:true}} — i.e. it already reports
// 0..100 % rather than the ZCL half-percent 0..200 encoding. Voltage
// (0x0020) and alarm-state (0x0035) handling are identical to fz_battery.
//
// z2m-source: converters/fromZigbee.ts `battery` (dontDividePercentage path).
bool fz_battery_no_divide(const DecodedMessage& msg,
                           const FzConverter&,
                           const PreparedDefinition&,
                           RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;

    // attr 0x0020 — batteryVoltage (u8 in units of 100 mV → emit in mV).
    // 0xFF on either u8 attribute is ZCL "invalid"; z2m fz.battery and
    // m.battery skip it (`< 255`).
    if (const Value* v = msg.payload.find("32")) {
        if (v->type == ValueType::Uint && v->u < 255) {
            Value volt{}; volt.type = ValueType::Uint; volt.u = v->u * 100;
            out.put("voltage", volt);
            emitted = true;
        }
    }

    // attr 0x0021 — batteryPercentageRemaining, reported as a whole
    // percent already (dontDividePercentage). Emit verbatim, no /2.
    if (const Value* v = msg.payload.find("33")) {
        if (v->type == ValueType::Uint && v->u < 255) {
            Value bat{}; bat.type = ValueType::Uint; bat.u = v->u;
            out.put("battery", bat);
            emitted = true;
        }
    }

    // attr 0x003E — batteryAlarmState (bitmap32), same bank decode as
    // fz_battery.
    if (const Value* v = msg.payload.find("62")) {
        if (v->type == ValueType::Uint) {
            const std::uint32_t st = static_cast<std::uint32_t>(v->u);
            const bool low = (st & 0x0000000Fu) || (st & 0x00003C00u) ||
                             (st & 0x00F00000u);
            Value bl{}; bl.type = ValueType::Bool; bl.b = low;
            out.put("battery_low", bl);
            emitted = true;
        }
    }

    return emitted;
}

extern const FzConverter kFzBatteryNoDivide{
    .family            = FrameFamily::Zcl,
    .cluster           = "genPowerCfg",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_battery_no_divide },
    .user_config       = nullptr,
};

// ── fz_brightness ───────────────────────────────────────────────────

bool fz_brightness(const DecodedMessage& msg,
                    const FzConverter&,
                    const PreparedDefinition&,
                    RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000 currentLevel
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = v->u;
    out.put("brightness", o);
    return true;
}

extern const FzConverter kFzBrightness{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_brightness },
    .user_config       = nullptr,
};

// ── fz_color_temperature ────────────────────────────────────────────

bool fz_color_temperature(const DecodedMessage& msg,
                            const FzConverter&,
                            const PreparedDefinition&,
                            RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("7");   // attr 0x0007 colorTemperature
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = v->u;
    out.put("color_temp", o);
    return true;
}

extern const FzConverter kFzColorTemperature{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_color_temperature },
    .user_config       = nullptr,
};

// ── colour memory ─────────────────────────────────────────────────────
// A colour bulb reports currentX / currentY / hue / saturation one attribute
// at a time and moveToColor needs both axes, so the last known values live in
// the device's runtime scratch (bytes 24..31), together with the light's
// colour mode (z2m keeps both in its state). A definition with two colour
// endpoints (two lights, the Hue Dymera) keeps one per light, as z2m keeps
// color_<endpoint>: the second light's at bytes 8..15. Without a store (host
// tests without one) memory is simply absent.
// Scratch (DeviceRuntimeState::scratch, 32 B per device) owners — a converter
// family owns its range on the definitions that wire it, so two families that
// overlap must never share a definition:
//   generic light: ColorMem 24..31, second light's ColorMem 8..15 (only on a
//                  def with two colour endpoints); the fade level memory has its
//                  own per-endpoint slots (DeviceRuntimeState::level_mem, W6-H);
//   Lumi: action-dedup ring 2..15, hold / opple / sensor state from byte 0;
//   Ensystec leak protect: 0..29;
//   Nous D4Z / D4Z-M: byte 16 (alarm-set interval decoded since boot, tuya/raw_write.cpp kAlarmIntervalSlot); no other scratch on those definitions;
//   from byte 0 (0..5 at most): SONOFF detach, Tuya temperature unit / floor
//                  thermostat / TS0505B / Tuya led_control lights / ZG-IR01, DEVI 140F1170, Gluon,
//                  HomyCloud, Shelly WS90, Sygonix, Develco.
// So a two-colour-endpoint def may wire only the generic light converters
// (today: Hue Dymera 046677585235).
namespace {
struct ColorMem {
    std::uint16_t x{0}, y{0};
    std::uint8_t  hue{0}, sat{0};
    std::uint8_t  have{0};   // kHave* bits; bits 4-5: colour mode + 1, 0 = unknown
    std::uint8_t  tag{0};    // kColorTag once written
};
constexpr std::size_t  kColorMemOff = 24;
constexpr std::size_t  kColorMem2Off = 8;    // a second colour endpoint's
constexpr std::uint8_t kColorTag = 0xC1;
constexpr std::uint8_t kHaveX = 1, kHaveY = 2, kHaveHue = 4, kHaveSat = 8;
static_assert(sizeof(ColorMem) == 8, "fits scratch[24..31]");
static_assert(kColorMem2Off + sizeof(ColorMem) <= kColorMemOff, "below the first light's ColorMem");

// ZCL colorMode values, the index into kColorModes.
constexpr std::uint8_t kModeHs = 0, kModeXy = 1, kModeColorTemp = 2;
void set_mode(ColorMem& m, std::uint8_t mode) {
    m.have = static_cast<std::uint8_t>((m.have & 0x0F) | ((mode + 1) << 4));
}
const char* mode_name(const ColorMem& m) {
    const unsigned v = (m.have >> 4) & 0x03;
    return v ? kColorModes[v - 1] : nullptr;
}

// `off`: the memory's scratch offset (color_mem_off), -1 = none.
bool color_mem_load(RuntimeContext& ctx, int off, ColorMem& m) {
    DeviceRuntimeState* st = ctx.device_state();
    if (!st || off < 0) return false;
    std::memcpy(&m, st->scratch.data() + off, sizeof(m));
    if (m.tag != kColorTag) { m = ColorMem{}; m.tag = kColorTag; }
    return true;
}
void color_mem_store(RuntimeContext& ctx, int off, const ColorMem& m) {
    if (DeviceRuntimeState* st = ctx.device_state(); st && off >= 0)
        std::memcpy(st->scratch.data() + off, &m, sizeof(m));
}
// "x,y" / "h,s": two decimals separated by a comma, nothing else.
bool parse_pair(const char* s, float& a, float& b) {
    if (!s) return false;
    char* end = nullptr;
    a = std::strtof(s, &end);
    if (end == s || *end != ',') return false;
    const char* second = end + 1;
    b = std::strtof(second, &end);
    if (end == second) return false;
    while (*end == ' ') end++;
    return *end == '\0';
}
// color_hex "#rrggbb": the colour at full brightness, which every UI's colour
// picker shows. From xy unless the light is in hs mode (or only hue/saturation
// are known); a string, so no x100 float rounding. False, `hex` untouched,
// when no whole pair is known or the xy pair is no colour.
bool mem_hex(const ColorMem& mem, char (&hex)[8]) {
    const bool have_xy = (mem.have & kHaveX) && (mem.have & kHaveY);
    const bool have_hs = (mem.have & kHaveHue) && (mem.have & kHaveSat);
    const bool hs_mode = ((mem.have >> 4) & 0x03) == kModeHs + 1;
    zhc::color::Rgb rgb{};
    if (have_xy && !(hs_mode && have_hs)) {
        // xy as z2m reads it off the wire (4 decimals), through z2m's inverse of the write.
        if (!zhc::color::xy_to_rgb(zhc::color::xy_from_wire(mem.x), zhc::color::xy_from_wire(mem.y), rgb)) return false;
    } else if (have_hs) {
        rgb = zhc::color::hs_to_rgb(mem.hue * 360.0f / 254.0f, mem.sat / 254.0f);
    } else {
        return false;
    }
    zhc::color::format_hex(rgb, hex);
    return true;
}

// The distinct endpoints of the def's endpoint_map that carry colour, the first two in
// expose order, into eps; their count: a mapped label with a colour expose (color_x_<l> /
// color_xy_<l> / color_<l> / hue_<l>). Labels on one endpoint count once.
int colour_endpoints(const PreparedDefinition& def, std::uint8_t (&eps)[2]) {
    if (def.endpoint_map_count < 2) return 0;
    constexpr const char* kPrefixes[] = { "color_x_", "color_xy_", "color_", "hue_" };
    int n = 0;
    for (std::size_t i = 0; i < def.exposes_count; ++i) {
        const char* name = def.exposes[i].name;
        for (const char* p : kPrefixes) {
            const std::size_t len = std::strlen(p);
            if (!name || std::strncmp(name, p, len) != 0) continue;
            for (std::uint8_t k = 0; k < def.endpoint_map_count; ++k) {
                const EndpointLabel& l = def.endpoint_map[k];
                if (!l.label || std::strcmp(l.label, name + len) != 0) continue;
                if (n == 0 || (n == 1 && l.endpoint != eps[0])) eps[n++] = l.endpoint;
                if (n == 2) return 2;
            }
        }
    }
    return n;
}
// Where endpoint `ep`'s colour memory lives: the device's one memory (24), unless the def
// has two colour endpoints — then the first one's at 24, the second one's at 8, and none
// (-1) for any other endpoint, so one light's axis or mode never completes another's.
int color_mem_off(const PreparedDefinition& def, std::uint8_t ep) {
    std::uint8_t eps[2]{};
    if (colour_endpoints(def, eps) < 2) return static_cast<int>(kColorMemOff);
    if (ep == eps[0]) return static_cast<int>(kColorMemOff);
    if (ep == eps[1]) return static_cast<int>(kColorMem2Off);
    return -1;
}
// The endpoint a write goes to (the sender's tz_endpoint, else the def's default).
std::uint8_t write_endpoint(const PreparedDefinition& def, const RuntimeContext& ctx) {
    return ctx.tz_endpoint ? ctx.tz_endpoint : def.default_endpoint;
}
}  // namespace

// ── fz_color (xy) ───────────────────────────────────────────────────

bool fz_color(const DecodedMessage& msg,
               const FzConverter&,
               const PreparedDefinition& def,
               RuntimeContext& ctx,
               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // lightingColorCtrl unified report decoder. Walks every attr the
    // ColorControl cluster might ship in a single AttributeReport so
    // we don't need a separate fz per axis. Besides the single axes it
    // emits the pairs Home Assistant speaks: `color_xy` "x,y" (CIE 1931,
    // four decimals) and `color_hs` "h,s" (0-360, 0-100), completed from
    // the remembered other axis when a report carries only one, and
    // `color_hex` "#rrggbb" (the colour at full brightness: from xy, or from
    // hue + saturation in hs mode).
    bool emitted = false;
    ColorMem mem{};
    // The memory of the light that sent the frame: per device, or per light on a
    // definition with two colour endpoints (the Hue Dymera), as z2m completes each
    // endpoint from its own color_<endpoint>; a frame from any other endpoint of such a
    // definition builds its pairs and colour only from what it carries.
    const int mem_off = color_mem_off(def, msg.src_endpoint);
    const bool have_mem = color_mem_load(ctx, mem_off, mem);
    bool xy_changed = false, hs_changed = false, mode_seen = false;
    // Attr 0x0000 currentHue (u8 [0,254]).
    if (const Value* v = msg.payload.find("0")) {
        if (v->type == ValueType::Uint && v->u <= 254) {
            Value o{}; o.type = ValueType::Uint; o.u = v->u;
            out.put("hue", o);
            mem.hue = static_cast<std::uint8_t>(v->u); mem.have |= kHaveHue;
            hs_changed = emitted = true;
        }
    }
    // Attr 0x0001 currentSaturation (u8 [0,254]).
    if (const Value* v = msg.payload.find("1")) {
        if (v->type == ValueType::Uint && v->u <= 254) {
            Value o{}; o.type = ValueType::Uint; o.u = v->u;
            out.put("saturation", o);
            mem.sat = static_cast<std::uint8_t>(v->u); mem.have |= kHaveSat;
            hs_changed = emitted = true;
        }
    }
    // Attr 0x0003 currentX / 0x0004 currentY (u16). z2m encodes CIE 1931
    // x/y as `raw / 65535`; emit float in [0,1].
    if (const Value* v = msg.payload.find("3")) {
        if (v->type == ValueType::Uint && v->u <= 0xFFFF) {
            Value o{}; o.type = ValueType::Float;
            o.f = static_cast<float>(v->u) / 65535.0f;
            out.put("color_x", o);
            mem.x = static_cast<std::uint16_t>(v->u); mem.have |= kHaveX;
            xy_changed = emitted = true;
        }
    }
    if (const Value* v = msg.payload.find("4")) {
        if (v->type == ValueType::Uint && v->u <= 0xFFFF) {
            Value o{}; o.type = ValueType::Float;
            o.f = static_cast<float>(v->u) / 65535.0f;
            out.put("color_y", o);
            mem.y = static_cast<std::uint16_t>(v->u); mem.have |= kHaveY;
            xy_changed = emitted = true;
        }
    }
    // Attr 0x0008 colorMode (enum8): 0 = hs, 1 = xy, 2 = color_temp
    // (z2m colorModeLookup). Emitted with the other attributes below.
    if (const Value* v = msg.payload.find("8")) {
        if (v->type == ValueType::Uint && v->u <= kModeColorTemp) {
            set_mode(mem, static_cast<std::uint8_t>(v->u));
            mode_seen = emitted = true;
        }
    }
    if (have_mem && (xy_changed || hs_changed || mode_seen)) color_mem_store(ctx, mem_off, mem);
    if (xy_changed && (mem.have & kHaveX) && (mem.have & kHaveY)) {
        char b[24];
        const int n = std::snprintf(b, sizeof(b), "%.4f,%.4f", mem.x / 65535.0f, mem.y / 65535.0f);
        if (const char* str = (n > 0) ? ctx.alloc_str(b, static_cast<std::size_t>(n)) : nullptr) {
            Value o{}; o.type = ValueType::StringRef; o.str = str;
            out.put("color_xy", o);
        }
    }
    if (hs_changed && (mem.have & kHaveHue) && (mem.have & kHaveSat)) {
        char b[24];
        const int n = std::snprintf(b, sizeof(b), "%.1f,%.1f", mem.hue * 360.0f / 254.0f, mem.sat * 100.0f / 254.0f);
        if (const char* str = (n > 0) ? ctx.alloc_str(b, static_cast<std::size_t>(n)) : nullptr) {
            Value o{}; o.type = ValueType::StringRef; o.str = str;
            out.put("color_hs", o);
        }
    }
    // color_hex (mem_hex; color_state gives the hub's mirror the same value).
    // The memory is the light's own (color_mem_off): per device, per light on a two-colour-endpoint
    // def, none on any other endpoint of one (pairs / colour from that frame only).
    if (xy_changed || hs_changed || mode_seen) {
        char hex[8];
        if (mem_hex(mem, hex)) {
            if (const char* str = ctx.alloc_str(hex, 7)) {
                Value o{}; o.type = ValueType::StringRef; o.str = str;
                out.put("color_hex", o);
            }
        }
    }
    // Attr 0x0007 colorTemperature (u16 mireds). Same as fz_color_temp
    // — duplicating here so a device can wire just kFzColor and still
    // round-trip color_temp on bulbs that ship all three axes in one
    // report.
    if (const Value* v = msg.payload.find("7")) {
        if (v->type == ValueType::Uint) {
            Value o{}; o.type = ValueType::Uint; o.u = v->u;
            out.put("color_temp", o);
            emitted = true;
        }
    }
    // Attr 0x4000 enhancedCurrentHue (u16). Optional on legacy bulbs;
    // kept under a separate key so the SPA/rules engine can tell it
    // apart from the 8-bit `hue`.
    if (const Value* v = msg.payload.find("16384")) {
        if (v->type == ValueType::Uint) {
            Value o{}; o.type = ValueType::Uint; o.u = v->u;
            out.put("enhanced_hue", o);
            emitted = true;
        }
    }
    // color_mode, as z2m fz.color_colortemp + syncColorState: the colorMode
    // this frame carries, else the light's last known mode — its last
    // colorMode, or the mode of the last colour command sent (kTzColor /
    // kTzColorTemp; z2m's tz.light_color / light_colortemp return it as
    // state). z2m guesses a mode from the attributes when its state has none;
    // not here: this memory is lost on a hub restart, and a guess would then
    // overwrite the mode the shadow kept.
    // A definition with two colour endpoints (the Dymera) keeps a memory per light, so each light
    // republishes its own kept mode (z2m color_mode_<ep> from that endpoint's state; W3-T3, C6 M2).
    // Any other multi-endpoint definition only gets the mode its frame carries (one memory per device).
    std::uint8_t colour_eps[2]{};
    const bool own_light_mem = mem_off >= 0 && colour_endpoints(def, colour_eps) == 2;
    if (emitted && (mode_seen || def.endpoint_map_count == 0 || own_light_mem)) {
        if (const char* mode = mode_name(mem)) {
            Value o{}; o.type = ValueType::StringRef; o.str = mode;
            out.put("color_mode", o);
        }
    }
    return emitted;
}

extern const FzConverter kFzColor{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_color },
    .user_config       = nullptr,
};

// ── fz_power_on_behavior (genOnOff 0x4003) ──────────────────────────

bool fz_power_on_behavior(const DecodedMessage& msg,
                            const FzConverter&,
                            const PreparedDefinition&,
                            RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // genOnOff attr 0x4003 startUpOnOff (enum8):
    //   0=off, 1=on, 2=toggle, 0xFF=previous.
    const Value* v = msg.payload.find("16387");    // 0x4003 = 16387
    if (!v || v->type != ValueType::Uint) return false;
    const char* label = nullptr;
    switch (v->u) {
        case 0:    label = "off";      break;
        case 1:    label = "on";       break;
        case 2:    label = "toggle";   break;
        case 0xFF: label = "previous"; break;
    }
    if (!label) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = label;
    out.put("power_on_behavior", o);
    return true;
}

extern const FzConverter kFzPowerOnBehavior{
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
    .fn                = { .zcl_fn = fz_power_on_behavior },
    .user_config       = nullptr,
};

// ── fz_ignore ───────────────────────────────────────────────────────

bool fz_ignore(const DecodedMessage&,
                const FzConverter&,
                const PreparedDefinition&,
                RuntimeContext&,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    return true;
}

ZHC_FZ_IGNORE(kFzIgnoreOccupancyReport,    "msOccupancySensing");
ZHC_FZ_IGNORE(kFzIgnoreIlluminanceReport,  "msIlluminanceMeasurement");

// ── Cluster-command action converters ───────────────────────────────
//
// Each handler emits `action = "<literal>"`. The string pointer must
// outlive the dispatch call — enforced here by using a static-storage
// string literal in each trampoline. ZCL cluster-specific commands
// travel Client→Server (device is client), so `direction` pins to
// `ClientToServer` to avoid a stray AttributeReport matching.
//
// Every kFzCommand* below is wrapped in tsn_deduped<> (command_dedupe.hpp): z2m's fz.command_* all start with
// utils.hasAlreadyProcessedMessage, so a re-sent frame (same device, endpoint and ZCL transaction number within 10 s)
// publishes no second action (Task 19, tuya parity round).

namespace {

bool emit_action(const char* label,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value v{};
    v.type = ValueType::StringRef;
    v.str  = label;
    out.put("action", v);
    return true;
}

bool fz_cmd_on(const DecodedMessage&, const FzConverter&,
                const PreparedDefinition&, RuntimeContext&,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return emit_action("on", out);
}

bool fz_cmd_off(const DecodedMessage&, const FzConverter&,
                 const PreparedDefinition&, RuntimeContext&,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return emit_action("off", out);
}

bool fz_cmd_toggle(const DecodedMessage&, const FzConverter&,
                    const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return emit_action("toggle", out);
}

// ZCL header = 3 bytes (FC, TSN, CmdID) or 5 when manu-specific.
// Payload follows at that offset inside `raw_data`.
std::size_t zcl_hdr_len(const DecodedMessage& msg) {
    return msg.manufacturer_specific ? 5u : 3u;
}

bool fz_cmd_move_to_level(const DecodedMessage& msg, const FzConverter&,
                           const PreparedDefinition&, RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    emit_action("brightness_move_to_level", out);
    // Payload: level u8, transition_time u16 LE. z2m command_move_to_level:
    // action_level + action_transition_time (transtime / 10).
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() >= off + 1) {
        Value v{}; v.type = ValueType::Uint; v.u = msg.raw_data[off];
        out.put("action_level", v);
    }
    if (msg.raw_data.size() >= off + 3) {
        const std::uint16_t tt = static_cast<std::uint16_t>(msg.raw_data[off + 1]) |
                                  (static_cast<std::uint16_t>(msg.raw_data[off + 2]) << 8);
        Value t{}; t.type = ValueType::Float; t.f = static_cast<float>(tt) / 10.0f;
        out.put("action_transition_time", t);
    }
    return true;
}

// z2m command_move_to_color_temp (fromZigbee.ts:1664): action "color_temperature_move", action_color_temperature =
// colortemp, action_transition_time = transtime (raw, tenths of a second as sent; not / 10 as the level / step ones).
bool fz_cmd_move_to_color_temp(const DecodedMessage& msg, const FzConverter&,
                                 const PreparedDefinition&, RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    emit_action("color_temperature_move", out);
    // Payload: color_temp u16 LE (mireds), transition_time u16 LE.
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() >= off + 2) {
        const std::uint16_t ct = static_cast<std::uint16_t>(msg.raw_data[off]) |
                                  (static_cast<std::uint16_t>(msg.raw_data[off + 1]) << 8);
        Value v{}; v.type = ValueType::Uint; v.u = ct;
        out.put("action_color_temperature", v);
    }
    if (msg.raw_data.size() >= off + 4) {
        const std::uint16_t tt = static_cast<std::uint16_t>(msg.raw_data[off + 2]) |
                                  (static_cast<std::uint16_t>(msg.raw_data[off + 3]) << 8);
        Value t{}; t.type = ValueType::Uint; t.u = tt;
        out.put("action_transition_time", t);
    }
    return true;
}

// z2m command_move_to_hue_and_saturation (fromZigbee.ts:1588): action "move_to_hue_and_saturation", action_hue,
// action_saturation and action_transition_time (raw), as sent.
bool fz_cmd_move_to_hue_and_sat(const DecodedMessage& msg, const FzConverter&,
                                  const PreparedDefinition&, RuntimeContext&,
                                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    emit_action("move_to_hue_and_saturation", out);
    // Payload: hue u8, saturation u8, transition_time u16 LE.
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() >= off + 2) {
        Value h{}; h.type = ValueType::Uint; h.u = msg.raw_data[off];
        out.put("action_hue", h);
        Value s{}; s.type = ValueType::Uint; s.u = msg.raw_data[off + 1];
        out.put("action_saturation", s);
    }
    if (msg.raw_data.size() >= off + 4) {
        const std::uint16_t tt = static_cast<std::uint16_t>(msg.raw_data[off + 2]) |
                                  (static_cast<std::uint16_t>(msg.raw_data[off + 3]) << 8);
        Value t{}; t.type = ValueType::Uint; t.u = tt;
        out.put("action_transition_time", t);
    }
    return true;
}

bool fz_cmd_step(const DecodedMessage& msg, const FzConverter&,
                  const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Payload: step_mode u8, step_size u8, transition_time u16 LE.
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 4) return false;
    const std::uint8_t mode = msg.raw_data[off];
    const std::uint8_t size = msg.raw_data[off + 1];
    const std::uint16_t tt  = static_cast<std::uint16_t>(msg.raw_data[off + 2]) |
                               (static_cast<std::uint16_t>(msg.raw_data[off + 3]) << 8);

    // z2m: stepmode === 1 ? "down" : "up" (reserved modes read as up).
    const char* label = (mode == 1) ? "brightness_step_down" : "brightness_step_up";

    emit_action(label, out);

    Value sz{}; sz.type = ValueType::Uint; sz.u = size;
    out.put("action_step_size", sz);

    Value tf{}; tf.type = ValueType::Float; tf.f = static_cast<float>(tt) / 10.0f;
    out.put("action_transition_time", tf);
    return true;
}

}  // namespace

extern const FzConverter kFzCommandOn{
    .family            = FrameFamily::Zcl,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x01,   // ZCL genOnOff cmd On
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_on> },
    .user_config       = nullptr,
};
// z2m ikea styrbarCommandOn: the same "on" from STYRBAR's own converter, which does not call addActionGroup (W6-H2).
extern const FzConverter kFzStyrbarCommandOn{
    .family            = FrameFamily::Zcl,
    .no_action_group   = true,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x01,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_on> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandOff{
    .family            = FrameFamily::Zcl,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x00,   // ZCL genOnOff cmd Off
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_off> },
    .user_config       = nullptr,
};

// genOnOff cmd 0x40 commandOffWithEffect — payload [effect_id u8,
// variant u8] is ignored; we emit the same `action="off"` as plain
// commandOff so downstream consumers don't need special handling.
extern const FzConverter kFzCommandOffWithEffect{
    .family            = FrameFamily::Zcl,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x40,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_off> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandToggle{
    .family            = FrameFamily::Zcl,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x02,   // ZCL genOnOff cmd Toggle
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_toggle> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandMoveToLevel{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x00,   // genLevelCtrl cmd MoveToLevel
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_move_to_level> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandMoveToColorTemp{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x0A,   // lightingColorCtrl cmd MoveToColorTemp
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_move_to_color_temp> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandMoveToHueAndSaturation{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x06,   // lightingColorCtrl cmd MoveToHueAndSat
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_move_to_hue_and_sat> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandStep{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x02,   // genLevelCtrl cmd Step
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_step> },
    .user_config       = nullptr,
};

namespace {

bool fz_cmd_move(const DecodedMessage& msg, const FzConverter&,
                  const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Payload: move_mode u8 (0=up, 1=down), rate u8.
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 2) return false;
    const std::uint8_t mode = msg.raw_data[off];
    const std::uint8_t rate = msg.raw_data[off + 1];
    // z2m: movemode === 1 ? "down" : "up" (reserved modes read as up).
    const char* label = (mode == 1) ? "brightness_move_down" : "brightness_move_up";
    emit_action(label, out);
    Value r{}; r.type = ValueType::Uint; r.u = rate;
    out.put("action_rate", r);
    return true;
}

bool fz_cmd_stop(const DecodedMessage&, const FzConverter&,
                  const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return emit_action("brightness_stop", out);
}

// ColorCtrl move-style commands (z2m fz.command_move_hue,
// fz.command_move_color_temperature). Movemode lookup matches
// z2m: 1 = up/move, 3 = down, 0 (and any other) = stop.

bool fz_cmd_move_hue(const DecodedMessage& msg, const FzConverter&,
                      const PreparedDefinition&, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Payload: move_mode u8, rate u8.
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 2) return false;
    const std::uint8_t mode = msg.raw_data[off];
    const std::uint8_t rate = msg.raw_data[off + 1];
    const char* sub = (mode == 1) ? "move" : (mode == 3) ? "down" : "stop";
    char buf[16];                                // "hue_<8>"
    std::size_t i = 0;
    const char* p = "hue_";
    while (*p && i + 1 < sizeof(buf)) buf[i++] = *p++;
    p = sub;
    while (*p && i + 1 < sizeof(buf)) buf[i++] = *p++;
    buf[i] = '\0';
    static char ring[3][16];
    static unsigned ring_idx = 0;
    auto& slot = ring[ring_idx++ % 3];
    std::memcpy(slot, buf, i + 1);
    Value a{}; a.type = ValueType::StringRef; a.str = slot;
    out.put("action", a);
    Value r{}; r.type = ValueType::Uint; r.u = rate;
    out.put("action_rate", r);
    return true;
}

bool fz_cmd_move_to_color(const DecodedMessage& msg, const FzConverter&,
                           const PreparedDefinition&, RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Payload: colorx u16le, colory u16le, transition_time u16le.
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 4) return false;
    emit_action("color_move", out);
    const std::uint16_t cx = static_cast<std::uint16_t>(msg.raw_data[off]) |
                              (static_cast<std::uint16_t>(msg.raw_data[off + 1]) << 8);
    const std::uint16_t cy = static_cast<std::uint16_t>(msg.raw_data[off + 2]) |
                              (static_cast<std::uint16_t>(msg.raw_data[off + 3]) << 8);
    Value vx{}; vx.type = ValueType::Uint; vx.u = cx;
    out.put("action_color_x", vx);
    Value vy{}; vy.type = ValueType::Uint; vy.u = cy;
    out.put("action_color_y", vy);
    if (msg.raw_data.size() >= off + 6) {
        const std::uint16_t tt = static_cast<std::uint16_t>(msg.raw_data[off + 4]) |
                                  (static_cast<std::uint16_t>(msg.raw_data[off + 5]) << 8);
        Value vt{}; vt.type = ValueType::Float; vt.f = static_cast<float>(tt) / 10.0f;
        out.put("action_transition_time", vt);
    }
    return true;
}

bool fz_cmd_move_color_temperature(const DecodedMessage& msg, const FzConverter&,
                                     const PreparedDefinition&, RuntimeContext&,
                                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Payload: move_mode u8, rate u16le, min u16le, max u16le.
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 1) return false;
    const std::uint8_t mode = msg.raw_data[off];
    const char* sub = (mode == 1) ? "up" : (mode == 3) ? "down" : "stop";
    char buf[40];                                // "color_temperature_move_<down>"
    const char* prefix = "color_temperature_move_";
    std::size_t i = 0;
    while (prefix[i] != '\0' && i + 1 < sizeof(buf)) { buf[i] = prefix[i]; ++i; }
    std::size_t k = 0;
    while (sub[k] != '\0' && i + 1 < sizeof(buf)) buf[i++] = sub[k++];
    buf[i] = '\0';
    static char ct_ring[3][40];
    static unsigned ct_ring_idx = 0;
    auto& slot = ct_ring[ct_ring_idx++ % 3];
    std::memcpy(slot, buf, i + 1);
    Value a{}; a.type = ValueType::StringRef; a.str = slot;
    out.put("action", a);
    if (msg.raw_data.size() >= off + 3) {
        const std::uint16_t rate = static_cast<std::uint16_t>(msg.raw_data[off + 1]) |
                                    (static_cast<std::uint16_t>(msg.raw_data[off + 2]) << 8);
        Value r{}; r.type = ValueType::Uint; r.u = rate;
        out.put("action_rate", r);
    }
    if (msg.raw_data.size() >= off + 5) {
        const std::uint16_t min = static_cast<std::uint16_t>(msg.raw_data[off + 3]) |
                                   (static_cast<std::uint16_t>(msg.raw_data[off + 4]) << 8);
        Value m{}; m.type = ValueType::Uint; m.u = min;
        out.put("action_minimum", m);
    }
    if (msg.raw_data.size() >= off + 7) {
        const std::uint16_t max = static_cast<std::uint16_t>(msg.raw_data[off + 5]) |
                                   (static_cast<std::uint16_t>(msg.raw_data[off + 6]) << 8);
        Value m{}; m.type = ValueType::Uint; m.u = max;
        out.put("action_maximum", m);
    }
    return true;
}

}  // namespace

extern const FzConverter kFzCommandMoveHue{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x01,   // lightingColorCtrl cmd MoveHue
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_move_hue> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandMoveToColor{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x07,   // lightingColorCtrl cmd MoveToColor
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_move_to_color> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandMoveColorTemperature{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x4B,   // lightingColorCtrl cmd MoveColorTemp
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_move_color_temperature> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandMove{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x01,   // genLevelCtrl cmd Move
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_move> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandStop{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x03,   // genLevelCtrl cmd Stop
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_stop> },
    .user_config       = nullptr,
};

// z2m fromZigbee.ts command_move_to_level / command_move / command_step:
// type [plain, WithOnOff], same payload and action.
extern const FzConverter kFzCommandMoveToLevelWithOnOff{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x04,   // genLevelCtrl cmd MoveToLevelWithOnOff
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_move_to_level> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandMoveWithOnOff{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x05,   // genLevelCtrl cmd MoveWithOnOff
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_move> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandStepWithOnOff{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x06,   // genLevelCtrl cmd StepWithOnOff
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_step> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandStopWithOnOff{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x07,   // genLevelCtrl cmd StopWithOnOff
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_stop> },
    .user_config       = nullptr,
};

namespace {
bool fz_cmd_cover_open(const DecodedMessage&, const FzConverter&,
                        const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return emit_action("open", out);
}
bool fz_cmd_cover_close(const DecodedMessage&, const FzConverter&,
                         const PreparedDefinition&, RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return emit_action("close", out);
}
bool fz_cmd_cover_stop(const DecodedMessage&, const FzConverter&,
                        const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return emit_action("stop", out);
}
}  // namespace

extern const FzConverter kFzCommandCoverOpen{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresWindowCovering",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x00,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_cover_open> },
    .user_config       = nullptr,
};
extern const FzConverter kFzCommandCoverClose{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresWindowCovering",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x01,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_cover_close> },
    .user_config       = nullptr,
};
extern const FzConverter kFzCommandCoverStop{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresWindowCovering",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x02,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_cover_stop> },
    .user_config       = nullptr,
};

// ── Temperature / humidity / pressure / illuminance ──────────────────

// z2m modernExtend `luxScale`: the ZCL measuredValue is 10000 * log10(lux) + 1,
// and 0 means "too low to be measured", published as 0 lux (v26.107.0, #13124)
// instead of the curve's 0.9998. Not rounded -- `m.illuminance()` sets no
// precision, so z2m publishes the float as computed.
float lux_from_measured_value(std::uint64_t raw) {
    if (raw == 0) return 0.0f;
    return static_cast<float>(std::pow(10.0, (static_cast<double>(raw) - 1.0) / 10000.0));
}

namespace {

bool fz_temperature(const DecodedMessage& msg, const FzConverter&,
                     const PreparedDefinition&, RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000 measuredValue
    if (!v) return false;
    std::int32_t raw = 0;
    if (v->type == ValueType::Int)       raw = static_cast<std::int32_t>(v->i);
    else if (v->type == ValueType::Uint) raw = static_cast<std::int32_t>(v->u);
    else return false;
    Value o{}; o.type = ValueType::Float;
    o.f = static_cast<float>(raw) / 100.0f;
    out.put("temperature", o);
    return true;
}

// genDeviceTempCfg (0x0002) attr 0x0000 currentTemperature (s16, whole °C).
// z2m `fz.device_temperature` returns the raw value unscaled.
bool fz_device_temperature(const DecodedMessage& msg, const FzConverter&,
                           const PreparedDefinition&, RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000 currentTemperature
    if (!v) return false;
    std::int32_t raw = 0;
    if (v->type == ValueType::Int)       raw = static_cast<std::int32_t>(v->i);
    else if (v->type == ValueType::Uint) raw = static_cast<std::int32_t>(v->u);
    else return false;
    Value o{}; o.type = ValueType::Int; o.i = raw;
    out.put("device_temperature", o);
    return true;
}

bool fz_humidity(const DecodedMessage& msg, const FzConverter&,
                   const PreparedDefinition&, RuntimeContext&,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Float;
    o.f = static_cast<float>(v->u) / 100.0f;
    out.put("humidity", o);
    return true;
}

// msSoilMoisture (0x0408) measuredValue (u16, 0.01 %). Mirrors fz_humidity.
bool fz_soil_moisture(const DecodedMessage& msg, const FzConverter&,
                        const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v) return false;
    std::int32_t raw = 0;
    if (v->type == ValueType::Uint)     raw = static_cast<std::int32_t>(v->u);
    else if (v->type == ValueType::Int) raw = static_cast<std::int32_t>(v->i);
    else return false;
    Value o{}; o.type = ValueType::Float;
    o.f = static_cast<float>(raw) / 100.0f;
    out.put("soil_moisture", o);
    return true;
}

bool fz_pressure(const DecodedMessage& msg, const FzConverter&,
                  const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v) return false;
    std::int32_t raw = 0;
    if (v->type == ValueType::Int)       raw = static_cast<std::int32_t>(v->i);
    else if (v->type == ValueType::Uint) raw = static_cast<std::int32_t>(v->u);
    else return false;
    Value o{}; o.type = ValueType::Int; o.i = raw;
    out.put("pressure", o);
    return true;
}

bool fz_illuminance(const DecodedMessage& msg, const FzConverter&,
                     const PreparedDefinition&, RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Float; o.f = lux_from_measured_value(v->u);
    out.put("illuminance", o);
    return true;
}

bool fz_illuminance_raw(const DecodedMessage& msg, const FzConverter&,
                         const PreparedDefinition&, RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = v->u;
    out.put("illuminance", o);
    return true;
}

bool fz_ias_zone_status_change(const DecodedMessage& msg, const FzConverter&,
                                const PreparedDefinition&, RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Payload (after ZCL header): zoneStatus:u16 LE, extendedStatus:u8,
    // zoneId:u8, delay:u16.  We only need zoneStatus.
    const std::size_t hdr = msg.manufacturer_specific ? 5 : 3;
    if (msg.raw_data.size() < hdr + 2) return false;
    const std::uint16_t status =
        static_cast<std::uint16_t>(msg.raw_data[hdr]) |
        (static_cast<std::uint16_t>(msg.raw_data[hdr + 1]) << 8);

    Value v{}; v.type = ValueType::Bool;
    v.b = (status & 0x0001) != 0; out.put("alarm_1",     v);
    v.b = (status & 0x0002) != 0; out.put("alarm_2",     v);
    v.b = (status & 0x0004) != 0; out.put("tamper",      v);
    v.b = (status & 0x0008) != 0; out.put("battery_low", v);
    return true;
}

}  // namespace

extern const FzConverter kFzTemperature{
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
    .fn                = { .zcl_fn = fz_temperature },
    .user_config       = nullptr,
};

extern const FzConverter kFzDeviceTemperature{
    .family            = FrameFamily::Zcl,
    .cluster           = "genDeviceTempCfg",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_device_temperature },
    .user_config       = nullptr,
};

extern const FzConverter kFzHumidity{
    .family            = FrameFamily::Zcl,
    .cluster           = "msRelativeHumidity",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_humidity },
    .user_config       = nullptr,
};

extern const FzConverter kFzPressure{
    .family            = FrameFamily::Zcl,
    .cluster           = "msPressureMeasurement",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_pressure },
    .user_config       = nullptr,
};

extern const FzConverter kFzIlluminance{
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
    .fn                = { .zcl_fn = fz_illuminance },
    .user_config       = nullptr,
};

extern const FzConverter kFzIlluminanceRaw{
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
    .fn                = { .zcl_fn = fz_illuminance_raw },
    .user_config       = nullptr,
};

extern const FzConverter kFzSoilMoisture{
    .family            = FrameFamily::Zcl,
    .cluster           = "msSoilMoisture",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_soil_moisture },
    .user_config       = nullptr,
};

extern const FzConverter kFzIasZoneStatusChange{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasZone",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x00,   // commandStatusChangeNotification
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    // ZoneStatusChangeNotification flows server (device) → client
    // (coord); FC bit 3 = 1 in the inbound frame.
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ias_zone_status_change },
    .user_config       = nullptr,
};

// ── zone-type-specific IAS converters ────────────────────────────────

namespace {

// user_config points at a static label + bit selector. Most z2m
// `fz.ias_*_alarm` decoders read bit 0 (alarm_1); a few
// (`fz.ias_occupancy_alarm_2` and friends) read bit 1 instead.
// `invert`: z2m publishes `contact = !(zoneStatus bit0)` (closed door =
// magnet present = bit0 clear = contact:true) for every zoneType:"contact"
// device — both fz.ias_contact_alarm_1 and the modernExtend iasZoneAlarm
// (which sets invertAlarmPayload = (zoneType==="contact")). So the contact
// label inverts. A device that additionally sets z2m `invertAlarm:true`
// double-inverts back to raw bit0 → use the non-inverting kLbl_ContactNI.
// `alarm_only`: publish the alarm key alone, for z2m zoneAttributes that leave
// out tamper / battery_low (a device that reports tamper elsewhere would
// otherwise see the zone's always-clear bit overwrite it).
// `no_tamper`: zoneAttributes [alarm_1, battery_low] — the alarm key and battery_low, no tamper (C3007).
// `no_battery_low`: zoneAttributes [alarm_1, tamper] — the alarm key and tamper, no battery_low (Tuya TS0205 smoke).
struct IasAlarmLabel { const char* alarm_1; std::uint8_t bit = 0; bool invert = false; bool alarm_only = false;
                       bool no_tamper = false; bool no_battery_low = false; };

bool fz_ias_typed(const DecodedMessage& msg, const FzConverter& self,
                   const PreparedDefinition&, RuntimeContext&,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::uint16_t status;
    if (msg.type == MessageType::Command) {   // commandStatusChangeNotification (0x00): zoneStatus is its first field
        if (msg.command_id != 0x00) return false;
        const std::size_t hdr = msg.manufacturer_specific ? 5 : 3;
        if (msg.raw_data.size() < hdr + 2) return false;
        status = static_cast<std::uint16_t>(msg.raw_data[hdr]) |
                 (static_cast<std::uint16_t>(msg.raw_data[hdr + 1]) << 8);
    } else {   // attributeReport / readResponse of zoneStatus (0x0002), the converters built by ZHC_IAS_ZONE_ALARM_CVT
        const Value* v = msg.payload.find("2");
        if (!v || v->type != ValueType::Uint) return false;
        status = static_cast<std::uint16_t>(v->u);
    }

    const auto* cfg = reinterpret_cast<const IasAlarmLabel*>(self.user_config);
    if (!cfg || !cfg->alarm_1) return false;

    Value v{}; v.type = ValueType::Bool;
    const bool raw_bit = (status & (1u << cfg->bit)) != 0;
    v.b = cfg->invert ? !raw_bit : raw_bit; out.put(cfg->alarm_1,  v);
    if (cfg->alarm_only) return true;
    v.b = (status & 0x0004) != 0;
    if (!cfg->no_tamper) out.put("tamper", v);
    v.b = (status & 0x0008) != 0;
    if (!cfg->no_battery_low) out.put("battery_low", v);
    return true;
}

constexpr IasAlarmLabel kLbl_Contact     { "contact",         0, true };  // z2m inverts contact: contact = !bit0
constexpr IasAlarmLabel kLbl_ContactNI   { "contact",         0, false }; // invertAlarm:true devices (vsmart HS-SEDR) → raw bit0
// z2m m.iasZoneAlarm({zoneType:"contact", zoneAttributes:["alarm_1","alarm_2",…]})
// `bothAlarms` split: contact_alarm_1 (!bit0) + contact_alarm_2 (!bit1).
// zoneType:"contact" sets invertAlarmPayload, so BOTH alarm keys are inverted.
// EZVIZ CS-T2C.
constexpr IasAlarmLabel kLbl_Contact1    { "contact_alarm_1", 0, true };
constexpr IasAlarmLabel kLbl_Contact2    { "contact_alarm_2", 1, true };
constexpr IasAlarmLabel kLbl_Motion      { "occupancy",       0 };
constexpr IasAlarmLabel kLbl_Motion2     { "occupancy",       1 };  // z2m fz.ias_occupancy_alarm_2
// z2m m.iasZoneAlarm({zoneType:"occupancy", zoneAttributes:["alarm_1","alarm_2",…]})
// `bothAlarms` split: occupancy_alarm_1 (bit 0) + occupancy_alarm_2 (bit 1).
// iLightsIn HSSA18-Z-MID.
constexpr IasAlarmLabel kLbl_OccAlarm1   { "occupancy_alarm_1", 0 };
constexpr IasAlarmLabel kLbl_OccAlarm2   { "occupancy_alarm_2", 1 };
constexpr IasAlarmLabel kLbl_WaterLeak   { "water_leak",      0 };
// z2m m.iasZoneAlarm({zoneType:"water_leak", zoneAttributes:["alarm_1","alarm_2",…]})
// sets `bothAlarms`, splitting the alarm into two keys: `water_leak_alarm_1`
// (zoneStatus bit 0) and `water_leak_alarm_2` (bit 1). Distinct from the
// single-alarm `kFzIasWaterLeakAlarm` above (bare `water_leak`). BlitzWolf
// BW-IS9.
constexpr IasAlarmLabel kLbl_WaterLeak1  { "water_leak_alarm_1", 0 };
constexpr IasAlarmLabel kLbl_WaterLeak2  { "water_leak_alarm_2", 1 };
constexpr IasAlarmLabel kLbl_Smoke       { "smoke",           0 };
constexpr IasAlarmLabel kLbl_Co          { "carbon_monoxide", 0 };
constexpr IasAlarmLabel kLbl_Vibration   { "vibration",       0 };
constexpr IasAlarmLabel kLbl_Vibration2  { "vibration",       1 };  // z2m fz.ias_occupancy_alarm_2 (Bitron AV2010/33)
constexpr IasAlarmLabel kLbl_Rain        { "rain",            0 };  // eWeLink WS01 rainfall
constexpr IasAlarmLabel kLbl_Gas         { "gas",             0 };  // z2m fz.ias_gas_alarm_1
constexpr IasAlarmLabel kLbl_Gas2        { "gas",             1 };  // z2m fz.ias_gas_alarm_2
// z2m m.iasZoneAlarm({zoneType: "alarm"}) publishes the single key `alarm`
// (both alarm_1/alarm_2 collapse onto it). Used by generic sirens (adeo
// LDSENK06). bit 0 → `alarm`.
constexpr IasAlarmLabel kLbl_Alarm       { "alarm",           0 };
// z2m fz.ias_sos_alarm_2: SOS / panic button reports on zoneStatus bit 1,
// published as `sos` (Feibit SEB01ZB SOS button).
constexpr IasAlarmLabel kLbl_Sos2        { "sos",             1 };
// z2m m.iasZoneAlarm({zoneType:"sos", zoneAttributes:["alarm_1", …]}):
// `sos` from bit 0 (Owon PB206).
constexpr IasAlarmLabel kLbl_Sos         { "sos",             0 };
// zoneType "contact", zoneAttributes ["alarm_1"] only (Sonoff SNZT-04P,
// whose tamper is 0xFC11 attribute 0x2000).
constexpr IasAlarmLabel kLbl_ContactOnly { "contact",         0, true, true };
// zoneType "contact", zoneAttributes ["alarm_2"] only: `contact` = !bit1 (OWON SLC631).
constexpr IasAlarmLabel kLbl_Contact2Only { "contact",        1, true, true };
// zoneType "occupancy", zoneAttributes ["alarm_1"] only (HOBEIAN ZG-204Z).
constexpr IasAlarmLabel kLbl_MotionOnly  { "occupancy",       0, false, true };
// zoneType "water_leak", zoneAttributes ["alarm_1"] only (Ensystec Leak-Protect).
constexpr IasAlarmLabel kLbl_WaterLeakOnly { "water_leak",    0, false, true };
// zoneType "alarm", zoneAttributes ["alarm_1"] only (AduroSmart 81868).
constexpr IasAlarmLabel kLbl_AlarmOnly   { "alarm",           0, false, true };
// z2m lumi_smoke: `test` = zoneStatus bit 1 (test mode), next to the
// smoke alarm (Xiaomi JTYJ-GD-01LM/BW).
constexpr IasAlarmLabel kLbl_Test        { "test",            1 };
// zoneType "pressure", zoneAttributes ["alarm_1", "battery_low"] (Tuya C3007 pressure pad, W6-T7c2).
constexpr IasAlarmLabel kLbl_Pressure    { "pressure",        0, false, false, true };
// z2m m.iasZoneAlarm({zoneType, zoneAttributes: ["alarm_1", "battery_low"]}) (SONOFF SNZB-04 / 04P / 04PR2 / 03 / 05P):
// the alarm key and battery_low, no tamper, from the status change notification AND a zoneStatus report / read response.
constexpr IasAlarmLabel kLbl_ZoneContact   { "contact",    0, true,  false, true };   // contact = !bit 0
constexpr IasAlarmLabel kLbl_ZoneOccupancy { "occupancy",  0, false, false, true };
constexpr IasAlarmLabel kLbl_ZoneWaterLeak { "water_leak", 0, false, false, true };
// z2m m.iasZoneAlarm({zoneType: "gas", zoneAttributes: ["alarm_1", "alarm_2", "tamper", "battery_low"]}) (Tuya SM0212): bothAlarms
// splits the alarm into gas_alarm_1 (bit 0) and gas_alarm_2 (bit 1), neither inverted; each converter also publishes tamper + battery_low.
constexpr IasAlarmLabel kLbl_ZoneGas1      { "gas_alarm_1", 0 };
constexpr IasAlarmLabel kLbl_ZoneGas2      { "gas_alarm_2", 1 };
// zoneAttributes ["alarm_1", "tamper"] (Tuya TS0205): smoke (bit 0) + tamper, no battery_low.
constexpr IasAlarmLabel kLbl_ZoneSmokeTamper { "smoke",    0, false, false, false, true };

}  // namespace

#define ZHC_IAS_TYPED_CVT(name, cfg_ptr)                                   \
    extern const FzConverter name{                                         \
        .family            = FrameFamily::Zcl,                             \
        .cluster           = "ssIasZone",                                  \
        .type_mask         = type_bit(MessageType::Command),               \
        .command_id        = 0x00,                                         \
        .attr_id           = WILDCARD_ATTR_ID,                             \
        .endpoint          = WILDCARD_ENDPOINT,                            \
        .frame_flags_mask  = 0,                                            \
        .frame_flags_value = 0,                                            \
        .direction         = Direction::ServerToClient,                   \
        .fn                = { .zcl_fn = fz_ias_typed },                   \
        .user_config       = cfg_ptr,                                      \
    }

ZHC_IAS_TYPED_CVT(kFzIasContactAlarm,   &kLbl_Contact);
ZHC_IAS_TYPED_CVT(kFzIasContactAlarmNI, &kLbl_ContactNI);
ZHC_IAS_TYPED_CVT(kFzIasContactAlarm1,  &kLbl_Contact1);
ZHC_IAS_TYPED_CVT(kFzIasContactAlarm2,  &kLbl_Contact2);
ZHC_IAS_TYPED_CVT(kFzIasMotionAlarm,    &kLbl_Motion);
ZHC_IAS_TYPED_CVT(kFzIasMotionAlarm2,   &kLbl_Motion2);
ZHC_IAS_TYPED_CVT(kFzIasOccupancyAlarm1, &kLbl_OccAlarm1);
ZHC_IAS_TYPED_CVT(kFzIasOccupancyAlarm2, &kLbl_OccAlarm2);
ZHC_IAS_TYPED_CVT(kFzIasWaterLeakAlarm, &kLbl_WaterLeak);
ZHC_IAS_TYPED_CVT(kFzIasWaterLeakAlarm1, &kLbl_WaterLeak1);
ZHC_IAS_TYPED_CVT(kFzIasWaterLeakAlarm2, &kLbl_WaterLeak2);
ZHC_IAS_TYPED_CVT(kFzIasSmokeAlarm,     &kLbl_Smoke);
ZHC_IAS_TYPED_CVT(kFzIasCoAlarm,        &kLbl_Co);
ZHC_IAS_TYPED_CVT(kFzIasVibrationAlarm, &kLbl_Vibration);
ZHC_IAS_TYPED_CVT(kFzIasVibrationAlarm2, &kLbl_Vibration2);
ZHC_IAS_TYPED_CVT(kFzIasRainAlarm,      &kLbl_Rain);
ZHC_IAS_TYPED_CVT(kFzIasGasAlarm,       &kLbl_Gas);
ZHC_IAS_TYPED_CVT(kFzIasGasAlarm2,      &kLbl_Gas2);
ZHC_IAS_TYPED_CVT(kFzIasGenericAlarm,   &kLbl_Alarm);
ZHC_IAS_TYPED_CVT(kFzIasSosAlarm2,      &kLbl_Sos2);
ZHC_IAS_TYPED_CVT(kFzIasSosAlarm,       &kLbl_Sos);
ZHC_IAS_TYPED_CVT(kFzIasContactAlarmOnly, &kLbl_ContactOnly);
ZHC_IAS_TYPED_CVT(kFzIasContactAlarm2Only, &kLbl_Contact2Only);
ZHC_IAS_TYPED_CVT(kFzIasMotionAlarmOnly,  &kLbl_MotionOnly);
ZHC_IAS_TYPED_CVT(kFzIasWaterLeakAlarmOnly, &kLbl_WaterLeakOnly);
ZHC_IAS_TYPED_CVT(kFzIasGenericAlarmOnly, &kLbl_AlarmOnly);
ZHC_IAS_TYPED_CVT(kFzIasTestBit,        &kLbl_Test);
ZHC_IAS_TYPED_CVT(kFzIasPressureAlarm,  &kLbl_Pressure);   // declared in _generic/ias_extra.hpp

// modernExtend.ts:1964: type ["commandStatusChangeNotification", "attributeReport", "readResponse"]. A Default /
// Write / Configure Reporting Response on the cluster is none of those (herdsman parses them as foundation
// commands), and any other cluster command (zone enroll request) is not the converter's: fz_ias_typed checks the id.
#define ZHC_IAS_ZONE_ALARM_CVT(name, cfg_ptr)                              \
    extern const FzConverter name{                                         \
        .family            = FrameFamily::Zcl,                             \
        .cluster           = "ssIasZone",                                  \
        .type_mask         = type_bit(MessageType::Command) |              \
                             type_bit(MessageType::AttributeReport) |      \
                             type_bit(MessageType::ReadResponse),          \
        .command_id        = WILDCARD_CMD_ID,                              \
        .attr_id           = WILDCARD_ATTR_ID,                             \
        .endpoint          = WILDCARD_ENDPOINT,                            \
        .frame_flags_mask  = 0,                                            \
        .frame_flags_value = 0,                                            \
        .direction         = Direction::ServerToClient,                    \
        .fn                = { .zcl_fn = fz_ias_typed },                   \
        .user_config       = cfg_ptr,                                      \
    }
ZHC_IAS_ZONE_ALARM_CVT(kFzIasZoneAlarmContact,   &kLbl_ZoneContact);
ZHC_IAS_ZONE_ALARM_CVT(kFzIasZoneAlarmOccupancy, &kLbl_ZoneOccupancy);
ZHC_IAS_ZONE_ALARM_CVT(kFzIasZoneAlarmWaterLeak, &kLbl_ZoneWaterLeak);
ZHC_IAS_ZONE_ALARM_CVT(kFzIasZoneAlarmGas1,        &kLbl_ZoneGas1);
ZHC_IAS_ZONE_ALARM_CVT(kFzIasZoneAlarmGas2,        &kLbl_ZoneGas2);
ZHC_IAS_ZONE_ALARM_CVT(kFzIasZoneAlarmSmokeTamper, &kLbl_ZoneSmokeTamper);
// zoneType "contact", zoneAttributes ["alarm_1", "tamper", "battery_low"] / fz.ias_contact_alarm_1 + _report (Tuya TS0203, SNTZ007):
// contact = !bit 0, tamper, battery_low — the label of kFzIasContactAlarm on all three frame types.
ZHC_IAS_ZONE_ALARM_CVT(kFzIasZoneAlarmContactTB,   &kLbl_Contact);
#undef ZHC_IAS_ZONE_ALARM_CVT

// ── ssIasAce arm / panic command decoders ───────────────────────────
//
// Closes z2m fz.command_arm + fz.command_panic. Used by security
// keypads + key fobs (linkind ZS130000078, ZS130000178).
//
// commandArm   (cmd 0x00): u8 arm_mode, octstr code (u8 len + bytes),
//                          u8 zone_id. Emit `action` (lookup),
//                          `action_code`, `action_zone`.
// commandPanic (cmd 0x04): no body. Emit `action = "panic"`.

namespace {

constexpr const char* kArmModeLut[] = {
    "disarm",          // 0
    "arm_day_zones",   // 1
    "arm_night_zones", // 2
    "arm_all_zones",   // 3
    "exit_delay",      // 4
    "entry_delay",     // 5
    "not_ready",       // 6
    "in_alarm",        // 7
    "arming_stay",     // 8
    "arming_night",    // 9
    "arming_away",     // 10
};

bool fz_ias_ace_arm(const DecodedMessage& msg, const FzConverter&,
                     const PreparedDefinition&, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.raw_body.size() < 2) return false;
    const std::uint8_t arm_mode = msg.raw_body[0];
    const std::uint8_t code_len = msg.raw_body[1];
    if (msg.raw_body.size() < 2u + code_len + 1u) return false;

    Value a{}; a.type = ValueType::StringRef;
    a.str = arm_mode < (sizeof(kArmModeLut) / sizeof(kArmModeLut[0]))
            ? kArmModeLut[arm_mode] : "unknown";
    out.put("action", a);

    // PIN code: copy into the per-dispatch arena so the StringRef
    // remains valid through the merge. Cap at 16 chars to match the
    // longest realistic ZCL ssIasAce code length; failure to allocate
    // (arena full) drops the field rather than dangling. The previous
    // 3-slot static ring could be clobbered by a 4th panel within the
    // same dispatch.
    const std::size_t kCodeCap = 15;   // +1 NUL fits in alloc_str
    const std::size_t n = code_len < kCodeCap ? code_len : kCodeCap;
    if (const char* s =
            ctx.alloc_str(reinterpret_cast<const char*>(msg.raw_body.data() + 2), n)) {
        Value c{}; c.type = ValueType::StringRef; c.str = s;
        out.put("action_code", c);
    }

    Value z{}; z.type = ValueType::Uint;
    z.u = msg.raw_body[2 + code_len];
    out.put("action_zone", z);
    return true;
}

bool fz_ias_ace_panic(const DecodedMessage&, const FzConverter&,
                       const PreparedDefinition&, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value a{}; a.type = ValueType::StringRef; a.str = "panic";
    out.put("action", a);
    return true;
}

// commandArm variant that also surfaces the ZCL transaction sequence
// number. Mirrors z2m fz.command_arm_with_transaction, which wraps
// fz.command_arm and copies msg.meta.zclTransactionSequenceNumber into
// `action_transaction`. Used by Xfinity/Iris-family security keypads
// (UEI XHK1-UE/UEHK2AZ0, centralite, linkind) that expose the field.
bool fz_ias_ace_arm_with_transaction(const DecodedMessage& msg, const FzConverter& cv,
                                     const PreparedDefinition& def, RuntimeContext& ctx,
                                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!fz_ias_ace_arm(msg, cv, def, ctx, out)) return false;
    Value t{}; t.type = ValueType::Uint; t.u = msg.transaction_sequence;
    out.put("action_transaction", t);
    return true;
}

}  // namespace

extern const FzConverter kFzIasAceArm{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasAce",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x00,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_ias_ace_arm },
    .user_config       = nullptr,
};

extern const FzConverter kFzIasAceArmWithTransaction{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasAce",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x00,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_ias_ace_arm_with_transaction },
    .user_config       = nullptr,
};

extern const FzConverter kFzIasAcePanic{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasAce",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x04,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_ias_ace_panic },
    .user_config       = nullptr,
};

// ssIasAce commandEmergency (cmd 0x02). z2m fz.command_emergency
// equivalent — emits action="emergency". No body.
namespace {
bool fz_ias_ace_emergency(const DecodedMessage&, const FzConverter&,
                            const PreparedDefinition&, RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value a{}; a.type = ValueType::StringRef; a.str = "emergency";
    out.put("action", a);
    return true;
}
}  // namespace

extern const FzConverter kFzIasAceEmergency{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasAce",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x02,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_ias_ace_emergency },
    .user_config       = nullptr,
};

// ssIasWd commandStartWarning shorthand (cmd 0x00) — `kTzWarningSimple`.
// z2m tz.warning_simple writes a single u16 `warningmode` (0=stop /
// 1=burglar / 2=fire / 3=emergency / 4=police_panic / 5=fire_panic /
// 6=emergency_panic) plus zero strobe + zero duration. Accepts a
// StringRef matching the labels above OR a raw uint mode.
namespace {
constexpr struct { const char* label; std::uint8_t mode; } kWarnModeLut[] = {
    {"stop",            0}, {"OFF",             0},
    {"burglar",         1},
    {"fire",            2},
    {"emergency",       3}, {"alarm",           3}, {"ON",              3},
    {"police_panic",    4},
    {"fire_panic",      5},
    {"emergency_panic", 6},
};

bool tz_ias_wd_warning_simple(std::string_view key, const Value& input,
                                const TzConverter&,
                                const PreparedDefinition&,
                                RuntimeContext&,
                                std::span<std::uint8_t> out, std::size_t& n) {
    if (key != "alarm" && key != "warning_simple") return false;
    std::uint8_t mode = 0;
    if (input.type == ValueType::Bool) mode = input.b ? 3 : 0;
    else if (input.type == ValueType::Uint) mode = static_cast<std::uint8_t>(input.u);
    else if (input.type == ValueType::Int)  mode = static_cast<std::uint8_t>(input.i);
    else if (input.type == ValueType::StringRef && input.str) {
        bool found = false;
        for (const auto& e : kWarnModeLut) {
            if (std::strcmp(e.label, input.str) == 0) {
                mode = e.mode; found = true; break;
            }
        }
        if (!found) return false;
    } else return false;

    // Build startWarning frame. Body per ZCL spec:
    //   warningmode_strobe_sirenLevel (u8: bits 0-3=mode, 4=strobe, 6-7=siren_level)
    //   warningduration u16 LE (seconds; 0 = device default)
    //   strobeDutyCycle u8 (0-100) ; strobeLevel u8 (0-3)
    if (out.size() < 8) return false;
    out[0] = 0x01;                          // fc cluster-specific
    out[1] = 0x00;                          // tsn
    out[2] = 0x00;                          // cmd startWarning
    // info byte: mode in low nibble, level very_high (3) in high bits
    const std::uint8_t info = mode | (mode != 0 ? (3u << 6) | (1u << 4) : 0u);
    out[3] = info;
    out[4] = 0x00; out[5] = 0x00;           // duration u16
    out[6] = 0x00;                          // strobe duty
    out[7] = 0x00;                          // strobe level
    n = 8;
    return true;
}

bool tz_ias_wd_squawk(std::string_view key, const Value& input,
                       const TzConverter&,
                       const PreparedDefinition&,
                       RuntimeContext&,
                       std::span<std::uint8_t> out, std::size_t& n) {
    if (key != "squawk") return false;
    // z2m tz.squawk: the object {state (required), level = very_high, strobe = false}.
    if (input.type == ValueType::StringRef && input.str && input.str[0] == '{') {
        static constexpr const char* kLevels[] = {"low", "medium", "high", "very_high"};
        JsonSpan obj, f;
        char w[24];
        if (!json_parse(input.str, kTextMax + 1, obj) || obj.kind() != '{') return false;
        if (!json_member(obj, "state", f) || !json_string(f, w, sizeof w)) return false;
        unsigned st = std::strcmp(w, "system_is_armed") == 0 ? 0u : std::strcmp(w, "system_is_disarmed") == 0 ? 1u : 9u;
        if (st > 1) return false;
        unsigned lv = 3;
        if (json_member(obj, "level", f) && !json_is_null(f)) {
            if (!json_string(f, w, sizeof w)) return false;
            lv = 9;
            for (unsigned i = 0; i < 4; ++i) if (std::strcmp(w, kLevels[i]) == 0) lv = i;
            if (lv > 3) return false;
        }
        bool strobe = false;
        if (json_member(obj, "strobe", f) && !json_is_null(f) && !json_bool(f, strobe)) return false;
        if (out.size() < 4) return false;
        out[0] = 0x01; out[1] = 0x00; out[2] = 0x01;   // squawk (herdsman ssIasWd 0x01)
        out[3] = static_cast<std::uint8_t>(st | (strobe ? 1u << 4 : 0u) | (lv << 6));
        n = 4;
        return true;
    }
    // ZHAC shorthand: accept Bool (true=armed-squawk default high) or
    // StringRef "system_is_armed"/"system_is_disarmed". Squawk
    // info: state(0=armed/1=disarmed) | strobe<<4 | level<<6.
    std::uint8_t state = 0;
    if (input.type == ValueType::Bool) state = input.b ? 0 : 1;
    else if (input.type == ValueType::StringRef && input.str) {
        if (std::strcmp(input.str, "system_is_armed") == 0)    state = 0;
        else if (std::strcmp(input.str, "system_is_disarmed") == 0) state = 1;
        else return false;
    } else if (input.type == ValueType::Uint) state = static_cast<std::uint8_t>(input.u);
    else return false;

    if (out.size() < 4) return false;
    out[0] = 0x01;                          // fc cluster-specific
    out[1] = 0x00;                          // tsn
    out[2] = 0x01;                          // cmd squawk (herdsman ssIasWd 0x01)
    // info: state | (strobe=1)<<4 | (level=very_high=3)<<6
    out[3] = state | (1u << 4) | (3u << 6);
    n = 4;
    return true;
}
}  // namespace

extern const TzConverter kTzIasWdWarningSimple{
    .key         = "alarm",
    .cluster     = "ssIasWd",
    .cluster_id  = 0x0502,
    .command_id  = 0x00,
    .fn          = tz_ias_wd_warning_simple,
    .user_config = nullptr,
};

extern const TzConverter kTzIasWdSquawk{
    .key         = "squawk",
    .cluster     = "ssIasWd",
    .cluster_id  = 0x0502,
    .command_id  = 0x01,   // squawk
    .fn          = tz_ias_wd_squawk,
    .user_config = nullptr,
};

// ── ColorCtrl extras: enhanced_move_to_hue_and_saturation, color_loop_set ─

namespace {

bool fz_cmd_enhanced_move_to_hue_and_sat(const DecodedMessage& msg,
                                            const FzConverter&,
                                            const PreparedDefinition&,
                                            RuntimeContext&,
                                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Body: enhancehue u16le + saturation u8 + transtime u16le.
    const std::size_t off = msg.manufacturer_specific ? 5u : 3u;
    if (msg.raw_data.size() < off + 5) return false;
    const std::uint16_t enh =
        static_cast<std::uint16_t>(msg.raw_data[off]) |
        (static_cast<std::uint16_t>(msg.raw_data[off + 1]) << 8);
    const std::uint8_t sat = msg.raw_data[off + 2];
    const std::uint16_t tt =
        static_cast<std::uint16_t>(msg.raw_data[off + 3]) |
        (static_cast<std::uint16_t>(msg.raw_data[off + 4]) << 8);

    Value a{}; a.type = ValueType::StringRef;
    a.str = "enhanced_move_to_hue_and_saturation";
    out.put("action", a);

    Value e{}; e.type = ValueType::Uint; e.u = enh;
    out.put("action_enhanced_hue", e);

    Value h{}; h.type = ValueType::Uint;
    h.u = static_cast<std::uint32_t>(
        (static_cast<std::uint64_t>(enh) * 360u) / 65535u);
    out.put("action_hue", h);

    Value s{}; s.type = ValueType::Uint; s.u = sat;
    out.put("action_saturation", s);

    Value t{}; t.type = ValueType::Float;
    t.f = static_cast<float>(tt) / 10.0f;
    out.put("action_transition_time", t);
    return true;
}

constexpr const char* kColorLoopSetActionLut[] = {
    "deactivate",                                  // 0
    "activate_from_color_loop_start_enhanced_hue", // 1
    "activate_from_enhanced_current_hue",          // 2
};

bool fz_cmd_color_loop_set(const DecodedMessage& msg, const FzConverter&,
                             const PreparedDefinition&, RuntimeContext&,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Body: updateflags u8 + action u8 + direction u8 + time u16le +
    //       startHue u16le. z2m command_color_loop_set: action is always
    //       "color_loop_set"; the loop action word goes to action_action
    //       (W6-T7a; it used to be the action itself).
    const std::size_t off = msg.manufacturer_specific ? 5u : 3u;
    if (msg.raw_data.size() < off + 1) return false;
    Value cls{}; cls.type = ValueType::StringRef; cls.str = "color_loop_set";
    out.put("action", cls);
    const std::uint8_t flags = msg.raw_data[off];
    // z2m: action_update_flags {action, direction, time, start_hue} = bits 0..3, an object (JSON text, C10).
    // Bounded: four booleans fit the buffer; .bss (no initialiser) per json_text.hpp.
    static char flags_json[80];
    auto tf = [](bool b) { return b ? "true" : "false"; };
    std::snprintf(flags_json, sizeof flags_json, "%c{\"action\":%s,\"direction\":%s,\"time\":%s,\"start_hue\":%s}",
                  ::zhc::kJsonTextMark, tf(flags & 0x01), tf(flags & 0x02), tf(flags & 0x04), tf(flags & 0x08));
    Value f{}; f.type = ValueType::StringRef; f.str = flags_json;
    out.put("action_update_flags", f);

    if (msg.raw_data.size() >= off + 2) {
        const std::uint8_t act = msg.raw_data[off + 1];
        if (act < (sizeof(kColorLoopSetActionLut)/sizeof(kColorLoopSetActionLut[0]))) {
            Value a{}; a.type = ValueType::StringRef; a.str = kColorLoopSetActionLut[act];
            out.put("action_action", a);
        }
    }
    if (msg.raw_data.size() >= off + 3) {
        Value d{}; d.type = ValueType::StringRef;
        d.str = msg.raw_data[off + 2] == 0 ? "decrement" : "increment";
        out.put("action_direction", d);
    }
    if (msg.raw_data.size() >= off + 5) {
        Value t{}; t.type = ValueType::Uint;
        t.u = static_cast<std::uint16_t>(msg.raw_data[off + 3] | (msg.raw_data[off + 4] << 8));
        out.put("action_time", t);
    }
    if (msg.raw_data.size() >= off + 7) {
        Value h{}; h.type = ValueType::Uint;
        h.u = static_cast<std::uint16_t>(msg.raw_data[off + 5] | (msg.raw_data[off + 6] << 8));
        out.put("action_start_hue", h);
    }
    return true;
}

bool fz_tint_scene(const DecodedMessage& msg, const FzConverter&,
                     const PreparedDefinition&, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // genBasic.write of attr 0x4005 — z2m emits action = "scene_<n>".
    // The foundation Write parser leaves the records in raw_body (W6-T7a): walk them
    // (attr u16, type u8, 1- or 2-byte integer value) when the payload has no "16389".
    std::uint64_t scene = 0;
    bool found = false;
    if (const Value* v = msg.payload.find("16389"); v && v->type == ValueType::Uint) {
        scene = v->u;
        found = true;
    }
    const auto b = msg.raw_body;
    for (std::size_t i = 0; !found && i + 3 <= b.size();) {
        const std::uint16_t attr = static_cast<std::uint16_t>(b[i] | (b[i + 1] << 8));
        const std::uint8_t t = b[i + 2];
        std::size_t len = 0;
        if (t == 0x08 || t == 0x10 || t == 0x18 || t == 0x20 || t == 0x28 || t == 0x30) len = 1;
        else if (t == 0x09 || t == 0x19 || t == 0x21 || t == 0x29 || t == 0x31) len = 2;
        if (len == 0 || i + 3 + len > b.size()) break;
        if (attr == 0x4005) {
            scene = len == 1 ? b[i + 3] : static_cast<std::uint64_t>(b[i + 3] | (b[i + 4] << 8));
            found = true;
        }
        i += 3 + len;
    }
    if (!found) return false;
    char tmp[24];
    const int n = std::snprintf(tmp, sizeof(tmp), "scene_%u",
                                  static_cast<unsigned>(scene));
    if (n <= 0) return false;
    const std::size_t slen =
        static_cast<std::size_t>(n) >= sizeof(tmp) ? sizeof(tmp) - 1
                                                    : static_cast<std::size_t>(n);
    const char* s = ctx.alloc_str(tmp, slen);
    if (!s) return false;
    Value a{}; a.type = ValueType::StringRef; a.str = s;
    out.put("action", a);
    return true;
}

}  // namespace

extern const FzConverter kFzCommandEnhancedMoveToHueAndSat{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x43,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_enhanced_move_to_hue_and_sat> },
    .user_config       = nullptr,
};

extern const FzConverter kFzCommandColorLoopSet{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x44,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_color_loop_set> },
    .user_config       = nullptr,
};

// genBasic write of attr 0x4005 (16389) — Tint scene picker. z2m
// `fz.tint_scene` equivalent. Emits action = "scene_<n>".
extern const FzConverter kFzTintScene{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::Write),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_tint_scene },
    .user_config       = nullptr,
};

#undef ZHC_IAS_TYPED_CVT

// ── power_on_behavior (genOnOff attr 0x4003) ─────────────────────────

namespace {

bool fz_pob1(const DecodedMessage& msg, const FzConverter&,
              const PreparedDefinition&, RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Attr id 0x4003 = 16387 — payload key formatted as decimal.
    const Value* v = msg.payload.find("16387");
    if (!v || v->type != ValueType::Uint) return false;
    const char* label = nullptr;
    switch (v->u) {
        case 0:   label = "off";      break;
        case 1:   label = "on";       break;
        case 2:   label = "toggle";   break;
        case 255: label = "previous"; break;
        default:  return false;
    }
    Value o{}; o.type = ValueType::StringRef; o.str = label;
    out.put("power_on_behavior", o);
    return true;
}

bool tz_pob1(std::string_view key, const Value& input, const TzConverter&,
              const PreparedDefinition&, RuntimeContext&,
              std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    if (key != "power_on_behavior") return false;

    std::uint8_t val = 0xFF;
    if (input.type == ValueType::StringRef && input.str) {
        if (std::strcmp(input.str, "off")      == 0) val = 0;
        else if (std::strcmp(input.str, "on")  == 0) val = 1;
        else if (std::strcmp(input.str, "toggle")   == 0) val = 2;
        else if (std::strcmp(input.str, "previous") == 0) val = 0xFF;
        else return false;
    } else if (input.type == ValueType::Uint) {
        // SPA's device.attr.set path forwards an int32 — accept 0/1/2/255.
        val = static_cast<std::uint8_t>(input.u == 0xFF || input.u <= 2 ? input.u : 0xFF);
        if (val != 0 && val != 1 && val != 2 && val != 0xFF) return false;
    } else {
        return false;
    }

    if (out_frame.size() < 8) return false;
    // ZCL writeAttributes: FC=0x10 (profile-wide, disable-default-response
    // off). TSN fill-in by adapter. CmdID=0x02.
    // Body: attrId LE (2), dataType u8, value u8.
    out_frame[0] = 0x10; out_frame[1] = 0; out_frame[2] = 0x02;
    out_frame[3] = 0x03; out_frame[4] = 0x40;     // attr 0x4003 LE
    out_frame[5] = 0x30;                          // dataType enum8
    out_frame[6] = val;
    out_size = 7;
    return true;
}

}  // namespace

extern const FzConverter kFzPowerOnBehavior1{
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
    .fn                = { .zcl_fn = fz_pob1 },
    .user_config       = nullptr,
};

extern const TzConverter kTzPowerOnBehavior1{
    .key         = "power_on_behavior",
    .cluster     = "genOnOff",
    .cluster_id  = 0x0006,
    .command_id  = 0x02,        // Write Attributes
    .fn          = tz_pob1,
    .user_config = nullptr,
};

// ── genOnOff onWithTimedOff (cmd 0x42) — countdown setter ────────────
//
// z2m-source: lib/tuya.ts tuyaTz.on_off_countdown.
// Body per ZCL spec: ctrlbits(1) + ontime(2 LE) + offwaittime(2 LE).
// z2m mirrors `ontime` into `offwaittime` per Tuya doc.

namespace {

bool tz_on_with_timed_off(std::string_view key, const Value& input,
                            const TzConverter&,
                            const PreparedDefinition&, RuntimeContext&,
                            std::span<std::uint8_t> out_frame,
                            std::size_t& out_size) {
    out_size = 0;
    if (key != "countdown") return false;

    // Range 0..43200s (12h). 0 cancels a running countdown.
    std::uint32_t seconds = 0;
    if (input.type == ValueType::Uint) {
        seconds = static_cast<std::uint32_t>(input.u);
    } else if (input.type == ValueType::Int) {
        if (input.i < 0) return false;
        seconds = static_cast<std::uint32_t>(input.i);
    } else {
        return false;
    }
    if (seconds > 43200) return false;

    if (out_frame.size() < 8) return false;
    // FC=0x11 (cluster-specific cmd + disable-default-response). TSN
    // patched by adapter. CmdID=0x42.
    const std::uint16_t t = static_cast<std::uint16_t>(seconds);
    out_frame[0] = 0x11;
    out_frame[1] = 0;
    out_frame[2] = 0x42;
    out_frame[3] = 0x00;                                   // ctrlbits
    out_frame[4] = static_cast<std::uint8_t>(t & 0xFF);    // ontime LE
    out_frame[5] = static_cast<std::uint8_t>((t >> 8) & 0xFF);
    out_frame[6] = static_cast<std::uint8_t>(t & 0xFF);    // offwaittime LE
    out_frame[7] = static_cast<std::uint8_t>((t >> 8) & 0xFF);
    out_size = 8;
    return true;
}

}  // namespace

extern const TzConverter kTzOnWithTimedOff{
    .key         = "countdown",
    .cluster     = "genOnOff",
    .cluster_id  = 0x0006,
    .command_id  = 0x42,        // onWithTimedOff
    .fn          = tz_on_with_timed_off,
    .user_config = nullptr,
};

namespace {
constexpr ZclAttrRow kOnOffCountdownRows[] = { {0x4001, "countdown"}, {0x4002, "countdown"} };
constexpr ZclAttrMap kOnOffCountdownMap{ kOnOffCountdownRows, 2 };
}  // namespace

extern const FzConverter kFzOnOffCountdown = zcl_attr_fz("genOnOff", &kOnOffCountdownMap);

namespace {
// The first matching label wins on write, the first matching value on read.
constexpr ZclWriteLookup kAcLouver[] = {
    {"fully_closed", 1}, {"fully_open", 2}, {"quarter_open", 3}, {"half_open", 4},
    {"three_quarters_open", 5}, {"fully_closed", 0} };
constexpr ZclAttrRow kAcLouverRows[] = { {0x0045, "ac_louver_position", 1, kAcLouver, 6} };
constexpr ZclAttrMap kAcLouverMap{ kAcLouverRows, 1 };
constexpr ZclWriteSpec kAcLouverSpec{"ac_louver_position", 0x0045, 0x30, 0, kAcLouver, 6, kZclWriteGetKey};
}  // namespace

extern const FzConverter kFzAcLouverPosition = zcl_attr_fz("hvacThermostat", &kAcLouverMap);
extern const TzConverter kTzAcLouverPosition = zcl_write_tz("hvacThermostat", 0x0201, &kAcLouverSpec);

// ── eWeLink action (SNZB-01 family) ──────────────────────────────────

namespace {

// z2m fz.ewelink_action (fromZigbee.ts:1974): commandToggle (0x02) -> single, commandOn (0x01) -> double,
// commandOff (0x00) -> long. SNZB-01 / SNZB-01P and Develco SBTZB-110. (Was 0x00 double, 0x01 single, 0x02 long.)
bool fz_ewelink_action(const DecodedMessage& msg, const FzConverter&,
                        const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const char* label = nullptr;
    switch (msg.command_id) {
        case 0x00: label = "long";   break;
        case 0x01: label = "double"; break;
        case 0x02: label = "single"; break;
        default:   return false;
    }
    return emit_action(label, out);
}

}  // namespace

extern const FzConverter kFzEwelinkAction{
    .family            = FrameFamily::Zcl,
    .no_action_group   = true,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_ewelink_action },
    .user_config       = nullptr,
};

// ── IKEA TRADFRI arrow buttons (genScenes custom cmds 0x07/0x08/0x09) ─

namespace {

bool fz_ikea_arrow_click(const DecodedMessage& msg, const FzConverter&,
                           const PreparedDefinition&, RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 2) return false;
    const std::uint16_t v = static_cast<std::uint16_t>(msg.raw_data[off]) |
                             (static_cast<std::uint16_t>(msg.raw_data[off + 1]) << 8);
    if (v == 2) return false;   // spurious on toggle hold
    const char* label = (v == 257) ? "arrow_left_click" : "arrow_right_click";
    return emit_action(label, out);
}

bool fz_ikea_arrow_hold(const DecodedMessage& msg, const FzConverter&,
                          const PreparedDefinition&, RuntimeContext&,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 2) return false;
    const std::uint16_t v = static_cast<std::uint16_t>(msg.raw_data[off]) |
                             (static_cast<std::uint16_t>(msg.raw_data[off + 1]) << 8);
    const char* label = (v == 3329) ? "arrow_left_hold" : "arrow_right_hold";
    return emit_action(label, out);
}

bool fz_ikea_arrow_release(const DecodedMessage& msg, const FzConverter&,
                             const PreparedDefinition&, RuntimeContext&,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    emit_action("arrow_release", out);
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() >= off + 2) {
        const std::uint16_t ms = static_cast<std::uint16_t>(msg.raw_data[off]) |
                                  (static_cast<std::uint16_t>(msg.raw_data[off + 1]) << 8);
        Value dur{}; dur.type = ValueType::Float; dur.f = static_cast<float>(ms) / 1000.0f;
        out.put("action_duration", dur);
    }
    return true;
}

}  // namespace

extern const FzConverter kFzIkeaArrowClick{
    .family            = FrameFamily::Zcl,
    .no_action_group   = true,
    .cluster           = "genScenes",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x07,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_ikea_arrow_click },
    .user_config       = nullptr,
};

extern const FzConverter kFzIkeaArrowHold{
    .family            = FrameFamily::Zcl,
    .no_action_group   = true,
    .cluster           = "genScenes",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x08,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_ikea_arrow_hold },
    .user_config       = nullptr,
};

extern const FzConverter kFzIkeaArrowRelease{
    .family            = FrameFamily::Zcl,
    .no_action_group   = true,
    .cluster           = "genScenes",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x09,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_ikea_arrow_release },
    .user_config       = nullptr,
};

// ── lightingColorCtrl StepColorTemperature (cmd 0x4C) ───────────────

namespace {

bool fz_cmd_step_color_temp(const DecodedMessage& msg, const FzConverter&,
                              const PreparedDefinition&, RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Payload: step_mode u8, step_size u16 LE, transition_time u16 LE,
    // (then min/max mireds we ignore). Some firmware omits the min/max
    // tail — guard accordingly.
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 5) return false;
    const std::uint8_t  mode = msg.raw_data[off];
    const std::uint16_t size = static_cast<std::uint16_t>(msg.raw_data[off + 1]) |
                                (static_cast<std::uint16_t>(msg.raw_data[off + 2]) << 8);
    const std::uint16_t tt   = static_cast<std::uint16_t>(msg.raw_data[off + 3]) |
                                (static_cast<std::uint16_t>(msg.raw_data[off + 4]) << 8);

    const char* label = (mode == 0x01) ? "color_temperature_step_up"
                       : (mode == 0x03) ? "color_temperature_step_down"
                                          : nullptr;
    if (!label) return false;

    emit_action(label, out);

    Value sz{}; sz.type = ValueType::Uint; sz.u = size;
    out.put("action_step_size", sz);
    // z2m: action_color_temperature_delta = up ? stepsize : -stepsize (W6-T7c2).
    Value dl{}; dl.type = ValueType::Int; dl.i = mode == 0x01 ? size : -static_cast<std::int64_t>(size);
    out.put("action_color_temperature_delta", dl);

    Value tf{}; tf.type = ValueType::Float; tf.f = static_cast<float>(tt) / 10.0f;
    out.put("action_transition_time", tf);
    return true;
}

}  // namespace

extern const FzConverter kFzCommandStepColorTemp{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x4C,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_step_color_temp> },
    .user_config       = nullptr,
};

// The three z2m converters that read the same frame as a fz.command_* but never call hasAlreadyProcessedMessage, so a repeated
// transaction number publishes again there: eglo99099_command_on (eglo.ts:19-30), eglo99099_color_temp_step (eglo.ts:112-125) and
// tint404011_move_to_color_temp (muller_licht.ts:28). Same decoders as kFzCommandOn / kFzCommandStepColorTemp /
// kFzCommandMoveToColorTemp, without tsn_deduped (Eglo 99099, Müller Licht MLI-404011).
extern const FzConverter kFzCommandOnNoDedupe{
    .family            = FrameFamily::Zcl,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x01,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_cmd_on },
    .user_config       = nullptr,
};
extern const FzConverter kFzCommandStepColorTempNoDedupe{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x4C,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_cmd_step_color_temp },
    .user_config       = nullptr,
};
extern const FzConverter kFzCommandMoveToColorTempNoDedupe{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x0A,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_cmd_move_to_color_temp },
    .user_config       = nullptr,
};

// ── Philips Hue dimmer (manuSpecificPhilips 0xFC00 cmd 0x00) ──────────

namespace {

bool fz_hue_dimmer_notification(const DecodedMessage& msg, const FzConverter&,
                                   const PreparedDefinition&, RuntimeContext&,
                                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Payload after 5-byte manu-specific ZCL header:
    //   [0]      button  u8  (1 on, 2 up, 3 down, 4 off)
    //   [1..3]   unknown u24 (skipped)
    //   [4]      type    u8  (0 press, 1 hold, 2 press_release,
    //                          3 hold_release)
    //   [5]      unknown u8, [6] time u8, [7] unknown u8
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 5) return false;
    const std::uint8_t button = msg.raw_data[off];
    const std::uint8_t type   = msg.raw_data[off + 4];
    if (button < 1 || button > 4 || type > 3) return false;

    // 4 buttons × 4 types = 16 stable string literals.
    static constexpr const char* kLabels[4][4] = {
        { "on_press",   "on_hold",   "on_press_release",   "on_hold_release"   },
        { "up_press",   "up_hold",   "up_press_release",   "up_hold_release"   },
        { "down_press", "down_hold", "down_press_release", "down_hold_release" },
        { "off_press",  "off_hold",  "off_press_release",  "off_hold_release"  },
    };
    return emit_action(kLabels[button - 1][type], out);
}

}  // namespace

extern const FzConverter kFzHueDimmerNotification{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificPhilips",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x00,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_hue_dimmer_notification },
    .user_config       = nullptr,
};

// ── genScenes Recall (cmd 0x05) ──────────────────────────────────────

namespace {

bool fz_cmd_recall(const DecodedMessage& msg, const FzConverter&,
                    const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Payload: group u16 LE, scene u8.
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 3) return false;
    const std::uint8_t scene = msg.raw_data[off + 2];
    // Stable literals for 0..15 (typical scene ID range). Out-of-band
    // scenes fall through without emitting — this is rare in practice.
    static constexpr const char* kLabels[16] = {
        "recall_0",  "recall_1",  "recall_2",  "recall_3",
        "recall_4",  "recall_5",  "recall_6",  "recall_7",
        "recall_8",  "recall_9",  "recall_10", "recall_11",
        "recall_12", "recall_13", "recall_14", "recall_15",
    };
    if (scene >= 16) return false;
    return emit_action(kLabels[scene], out);
}

}  // namespace

extern const FzConverter kFzCommandRecall{
    .family            = FrameFamily::Zcl,
    .cluster           = "genScenes",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x05,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_recall> },
    .user_config       = nullptr,
};

// genScenes commandStore (cmd 0x04). z2m fz.command_store equivalent —
// emits action="store_<scene>" from u16 group + u8 scene_id body.
namespace {

bool fz_cmd_store(const DecodedMessage& msg, const FzConverter&,
                    const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::size_t off = zcl_hdr_len(msg);
    if (msg.raw_data.size() < off + 3) return false;
    const std::uint8_t scene = msg.raw_data[off + 2];
    static constexpr const char* kLabels[16] = {
        "store_0",  "store_1",  "store_2",  "store_3",
        "store_4",  "store_5",  "store_6",  "store_7",
        "store_8",  "store_9",  "store_10", "store_11",
        "store_12", "store_13", "store_14", "store_15",
    };
    if (scene >= 16) return false;
    return emit_action(kLabels[scene], out);
}

}  // namespace

extern const FzConverter kFzCommandStore{
    .family            = FrameFamily::Zcl,
    .cluster           = "genScenes",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x04,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = tsn_deduped<fz_cmd_store> },
    .user_config       = nullptr,
};

// ── window covering (closuresWindowCovering 0x0102) ──────────────────

namespace {

bool tz_cover_state(std::string_view key, const Value& input,
                     const TzConverter&, const PreparedDefinition&,
                     RuntimeContext&, std::span<std::uint8_t> out_frame,
                     std::size_t& out_size) {
    if (key != "state") return false;

    std::uint8_t cmd = 0xFF;
    if (input.type == ValueType::StringRef && input.str) {
        // Case-insensitive match — z2m sends uppercase OPEN/CLOSE/STOP.
        auto ieq = [](const char* s, const char* target) {
            while (*s && *target) {
                char a = *s, b = *target;
                if (a >= 'a' && a <= 'z') a -= 32;
                if (b >= 'a' && b <= 'z') b -= 32;
                if (a != b) return false;
                ++s; ++target;
            }
            return *s == 0 && *target == 0;
        };
        // z2m tz.cover_state lookup: open / close / stop, and on → upOpen, off → downClose (C3 m-1).
        if      (ieq(input.str, "OPEN") || ieq(input.str, "ON"))   cmd = 0x00;
        else if (ieq(input.str, "CLOSE") || ieq(input.str, "OFF")) cmd = 0x01;
        else if (ieq(input.str, "STOP"))  cmd = 0x02;
        else return false;
    } else if (input.type == ValueType::Uint) {
        // SPA path: 0=OPEN, 1=CLOSE, 2=STOP — matches the underlying
        // ZCL cluster-specific command IDs.
        if      (input.u == 0) cmd = 0x00;
        else if (input.u == 1) cmd = 0x01;
        else if (input.u == 2) cmd = 0x02;
        else return false;
    } else {
        return false;
    }

    // FC = 0x11 (cluster-specific + disable default response), TSN
    // placeholder, cmd, no payload.
    if (out_frame.size() < 3) return false;
    out_frame[0] = 0x11; out_frame[1] = 0; out_frame[2] = cmd;
    out_size = 3;
    return true;
}

// A non-null user_config flips the percentage (z2m tz.cover_position_tilt without
// meta.coverInverted sends 100 - value): kTzCoverPositionZ2m / kTzCoverTiltZ2m.
bool tz_cover_lift(std::string_view key, const Value& input,
                    const TzConverter& self, const PreparedDefinition&,
                    RuntimeContext&, std::span<std::uint8_t> out_frame,
                    std::size_t& out_size) {
    if (key != "position") return false;
    // z2m tz.cover_position_tilt: assertNumber, 100 - value unless coverInverted; herdsman takes the percentage
    // 0..100 and writes the uint8 cut toward zero (97.75 → 97) (W6-H3 fix 3: a fraction was refused).
    double v = 0;
    if (input.type == ValueType::Uint) v = static_cast<double>(input.u);
    else if (input.type == ValueType::Int) v = static_cast<double>(input.i);
    else if (input.type == ValueType::Float) v = input.f;
    else return false;
    const double pct = self.user_config ? 100 - v : v;
    if (!(pct >= 0 && pct <= 100)) return false;

    if (out_frame.size() < 4) return false;
    out_frame[0] = 0x11; out_frame[1] = 0; out_frame[2] = 0x05;
    out_frame[3] = static_cast<std::uint8_t>(pct);
    out_size = 4;
    return true;
}

// closuresWindowCovering cmd 0x08 (goToTiltPercentage). z2m
// tz.cover_position_tilt equivalent — accepts `tilt` (Uint/Int 0..100).
bool tz_cover_tilt(std::string_view key, const Value& input,
                    const TzConverter& self, const PreparedDefinition&,
                    RuntimeContext&, std::span<std::uint8_t> out_frame,
                    std::size_t& out_size) {
    if (key != "tilt") return false;
    // z2m tz.cover_position_tilt: assertNumber, 100 - value unless coverInverted; herdsman takes the percentage
    // 0..100 and writes the uint8 cut toward zero (97.75 → 97) (W6-H3 fix 3: a fraction was refused).
    double v = 0;
    if (input.type == ValueType::Uint) v = static_cast<double>(input.u);
    else if (input.type == ValueType::Int) v = static_cast<double>(input.i);
    else if (input.type == ValueType::Float) v = input.f;
    else return false;
    const double pct = self.user_config ? 100 - v : v;
    if (!(pct >= 0 && pct <= 100)) return false;

    if (out_frame.size() < 4) return false;
    out_frame[0] = 0x11; out_frame[1] = 0; out_frame[2] = 0x08;
    out_frame[3] = static_cast<std::uint8_t>(pct);
    out_size = 4;
    return true;
}

constexpr bool kCoverFlip = true;       // tz user_config marker: send z2m's 100 - value
constexpr bool kCoverInverted = true;   // fz user_config marker: meta.coverInverted

// z2m fz.cover_position_tilt. user_config non-null = meta.coverInverted (no flip,
// CLOSE at lift 0); null = z2m's default (100 - value, CLOSE at lift 100).
bool fz_cover_position_tilt_z2m(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                                RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const bool inverted = self.user_config != nullptr;
    bool emitted = false;
    if (const Value* v = msg.payload.find("8"); v && v->type == ValueType::Uint && v->u <= 100) {
        Value p{}; p.type = ValueType::Uint; p.u = inverted ? v->u : 100 - v->u;
        Value s{}; s.type = ValueType::StringRef; s.str = v->u == (inverted ? 0u : 100u) ? "CLOSE" : "OPEN";
        out.put("position", p);
        out.put("state", s);
        emitted = true;
    }
    if (const Value* v = msg.payload.find("9"); v && v->type == ValueType::Uint && v->u <= 100) {
        Value t{}; t.type = ValueType::Uint; t.u = inverted ? v->u : 100 - v->u;
        out.put("tilt", t);
        emitted = true;
    }
    return emitted;
}

}  // namespace

extern const FzConverter kFzCoverPositionTiltZ2m{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresWindowCovering",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_cover_position_tilt_z2m },
    .user_config       = nullptr,
};
extern const FzConverter kFzCoverPositionTiltZ2mInverted{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresWindowCovering",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_cover_position_tilt_z2m },
    .user_config       = &kCoverInverted,
};
extern const TzConverter kTzCoverPositionZ2m{
    .key         = "position",
    .cluster     = "closuresWindowCovering",
    .cluster_id  = 0x0102,
    .command_id  = 0x05,        // goToLiftPercentage
    .fn          = tz_cover_lift,
    .user_config = &kCoverFlip,
};
extern const TzConverter kTzCoverTiltZ2m{
    .key         = "tilt",
    .cluster     = "closuresWindowCovering",
    .cluster_id  = 0x0102,
    .command_id  = 0x08,        // goToTiltPercentage
    .fn          = tz_cover_tilt,
    .user_config = &kCoverFlip,
};

extern const TzConverter kTzCoverState{
    .key         = "state",
    .cluster     = "closuresWindowCovering",
    .cluster_id  = 0x0102,
    .command_id  = 0x00,        // runtime-selected (open/close/stop)
    .fn          = tz_cover_state,
    .user_config = nullptr,
};

extern const TzConverter kTzCoverPositionLift{
    .key         = "position",
    .cluster     = "closuresWindowCovering",
    .cluster_id  = 0x0102,
    .command_id  = 0x05,        // goToLiftPercentage
    .fn          = tz_cover_lift,
    .user_config = nullptr,
};

extern const TzConverter kTzCoverPositionTilt{
    .key         = "tilt",
    .cluster     = "closuresWindowCovering",
    .cluster_id  = 0x0102,
    .command_id  = 0x08,        // goToTiltPercentage
    .fn          = tz_cover_tilt,
    .user_config = nullptr,
};

// ── Outbound encoders ───────────────────────────────────────────────

namespace {

// ZCL frame-control byte for a cluster-specific c→s command with the
// default-response bit suppressed. Matches z2m's convention.
constexpr std::uint8_t kCmdFc = 0x11;

bool write_header(std::span<std::uint8_t> out, std::uint8_t cmd_id,
                   std::size_t payload_len, std::size_t& out_size) {
    const std::size_t total = 3 + payload_len;
    if (out.size() < total) return false;
    out[0] = kCmdFc;
    out[1] = 0x00;         // TSN — platform adapter patches.
    out[2] = cmd_id;
    out_size = total;
    return true;
}

}  // namespace

// ── on/off fade (z2m tz.light_onoff_brightness with `transition`) ────
// A light turned off with a transition goes through genLevelCtrl
// (moveToLevelWithOnOff 0), so it must come back through it to the brightness
// it had: the level and a "turned off with a transition" flag live in the
// device's level memory, one slot per endpoint the write goes to
// (DeviceRuntimeState::level_mem, keyed by ctx.tz_endpoint; z2m keeps them per
// endpoint in its state). Without a store the memory is simply absent.
namespace {
constexpr std::uint8_t kLevelFaded = 1;

// The slot of this write's endpoint, else an empty one for it (the memory is
// then all zero). False without a store.
bool level_mem_load(RuntimeContext& ctx, LevelMemory& m) {
    DeviceRuntimeState* st = ctx.device_state();
    if (!st) return false;
    m = LevelMemory{ctx.tz_endpoint, 0, 0};
    for (const LevelMemory& s : st->level_mem)
        if ((s.level || s.flags) && s.endpoint == ctx.tz_endpoint) m = s;
    return true;
}
// Writes the endpoint's slot (or frees it when level and flags are 0). A fifth
// endpoint takes the first slot. ponytail: four endpoints per device remember a
// fade; add slots if a light ever needs more.
void level_mem_store(RuntimeContext& ctx, const LevelMemory& m) {
    DeviceRuntimeState* st = ctx.device_state();
    if (!st) return;
    LevelMemory* at = nullptr;
    for (LevelMemory& s : st->level_mem)
        if ((s.level || s.flags) && s.endpoint == m.endpoint) at = &s;
    for (LevelMemory& s : st->level_mem)
        if (!at && !s.level && !s.flags) at = &s;
    if (!at) at = &st->level_mem[0];
    *at = m;
}

// The light is no longer where a fade left it (brightness written, or turned
// off plainly while on, as z2m clears turnedOffWithTransition): drop the
// remembered level and the fact, so the next ON does not jump back to it.
void level_mem_forget(RuntimeContext& ctx) {
    LevelMemory m{};
    if (level_mem_load(ctx, m) && (m.level || m.flags)) {
        m.level = 0;
        m.flags = 0;
        level_mem_store(ctx, m);
    }
}

int shadow_on(const PreparedDefinition& def, const RuntimeContext& ctx);
int shadow_brightness(const PreparedDefinition& def, const RuntimeContext& ctx);
const TzConverter* light_fade_writer(const PreparedDefinition& def);
// A light sent to level 0 (z2m brightness === 0 → moveToLevelWithOnOff 0): as z2m, remember the level it had
// when the shadow says it was on, and that it went off through the level, so the next ON restores it (fix round 1
// M2), per endpoint.
void remember_off_level(const PreparedDefinition& def, RuntimeContext& ctx) {
    LevelMemory m{};
    if (!light_fade_writer(def) || shadow_on(def, ctx) != 1 || !level_mem_load(ctx, m)) return;
    if (const int b = shadow_brightness(def, ctx)) m.level = static_cast<std::uint8_t>(b);
    m.flags = static_cast<std::uint8_t>(m.flags | kLevelFaded);
    level_mem_store(ctx, m);
}

// The kept key of `base` for the endpoint this write goes to: `<base>_<label>` on a definition with an endpoint
// map (the hub keeps state_l2), else `base`.
const char* shadow_key(const PreparedDefinition& def, const RuntimeContext& ctx, const char* base, char (&buf)[32]) {
    for (std::uint8_t i = 0; ctx.tz_endpoint && def.endpoint_map && i < def.endpoint_map_count; ++i) {
        const EndpointLabel& l = def.endpoint_map[i];
        if (l.endpoint != ctx.tz_endpoint || !l.label) continue;
        const int w = std::snprintf(buf, sizeof buf, "%s_%s", base, l.label);
        return (w > 0 && static_cast<std::size_t>(w) < sizeof buf) ? buf : base;
    }
    return base;
}
// The shadow's on/off state, from the host's text ("1"/"0" from the hub's
// shadow, or "ON"/"OFF"): 1 on, 0 off, -1 unknown (no hook, nothing kept).
int shadow_on(const PreparedDefinition& def, const RuntimeContext& ctx) {
    static const char* const kLabels[] = {"1", "ON", "0", "OFF"};
    char k[32];
    const int i = ctx.state_index(shadow_key(def, ctx, "state", k), kLabels, 4);
    return i < 0 ? -1 : (i < 2 ? 1 : 0);
}
// The shadow's brightness clamped to 1..254; 0 when unknown or zero.
int shadow_brightness(const PreparedDefinition& def, const RuntimeContext& ctx) {
    char b[48];
    char k[32];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, shadow_key(def, ctx, "brightness", k), b, sizeof b))
        return 0;
    b[sizeof b - 1] = '\0';
    char* end = nullptr;
    const long v = std::strtol(b, &end, 10);
    if (end == b || *end != '\0' || v < 1) return 0;
    return v > 254 ? 254 : static_cast<int>(v);
}
// A def that writes `brightness` on genLevelCtrl fades: it is the light's own
// level the fade moves (per endpoint on a multi-endpoint light, W6-H).
// Returns that brightness writer (its variant says how the fade frame looks), else null.
const TzConverter* light_fade_writer(const PreparedDefinition& def) {
    for (std::uint8_t i = 0; def.to_zigbee && i < def.to_zigbee_count; i++) {
        const TzConverter* c = def.to_zigbee[i];
        if (c && c->key && c->cluster_id == 0x0008 && std::strcmp(c->key, "brightness") == 0) return c;
    }
    return nullptr;
}

// Accept Bool, Uint (0/1/2), Int (same), and StringRef ("ON"/"OFF"/
// "TOGGLE"). The UI's `device.attr.set` path ultimately arrives as
// Uint (`attr.val` is int32_t cast to uint64), so narrowing to Bool
// only was silently rejecting every toggle from the SPA. -1 = refused.
int on_off_cmd(const Value& input) {
    if (input.type == ValueType::Bool) return input.b ? 0x01 : 0x00;
    if (input.type == ValueType::Uint) return (input.u == 2) ? 0x02 : (input.u ? 0x01 : 0x00);
    if (input.type == ValueType::Int) return (input.i == 2) ? 0x02 : (input.i != 0 ? 0x01 : 0x00);
    if (input.type == ValueType::StringRef && input.str) {
        // z2m tz.on_off: value.toLowerCase() in ["toggle", "off", "on"] — any case (W6-H3 fix 1).
        char s[8] = {};
        for (std::size_t i = 0; i + 1 < sizeof s && input.str[i]; ++i)
            s[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(input.str[i])));
        if (std::strlen(input.str) >= sizeof s) return -1;
        if (std::strcmp(s, "ON") == 0) return 0x01;
        if (std::strcmp(s, "OFF") == 0) return 0x00;
        if (std::strcmp(s, "TOGGLE") == 0) return 0x02;
    }
    return -1;
}
bool light_state_and_level(const PreparedDefinition& def, RuntimeContext& ctx, const TzConverter& state_writer,
                           const TzConverter& level_writer, std::uint8_t cmd, int level, bool from_state,
                           std::span<std::uint8_t> out_frame, std::size_t& out_size);
const TzConverter* light_level_writer(const PreparedDefinition& def);
const TzConverter* light_state_writer(const PreparedDefinition& def);
int take_level(RuntimeContext& ctx);

// The on/off frame alone (no sibling level): plain genOnOff, or the fade below.
bool on_off_plain(std::uint8_t cmd, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                  std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;

    // With a `transition` (or after one turned the light off) on a light that
    // takes brightness through genLevelCtrl, on/off is a fade there:
    //   OFF + transition: moveToLevelWithOnOff 0, remembering the brightness
    //     (kept as it was when the light is off or unknown) and the fact;
    //   ON + transition, or ON after such an OFF: moveToLevelWithOnOff to the
    //     remembered level, else the shadow's, else 254 (z2m reads onLevel
    //     first; the previous brightness is its fallback), clearing the fact
    //     and the remembered level.
    // A plain OFF while the shadow says ON, and a brightness write (tz_brightness),
    // forget both: the light is no longer where the fade left it.
    // TOGGLE takes its target from the shadow; unknown stays a plain toggle,
    // and so does any case above that does not apply.
    const TzConverter* fade = self.cluster_id == 0x0006 ? light_fade_writer(def) : nullptr;
    if (fade) {
        const int  cur    = shadow_on(def, ctx);
        const int  target = cmd != 0x02 ? cmd : (cur < 0 ? -1 : !cur);   // -1: toggle of an unknown state
        const bool timed  = transition_specified(ctx);
        LevelMemory mem{};
        const bool have   = level_mem_load(ctx, mem);
        int level = -1;                                 // -1: no fade
        if (target == 0 && timed) {
            if (cur == 1) {
                const int b = shadow_brightness(def, ctx);
                if (b) mem.level = static_cast<std::uint8_t>(b);
            }
            mem.flags = static_cast<std::uint8_t>(mem.flags | kLevelFaded);
            level = 0;
        } else if (target == 1 && (timed || (mem.flags & kLevelFaded))) {
            level = mem.level ? mem.level : shadow_brightness(def, ctx);
            if (!level) level = 254;
            mem.flags = static_cast<std::uint8_t>(mem.flags & ~kLevelFaded);
            mem.level = 0;      // used up: the next ON falls back to the shadow, then 254
        }
        if (level >= 0) {
            // z2m light_onoff_brightness applies turnsOffAtBrightness1 to the restored level too.
            if (level == 1 && fade == &kTzBrightnessTurnsOffAt1) level = 2;
            // moveToLevelWithOnOff (0x04): level u8, transition u16 LE, optionsMask / optionsOverride 0
            // (z2m optionalParams) unless the light's writer is kTzBrightnessShort.
            const bool options = fade != &kTzBrightnessShort;
            if (!write_header(out_frame, 0x04, /*payload_len=*/options ? 5 : 3, out_size)) return false;
            const std::uint16_t t = transition_time(ctx);
            out_frame[3] = static_cast<std::uint8_t>(level);
            out_frame[4] = static_cast<std::uint8_t>(t & 0xFF);
            out_frame[5] = static_cast<std::uint8_t>(t >> 8);
            if (options) { out_frame[6] = 0x00; out_frame[7] = 0x00; }
            ctx.tz_cluster_override = 0x0008;
            if (have) level_mem_store(ctx, mem);
            return true;
        }
        if (target == 0 && cur == 1) {      // plain OFF (or toggle off) of a light that is on
            if (!write_header(out_frame, cmd, /*payload_len=*/0, out_size)) return false;
            level_mem_forget(ctx);
            return true;
        }
    }
    return write_header(out_frame, cmd, /*payload_len=*/0, out_size);
}
}  // namespace

bool tz_on_off(std::string_view key, const Value& input,
                const TzConverter& self,
                const PreparedDefinition& def, RuntimeContext& ctx,
                std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "state") return false;
    const int cmd = on_off_cmd(input);
    if (cmd < 0) return false;
    // z2m light_onoff_brightness: a brightness / brightness_percent in the same message goes in this one call.
    if (self.cluster_id == 0x0006 && light_state_writer(def) == &self) {
        if (const TzConverter* lw = light_level_writer(def)) {
            const int level = take_level(ctx);
            if (level == -2) return false;
            if (level >= 0)
                return light_state_and_level(def, ctx, self, *lw, static_cast<std::uint8_t>(cmd), level, true,
                                             out_frame, out_size);
        }
    }
    return on_off_plain(static_cast<std::uint8_t>(cmd), self, def, ctx, out_frame, out_size);
}

extern const TzConverter kTzOnOff{
    .key          = "state",
    .cluster      = "genOnOff",
    .cluster_id   = 0x0006,
    .command_id   = 0x00,    // encoded per-request (on/off/toggle)
    .fn           = tz_on_off,
    .user_config  = nullptr,
};

namespace {
// A brightness value as z2m light_onoff_brightness reads it: 0..254, 255 sent as 254 ("backwards compatibility"),
// a decimal rounded to the nearest level (as the other raw level writers do); -1 = refused (NaN, negative, > 255).
int level_of(const Value& input) {
    std::uint64_t level;
    if (input.type == ValueType::Uint) {
        level = input.u;
    } else if (input.type == ValueType::Float) {
        if (!(input.f >= 0.0f && input.f < 255.5f)) return -1;
        level = static_cast<std::uint64_t>(input.f + 0.5f);
    } else {
        return -1;
    }
    if (level == 255) level = 254;
    return level > 254 ? -1 : static_cast<int>(level);
}

bool brightness_plain(std::uint64_t level, const TzConverter& self, RuntimeContext& ctx,
                      std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;

    // moveToLevelWithOnOff (0x04) or moveToLevel (0x00), per the converter —
    // payload: level u8, transtime u16 LE, then optionsMask = optionsOverride = 0 (z2m
    // light_onoff_brightness optionalParams) unless the converter is kTzBrightnessShort
    // (meta.omitOptionalLevelAndColorParams).
    const bool options = &self != &kTzBrightnessShort;
    if (!write_header(out_frame, static_cast<std::uint8_t>(self.command_id),
                      /*payload_len=*/options ? 5 : 3, out_size)) {
        return false;
    }
    const std::uint16_t t = transition_time(ctx);    // 0 when none was given
    out_frame[3] = static_cast<std::uint8_t>(level);
    out_frame[4] = static_cast<std::uint8_t>(t & 0xFF);
    out_frame[5] = static_cast<std::uint8_t>(t >> 8);
    if (options) { out_frame[6] = 0x00; out_frame[7] = 0x00; }
    if (level != 0) level_mem_forget(ctx);      // a new level: the fade memory is stale
    return true;
}
}  // namespace

bool tz_brightness(std::string_view key, const Value& input,
                    const TzConverter& self,
                    const PreparedDefinition& def, RuntimeContext& ctx,
                    std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "brightness") return false;
    const int level = level_of(input);
    if (level < 0) return false;
    // z2m light_onoff_brightness: a `state` in the same message goes in this one call.
    if (light_level_writer(def) == &self) {
        if (const TzConverter* sw = light_state_writer(def)) {
            if (const Value* st = tz_take(ctx, "state")) {
                const int cmd = on_off_cmd(*st);
                if (cmd < 0) return false;
                return light_state_and_level(def, ctx, *sw, self, static_cast<std::uint8_t>(cmd), level, false,
                                             out_frame, out_size);
            }
        }
    }
    if (!brightness_plain(static_cast<std::uint64_t>(level), self, ctx, out_frame, out_size)) return false;
    if (level == 0 && self.command_id == 0x04) remember_off_level(def, ctx);   // z2m: brightness 0 = off
    return true;
}

// z2m meta.omitOptionalLevelAndColorParams: moveToLevelWithOnOff without the options bytes.
extern const TzConverter kTzBrightnessShort{
    .key          = "brightness",
    .cluster      = "genLevelCtrl",
    .cluster_id   = 0x0008,
    .command_id   = 0x04,
    .fn           = tz_brightness,
    .user_config  = nullptr,
};

extern const TzConverter kTzBrightness{
    .key          = "brightness",
    .cluster      = "genLevelCtrl",
    .cluster_id   = 0x0008,
    .command_id   = 0x04,
    .fn           = tz_brightness,
    .user_config  = nullptr,
};

extern const TzConverter kTzBrightnessMoveToLevel{
    .key          = "brightness",
    .cluster      = "genLevelCtrl",
    .cluster_id   = 0x0008,
    .command_id   = 0x00,
    .fn           = tz_brightness,
    .user_config  = nullptr,
};

// z2m light_onoff_brightness: `if (brightness === 1 && turnsOffAtBrightness1) brightness = 2` — exactly 1;
// any other value goes to tz_brightness as it is (z2m sends 1.2 as given, herdsman's u8 makes it 1).
namespace {
bool tz_brightness_turns_off_at_1(std::string_view key, const Value& input, const TzConverter& self,
                                  const PreparedDefinition& def, RuntimeContext& ctx,
                                  std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    const bool one = (input.type == ValueType::Uint && input.u == 1) ||
                     (input.type == ValueType::Float && input.f == 1.0f);
    if (!one) return tz_brightness(key, input, self, def, ctx, out_frame, out_size);
    Value two{}; two.type = ValueType::Uint; two.u = 2;
    return tz_brightness(key, two, self, def, ctx, out_frame, out_size);
}
}  // namespace

extern const TzConverter kTzBrightnessTurnsOffAt1{
    .key          = "brightness",
    .cluster      = "genLevelCtrl",
    .cluster_id   = 0x0008,
    .command_id   = 0x04,
    .fn           = tz_brightness_turns_off_at_1,
    .user_config  = nullptr,
};

// ── z2m light_onoff_brightness: state + level in one message (W6-T2 phase B) ──
// With the W6-T1 multi-key contract the hub hands a converter the message's other keys (tz_take). The generic
// state writer takes brightness / brightness_percent and the generic brightness writer takes state, so
//   ON (or TOGGLE to on) + level → one moveToLevelWithOnOff (level 0 → 1; turnsOffAtBrightness1: 1 → 2),
//   OFF (or TOGGLE to off) + level → the state frame alone (Off / Toggle, the fade with a transition); a level 0
//     without a transition → moveToLevelWithOnOff 0, as z2m,
// whichever of the two converters the hub calls first. moveToLevel lights (kTzBrightnessMoveToLevel = z2m
// moveToLevelWithOnOffDisable) take z2m's other branch (fix round 1): ON + N while the light is off → moveToLevel N,
// then On (one extra frame after, W6-T1 multi-frame); ON + N while on / unknown → moveToLevel N; OFF + N → Off.
// Only a definition whose writers are these generic ones combines; Tuya datapoint dimmers and vendor writers keep
// one frame per key.
namespace {
const TzConverter* light_level_writer(const PreparedDefinition& def) {
    for (std::uint8_t i = 0; def.to_zigbee && i < def.to_zigbee_count; i++) {
        const TzConverter* c = def.to_zigbee[i];
        if (!c || !c->key || std::strcmp(c->key, "brightness") != 0) continue;
        if (c->cluster_id == 0x0008 && (c->command_id == 0x04 || c->command_id == 0x00) &&
            (c->fn == &tz_brightness || c->fn == &tz_brightness_turns_off_at_1))
            return c;
        return nullptr;     // the first brightness writer decides, as dispatch_to_zigbee picks it
    }
    return nullptr;
}
const TzConverter* light_state_writer(const PreparedDefinition& def) {
    for (std::uint8_t i = 0; def.to_zigbee && i < def.to_zigbee_count; i++) {
        const TzConverter* c = def.to_zigbee[i];
        if (!c || !c->key || std::strcmp(c->key, "state") != 0) continue;
        return (c->cluster_id == 0x0006 && c->fn == &tz_on_off) ? c : nullptr;
    }
    return nullptr;
}
// The message's level: brightness, else brightness_percent (z2m mapNumberRange 0-100 → 0-255, rounded). -1 none,
// -2 invalid (z2m throws for the whole message).
// Both keys are taken (z2m's one converter call covers both; brightness wins, fix round 1 M3).
int take_level(RuntimeContext& ctx) {
    const Value* b = tz_take(ctx, "brightness");
    const Value* pc = tz_take(ctx, "brightness_percent");
    if (b) {
        const int l = level_of(*b);
        return l < 0 ? -2 : l;
    }
    if (const Value* v = pc) {
        double p;
        if (v->type == ValueType::Uint) p = static_cast<double>(v->u);
        else if (v->type == ValueType::Int) p = static_cast<double>(v->i);
        else if (v->type == ValueType::Float) p = v->f;
        else return -2;
        if (!(p >= 0.0 && p <= 100.0)) return -2;
        const int l = static_cast<int>(std::lround(p * 255.0 / 100.0));
        return l == 255 ? 254 : l;
    }
    return -1;
}
bool light_state_and_level(const PreparedDefinition& def, RuntimeContext& ctx, const TzConverter& state_writer,
                           const TzConverter& level_writer, std::uint8_t cmd, int level, bool from_state,
                           std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    const int cur = shadow_on(def, ctx);
    const int target = cmd != 0x02 ? cmd : (cur == 1 ? 0 : 1);   // z2m: unknown toggles to on
    if (level_writer.command_id == 0x00) {
        // z2m moveToLevelWithOnOffDisable: OFF (+ level) → the state frame alone; ON + N → moveToLevel N, and when
        // the shadow says the light is off, the On (or Toggle) after it.
        if (ctx.tz_frame == 1) {
            if (!write_header(out_frame, cmd, /*payload_len=*/0, out_size)) return false;
            ctx.tz_cluster_override = 0x0006;
            return true;
        }
        if (target == 0) {   // z2m: the on_off command itself (no level fade on these lights)
            if (!write_header(out_frame, cmd, /*payload_len=*/0, out_size)) return false;
            ctx.tz_cluster_override = 0x0006;
            return true;
        }
        if (!brightness_plain(static_cast<std::uint64_t>(level == 0 ? 1 : level), level_writer, ctx, out_frame,
                              out_size))
            return false;
        ctx.tz_cluster_override = 0x0008;
        if (cur == 0) ctx.tz_frames_after = 1;
        return true;
    }
    if (target == 0) {
        if (level == 0 && !transition_specified(ctx)) {
            if (!brightness_plain(0, level_writer, ctx, out_frame, out_size)) return false;
            if (from_state) ctx.tz_cluster_override = 0x0008;
            remember_off_level(def, ctx);
            return true;
        }
        if (!on_off_plain(cmd, state_writer, def, ctx, out_frame, out_size)) return false;
        if (!from_state && ctx.tz_cluster_override == 0xFFFF) ctx.tz_cluster_override = 0x0006;
        return true;
    }
    int l = level == 0 ? 1 : level;
    if (l == 1 && &level_writer == &kTzBrightnessTurnsOffAt1) l = 2;
    if (!brightness_plain(static_cast<std::uint64_t>(l), level_writer, ctx, out_frame, out_size)) return false;
    if (from_state) ctx.tz_cluster_override = 0x0008;
    return true;
}
}  // namespace

// z2m `tz.effect`: the identify effects go out as genIdentify triggerEffect
// [effect id, variant 0]; colorloop / stop_colorloop are `hue_move` on
// lightingColorCtrl (below). Each converter abstains on the other's labels.
namespace {
struct EffectId { const char* label; std::uint8_t id; };
constexpr EffectId kIdentifyEffects[] = {
    {"blink", 0x00}, {"breathe", 0x01}, {"okay", 0x02},
    {"channel_change", 0x0B}, {"finish_effect", 0xFE}, {"stop_effect", 0xFF},
};

bool tz_effect(std::string_view key, const Value& input, const TzConverter&,
               const PreparedDefinition&, RuntimeContext&,
               std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "effect" || input.type != ValueType::StringRef || !input.str) return false;
    for (const auto& e : kIdentifyEffects) {
        if (std::strcmp(input.str, e.label) != 0) continue;
        if (!write_header(out_frame, 0x40, /*payload_len=*/2, out_size)) return false;
        out_frame[3] = e.id;
        out_frame[4] = 0x00;     // effect variant
        return true;
    }
    return false;
}
}  // namespace

extern const TzConverter kTzEffect{
    .key          = "effect",
    .cluster      = "genIdentify",
    .cluster_id   = 0x0003,
    .command_id   = 0x40,     // triggerEffect
    .fn           = tz_effect,
    .user_config  = nullptr,
};

// z2m m.identify(): genIdentify identify {identifytime: identify_timeout ?? 3}; the value is not looked at.
namespace {
bool tz_identify(std::string_view key, const Value&, const TzConverter&, const PreparedDefinition&,
                 RuntimeContext&, std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "identify" || !write_header(out_frame, 0x00, /*payload_len=*/2, out_size)) return false;
    out_frame[3] = 3;   // identifytime u16 LE, seconds
    out_frame[4] = 0;
    return true;
}
}  // namespace
extern const TzConverter kTzIdentify{
    .key          = "identify",
    .cluster      = "genIdentify",
    .cluster_id   = 0x0003,
    .command_id   = 0x00,     // identify
    .fn           = tz_identify,
    .user_config  = nullptr,
};

// colorloop = moveHue up at 255 / 15 s = 17 (z2m's default transition),
// stop_colorloop = moveHue stop, rate 1. Payload: mode, rate, optionsMask,
// optionsOverride.
namespace {
bool tz_effect_color_loop(std::string_view key, const Value& input, const TzConverter&,
                          const PreparedDefinition&, RuntimeContext&,
                          std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "effect" || input.type != ValueType::StringRef || !input.str) return false;
    const bool start = std::strcmp(input.str, "colorloop") == 0;
    if (!start && std::strcmp(input.str, "stop_colorloop") != 0) return false;
    if (!write_header(out_frame, 0x01, /*payload_len=*/4, out_size)) return false;
    out_frame[3] = start ? 0x01 : 0x00;     // move mode: up / stop
    out_frame[4] = start ? 17 : 1;          // rate
    out_frame[5] = 0x00;
    out_frame[6] = 0x00;
    return true;
}
}  // namespace

extern const TzConverter kTzEffectColorLoop{
    .key          = "effect",
    .cluster      = "lightingColorCtrl",
    .cluster_id   = 0x0300,
    .command_id   = 0x01,     // moveHue
    .fn           = tz_effect_color_loop,
    .user_config  = nullptr,
};


// z2m tz.cover_via_brightness, whole (keys position and state; W6-H3 fix 5, Heiman HS2CM-N-DC): a non-number must be
// a string — lower-cased, "stop" → genLevelCtrl stop {optionsMask 0, optionsOverride 0}, else getFromLookup
// {open 100, close 0}; a number as given. Level = Math.round(position × 255 / 100) in moveToLevelWithOnOff {level,
// transtime 0, optionsMask 0, optionsOverride 0}; herdsman's uint8 refuses a level outside 0..255. No coverInverted.
// Owner ruling: on `state` the numbers 0 / 1 / 2 are open / close / stop.
bool tz_cover_via_brightness_z2m(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                                 RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    auto ieq = [](const char* a, const char* b) {
        for (; *a && *b; ++a, ++b)
            if (std::tolower(static_cast<unsigned char>(*a)) != *b) return false;
        return *a == *b;
    };
    double pos = 0;
    const char* word = nullptr;
    if (key == "state" && in.type == ValueType::Uint && in.u <= 2) word = in.u == 0 ? "open" : in.u == 1 ? "close" : "stop";
    else if (in.type == ValueType::StringRef && in.str) word = in.str;
    if (word) {
        if (ieq(word, "stop")) {
            if (!write_header(out, 0x03, 2, n)) return false;
            out[3] = 0x00; out[4] = 0x00;
            return true;
        }
        if (ieq(word, "open")) pos = 100;
        else if (ieq(word, "close")) pos = 0;
        else return false;
    } else if (in.type == ValueType::Uint) pos = static_cast<double>(in.u);
    else if (in.type == ValueType::Int) pos = static_cast<double>(in.i);
    else if (in.type == ValueType::Float) pos = float_as_decimal(in.f);
    else return false;
    const double level = std::floor(pos * 255.0 / 100.0 + 0.5);
    if (!(level >= 0 && level <= 255)) return false;
    if (!write_header(out, 0x04, 5, n)) return false;
    out[3] = static_cast<std::uint8_t>(level);
    out[4] = 0x00; out[5] = 0x00; out[6] = 0x00; out[7] = 0x00;
    return true;
}
extern const TzConverter kTzCoverViaBrightnessPositionZ2m{
    .key = "position", .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x04,
    .fn = tz_cover_via_brightness_z2m, .user_config = nullptr };
extern const TzConverter kTzCoverViaBrightnessStateZ2m{
    .key = "state", .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x04,
    .fn = tz_cover_via_brightness_z2m, .user_config = nullptr };

namespace {

// The light's own colour-temperature range, when its definition declares one
// on the u16 mired scale; a bound outside 0..65535 counts as undeclared.
bool color_temp_range(const PreparedDefinition& def, std::int32_t& lo, std::int32_t& hi) {
    if (!def.exposes) return false;
    for (std::size_t i = 0; i < def.exposes_count; i++) {
        const auto& e = def.exposes[i];
        if (e.name && std::strcmp(e.name, "color_temp") == 0 && e.value_decimals == 0 && e.value_max > e.value_min &&
            e.value_min >= 0 && e.value_max <= 0xFFFF) {
            lo = e.value_min; hi = e.value_max;
            return true;
        }
    }
    return false;
}

// A `color_temp` text: Kelvin "2700K" / "2700k" (mireds = round(1 000 000 / K),
// half up) or one of z2m's presets (tz.light_colortemp: cool 250, neutral 370,
// warm 454, coolest / warmest = the light's own range). False for anything else,
// and for a Kelvin value whose mireds would not fit the u16 field (K below 16) or
// round to 0 (K above 2 000 000). The clamp to the light's range is the caller's.
bool color_temp_text(const PreparedDefinition& def, const char* s, std::int64_t& mireds) {
    if (!s) return false;
    static constexpr struct { const char* name; std::int64_t mireds; } kFixed[] = {
        {"cool", 250}, {"neutral", 370}, {"warm", 454}};
    for (const auto& p : kFixed) {
        if (std::strcmp(s, p.name) == 0) { mireds = p.mireds; return true; }
    }
    const bool coolest = std::strcmp(s, "coolest") == 0;
    if (coolest || std::strcmp(s, "warmest") == 0) {
        std::int32_t lo = 0, hi = 0;
        if (!color_temp_range(def, lo, hi)) return false;      // no range declared: nothing to name
        mireds = coolest ? lo : hi;
        return true;
    }
    std::uint64_t kelvin = 0;
    int digits = 0;
    for (; s[digits] >= '0' && s[digits] <= '9'; digits++) {
        if (digits >= 7) return false;                         // keeps the product far from overflow
        kelvin = kelvin * 10 + static_cast<std::uint64_t>(s[digits] - '0');
    }
    if (digits == 0 || kelvin == 0 || (s[digits] != 'K' && s[digits] != 'k') || s[digits + 1] != '\0') return false;
    mireds = static_cast<std::int64_t>((2000000u + kelvin) / (2u * kelvin));
    return mireds >= 1 && mireds <= 0xFFFF;
}

}  // namespace

std::int32_t color_temp_to_send(const PreparedDefinition& def, const Value& input) {
    std::int64_t mireds = 0;
    if (input.type == ValueType::Uint) {
        if (input.u > 0xFFFF) return -1;
        mireds = static_cast<std::int64_t>(input.u);
    } else if (input.type == ValueType::Float) {
        if (!(input.f >= 0.0f && input.f < 65535.5f)) return -1;
        mireds = static_cast<std::int64_t>(input.f + 0.5f);
    } else if (input.type == ValueType::StringRef) {
        if (!color_temp_text(def, input.str, mireds)) return -1;
    } else {
        return -1;
    }
    // z2m clampColorTemp: the light's own range wins, when it has one.
    std::int32_t lo = 0, hi = 0;
    if (color_temp_range(def, lo, hi)) {
        if (mireds < lo) mireds = lo;
        if (mireds > hi) mireds = hi;
    }
    return static_cast<std::int32_t>(mireds);
}

// Uint or Float mireds, or a Kelvin / preset text (color_temp_text); clamped to
// the definition's color_temp range when declared.
bool tz_color_temp(std::string_view key, const Value& input,
                    const TzConverter& self,
                    const PreparedDefinition& def, RuntimeContext& ctx,
                    std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "color_temp") return false;
    const std::int32_t sent = color_temp_to_send(def, input);
    if (sent < 0) return false;

    // moveToColorTemp (0x0A) — payload: colortemp u16 LE, transtime u16 LE, then optionsMask and
    // optionsOverride 0 (z2m optionalParams) unless the converter is kTzColorTempShort (user_config set).
    const bool options = self.user_config == nullptr;
    if (!write_header(out_frame, 0x0A, /*payload_len=*/options ? 6 : 4, out_size)) {
        return false;
    }
    const std::uint16_t mireds = static_cast<std::uint16_t>(sent);
    const std::uint16_t t = transition_time(ctx);
    out_frame[3] = static_cast<std::uint8_t>(mireds & 0xFF);
    out_frame[4] = static_cast<std::uint8_t>((mireds >> 8) & 0xFF);
    out_frame[5] = static_cast<std::uint8_t>(t & 0xFF);
    out_frame[6] = static_cast<std::uint8_t>(t >> 8);
    if (options) { out_frame[7] = 0x00; out_frame[8] = 0x00; }
    // z2m tz.light_colortemp returns color_mode "color_temp" as state; here
    // the light's next colour report carries it (fz_color).
    ColorMem mem{};
    const int off = color_mem_off(def, write_endpoint(def, ctx));
    if (color_mem_load(ctx, off, mem)) { set_mode(mem, kModeColorTemp); color_mem_store(ctx, off, mem); }
    return true;
}

extern const TzConverter kTzColorTemp{
    .key          = "color_temp",
    .cluster      = "lightingColorCtrl",
    .cluster_id   = 0x0300,
    .command_id   = 0x0A,
    .fn           = tz_color_temp,
    .user_config  = nullptr,
};

// z2m meta.omitOptionalLevelAndColorParams: moveToColorTemp without optionsMask / optionsOverride.
namespace { constexpr bool kShortColorTempFlag = true; }
extern const TzConverter kTzColorTempShort{
    .key          = "color_temp",
    .cluster      = "lightingColorCtrl",
    .cluster_id   = 0x0300,
    .command_id   = 0x0A,
    .fn           = tz_color_temp,
    .user_config  = &kShortColorTempFlag,
};

// ── tz_color (lightingColorCtrl 0x0300, multi-key) ───────────────────
//
// Single wildcard TzConverter that claims `color_x` / `color_y` /
// `hue` / `saturation`. Each key encodes a different ZCL command on
// the same cluster. See header docs for input shape contract.
namespace {

bool has_expose(const PreparedDefinition& def, const char* name) {
    if (!def.exposes) return false;
    for (std::size_t i = 0; i < def.exposes_count; i++)
        if (def.exposes[i].name && std::strcmp(def.exposes[i].name, name) == 0) return true;
    return false;
}

// `name` or a per-endpoint `name_<label>` row (dispatch suffixes the key with the endpoint label).
bool has_expose_or_suffixed(const PreparedDefinition& def, const char* name) {
    if (!def.exposes) return false;
    const std::size_t n = std::strlen(name);
    for (std::size_t i = 0; i < def.exposes_count; i++) {
        const char* e = def.exposes[i].name;
        if (e && std::strncmp(e, name, n) == 0 && (e[n] == '\0' || e[n] == '_')) return true;
    }
    return false;
}

// tz_color's user_config: null = moveToHue/… with the options bytes, kTzColor.
struct ColorTzFlags { bool enhanced; bool short_form; bool red_fix; };

// Convert a Value-shaped color axis to a u16 ZCL CIE x/y. Accepts
// Float in [0,1] (z2m's normalised shape) or Uint already in [0,
// 65535]. Returns false on type mismatch / out-of-range.
bool color_axis_to_u16(const Value& v, std::uint16_t& out) {
    if (v.type == ValueType::Float) {
        if (v.f < 0.0f || v.f > 1.0f) return false;
        out = static_cast<std::uint16_t>(v.f * 65535.0f + 0.5f);
        return true;
    }
    if (v.type == ValueType::Uint) {
        if (v.u > 0xFFFF) return false;
        out = static_cast<std::uint16_t>(v.u);
        return true;
    }
    return false;
}

bool color_u8_arg(const Value& v, std::uint8_t& out) {
    // Accept Uint in [0, 254]. Float is also tolerated since the SPA
    // sometimes ships hue/saturation as fractions; clamp + scale.
    if (v.type == ValueType::Uint) {
        if (v.u > 254) return false;
        out = static_cast<std::uint8_t>(v.u);
        return true;
    }
    if (v.type == ValueType::Float) {
        if (v.f < 0.0f || v.f > 254.0f) return false;
        out = static_cast<std::uint8_t>(v.f + 0.5f);
        return true;
    }
    return false;
}

}  // namespace

// Claims `color_x` / `color_y` (the other axis from memory, centre when
// unknown), `color_xy` "x,y" in [0,1], `color_hs` "h,s" (0-360, 0-100),
// `color_hex` "#rrggbb" and `color` "rgb(r, g, b)" / "#rrggbb" / "rrggbb"
// (moveToColor, or moveToHueAndSaturation on a hue/saturation-only light;
// malformed and black are refused; both convert as z2m does, color_hex.hpp)
// and the single `hue` / `saturation`. Every write
// also updates the memory, so two axis writes in a row land where the caller
// meant, and records the command's colour mode (moveToColor xy, the
// hue/saturation moves hs), which z2m's tz.light_color returns as state.
bool tz_color(std::string_view key, const Value& input,
               const TzConverter& self,
               const PreparedDefinition& def, RuntimeContext& ctx,
               std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    // user_config (ColorTzFlags): kTzColorEnhancedHue sends hue/saturation writes as
    // enhancedMoveToHueAndSaturation and `hue` as enhancedMoveToHue (z2m supportsEnhancedHue);
    // kTzColorShort leaves out the optionsMask / optionsOverride bytes every other colour command ends
    // with (z2m optionalParams); the RedFix variants apply z2m applyRedFix to xy writes.
    const auto* flags = static_cast<const ColorTzFlags*>(self.user_config);
    const bool enhanced = flags && flags->enhanced;
    const bool red_fix = flags && flags->red_fix;
    const std::size_t opt = (flags && flags->short_form) ? 0 : 2;
    auto options = [&](std::size_t at) { if (opt) { out_frame[at] = 0x00; out_frame[at + 1] = 0x00; } };
    const std::uint16_t t = transition_time(ctx);    // 0 when none was given
    const std::uint8_t  tl = static_cast<std::uint8_t>(t & 0xFF);
    const std::uint8_t  th = static_cast<std::uint8_t>(t >> 8);
    // The memory of the light the write goes to (per light on a two-colour-endpoint def).
    ColorMem mem{};
    const int mem_off = color_mem_off(def, write_endpoint(def, ctx));
    const bool have_mem = color_mem_load(ctx, mem_off, mem);
    auto remember = [&]() { if (have_mem) color_mem_store(ctx, mem_off, mem); };
    auto move_to_color = [&](std::uint16_t x, std::uint16_t y) {
        // moveToColor (0x07): x u16 LE, y u16 LE, transition u16 LE.
        if (!write_header(out_frame, 0x07, /*payload_len=*/6 + opt, out_size)) return false;
        out_frame[3] = static_cast<std::uint8_t>(x & 0xFF);
        out_frame[4] = static_cast<std::uint8_t>((x >> 8) & 0xFF);
        out_frame[5] = static_cast<std::uint8_t>(y & 0xFF);
        out_frame[6] = static_cast<std::uint8_t>((y >> 8) & 0xFF);
        out_frame[7] = tl;
        out_frame[8] = th;
        options(9);
        mem.x = x; mem.y = y; mem.have |= kHaveX | kHaveY;
        set_mode(mem, kModeXy);
        remember();
        return true;
    };
    // The hue/saturation frame for hue8 / sat8 (0..254); `h` (degrees) feeds the
    // enhanced hue.
    auto send_hs = [&](std::uint8_t hue8, std::uint8_t sat8, float h) {
        if (enhanced) {
            // enhancedMoveToHueAndSaturation (0x43): enhancedHue u16 LE
            // (round(h * 65535 / 360), as z2m's mapNumberRange), saturation u8,
            // transition u16 LE.
            if (!write_header(out_frame, 0x43, /*payload_len=*/5 + opt, out_size)) return false;
            const std::uint16_t eh = static_cast<std::uint16_t>(h * 65535.0f / 360.0f + 0.5f);
            out_frame[3] = static_cast<std::uint8_t>(eh & 0xFF);
            out_frame[4] = static_cast<std::uint8_t>(eh >> 8);
            out_frame[5] = sat8;
            out_frame[6] = tl;
            out_frame[7] = th;
            options(8);
        } else {
            // moveToHueAndSaturation (0x06): hue u8, saturation u8, transition u16 LE.
            if (!write_header(out_frame, 0x06, /*payload_len=*/4 + opt, out_size)) return false;
            out_frame[3] = hue8;
            out_frame[4] = sat8;
            out_frame[5] = tl;
            out_frame[6] = th;
            options(7);
        }
        mem.hue = hue8; mem.sat = sat8; mem.have |= kHaveHue | kHaveSat;
        set_mode(mem, kModeHs);
        remember();
        return true;
    };
    auto move_to_hs = [&](float h, float sat) {
        return send_hs(static_cast<std::uint8_t>(h * 254.0f / 360.0f + 0.5f),
                       static_cast<std::uint8_t>(sat * 254.0f / 100.0f + 0.5f), h);
    };
    if (key == "color_x" || key == "color_y") {
        std::uint16_t axis = 0;
        if (!color_axis_to_u16(input, axis)) return false;
        const std::uint16_t kCentre = 0x8000;
        const std::uint16_t x = (key == "color_x") ? axis : ((mem.have & kHaveX) ? mem.x : kCentre);
        const std::uint16_t y = (key == "color_y") ? axis : ((mem.have & kHaveY) ? mem.y : kCentre);
        return move_to_color(x, y);
    }
    if (key == "color_xy") {
        float fx = 0, fy = 0;
        if (input.type != ValueType::StringRef || !parse_pair(input.str, fx, fy)) return false;
        if (fx < 0.0f || fx > 1.0f || fy < 0.0f || fy > 1.0f) return false;
        // z2m meta.applyRedFix (toZigbee.ts light_color): x 0.701 / y 0.299 (Home Assistant's red) goes
        // out as 0.7006 / 0.2993, which bulbs like Innr RB 185 C follow.
        if (red_fix && std::fabs(fx - 0.701f) < 1e-6f && std::fabs(fy - 0.299f) < 1e-6f)
            return move_to_color(zhc::color::xy_to_wire(0.7006), zhc::color::xy_to_wire(0.2993));
        return move_to_color(static_cast<std::uint16_t>(fx * 65535.0f + 0.5f),
                             static_cast<std::uint16_t>(fy * 65535.0f + 0.5f));
    }
    if (key == "color_hs") {
        float h = 0, sat = 0;
        if (input.type != ValueType::StringRef || !parse_pair(input.str, h, sat)) return false;
        if (h < 0.0f || h > 360.0f || sat < 0.0f || sat > 100.0f) return false;
        return move_to_hs(h, sat);
    }
    if (key == "color_hex" || key == "color") {
        // `color` also takes "rgb(r, g, b)" and a bare "rrggbb"; `color_hex` only "#rrggbb".
        // Both convert as z2m does (color_hex.hpp), so the same colour is the same frame.
        zhc::color::Rgb rgb{};
        if (input.type != ValueType::StringRef) return false;
        if (!(key == "color" ? zhc::color::parse_color(input.str, rgb) : zhc::color::parse_hex(input.str, rgb)))
            return false;
        if (rgb.r == 0 && rgb.g == 0 && rgb.b == 0) return false;   // black has no colour
        if (color_hex_support(def).mode == kColorModes[0]) {        // an HS-only light
            // z2m's ColorRGB.toHSV() through utils.mapNumberRange(hue, 0, 360, 0, 254) and
            // (saturation 0..100, 0, 254).
            double hue = 0, sat01 = 0;
            zhc::color::rgb_to_hs(rgb, hue, sat01);
            return send_hs(static_cast<std::uint8_t>(std::floor(hue * 254.0 / 360.0 + 0.5)),
                           static_cast<std::uint8_t>(std::floor(sat01 * 100.0 * 254.0 / 100.0 + 0.5)),
                           static_cast<float>(hue));
        }
        double x = 0, y = 0;
        if (!zhc::color::rgb_to_xy(rgb, x, y)) return false;
        if (red_fix && std::fabs(x - 0.701) < 1e-9 && std::fabs(y - 0.299) < 1e-9) { x = 0.7006; y = 0.2993; }
        return move_to_color(zhc::color::xy_to_wire(x), zhc::color::xy_to_wire(y));
    }
    if (key == "hue") {
        std::uint8_t hue = 0;
        if (!color_u8_arg(input, hue)) return false;
        if (enhanced) {
            // z2m supportsEnhancedHue: enhancedMoveToHue (0x40): enhancedHue u16 LE (the 0..254 hue as
            // degrees, round(deg * 65535 / 360)), direction u8, transition u16 LE, options.
            if (!write_header(out_frame, 0x40, /*payload_len=*/5 + opt, out_size)) return false;
            const std::uint16_t eh = static_cast<std::uint16_t>(std::floor(hue * 65535.0 / 254.0 + 0.5));
            out_frame[3] = static_cast<std::uint8_t>(eh & 0xFF);
            out_frame[4] = static_cast<std::uint8_t>(eh >> 8);
            out_frame[5] = 0x00;
            out_frame[6] = tl;
            out_frame[7] = th;
            options(8);
        } else {
            // moveToHue (0x00): hue u8, direction u8 (0=shortest), transition u16 LE, options.
            if (!write_header(out_frame, 0x00, /*payload_len=*/4 + opt, out_size)) return false;
            out_frame[3] = hue;
            out_frame[4] = 0x00;
            out_frame[5] = tl;
            out_frame[6] = th;
            options(7);
        }
        mem.hue = hue; mem.have |= kHaveHue;
        set_mode(mem, kModeHs);
        remember();
        return true;
    }
    if (key == "saturation") {
        std::uint8_t sat = 0;
        if (!color_u8_arg(input, sat)) return false;
        // moveToSaturation (0x03): saturation u8, transition u16 LE, options.
        if (!write_header(out_frame, 0x03, /*payload_len=*/3 + opt, out_size)) return false;
        out_frame[3] = sat;
        out_frame[4] = tl;
        out_frame[5] = th;
        options(6);
        mem.sat = sat; mem.have |= kHaveSat;
        set_mode(mem, kModeHs);
        remember();
        return true;
    }
    return false;
}

extern const TzConverter kTzColor{
    .key          = nullptr,
    .cluster      = "lightingColorCtrl",
    .cluster_id   = 0x0300,
    .command_id   = 0x07,
    .fn           = tz_color,
    .user_config  = nullptr,
};

// kTzColor with hue/saturation writes as enhancedMoveToHueAndSaturation (0x43) / enhancedMoveToHue
// (0x40), kTzColor without the options bytes, and with z2m's red fix: the same encoder, switched by
// user_config (ColorTzFlags).
namespace {
constexpr ColorTzFlags kEnhancedHueFlags{.enhanced = true, .short_form = false, .red_fix = false};
constexpr ColorTzFlags kShortColorFlags{.enhanced = false, .short_form = true, .red_fix = false};
constexpr ColorTzFlags kRedFixFlags{.enhanced = false, .short_form = false, .red_fix = true};
constexpr ColorTzFlags kEnhancedHueRedFixFlags{.enhanced = true, .short_form = false, .red_fix = true};
}  // namespace
extern const TzConverter kTzColorRedFix{
    .key          = nullptr,
    .cluster      = "lightingColorCtrl",
    .cluster_id   = 0x0300,
    .command_id   = 0x07,
    .fn           = tz_color,
    .user_config  = &kRedFixFlags,
};
extern const TzConverter kTzColorEnhancedHueRedFix{
    .key          = nullptr,
    .cluster      = "lightingColorCtrl",
    .cluster_id   = 0x0300,
    .command_id   = 0x07,
    .fn           = tz_color,
    .user_config  = &kEnhancedHueRedFixFlags,
};
extern const TzConverter kTzColorEnhancedHue{
    .key          = nullptr,
    .cluster      = "lightingColorCtrl",
    .cluster_id   = 0x0300,
    .command_id   = 0x07,
    .fn           = tz_color,
    .user_config  = &kEnhancedHueFlags,
};
extern const TzConverter kTzColorShort{
    .key          = nullptr,
    .cluster      = "lightingColorCtrl",
    .cluster_id   = 0x0300,
    .command_id   = 0x07,
    .fn           = tz_color,
    .user_config  = &kShortColorFlags,
};

// ── Light move / step converters, color_temp_startup ─────────────────
//
// z2m toZigbee.ts (v26.139.0): light_brightness_step 940, light_brightness_move
// 986, light_colortemp_step 1013, light_colortemp_move 1049,
// light_hue_saturation_step 1187, light_hue_saturation_move 1217,
// light_colortemp_startup 1429. Payload layouts: herdsman cluster.ts (genLevelCtrl
// 728-825, lightingColorCtrl 3898-4199).
//
// Each move / step claims several keys (wildcard `key`, the encoder abstains on
// the others) and sends optionsMask = optionsOverride = 0, as z2m's
// `optionalParams`. A bad value (NaN, infinity, out of range, a wrong type, a
// numeral text) makes the encoder return false. z2m's read-backs go through
// ctx.read_back: the adapter sends them delay_ms after the command.
namespace {

constexpr std::uint16_t kClsOnOff = 0x0006, kClsLevel = 0x0008, kClsColor = 0x0300;
constexpr std::uint16_t kAttrOnOffOnOff = 0x0000, kAttrCurrentLevel = 0x0000;
constexpr std::uint16_t kAttrCurrentHue = 0x0000, kAttrCurrentSat = 0x0001;
constexpr std::uint16_t kAttrColorTemp = 0x0007, kAttrColorMode = 0x0008;

// A whole-number argument: Uint, Int, or a Float rounded to the nearest. NaN,
// infinity, every other type and anything past 2^53 (far beyond every field
// here) are refused, which keeps the casts defined.
bool ms_whole(const Value& v, std::int64_t& out) {
    constexpr std::int64_t kLim = std::int64_t{1} << 53;
    switch (v.type) {
        case ValueType::Uint:
            if (v.u > static_cast<std::uint64_t>(kLim)) return false;
            out = static_cast<std::int64_t>(v.u);
            return true;
        case ValueType::Int:
            if (v.i > kLim || v.i < -kLim) return false;
            out = v.i;
            return true;
        case ValueType::Float:
            if (!(v.f > -9.0e15f && v.f < 9.0e15f)) return false;   // NaN fails both
            out = std::llround(static_cast<double>(v.f));
            return true;
        default:
            return false;
    }
}

// The input is the text `word`; `nocase` = ASCII case-insensitive (z2m
// lower-cases color_temp_move's words, but compares "stop" elsewhere as is).
bool ms_word(const Value& v, const char* word, bool nocase) {
    if (v.type != ValueType::StringRef || !v.str) return false;
    const char* a = v.str;
    for (; *a && *word; ++a, ++word) {
        char c = *a;
        if (nocase && c >= 'A' && c <= 'Z') c = static_cast<char>(c + ('a' - 'A'));
        if (c != *word) return false;
    }
    return *a == '\0' && *word == '\0';
}

std::int64_t ms_abs(std::int64_t v) { return v < 0 ? -v : v; }

// Ask for a read of `attr` on `cluster` (at most two per command).
void ms_read(RuntimeContext& ctx, std::uint16_t cluster, std::uint16_t attr) {
    TzReadBack& rb = ctx.read_back;
    if (rb.count >= 2) return;
    rb.cluster[rb.count] = cluster;
    rb.attr[rb.count]    = attr;
    ++rb.count;
}
void ms_read_after(RuntimeContext& ctx, std::uint32_t ms) {
    ctx.read_back.delay_ms = static_cast<std::uint16_t>(ms > 0xFFFF ? 0xFFFF : ms);
}
void ms_put16(std::span<std::uint8_t> out, std::size_t at, std::uint32_t v) {
    out[at]     = static_cast<std::uint8_t>(v & 0xFF);
    out[at + 1] = static_cast<std::uint8_t>((v >> 8) & 0xFF);
}

// genLevelCtrl move 0x01 / moveWithOnOff 0x05: movemode u8 (0 up, 1 down), rate u8,
// options 00 00 (toZigbee.ts:1004-1009). "stop" or 0: stop 0x03 (options only),
// then z2m cannot know where the light ended and reads genOnOff onOff and
// genLevelCtrl currentLevel after 500 ms (toZigbee.ts:992-999).
bool tz_brightness_move(std::string_view key, const Value& input, const TzConverter&,
                        const PreparedDefinition&, RuntimeContext& ctx,
                        std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    const bool onoff = key == "brightness_move_onoff";
    if (!onoff && key != "brightness_move") return false;
    std::int64_t v = 0;
    bool stop = ms_word(input, "stop", false);
    if (!stop) {
        if (!ms_whole(input, v) || ms_abs(v) > 255) return false;
        stop = v == 0;
    }
    if (stop) {
        if (!write_header(out_frame, 0x03, /*payload_len=*/2, out_size)) return false;
        out_frame[3] = 0x00;
        out_frame[4] = 0x00;
        ms_read(ctx, kClsOnOff, kAttrOnOffOnOff);
        ms_read(ctx, kClsLevel, kAttrCurrentLevel);
        ms_read_after(ctx, 500);
        return true;
    }
    if (!write_header(out_frame, onoff ? 0x05 : 0x01, /*payload_len=*/4, out_size)) return false;
    out_frame[3] = v > 0 ? 0x00 : 0x01;
    out_frame[4] = static_cast<std::uint8_t>(ms_abs(v));
    out_frame[5] = 0x00;
    out_frame[6] = 0x00;
    return true;
}

// genLevelCtrl step 0x02 / stepWithOnOff 0x06: stepmode u8 (0 up, 1 down; a step
// of 0 is "down", toZigbee.ts:952), stepsize u8, transtime u16 (the command's
// `transition`), options 00 00. A step of 0 moves nothing: z2m reads currentLevel
// back (toZigbee.ts:964-968), at once.
bool tz_brightness_step(std::string_view key, const Value& input, const TzConverter&,
                        const PreparedDefinition&, RuntimeContext& ctx,
                        std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    const bool onoff = key == "brightness_step_onoff";
    if (!onoff && key != "brightness_step") return false;
    std::int64_t v = 0;
    if (!ms_whole(input, v) || ms_abs(v) > 255) return false;
    if (!write_header(out_frame, onoff ? 0x06 : 0x02, /*payload_len=*/6, out_size)) return false;
    out_frame[3] = v > 0 ? 0x00 : 0x01;
    out_frame[4] = static_cast<std::uint8_t>(ms_abs(v));
    ms_put16(out_frame, 5, transition_time(ctx));
    out_frame[7] = 0x00;
    out_frame[8] = 0x00;
    if (v == 0) ms_read(ctx, kClsLevel, kAttrCurrentLevel);
    return true;
}

// lightingColorCtrl moveColorTemp 0x4B: movemode u8 (1 up, 3 down, 0 stop), rate u16,
// minimum u16, maximum u16, options 00 00.
//   A number: 0 stops (rate 1), else rate |v|, limits 0..600 (toZigbee.ts:1056-1057,
//   1083-1094). The words stop / release / 0 (rate 1, mode 0), up / 1 and down
//   (rate 55, modes 1 / 3; z2m takes the message's own `rate` when it has one, an
//   encoder sees one key), all lower-cased first, with the legacy limits 153..370
//   (toZigbee.ts:1066-1081). z2m's object form {rate, minimum, maximum} is not ported.
//   A stop reads colorTemperature and colorMode after 100 ms (toZigbee.ts:1143-1150).
bool tz_color_temp_move(std::string_view key, const Value& input, const TzConverter&,
                        const PreparedDefinition&, RuntimeContext& ctx,
                        std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "color_temp_move" && key != "colortemp_move") return false;
    std::uint8_t mode = 0;
    std::uint32_t rate = 1, mn = 0, mx = 600;
    if (input.type == ValueType::StringRef) {
        if (ms_word(input, "stop", true) || ms_word(input, "release", true) || ms_word(input, "0", true)) {
            mode = 0; rate = 1;
        } else if (ms_word(input, "up", true) || ms_word(input, "1", true)) {
            mode = 1; rate = 55;
        } else if (ms_word(input, "down", true)) {
            mode = 3; rate = 55;
        } else {
            return false;
        }
        mn = 153; mx = 370;
    } else {
        std::int64_t v = 0;
        if (!ms_whole(input, v) || ms_abs(v) > 0xFFFF) return false;
        if (v != 0) { mode = v > 0 ? 1 : 3; rate = static_cast<std::uint32_t>(ms_abs(v)); }
    }
    if (!write_header(out_frame, 0x4B, /*payload_len=*/9, out_size)) return false;
    out_frame[3] = mode;
    ms_put16(out_frame, 4, rate);
    ms_put16(out_frame, 6, mn);
    ms_put16(out_frame, 8, mx);
    out_frame[10] = 0x00;
    out_frame[11] = 0x00;
    if (mode == 0) {
        ms_read(ctx, kClsColor, kAttrColorTemp);
        ms_read(ctx, kClsColor, kAttrColorMode);
        ms_read_after(ctx, 100);
    }
    return true;
}

// lightingColorCtrl stepColorTemp 0x4C: stepmode u8 (1 up, 3 down), stepsize u16,
// transtime u16 (the command's `transition`), minimum u16 = 0, maximum u16 = 600,
// options 00 00 (toZigbee.ts:1023-1036). z2m cannot know the result (limits, colour
// mode) and reads colorTemperature after 100 ms + the transition (toZigbee.ts:1043-1046).
bool tz_color_temp_step(std::string_view key, const Value& input, const TzConverter&,
                        const PreparedDefinition&, RuntimeContext& ctx,
                        std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "color_temp_step") return false;
    std::int64_t v = 0;
    if (!ms_whole(input, v) || ms_abs(v) > 0xFFFF) return false;
    if (!write_header(out_frame, 0x4C, /*payload_len=*/11, out_size)) return false;
    const std::uint16_t t = transition_time(ctx);
    out_frame[3] = v > 0 ? 0x01 : 0x03;
    ms_put16(out_frame, 4, static_cast<std::uint32_t>(ms_abs(v)));
    ms_put16(out_frame, 6, t);
    ms_put16(out_frame, 8, 0);
    ms_put16(out_frame, 10, 600);
    out_frame[12] = 0x00;
    out_frame[13] = 0x00;
    ms_read(ctx, kClsColor, kAttrColorTemp);
    ms_read_after(ctx, 100u + 100u * t);
    return true;
}

// moveHue 0x01 / moveSaturation 0x04: movemode u8 (1 up, 3 down, 0 stop), rate u8,
// options 00 00. "stop" or 0: mode 0, rate 1 (toZigbee.ts:1229-1231); a stop reads the
// attribute (currentHue / currentSaturation) and colorMode after 100 ms
// (toZigbee.ts:1242-1246).
bool tz_hue_sat_move(std::string_view key, const Value& input, const TzConverter&,
                     const PreparedDefinition&, RuntimeContext& ctx,
                     std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    const bool hue = key == "hue_move";
    if (!hue && key != "saturation_move") return false;
    std::int64_t v = 0;
    bool stop = ms_word(input, "stop", false);
    if (!stop) {
        if (!ms_whole(input, v) || ms_abs(v) > 255) return false;
        stop = v == 0;
    }
    if (!write_header(out_frame, hue ? 0x01 : 0x04, /*payload_len=*/4, out_size)) return false;
    out_frame[3] = stop ? 0x00 : (v > 0 ? 0x01 : 0x03);
    out_frame[4] = stop ? 0x01 : static_cast<std::uint8_t>(ms_abs(v));
    out_frame[5] = 0x00;
    out_frame[6] = 0x00;
    if (stop) {
        ms_read(ctx, kClsColor, hue ? kAttrCurrentHue : kAttrCurrentSat);
        ms_read(ctx, kClsColor, kAttrColorMode);
        ms_read_after(ctx, 100);
    }
    return true;
}

// stepHue 0x02 / stepSaturation 0x05: stepmode u8 (1 up, 3 down), stepsize u8,
// transtime u8 (cluster.ts:3914-3921, 3963-3970: not u16 as in the level and
// colour-temperature steps; the command's `transition` clamped to 255), options 00 00.
// z2m reads the attribute and colorMode after 100 ms + the transition
// (toZigbee.ts:1210-1213); the wait is for the transtime that was sent.
bool tz_hue_sat_step(std::string_view key, const Value& input, const TzConverter&,
                     const PreparedDefinition&, RuntimeContext& ctx,
                     std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    const bool hue = key == "hue_step";
    if (!hue && key != "saturation_step") return false;
    std::int64_t v = 0;
    if (!ms_whole(input, v) || ms_abs(v) > 255) return false;
    if (!write_header(out_frame, hue ? 0x02 : 0x05, /*payload_len=*/5, out_size)) return false;
    const std::uint16_t t = transition_time(ctx) > 0xFF ? std::uint16_t{0xFF} : transition_time(ctx);
    out_frame[3] = v > 0 ? 0x01 : 0x03;
    out_frame[4] = static_cast<std::uint8_t>(ms_abs(v));
    out_frame[5] = static_cast<std::uint8_t>(t);
    out_frame[6] = 0x00;
    out_frame[7] = 0x00;
    ms_read(ctx, kClsColor, hue ? kAttrCurrentHue : kAttrCurrentSat);
    ms_read(ctx, kClsColor, kAttrColorMode);
    ms_read_after(ctx, 100u + 100u * t);
    return true;
}

// color_temp_startup: write startUpColorTemperature (lightingColorCtrl 0x4010, u16,
// data type 0x21). The words warmest = the range's maximum, warm 454, neutral 370,
// cool 250, coolest = its minimum, previous 65535 (toZigbee.ts:1433); a number or a
// word is clamped to the range except 65535 = "previous" (toZigbee.ts:1444). The range
// is the definition's color_temp expose; without one z2m's default for a color_temp
// expose, 150..500 (exposes.ts:481 `range = [150, 500]`; z2m's own clamp reads the
// device's colorTempPhysicalMin / Max, which this library has no copy of).
bool tz_color_temp_startup(std::string_view key, const Value& input, const TzConverter&,
                           const PreparedDefinition& def, RuntimeContext&,
                           std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    if (key != "color_temp_startup") return false;
    std::int32_t lo = 0, hi = 0, step = 0;
    if (!color_temp_range(def, lo, hi) && !default_numeric_range("color_temp", lo, hi, step)) return false;
    std::int64_t v = 0;
    if (input.type == ValueType::StringRef) {
        if (ms_word(input, "warmest", false))       v = hi;
        else if (ms_word(input, "warm", false))     v = 454;
        else if (ms_word(input, "neutral", false))  v = 370;
        else if (ms_word(input, "cool", false))     v = 250;
        else if (ms_word(input, "coolest", false))  v = lo;
        else if (ms_word(input, "previous", false)) v = 65535;
        else return false;
    } else if (!ms_whole(input, v)) {
        return false;
    }
    if (v != 65535) v = v < lo ? lo : (v > hi ? hi : v);
    if (out_frame.size() < 8) return false;
    // writeAttributes (0x02): frame control 0x10 (profile-wide), TSN left to the adapter.
    out_frame[0] = 0x10; out_frame[1] = 0x00; out_frame[2] = 0x02;
    out_frame[3] = 0x10; out_frame[4] = 0x40;       // attr 0x4010 LE
    out_frame[5] = 0x21;                            // data type u16
    ms_put16(out_frame, 6, static_cast<std::uint32_t>(v));
    out_size = 8;
    return true;
}

// z2m fz.color_colortemp, attribute startUpColorTemperature (fromZigbee.ts:705-707).
bool fz_color_temp_startup(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                           RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("16400");     // attr 0x4010 = 16400
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = v->u;
    out.put("color_temp_startup", o);
    return true;
}

// z2m fz.level_config (fromZigbee.ts:628) with the composite's features as flat
// keys: genLevelCtrl onOffTransitionTime 0x0010, onTransitionTime 0x0012 and
// offTransitionTime 0x0013 in seconds (raw / 10; 65535 "disabled" on the last two),
// onLevel 0x0011 (255 "previous"), startUpCurrentLevel 0x4000 (255 "previous",
// 0 "minimum"), options 0x000F bit 0 execute_if_off.
// Publishes only the features the definition exposes (z2m's withLevelConfig(features) names them; its
// fz.level_config output of a feature the light lacks never reaches an expose).
bool fz_level_config(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition& def,
                     RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    auto get = [&](const char* id, std::uint64_t& n) {
        const Value* v = msg.payload.find(id);
        if (!v || (v->type != ValueType::Uint && v->type != ValueType::Bool)) return false;
        n = v->type == ValueType::Bool ? (v->b ? 1 : 0) : v->u;
        return true;
    };
    auto put = [&](const char* key, Value o) {
        if (has_expose_or_suffixed(def, key)) any = out.put(key, o) || any;
    };
    auto word = [](const char* w) { Value o{}; o.type = ValueType::StringRef; o.str = w; return o; };
    auto whole = [](std::uint64_t n) { Value o{}; o.type = ValueType::Uint; o.u = n; return o; };
    auto secs = [](std::uint64_t n) { Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(n) / 10.0f; return o; };
    std::uint64_t n = 0;
    if (get("16", n)) put("on_off_transition_time", secs(n));
    if (get("18", n)) put("on_transition_time", n == 65535 ? word("disabled") : secs(n));
    if (get("19", n)) put("off_transition_time", n == 65535 ? word("disabled") : secs(n));
    if (get("16384", n)) put("current_level_startup", n == 255 ? word("previous") : n == 0 ? word("minimum") : whole(n));
    if (get("17", n)) put("on_level", n == 255 ? word("previous") : whole(n));
    if (get("15", n)) { Value o{}; o.type = ValueType::Bool; o.b = (n & 1) != 0; put("execute_if_off", o); }
    return any;
}

// z2m tz.level_config (toZigbee.ts:740), one feature per key: the times in seconds
// (x 10, 0..65535; on/off_transition_time above 65535 send 65534, "disabled" 65535),
// on_level ("previous" 255, above 255 → 254, below 1 → 1), current_level_startup
// ("previous" 255, "minimum" 0, above 255 → 254, below 0 → 1), execute_if_off as
// options bit 0. A genLevelCtrl writeAttributes.
bool tz_level_config(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                     RuntimeContext&, std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    double d = 0;
    bool number = true;
    if (input.type == ValueType::Float)     d = input.f;
    else if (input.type == ValueType::Uint) d = static_cast<double>(input.u);
    else if (input.type == ValueType::Int)  d = static_cast<double>(input.i);
    else number = false;
    number = number && std::isfinite(d);
    std::uint16_t attr = 0;
    std::uint8_t type = 0x20;
    double v = 0;
    if (key == "on_off_transition_time") {
        if (!number) return false;
        attr = 0x0010; type = 0x21;
        v = std::clamp(d * 10, 0.0, 65535.0);
    } else if (key == "on_transition_time" || key == "off_transition_time") {
        attr = key == "on_transition_time" ? 0x0012 : 0x0013; type = 0x21;
        if (ms_word(input, "disabled", true)) v = 65535;
        else if (number) v = d * 10 > 65535 ? 65534 : std::max(d * 10, 0.0);
        else return false;
    } else if (key == "on_level") {
        attr = 0x0011;
        if (ms_word(input, "previous", true)) v = 255;
        else if (number) v = d > 255 ? 254 : std::max(d, 1.0);
        else return false;
    } else if (key == "current_level_startup") {
        attr = 0x4000;
        if (ms_word(input, "previous", true)) v = 255;
        else if (ms_word(input, "minimum", true)) v = 0;
        else if (number) v = d > 255 ? 254 : d < 0 ? 1 : d;
        else return false;
    } else if (key == "execute_if_off") {
        attr = 0x000F; type = 0x18;
        if (input.type == ValueType::Bool) v = input.b ? 1 : 0;
        else if (number) v = d != 0 ? 1 : 0;
        else return false;
    } else {
        return false;
    }
    const std::size_t n = type == 0x21 ? 8 : 7;
    if (out_frame.size() < n) return false;
    const auto raw = static_cast<std::uint32_t>(std::llround(v));
    // writeAttributes (0x02): frame control 0x10 (profile-wide), TSN left to the adapter.
    out_frame[0] = 0x10; out_frame[1] = 0x00; out_frame[2] = 0x02;
    out_frame[3] = static_cast<std::uint8_t>(attr & 0xFF);
    out_frame[4] = static_cast<std::uint8_t>(attr >> 8);
    out_frame[5] = type;
    if (type == 0x21) ms_put16(out_frame, 6, raw);
    else out_frame[6] = static_cast<std::uint8_t>(raw);
    out_size = n;
    return true;
}

}  // namespace

extern const FzConverter kFzLevelConfig{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_level_config },
    .user_config       = nullptr,
};
extern const TzConverter kTzLevelConfig{
    .key = nullptr, .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x02,   // writeAttributes
    .fn = tz_level_config, .user_config = nullptr,
};

extern const TzConverter kTzColorTempStartup{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300, .command_id = 0x02,   // writeAttributes
    .fn = tz_color_temp_startup, .user_config = nullptr,
};
extern const TzConverter kTzBrightnessMove{
    .key = nullptr, .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x01,
    .fn = tz_brightness_move, .user_config = nullptr,
};
extern const TzConverter kTzBrightnessStep{
    .key = nullptr, .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x02,
    .fn = tz_brightness_step, .user_config = nullptr,
};
extern const TzConverter kTzColorTempMove{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300, .command_id = 0x4B,
    .fn = tz_color_temp_move, .user_config = nullptr,
};
extern const TzConverter kTzColorTempStep{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300, .command_id = 0x4C,
    .fn = tz_color_temp_step, .user_config = nullptr,
};
extern const TzConverter kTzHueSatMove{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300, .command_id = 0x01,
    .fn = tz_hue_sat_move, .user_config = nullptr,
};
extern const TzConverter kTzHueSatStep{
    .key = nullptr, .cluster = "lightingColorCtrl", .cluster_id = 0x0300, .command_id = 0x02,
    .fn = tz_hue_sat_step, .user_config = nullptr,
};
extern const FzConverter kFzColorTempStartup{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_color_temp_startup },
    .user_config       = nullptr,
};

bool writes_generic_color_temp(const PreparedDefinition& def) {
    for (std::uint8_t i = 0; def.to_zigbee && i < def.to_zigbee_count; i++)
        if (def.to_zigbee[i] && def.to_zigbee[i]->fn == tz_color_temp) return true;
    return false;
}

ColorHexSupport color_hex_support(const PreparedDefinition& def) {
    ColorHexSupport s{};
    for (std::uint8_t i = 0; def.from_zigbee && i < def.from_zigbee_count; i++)
        if (def.from_zigbee[i] == &kFzColor) s.read = true;
    for (std::uint8_t i = 0; def.to_zigbee && i < def.to_zigbee_count; i++)
        if (def.to_zigbee[i] && def.to_zigbee[i]->fn == tz_color) s.write = true;   // kTzColor and its variants
    const bool xy = has_expose(def, "color_x") || has_expose(def, "color_xy");
    const bool hs = has_expose(def, "hue") || has_expose(def, "color_hs");
    s.mode = (hs && !xy) ? kColorModes[0] : kColorModes[1];
    return s;
}

// ponytail: reads the device's memory (24) — on a two-colour-endpoint def the first colour
// light's, which is the bare key's on the Dymera (default endpoint 11). The hub mirrors bare
// colour keys and any `_l…` suffix (device_cmd is_channel_suffix: _l1, _left, _lower …), so no
// Dymera write (top / bottom) reads it; pass the endpoint here if a two-colour def with such
// labels arrives.
ColorState color_state(RuntimeContext& ctx) {
    ColorState s{};
    ColorMem mem{};
    if (!color_mem_load(ctx, static_cast<int>(kColorMemOff), mem)) return s;
    mem_hex(mem, s.hex);
    s.mode = mode_name(mem);
    return s;
}

// ── tz_lock (closuresDoorLock 0x0101) ───────────────────────────────
//
// Accepts "state" StringRef "LOCK" / "UNLOCK" → cmd 0x00 / 0x01.
bool tz_lock(std::string_view key, const Value& input,
              const TzConverter&,
              const PreparedDefinition&, RuntimeContext&,
              std::span<std::uint8_t> out_frame,
              std::size_t& out_size) {
    out_size = 0;
    if (key != "state") return false;
    std::uint8_t cmd;
    if (input.type == ValueType::StringRef && input.str) {
        if      (std::strcmp(input.str, "LOCK")   == 0) cmd = 0x00;
        else if (std::strcmp(input.str, "UNLOCK") == 0) cmd = 0x01;
        else return false;
    } else if (input.type == ValueType::Bool) {
        cmd = input.b ? 0x00 : 0x01;   // true = LOCK
    } else if (input.type == ValueType::Uint) {
        cmd = input.u ? 0x00 : 0x01;   // 1 = LOCK, 0 = UNLOCK
    } else {
        return false;
    }
    // z2m tz.lock sends lockDoor / unlockDoor {pincodevalue: ""}: one 0x00 length byte (W6-T4 fix M-4).
    if (!write_header(out_frame, cmd, /*payload_len=*/1, out_size)) return false;
    out_frame[3] = 0x00;
    return true;
}

extern const TzConverter kTzLock{
    .key          = "state",
    .cluster      = "closuresDoorLock",
    .cluster_id   = 0x0101,
    .command_id   = 0x00,
    .fn           = tz_lock,
    .user_config  = nullptr,
};

// ── tz_thermostat (hvacThermostat 0x0201 writeAttributes) ──────────
//
//   "occupied_heating_setpoint" / "current_heating_setpoint"
//        → attr 0x0012, int16 in 0.01 °C. Input °C (Float/Int/Uint):
//          21.5 → 2150, 21 → 2100, rounded to 0.01 °C. Refused outside
//          kThermostatTempMin..Max — a reading already in 0.01 °C
//          (2150) used to go out as 2150 × 100 cut to 16 bits = 183.92 °C.
//   "system_mode" → attr 0x001C, enum8 (z2m's mode words, or the number
//          as Uint; an unknown word writes 0 = off, as z2m).
// Both are profile-wide writeAttributes (fc 0x10) built by
// tz_zcl_write_attr. This used to emit fc 0x11 (cluster-specific), which
// on hvacThermostat is command 0x02 GetWeeklySchedule, not a write.
namespace {
constexpr ZclWriteSpec kSpecHeatingSetpoint = thermostat_celsius_spec(nullptr, 0x0012);
// z2m tz.thermostat_system_mode: getKey(constants.thermostatSystemModes) — a mode word, else the value as given
// (a number goes out as is, an unknown word as 0), W6-H2.
constexpr ZclWriteLookup kSystemModes[] = {
    {"off", 0}, {"auto", 1}, {"cool", 3}, {"heat", 4}, {"emergency_heating", 5}, {"precooling", 6},
    {"fan_only", 7}, {"dry", 8}, {"sleep", 9},
    {"emergency heating", 5}, {"Sleep", 9},   // z2m legacy.thermostatSystemModes (getKey's second table)
};
constexpr ZclWriteSpec kSpecSystemMode{nullptr, 0x001C, 0x30, 0, kSystemModes, sizeof(kSystemModes) / sizeof(kSystemModes[0]),
                                       kZclWriteGetKey};
}  // namespace

bool tz_thermostat(std::string_view key, const Value& input,
                    const TzConverter& self,
                    const PreparedDefinition& def, RuntimeContext& ctx,
                    std::span<std::uint8_t> out_frame,
                    std::size_t& out_size) {
    out_size = 0;
    // As a catch-all (key == nullptr) it leaves a key to the definition's own converter of that key: never a value
    // that converter refused (dispatch falls through to the next converter), nor ahead of it (W6-H3 fix 1, C-1: a
    // word-only system_mode refused "away" and this wrote it as 0 = off). z2m uses the first converter with the key.
    if (!self.key) {
        for (std::uint8_t i = 0; i < def.to_zigbee_count; ++i)
            if (def.to_zigbee[i] && def.to_zigbee[i]->key && key == def.to_zigbee[i]->key) return false;
    }
    TzConverter attr = self;
    if (key == "occupied_heating_setpoint" || key == "current_heating_setpoint") {
        attr.user_config = &kSpecHeatingSetpoint;
    } else if (key == "system_mode" &&
               (input.type == ValueType::StringRef || input.type == ValueType::Uint)) {
        attr.user_config = &kSpecSystemMode;
    } else {
        return false;
    }
    return tz_zcl_write_attr(key, input, attr, def, ctx, out_frame, out_size);
}

extern const TzConverter kTzThermostat{
    .key          = nullptr,
    .cluster      = "hvacThermostat",
    .cluster_id   = 0x0201,
    .command_id   = 0x02,
    .fn           = tz_thermostat,
    .user_config  = nullptr,
};

// ── tz_warning (ssIasWd 0x0502) ─────────────────────────────────────
//
// startWarning (cmd 0x00) with z2m's defaults (tz.warning, m.iasWarning).
// z2m's `warning` is a composite (mode, level, strobe…); ez has no composite
// expose, so `warning` is a settable binary:
//   Bool true  — mode emergency, level medium, strobe on, 10 s.
//   Uint n     — the same warning for n seconds; 0 stops.
//   Bool false — m.iasWarning's stop: mode stop, level low, strobe off, 0 s.
//   Text       — z2m's warning object as "mode[,level[,strobe[,duration]]]",
//                e.g. "burglar,high,1,180", each left-out field at the default
//                above (rules and the alarm panel send it). Mode stop or 0 s stops.
//   Object     — z2m's composite as JSON text {mode, level, strobe, strobe_level, strobe_duty_cycle, duration},
//                each field as z2m's converter fills it: tz.warning (kTzWarning / kTzWarningReversed: stop keeps
//                level medium, strobe on, 10 s) or m.iasWarning (kTzIasWarning / kTzIasWarningReversed, ias_wd.hpp:
//                stop defaults to level low, strobe off, 0 s); strobe_duty_cycle × 10, strobe_level default medium.
// Payload: info u8, duration u16 LE, strobe duty cycle, strobe level (1 =
// medium outside the object). info = (mode << 4) | (strobe << 2) | level, or
// reversed (WarningStyle) mode | (strobe << 4) | (level << 6).
bool warning_text(std::string_view s, unsigned& mode, unsigned& level, unsigned& strobe,
                  std::uint16_t& dur) {
    static constexpr std::string_view kLevels[] = {"low", "medium", "high", "very_high"};
    for (unsigned field = 0;; ++field) {
        const std::size_t comma = s.find(',');
        const std::string_view w = s.substr(0, comma);
        bool ok = false;
        if (field == 0) {
            for (const auto& e : kWarnModeLut)   // warning_simple's words (z2m's modes, plus ON/OFF/alarm)
                if (w == e.label) { mode = e.mode; ok = true; }
        } else if (field == 1) {
            for (unsigned i = 0; i < 4; ++i)
                if (w == kLevels[i]) { level = i; ok = true; }
        } else if (field == 2) {
            ok = w == "1" || w == "true" || w == "0" || w == "false";
            strobe = w == "1" || w == "true";
        } else if (field == 3) {
            unsigned long n = 0;
            const auto r = std::from_chars(w.data(), w.data() + w.size(), n);
            ok = !w.empty() && r.ec == std::errc() && r.ptr == w.data() + w.size();
            dur = static_cast<std::uint16_t>(n > 0xFFFF ? 0xFFFF : n);
        }
        if (!ok) return false;
        if (comma == std::string_view::npos) return true;
        s.remove_prefix(comma + 1);
    }
}

struct WarningStyle { bool reversed; bool legacy; };   // legacy = tz.warning, else m.iasWarning
constexpr WarningStyle kWarningLegacy{false, true};
constexpr WarningStyle kWarningLegacyReversed{true, true};
constexpr WarningStyle kWarningModern{false, false};
constexpr WarningStyle kWarningModernReversed{true, false};

// z2m's warning object. False = refuse (a field outside z2m's lookups).
bool warning_object(const char* text, const WarningStyle& st, unsigned& mode, unsigned& level, unsigned& strobe,
                    std::uint16_t& dur, unsigned& duty, unsigned& slevel) {
    static constexpr const char* kModes[] = {"stop", "burglar", "fire", "emergency", "police_panic", "fire_panic",
                                             "emergency_panic"};
    static constexpr const char* kLevels[] = {"low", "medium", "high", "very_high"};
    auto pick = [](const char* w, const char* const* lut, unsigned n, unsigned& out) {
        for (unsigned i = 0; i < n; ++i) if (std::strcmp(w, lut[i]) == 0) { out = i; return true; }
        return false;
    };
    JsonSpan obj, f;
    char w[24];
    if (!json_parse(text, kTextMax + 1, obj) || obj.kind() != '{') return false;
    mode = 3;   // value.mode || "emergency"
    if (json_member(obj, "mode", f) && !json_is_null(f)) {
        if (!json_string(f, w, sizeof w)) return false;
        if (*w && !pick(w, kModes, 7, mode)) return false;
    }
    const bool stop = !st.legacy && mode == 0;
    level = stop ? 0 : 1;
    if (json_member(obj, "level", f) && !json_is_null(f)) {
        if (!json_string(f, w, sizeof w)) return false;
        if (*w && !pick(w, kLevels, 4, level)) return false;
    }
    bool b = !stop;
    if (json_member(obj, "strobe", f) && !json_is_null(f) && !json_bool(f, b)) return false;
    strobe = b ? 1 : 0;
    double d = stop ? 0 : 10;
    if (json_member(obj, "duration", f) && !json_is_null(f) && (!json_number(f, d) || d < 0 || d > 0xFFFF))
        return false;
    dur = static_cast<std::uint16_t>(d);
    d = 0;
    if (json_member(obj, "strobe_duty_cycle", f) && !json_is_null(f) &&
        (!json_number(f, d) || d < 0 || d > 10))   // z2m expose 0–10
        return false;
    duty = static_cast<unsigned>(d * 10 + 0.5);
    slevel = 1;
    if (json_member(obj, "strobe_level", f) && !json_is_null(f)) {
        if (!json_string(f, w, sizeof w) || !pick(w, kLevels, 4, slevel)) return false;
    }
    return true;
}

bool tz_warning(std::string_view key, const Value& input,
                 const TzConverter& self,
                 const PreparedDefinition&, RuntimeContext&,
                 std::span<std::uint8_t> out_frame,
                 std::size_t& out_size) {
    out_size = 0;
    if (key != "warning") return false;
    const WarningStyle& style = self.user_config ? *static_cast<const WarningStyle*>(self.user_config) : kWarningLegacy;
    unsigned mode = 3, level = 1, strobe = 1;   // emergency, medium, strobe on
    unsigned duty = 0, slevel = 1;
    std::uint16_t dur = 10;
    if (input.type == ValueType::StringRef && input.str && input.str[0] == '{') {
        if (!warning_object(input.str, style, mode, level, strobe, dur, duty, slevel)) return false;
        const unsigned info = style.reversed ? mode | (strobe << 4) | (level << 6) : (mode << 4) | (strobe << 2) | level;
        if (!write_header(out_frame, 0x00, /*payload_len=*/5, out_size)) return false;
        out_frame[3] = static_cast<std::uint8_t>(info);
        out_frame[4] = static_cast<std::uint8_t>(dur & 0xFF);
        out_frame[5] = static_cast<std::uint8_t>(dur >> 8);
        out_frame[6] = static_cast<std::uint8_t>(duty);
        out_frame[7] = static_cast<std::uint8_t>(slevel);
        return true;
    }
    if (input.type == ValueType::Bool) {
        if (!input.b) dur = 0;
    } else if (input.type == ValueType::Uint) {
        dur = static_cast<std::uint16_t>(input.u > 0xFFFF ? 0xFFFF : input.u);
    } else if (input.type != ValueType::StringRef || !input.str ||
               !warning_text(input.str, mode, level, strobe, dur)) {
        return false;
    }
    if (mode == 0 || dur == 0) {   // the stop: mode stop, level low, strobe off, 0 s
        mode = level = strobe = 0;
        dur = 0;
    }
    const unsigned info = style.reversed ? mode | (strobe << 4) | (level << 6)
                                         : (mode << 4) | (strobe << 2) | level;
    if (!write_header(out_frame, 0x00, /*payload_len=*/5, out_size)) {
        return false;
    }
    out_frame[3] = static_cast<std::uint8_t>(info);
    out_frame[4] = static_cast<std::uint8_t>(dur & 0xFF);
    out_frame[5] = static_cast<std::uint8_t>(dur >> 8);
    out_frame[6] = 0;   // strobe duty cycle
    out_frame[7] = 1;   // strobe level medium
    return true;
}

extern const TzConverter kTzWarning{
    .key          = "warning",
    .cluster      = "ssIasWd",
    .cluster_id   = 0x0502,
    .command_id   = 0x00,
    .fn           = tz_warning,
    .user_config  = &kWarningLegacy,
};

extern const TzConverter kTzWarningReversed{
    .key          = "warning",
    .cluster      = "ssIasWd",
    .cluster_id   = 0x0502,
    .command_id   = 0x00,
    .fn           = tz_warning,
    .user_config  = &kWarningLegacyReversed,
};
// m.iasWarning() / m.iasWarning({reversePayload: true}) (declared in ias_wd.hpp).
extern const TzConverter kTzIasWarning{
    .key = "warning", .cluster = "ssIasWd", .cluster_id = 0x0502, .command_id = 0x00,
    .fn = tz_warning, .user_config = &kWarningModern};
extern const TzConverter kTzIasWarningReversed{
    .key = "warning", .cluster = "ssIasWd", .cluster_id = 0x0502, .command_id = 0x00,
    .fn = tz_warning, .user_config = &kWarningModernReversed};

// ── tz_cover_position (closuresWindowCovering 0x0102) ───────────────
//
// Accepts:
//   "position" (Uint 0–100)          → goToLiftPercentage (0x05)
//   "state"    (StringRef "OPEN"|    → upOpen (0x00) / downClose (0x01)
//               "CLOSE"|"STOP")         / stop (0x02)
bool tz_cover_position(std::string_view key, const Value& input,
                        const TzConverter&,
                        const PreparedDefinition&, RuntimeContext&,
                        std::span<std::uint8_t> out_frame,
                        std::size_t& out_size) {
    out_size = 0;
    if (key == "position") {
        // z2m tz.cover_position_tilt on a coverInverted definition (no flip): assertNumber; herdsman keeps 0..100 and
        // cuts the uint8 toward zero (W6-H3 fix 5, F3-4: an Int or a fraction was refused).
        double v = 0;
        if (input.type == ValueType::Uint) v = static_cast<double>(input.u);
        else if (input.type == ValueType::Int) v = static_cast<double>(input.i);
        else if (input.type == ValueType::Float) v = input.f;
        else return false;
        if (!(v >= 0 && v <= 100)) return false;
        if (!write_header(out_frame, 0x05, /*payload_len=*/1, out_size)) {
            return false;
        }
        out_frame[3] = static_cast<std::uint8_t>(v);
        return true;
    }
    if (key == "state") {
        std::uint8_t cmd;
        if (input.type == ValueType::StringRef && input.str) {
            // z2m tz.cover_state: value.toLowerCase() in {open, close, stop, on → open, off → close} (W6-H3 fix 5).
            char w[8] = {};
            for (std::size_t i = 0; i + 1 < sizeof w && input.str[i]; ++i)
                w[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(input.str[i])));
            if (std::strlen(input.str) >= sizeof w) return false;
            if      (!std::strcmp(w, "open") || !std::strcmp(w, "on"))   cmd = 0x00;
            else if (!std::strcmp(w, "close") || !std::strcmp(w, "off")) cmd = 0x01;
            else if (!std::strcmp(w, "stop"))  cmd = 0x02;
            else return false;
        } else if (input.type == ValueType::Uint) {
            // SPA path: 0=OPEN, 1=CLOSE, 2=STOP — matches ZCL cmd IDs.
            if      (input.u == 0) cmd = 0x00;
            else if (input.u == 1) cmd = 0x01;
            else if (input.u == 2) cmd = 0x02;
            else return false;
        } else {
            return false;
        }
        return write_header(out_frame, cmd, /*payload_len=*/0, out_size);
    }
    return false;
}

extern const TzConverter kTzCoverPosition{
    .key          = nullptr,  // claims "position" + "state"
    .cluster      = "closuresWindowCovering",
    .cluster_id   = 0x0102,
    .command_id   = 0x05,
    .fn           = tz_cover_position,
    .user_config  = nullptr,
};

// ── tz_zcl_write_attr — generic writeAttributes encoder ──────────

namespace {

std::size_t zcl_type_len(std::uint8_t t) {
    switch (t) {
        case 0x08: return 1;   // data8 (W6-H3)
        case 0x09: return 2;   // data16 (Legrand deviceMode)
        case 0x0A: return 3;   // data24
        case 0x0B: return 4;   // data32
        case 0x10: return 1;   // boolean
        case 0x18: return 1;   // 8-bit bitmap
        case 0x19: return 2;   // 16-bit bitmap
        case 0x1B: return 4;   // 32-bit bitmap (Niko ledSyncMode)
        case 0x20: return 1;   // u8
        case 0x21: return 2;   // u16
        case 0x22: return 3;   // u24
        case 0x23: return 4;   // u32
        case 0x28: return 1;   // s8
        case 0x29: return 2;   // s16
        case 0x2B: return 4;   // s32 (DIYRuZ_AirSense pressure_offset, W6-T5b)
        case 0x30: return 1;   // enum8
        case 0x31: return 2;   // enum16
        case 0x39: return 4;   // single float (zcl_coerce_float)
        default:   return 0;
    }
}

// ── H7 = z2m (W6-H2): the input → the number herdsman writes, per z2m converter type ──
// z2m-source: lib/modernExtend.ts numeric / binary / enumLookup, lib/utils.ts getFromLookup / getKey,
// herdsman 11.3.0 src/zspec/zcl/utils.ts processAttributeWrite, src/buffalo/buffalo.ts write*.
// JavaScript's own conversions, for the values a hub sends: Number(text) (decimal, 0x hex, blank = 0, else NaN),
// parseFloat / parseInt (a leading number, else NaN), String(number) (a whole number without ".0", else the
// shortest form that reads back) and truthiness.
bool js_blank(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v'; }

double js_number(const char* s) {
    while (*s && js_blank(*s)) ++s;
    const char* e = s + std::strlen(s);
    while (e > s && js_blank(e[-1])) --e;
    if (s == e) return 0.0;
    std::string t(s, static_cast<std::size_t>(e - s));
    if (t.size() > 2 && t[0] == '0' && (t[1] == 'x' || t[1] == 'X')) {
        double v = 0;
        for (std::size_t i = 2; i < t.size(); ++i) {
            const char c = t[i];
            const int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10
                        : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
            if (d < 0) return std::nan("");
            v = v * 16 + d;
        }
        return v;
    }
    if (t == "Infinity" || t == "+Infinity") return HUGE_VAL;
    if (t == "-Infinity") return -HUGE_VAL;
    // ponytail: decimal / exponent only; JS's 0b / 0o prefixes read as NaN here.
    for (char c : t)
        if (!((c >= '0' && c <= '9') || c == '.' || c == 'e' || c == 'E' || c == '+' || c == '-')) return std::nan("");
    char* end = nullptr;
    const double v = std::strtod(t.c_str(), &end);
    return end && *end == '\0' ? v : std::nan("");
}

double js_parse_float(const char* s) {
    while (*s && js_blank(*s)) ++s;
    const char* p = s;
    if (*p == '+' || *p == '-') ++p;
    const char* digits = p;
    while (*p >= '0' && *p <= '9') ++p;
    if (*p == '.') { ++p; while (*p >= '0' && *p <= '9') ++p; }
    if (p == digits || (p == digits + 1 && *digits == '.')) return std::nan("");
    if (*p == 'e' || *p == 'E') {
        const char* q = p + 1;
        if (*q == '+' || *q == '-') ++q;
        if (*q >= '0' && *q <= '9') { while (*q >= '0' && *q <= '9') ++q; p = q; }
    }
    return std::strtod(std::string(s, static_cast<std::size_t>(p - s)).c_str(), nullptr);
}

double js_parse_int(const char* s) {
    while (*s && js_blank(*s)) ++s;
    const bool neg = *s == '-';
    if (*s == '+' || *s == '-') ++s;
    if (!(*s >= '0' && *s <= '9')) return std::nan("");
    double v = 0;
    while (*s >= '0' && *s <= '9') v = v * 10 + (*s++ - '0');
    return neg ? -v : v;
}

// String(number) as JavaScript spells it, for a label that names a number ("60", "0.5").
void js_string(double d, char (&buf)[32]) {
    if (d == std::floor(d) && std::fabs(d) < 1e21) { std::snprintf(buf, sizeof buf, "%.0f", d); return; }
    for (int p = 1; p <= 17; ++p) {
        std::snprintf(buf, sizeof buf, "%.*g", p, d);
        if (std::strtod(buf, nullptr) == d) return;
    }
}

// Math.round: half up, and -0 for -0.5 <= x < 0 (a single float sends that sign).
double js_round(double x) {
    const double r = std::floor(x + 0.5);
    return r == 0 && std::signbit(x) ? -0.0 : r;
}

bool number_of(const Value& in, double& d) {
    if (in.type == ValueType::Uint)  { d = static_cast<double>(in.u); return true; }
    if (in.type == ValueType::Int)   { d = static_cast<double>(in.i); return true; }
    if (in.type == ValueType::Float) { d = static_cast<double>(in.f); return true; }
    return false;
}

// herdsman's `+value` on what a converter passes through as given.
double js_coerce(const Value& in) {
    double d = 0;
    if (number_of(in, d)) return d;
    if (in.type == ValueType::Bool) return in.b ? 1.0 : 0.0;
    if (in.type == ValueType::StringRef && in.str) return js_number(in.str);
    return std::nan("");
}

bool js_truthy(const Value& in) {
    double d = 0;
    if (number_of(in, d)) return d != 0 && !std::isnan(d);
    if (in.type == ValueType::Bool) return in.b;
    if (in.type == ValueType::StringRef) return in.str && in.str[0];
    return false;
}

bool signed_type(std::uint8_t t) { return t == 0x28 || t == 0x29 || t == 0x2B; }

// A lookup value: a signed attribute keeps a negative value as its uint32 bit pattern (MODKAM "-4dbm").
double lookup_value(const ZclWriteSpec& s, std::uint8_t i) {
    return signed_type(s.attr_type) ? static_cast<double>(static_cast<std::int32_t>(s.lookup[i].value))
                                    : static_cast<double>(s.lookup[i].value);
}

bool label_index(const ZclWriteSpec& s, const char* w, std::uint8_t& idx) {
    for (std::uint8_t i = 0; w && s.lookup && i < s.lookup_count; ++i)
        if (s.lookup[i].label && std::strcmp(s.lookup[i].label, w) == 0) { idx = i; return true; }
    return false;
}

// z2m utils.getFromLookup: a word as given, lower-cased, upper-cased; a number names the label spelled as it; a Bool
// (or anything else) is refused.
bool get_from_lookup(const ZclWriteSpec& s, const Value& in, double& out) {
    std::uint8_t idx = 0;
    if (in.type == ValueType::StringRef && in.str) {
        const std::size_t n = std::strlen(in.str);
        if (n < 64) {
            char lo[64], up[64];
            for (std::size_t i = 0; i <= n; ++i) {
                lo[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(in.str[i])));
                up[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(in.str[i])));
            }
            for (const char* w : {in.str, static_cast<const char*>(lo), static_cast<const char*>(up)})
                if (label_index(s, w, idx)) { out = lookup_value(s, idx); return true; }
        } else if (label_index(s, in.str, idx)) {
            out = lookup_value(s, idx); return true;
        }
        return false;
    }
    double d = 0;
    if (!number_of(in, d) || std::isnan(d)) return false;
    char buf[32];
    js_string(d, buf);
    if (!label_index(s, buf, idx)) return false;
    out = lookup_value(s, idx);
    return true;
}

// 1 / 0, flipped by kZclWriteFlagInvertBool on a key without a lookup.
double bit(const ZclWriteSpec& s, bool on) {
    if (!(s.lookup && s.lookup_count) && (s.flags & kZclWriteFlagInvertBool)) on = !on;
    return on ? 1.0 : 0.0;
}

// m.binary: valueOn / valueOff from the first two lookup rows (kZclWriteOnSecond: the second row is on); without
// a lookup 1 / 0 (kZclWriteFlagInvertBool: 0 / 1).
int strcasecmp_ascii(const char* a, const char* b) {
    for (; *a && *b; ++a, ++b) {
        const int d = std::tolower(static_cast<unsigned char>(*a)) - std::tolower(static_cast<unsigned char>(*b));
        if (d) return d;
    }
    return static_cast<unsigned char>(*a) - static_cast<unsigned char>(*b);
}
double binary_value(const ZclWriteSpec& s, bool on) {
    const std::uint8_t k = (s.flags & kZclWriteOnSecond) ? 1 : 0;
    if (s.lookup && s.lookup_count >= 2) return lookup_value(s, on ? k : static_cast<std::uint8_t>(1 - k));
    return bit(s, on);
}

// The converter step: false = refused; `out` may be NaN (herdsman writes it as 0).
// The key's expose is Binary (the name, or the name + "_" + one of the definition's endpoint labels): ZHAC
// publishes it as true / false.
bool binary_expose(const PreparedDefinition& def, std::string_view key) {
    for (std::size_t i = 0; def.exposes && i < def.exposes_count; ++i) {
        const Expose& e = def.exposes[i];
        if (e.type != ExposeType::Binary || !e.name) continue;
        const std::string_view n = e.name;
        if (n == key) return true;
        if (n.size() <= key.size() + 1 || n.substr(0, key.size()) != key || n[key.size()] != '_') continue;
        for (std::uint8_t l = 0; def.endpoint_map && l < def.endpoint_map_count; ++l)
            if (def.endpoint_map[l].label && n.substr(key.size() + 1) == def.endpoint_map[l].label) return true;
    }
    return false;
}

// House rule on a binary key: Bool, Int / Uint / Float 1 / 0 and "1" / "0" all mean on / off (HA payload_on "1", rule
// `set … on`, the cloud's rules and zigbee.toggle send numbers). Anything else stays as given.
Value binary_input(const Value& in) {
    Value b{};
    b.type = ValueType::Bool;
    if (in.type == ValueType::Bool) return in;
    if (in.type == ValueType::Uint && in.u <= 1) { b.b = in.u == 1; return b; }
    if (in.type == ValueType::Int && (in.i == 0 || in.i == 1)) { b.b = in.i == 1; return b; }
    if (in.type == ValueType::Float && (in.f == 0.0f || in.f == 1.0f)) { b.b = in.f == 1.0f; return b; }
    if (in.type == ValueType::StringRef && in.str && (!std::strcmp(in.str, "1") || !std::strcmp(in.str, "0"))) {
        b.b = in.str[0] == '1';
        return b;
    }
    return in;
}

bool z2m_value(const ZclWriteSpec& s, const Value& in, bool binary_key, double& out) {
    if ((s.flags & kZclWriteFlagBoolLabelsOnly) && in.type == ValueType::StringRef && in.str &&
        (!strcasecmp_ascii(in.str, "true") || !strcasecmp_ascii(in.str, "false")))
        return false;
    const bool has_lookup = s.lookup && s.lookup_count;
    const double m = static_cast<double>(s.multiplier);
    std::uint8_t idx = 0;
    double d = 0;
    const std::uint16_t mode = s.flags & kZclWriteModeMask;
    // ZHAC's binary exposes take true / false where z2m's take the expose's words (value_on / value_off): a Bool is
    // that word, not JavaScript's `true` — m.binary's valueOn / valueOff; on another binary key the label "true" /
    // "false" of its word list, else 1 / 0 (kZclWriteFlagInvertBool flips it), as before W6-H2. A Bool on a list
    // (enum) or numeric key is refused, as z2m's getFromLookup / assertNumber refuse it.
    if (in.type == ValueType::Bool) {
        if (mode == kZclWriteBinary || mode == kZclWriteBinaryLower) {
            if (has_lookup && s.lookup_count < 2) return false;
            // A "true" / "false" label names the value when the expose's on word is not the converter's (SR-ZG9092A:
            // expose UNLOCK / LOCK, converter "LOCK" → 1).
            // On a key ZHAC does not expose as binary a Bool is just not the valueOn word: off, as z2m (W6-H3).
            out = !binary_key ? binary_value(s, false)
                : label_index(s, in.b ? "true" : "false", idx) ? lookup_value(s, idx) : binary_value(s, in.b);
            return true;
        }
        const bool takes_words = mode == 0 || mode == kZclWriteNum || mode == kZclWriteLookup || mode == kZclWriteExact ||
                                 mode == kZclWriteGetKey || mode == kZclWriteParseInt;
        if (takes_words && binary_key) {
            const bool labelled = has_lookup && label_index(s, in.b ? "true" : "false", idx);
            const bool on = labelled ? lookup_value(s, idx) != 0 : in.b;
            out = labelled ? lookup_value(s, idx) : (on ? 1.0 : 0.0);
            if (s.flags & kZclWriteFlagInvertBool) out = out != 0 ? 0.0 : 1.0;
            return true;
        }
    }
    switch (mode) {
        case 0:
            if (has_lookup) return get_from_lookup(s, in, out);
            if (s.attr_type == 0x10) {
                if (in.type == ValueType::Bool) { out = (in.b != ((s.flags & kZclWriteFlagInvertBool) != 0)) ? 1 : 0; return true; }
                return number_of(in, out);
            }
            [[fallthrough]];
        case kZclWriteNum:
            if (!number_of(in, d) || std::isnan(d)) return false;
            out = s.multiplier != 1 ? js_round(d * m) : d;
            return true;
        case kZclWriteLookup:
            return get_from_lookup(s, in, out);
        case kZclWriteBinary: {
            if (has_lookup && s.lookup_count < 2) return false;
            const char* on_word = has_lookup ? s.lookup[(s.flags & kZclWriteOnSecond) ? 1 : 0].label : "ON";
            out = binary_value(s, in.type == ValueType::StringRef && in.str && on_word && !std::strcmp(in.str, on_word));
            return true;
        }
        case kZclWriteBinaryBool:
            out = binary_value(s, in.type == ValueType::Bool && in.b);
            return true;
        case kZclWriteExact:
            if (in.type != ValueType::StringRef || !label_index(s, in.str, idx)) return false;
            out = lookup_value(s, idx);
            return true;
        case kZclWriteTruthy:
            out = bit(s, js_truthy(in));
            return true;
        case kZclWriteRaw:
            out = js_coerce(in) * (s.multiplier != 1 ? m : 1.0);
            return true;
        case kZclWriteGetKey:
            if (in.type == ValueType::StringRef && label_index(s, in.str, idx)) { out = lookup_value(s, idx); return true; }
            out = js_coerce(in);
            return true;
        case kZclWriteRound:
            if (!number_of(in, d) || std::isnan(d)) return false;
            out = js_round(d * m);
            return true;
        case kZclWriteHalfStep: {
            if (!number_of(in, d) || std::isnan(d)) return false;
            // (v * 2).toFixed(1); toFixed rounds the magnitude, so -0.05 .. 0 °C differs from z2m by a 0.5 step (nit).
            const double fixed = std::floor(d * 2 * 10 + 0.5) / 10;
            out = std::floor(std::floor(fixed + 0.5) / 2 * m + 0.5);
            return true;
        }
        case kZclWriteOnOffTruthy: {
            const bool word = in.type == ValueType::StringRef && in.str;
            out = bit(s, word && !std::strcmp(in.str, "ON") ? true : word && !std::strcmp(in.str, "OFF") ? false : js_truthy(in));
            return true;
        }
        case kZclWriteParseInt:
            if (in.type != ValueType::StringRef || !in.str) return false;
            out = label_index(s, in.str, idx) ? lookup_value(s, idx) : js_parse_int(in.str);
            return true;
        case kZclWriteBoolOnly:
            if (in.type != ValueType::Bool) return false;
            out = bit(s, in.b);
            return true;
        case kZclWriteParseFloat:
            if (in.type == ValueType::Bool) return false;
            if (in.type == ValueType::StringRef) d = in.str ? js_parse_float(in.str) : std::nan("");
            else if (!number_of(in, d)) return false;
            if (std::isnan(d)) return false;
            out = d * m;
            return true;
        case kZclWriteWhole:
            d = js_coerce(in);
            if (!std::isfinite(d) || d != std::floor(d)) return false;
            out = d;
            return true;
        case kZclWriteLabelOrZero: {
            char text[32];
            const char* k = nullptr;
            if (in.type == ValueType::StringRef) k = in.str;
            else if (in.type == ValueType::Bool) k = in.b ? "true" : "false";
            else if (number_of(in, d)) { js_string(d, text); k = text; }
            out = k && label_index(s, k, idx) ? lookup_value(s, idx) : 0.0;
            return true;
        }
        case kZclWriteLookupOrNumber:
            if (in.type == ValueType::StringRef) return get_from_lookup(s, in, out);
            if (in.type == ValueType::Bool || !number_of(in, d)) return false;
            out = d;
            return true;
        case kZclWriteNumRaw:
            if (!number_of(in, d) || std::isnan(d)) return false;
            out = d * m;
            return true;
        case kZclWriteNumberRound:   // a NaN is refused (the converter's isNaN check) unless written as the non-value
            if ((s.flags & kZclWriteFlagNumericStringOnly) && in.type == ValueType::StringRef) {
                bool blank = true;
                for (const char* c = in.str; c && *c && blank; ++c) blank = std::isspace(static_cast<unsigned char>(*c)) != 0;
                if (blank || std::isnan(js_coerce(in))) return false;
            }
            d = js_coerce(in);
            if (std::isnan(d) && !(s.flags & kZclWriteFlagNaNNonValue)) return false;
            out = js_round(d * m);
            return true;
        case kZclWriteBinaryLower: {
            if (in.type != ValueType::StringRef || !in.str) return false;
            if (has_lookup && s.lookup_count < 2) return false;
            const char* on_word = has_lookup ? s.lookup[(s.flags & kZclWriteOnSecond) ? 1 : 0].label : "on";
            bool same = on_word != nullptr;
            std::size_t q = 0;
            for (; same && in.str[q] && on_word[q]; ++q)
                same = std::tolower(static_cast<unsigned char>(in.str[q])) == std::tolower(static_cast<unsigned char>(on_word[q]));
            out = binary_value(s, same && !in.str[q] && !on_word[q]);
            return true;
        }
        case kZclWriteLookupElseNumber:
            if (in.type == ValueType::Bool) return false;
            if (in.type == ValueType::StringRef) {
                if (get_from_lookup(s, in, out)) return true;
                out = in.str ? js_number(in.str) : std::nan("");
                return true;
            }
            if (!number_of(in, d)) return false;
            out = d;
            return true;
        case kZclWriteConst:
            out = has_lookup ? lookup_value(s, 0) : 1;
            return true;
        case kZclWriteStringLabelOrZero: {
            if (in.type != ValueType::StringRef || !in.str) return false;
            std::uint8_t idx = 0;
            out = label_index(s, in.str, idx) ? lookup_value(s, idx) : 0;
            return true;
        }
        case kZclWriteParseFloatRound:
            if (in.type == ValueType::Bool) return false;
            if (in.type == ValueType::StringRef) d = in.str ? js_parse_float(in.str) : std::nan("");
            else if (!number_of(in, d)) return false;
            if (std::isnan(d)) return false;
            out = js_round(d * m);
            return true;
        case kZclWriteNumWhole:
            if (in.type == ValueType::Bool || in.type == ValueType::StringRef || !number_of(in, d)) return false;
            if (!std::isfinite(d) || d != std::floor(d)) return false;
            out = d;
            return true;
        default:
            return false;
    }
}

// herdsman Buffalo: the data type's range (refused outside), a fraction cut toward zero, NaN as 0.
bool type_range(std::uint8_t t, double& lo, double& hi) {
    switch (t) {
        case 0x08: case 0x10: case 0x18: case 0x20: case 0x30: lo = 0; hi = 255; return true;
        case 0x09: case 0x19: case 0x21: case 0x31:            lo = 0; hi = 65535; return true;
        case 0x0A: case 0x22:                                  lo = 0; hi = 16777215; return true;
        case 0x0B: case 0x1B: case 0x23:                       lo = 0; hi = 4294967295.0; return true;
        case 0x28: lo = -128; hi = 127; return true;
        case 0x29: lo = -32768; hi = 32767; return true;
        case 0x2B: lo = -2147483648.0; hi = 2147483647.0; return true;
        default: return false;
    }
}

}  // namespace

double js_coerce_decimal(const Value& in) {
    return in.type == ValueType::Float ? float_as_decimal(in.f) : js_coerce(in);
}

bool tz_zcl_write_attr(std::string_view key,
                        const Value& input,
                        const TzConverter& self,
                        const PreparedDefinition& def,
                        RuntimeContext&,
                        std::span<std::uint8_t> out_frame,
                        std::size_t& out_size) {
    out_size = 0;
    const auto* spec = static_cast<const ZclWriteSpec*>(self.user_config);
    if (!spec) return false;
    if (spec->key && key != spec->key) return false;
    double p = 0;
    const bool binary_key = binary_expose(def, key);
    const Value in = binary_key ? binary_input(input) : input;
    if (!z2m_value(*spec, in, binary_key && in.type == ValueType::Bool, p)) return false;
    // herdsman processAttributeWrite: the attribute's min / max (a NaN compares false and passes, as in JavaScript).
    if (spec->max_value > spec->min_value && (p < spec->min_value || p > spec->max_value)) return false;
    std::uint32_t v = 0;
    if (spec->attr_type == 0x39) {
        const float f = static_cast<float>(p);
        std::memcpy(&v, &f, sizeof(v));
    } else {
        double lo = 0, hi = 0;
        if (!type_range(spec->attr_type, lo, hi)) return false;
        if (p > hi || p < lo) return false;
        if (std::isnan(p)) {
            const bool sgn = spec->attr_type == 0x28 || spec->attr_type == 0x29 || spec->attr_type == 0x2B;
            p = !(spec->flags & kZclWriteFlagNaNNonValue) ? 0.0 : sgn ? lo : hi;   // non-value: -2^(n-1) / 2^n - 1
        }
        v = static_cast<std::uint32_t>(static_cast<std::int64_t>(std::trunc(p)));
    }
    const std::size_t vlen = zcl_type_len(spec->attr_type);
    if (vlen == 0) return false;

    const bool manu = spec->manufacturer_code != 0;
    // fc: bit 2 = manu-specific, bit 4 = disable-default-response.
    const std::uint8_t fc = static_cast<std::uint8_t>((manu ? 0x04 : 0x00) |
        ((spec->flags & kZclWriteFlagDefaultResponse) ? 0x00 : 0x10));
    const std::size_t total = 1 + (manu ? 2 : 0) + 1 + 1 + 2 + 1 + vlen;
    if (out_frame.size() < total) return false;

    std::size_t i = 0;
    out_frame[i++] = fc;
    if (manu) {
        out_frame[i++] = static_cast<std::uint8_t>(spec->manufacturer_code & 0xFF);
        out_frame[i++] = static_cast<std::uint8_t>((spec->manufacturer_code >> 8) & 0xFF);
    }
    out_frame[i++] = 0x00;                  // tsn placeholder
    out_frame[i++] = 0x02;                  // cmd = writeAttributes
    out_frame[i++] = static_cast<std::uint8_t>(spec->attr_id & 0xFF);
    out_frame[i++] = static_cast<std::uint8_t>((spec->attr_id >> 8) & 0xFF);
    out_frame[i++] = spec->attr_type;
    for (std::size_t b = 0; b < vlen; ++b) {
        out_frame[i++] = static_cast<std::uint8_t>((v >> (b * 8)) & 0xFF);
    }
    out_size = total;
    return true;
}

// ── fz_battery_voltage_pct — batteryVoltage → voltage + linear % ────
bool fz_battery_voltage_pct(const DecodedMessage& msg,
                            const FzConverter& self,
                            const PreparedDefinition&,
                            RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* r = static_cast<const BatteryVoltageRange*>(self.user_config);
    const Value* v = msg.payload.find("32");   // batteryVoltage
    if (!r || r->max_mv <= r->min_mv || !v || v->type != ValueType::Uint || v->u >= 255) return false;
    const std::uint32_t mv = static_cast<std::uint32_t>(v->u) * 100;
    const std::uint32_t c = mv < r->min_mv ? r->min_mv : mv > r->max_mv ? r->max_mv : mv;
    const std::uint32_t span = r->max_mv - r->min_mv;
    Value volt{}; volt.type = ValueType::Uint; volt.u = mv;
    Value pct{};  pct.type  = ValueType::Uint; pct.u  = ((c - r->min_mv) * 200 + span) / (2 * span);   // round half up
    out.put("voltage", volt);
    out.put("battery", pct);
    return true;
}

// ── fz_zcl_attr_map — data-driven attribute decoder ─────────────────

bool fz_zcl_attr_map(const DecodedMessage& msg,
                      const FzConverter& self,
                      const PreparedDefinition&,
                      RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* map = static_cast<const ZclAttrMap*>(self.user_config);
    if (!map || !map->rows) return false;
    if (map->manufacturer_code != 0 &&
        (!msg.manufacturer_specific || msg.manufacturer_code != map->manufacturer_code)) {
        return false;
    }
    bool any = false;
    for (std::uint8_t i = 0; i < map->count; ++i) {
        const ZclAttrRow& r = map->rows[i];
        char key[8];
        std::snprintf(key, sizeof(key), "%u", static_cast<unsigned>(r.attr_id));
        const Value* v = msg.payload.find(key);
        if (!v) continue;

        if (r.lookup) {
            std::int64_t raw = 0;
            if (v->type == ValueType::Uint)      raw = static_cast<std::int64_t>(v->u);
            else if (v->type == ValueType::Int)  raw = v->i;
            else if (v->type == ValueType::Bool) raw = v->b ? 1 : 0;
            // A whole single-float presentValue (genAnalog*) names its label as z2m's getFromLookup does (W6-T7b2).
            else if (v->type == ValueType::Float && std::isfinite(v->f) && v->f == std::floor(v->f) &&
                     std::fabs(v->f) < 2147483648.0f) raw = static_cast<std::int64_t>(v->f);
            else continue;
            // A signed attribute's lookup holds a negative value as its uint32 bit pattern (MODKAM "-4dbm" =
            // 0xFFFFFFFC), so a signed raw compares against the value read back as int32.
            const char* label = nullptr;
            for (std::uint8_t k = 0; k < r.lookup_count; ++k) {
                const std::int64_t want = v->type == ValueType::Int
                    ? static_cast<std::int64_t>(static_cast<std::int32_t>(r.lookup[k].value))
                    : static_cast<std::int64_t>(r.lookup[k].value);
                if (want == raw) { label = r.lookup[k].label; break; }
            }
            if (!label) continue;
            Value o{}; o.type = ValueType::StringRef; o.str = label;
            any |= out.put(r.key, o);
            continue;
        }
        if (r.flags & kZclAttrFlagBool) {
            Value o{}; o.type = ValueType::Bool;
            const bool exact = (r.flags & kZclAttrFlagBoolExact) != 0;   // zcl_extend.hpp: only 1 is true
            if (v->type == ValueType::Bool)      o.b = v->b;
            else if (v->type == ValueType::Uint) o.b = exact ? v->u == 1 : v->u != 0;
            else if (v->type == ValueType::Int)  o.b = exact ? v->i == 1 : v->i != 0;
            else continue;
            if (r.flags & kZclAttrFlagInvert) o.b = !o.b;
            any |= out.put(r.key, o);
            continue;
        }
        if (r.divisor > 1 || r.precision >= 0) {
            double f = 0.0;
            if (v->type == ValueType::Uint)       f = static_cast<double>(v->u);
            else if (v->type == ValueType::Int)   f = static_cast<double>(v->i);
            else if (v->type == ValueType::Float) f = v->f;
            else continue;
            Value o{}; o.type = ValueType::Float;
            if (r.precision < 0) {
                o.f = static_cast<float>(f) / static_cast<float>(r.divisor);   // as before precision existed
            } else {   // z2m: value / scale, then precisionRound = Math.round(v * 10^p) / 10^p
                if (r.divisor > 1) f /= r.divisor;
                o.f = static_cast<float>(precision_round(f, r.precision));
            }
            any |= out.put(r.key, o);
            continue;
        }
        any |= out.put(r.key, *v);
    }
    return any;
}

// ── hvacUserInterfaceCfg (keypad lockout / display unit) ────────────

namespace {
constexpr ZclAttrRow kHvacUiRows[] = {
    { 0x0001, "keypad_lockout", 1, kKeypadLockoutModes, 6 },
    { 0x0000, "temperature_display_mode", 1, kTemperatureDisplayModes, 2 },
};
constexpr ZclAttrMap kHvacUiMap{ kHvacUiRows, sizeof(kHvacUiRows)/sizeof(kHvacUiRows[0]) };
// z2m fz.hvac_user_interface: a raw value the lookup does not name is published as the number (W6-T6a2).
bool fz_hvac_user_interface(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                            RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = fz_zcl_attr_map(msg, self, def, ctx, out);
    for (const ZclAttrRow& r : kHvacUiRows) {
        const Value* v = msg.payload.find(r.attr_id ? "1" : "0");
        if (v && !out.find(r.key)) any |= out.put(r.key, *v);
    }
    return any;
}
constexpr FzConverter hvac_ui_fz() {
    FzConverter c = zcl_attr_fz("hvacUserInterfaceCfg", &kHvacUiMap);
    c.fn.zcl_fn = fz_hvac_user_interface;
    return c;
}
}  // namespace

extern const FzConverter kFzHvacUserInterface = hvac_ui_fz();
extern const TzConverter kTzKeypadLockout = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kKeypadLockoutSpec);
extern const TzConverter kTzTemperatureDisplayMode = zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kTemperatureDisplayModeSpec);

// ── fz_lock (closuresDoorLock 0x0101) ───────────────────────────────
//
// z2m fz.lock: lockState 0x0000 → `state` LOCK / UNLOCK (LOCK only for 1) + `lock_state`
// (not_fully_locked / locked / unlocked; other values publish no lock_state), autoRelockTime 0x0023 →
// `auto_relock_time`, soundVolume 0x0024 → `sound_volume` (constants.lockSoundVolume), doorState 0x0003 →
// `door_state`.

bool fz_lock(const DecodedMessage& msg,
              const FzConverter&,
              const PreparedDefinition&,
              RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr const char* kLockStates[] = {"not_fully_locked", "locked", "unlocked"};
    static constexpr const char* kVolumes[] = {"silent_mode", "low_volume", "high_volume"};
    auto word = [&](const char* key, const char* w) {
        Value o{}; o.type = ValueType::StringRef; o.str = w;
        out.put(key, o);
    };
    bool any = false;
    if (const Value* v = msg.payload.find("0"); v && v->type == ValueType::Uint) {
        word("state", v->u == 1 ? "LOCK" : "UNLOCK");
        if (v->u < 3) word("lock_state", kLockStates[v->u]);
        any = true;
    }
    if (const Value* v = msg.payload.find("35"); v && v->type == ValueType::Uint) {
        out.put("auto_relock_time", *v);
        any = true;
    }
    if (const Value* v = msg.payload.find("36"); v && v->type == ValueType::Uint && v->u < 3) {
        word("sound_volume", kVolumes[v->u]);
        any = true;
    }
    if (const Value* v = msg.payload.find("3"); v && v->type == ValueType::Uint) {
        const char* d = v->u == 0 ? "open" : v->u == 1 ? "closed" : v->u == 2 ? "error_jammed"
                      : v->u == 3 ? "error_forced_open" : v->u == 4 ? "error_unspecified"
                      : v->u == 255 ? "undefined" : nullptr;
        if (d) { word("door_state", d); any = true; }
    }
    return any;
}

extern const FzConverter kFzLock{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresDoorLock",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lock },
    .user_config       = nullptr,
};

// ── fz_ias_zone ─────────────────────────────────────────────────────
//
// ssIasZone (0x0500). Decodes ZoneStatus (attr 0x0002, u16):
//   bit 0 — alarm1       → "alarm" (Bool)
//   bit 2 — tamper       → "tamper"
//   bit 3 — battery_low  → "battery_low"
// Semantic key ("water_leak", "contact", "smoke", …) is device-
// specific; the generic emits "alarm" and callers rename via an
// outer layer (per-device z2m key lives in the `exposes[]`).

bool fz_ias_zone(const DecodedMessage& msg,
                  const FzConverter&,
                  const PreparedDefinition&,
                  RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // attr 0x0002 — ZoneStatus (u16).
    const Value* v = msg.payload.find("2");
    if (!v || v->type != ValueType::Uint) return false;
    const std::uint32_t s = static_cast<std::uint32_t>(v->u);
    Value a{};  a.type  = ValueType::Bool; a.b  = (s & 0x0001) != 0;
    Value tp{}; tp.type = ValueType::Bool; tp.b = (s & 0x0004) != 0;
    Value bl{}; bl.type = ValueType::Bool; bl.b = (s & 0x0008) != 0;
    out.put("alarm", a);
    out.put("tamper", tp);
    out.put("battery_low", bl);
    return true;
}

extern const FzConverter kFzIasZone{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasZone",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse) |
                         type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ias_zone },
    .user_config       = nullptr,
};

// ── fz_ias_zone_alarm_only ──────────────────────────────────────────
//
// z2m `fz.ias_alarm_only_alarm_1` (type: attributeReport): decodes
// ZoneStatus (attr 0x0002, u16) bit 0 → `alarm` (Bool) and NOTHING
// else. Tuya sirens (TS0216 / TS0219) expose a single `alarm` binary;
// the broader kFzIasZone would leak phantom tamper / battery_low keys.

bool fz_ias_zone_alarm_only(const DecodedMessage& msg,
                             const FzConverter&,
                             const PreparedDefinition&,
                             RuntimeContext&,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // attr 0x0002 — ZoneStatus (u16).
    const Value* v = msg.payload.find("2");
    if (!v || v->type != ValueType::Uint) return false;
    Value a{}; a.type = ValueType::Bool;
    a.b = (static_cast<std::uint32_t>(v->u) & 0x0001) != 0;
    out.put("alarm", a);
    return true;
}

extern const FzConverter kFzIasZoneAlarmOnly{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasZone",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ias_zone_alarm_only },
    .user_config       = nullptr,
};

// ── fz_ias_zone_config (sensitivity + keep_time) ────────────────────
//
// Tuya PIR family (ZG-204Z / IH012-RT01 / ZMS-102 / …) configures
// sensitivity + PIR keep-time via two ssIasZone attributes:
//
//   attr 0x0013 currentZoneSensitivityLevel (ENUM8): 0=low / 1=medium / 2=high
//   attr 0xF001 (61441, manuSpec, ENUM8):            0=30s / 1=60s / 2=120s
//
// Mirrors z2m `fz.ZM35HQ_attr`. The decoder runs the dispatcher with an
// empty AttrKeyEntry table so attr ids surface as decimal-string keys
// in `msg.payload` (`"19"` and `"61441"`). Both keys are independent;
// either or both may be present in a single AttributeReport / ReadResponse.
//
// Output uses StringRef so the SPA's enum picker can render the values
// directly; the matching TZ uses `tz_zcl_write_attr` with a string
// lookup table for symmetry.

bool fz_ias_zone_config(const DecodedMessage& msg,
                         const FzConverter&,
                         const PreparedDefinition&,
                         RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;
    if (const Value* v = msg.payload.find("19");
        v && v->type == ValueType::Uint && v->u < 3) {
        static const char* const kSens[3] = { "low", "medium", "high" };
        Value o{}; o.type = ValueType::StringRef; o.str = kSens[v->u];
        out.put("sensitivity", o);
        emitted = true;
    }
    if (const Value* v = msg.payload.find("61441");
        v && v->type == ValueType::Uint && v->u < 3) {
        static const char* const kKeep[3] = { "30", "60", "120" };
        Value o{}; o.type = ValueType::StringRef; o.str = kKeep[v->u];
        out.put("keep_time", o);
        emitted = true;
    }
    return emitted;
}

extern const FzConverter kFzIasZoneConfig{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasZone",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ias_zone_config },
    .user_config       = nullptr,
};

// ── fz_ias_occupancy_alarm_1_report (ssIasZone zoneStatus attribute) ─
//
// z2m fz.ias_occupancy_alarm_1_report (fromZigbee.ts:1239): type ["attributeReport", "readResponse"] of ssIasZone,
// zoneStatus (attr 0x0002) present: occupancy = bit 0, tamper = bit 2, battery_low = bit 3. The command twin is
// kFzIasMotionAlarm. Attribute reports and read responses only: a Default / Write / Configure Reporting Response
// on the cluster is not handed to it (z2m's stack parses them as foundation commands, not as an attribute report).
// Moved here from tuya/ZP01.cpp (Task 3, TS0202 / PIR1-ZB).
bool fz_ias_occupancy_alarm_1_report(const DecodedMessage& msg,
                                     const FzConverter&,
                                     const PreparedDefinition&,
                                     RuntimeContext&,
                                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("2");
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Bool;
    o.b = (v->u & 0x0001) != 0; out.put("occupancy", o);
    o.b = (v->u & 0x0004) != 0; out.put("tamper", o);
    o.b = (v->u & 0x0008) != 0; out.put("battery_low", o);
    return true;
}

extern const FzConverter kFzIasOccupancyAlarm1Report{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasZone",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ias_occupancy_alarm_1_report },
    .user_config       = nullptr,
};

// ── fz_fan_mode (hvacFanCtrl 0x0202) ────────────────────────────────
//
// Emits "fan_mode" (u8 enum) from attribute 0x0000 (FanMode).

bool fz_fan_mode(const DecodedMessage& msg,
                  const FzConverter&,
                  const PreparedDefinition&,
                  RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = v->u;
    out.put("fan_mode", o);
    return true;
}

extern const FzConverter kFzFanMode{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacFanCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_fan_mode },
    .user_config       = nullptr,
};

// ── fz_cover_position ───────────────────────────────────────────────
//
// closuresWindowCovering (0x0102). Emits "position" from attribute
// 0x0008 (CurrentPositionLiftPercentage, u8) as is: the raw ZCL direction
// (0 = open), NOT z2m's (100 - value unless meta.coverInverted). Since C3 only
// the exclusions keep kFzCoverPosition / kFzCoverTilt (generated definitions
// whose z2m position comes from a Tuya datapoint or genLevelCtrl); every
// windowCovering cover uses kFzCoverPositionTiltZ2m[Inverted] above, and
// zhc_cover_direction_tests walks the registry for it.

bool fz_cover_position(const DecodedMessage& msg,
                        const FzConverter&,
                        const PreparedDefinition&,
                        RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("8");
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = v->u;
    out.put("position", o);
    return true;
}

extern const FzConverter kFzCoverPosition{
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
    .fn                = { .zcl_fn = fz_cover_position },
    .user_config       = nullptr,
};

// ── fz_cover_tilt (closuresWindowCovering attr 0x0009) ──────────────
// currentPositionTiltPercentage (u8) → "tilt", raw like fz_cover_position (C3 exclusions only).
bool fz_cover_tilt(const DecodedMessage& msg,
                    const FzConverter&,
                    const PreparedDefinition&,
                    RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("9");
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = v->u;
    out.put("tilt", o);
    return true;
}

extern const FzConverter kFzCoverTilt{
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
    .fn                = { .zcl_fn = fz_cover_tilt },
    .user_config       = nullptr,
};

// ── fz_cover_position_via_brightness (genLevelCtrl 0x0008) ──────────
//
// z2m `fz.cover_position_via_brightness`: reads `currentLevel` (attr
// 0x0000, u8 0-255) and maps it onto a 0-100 % `position`, deriving
// `state` ("OPEN" when position > 0, else "CLOSE"). Used by covers that
// proxy lift through the level cluster (Climax SCM-5ZBS). No invert
// option support — matches the default (non-inverted) z2m path.

bool fz_cover_position_via_brightness(const DecodedMessage& msg,
                                       const FzConverter&,
                                       const PreparedDefinition&,
                                       RuntimeContext&,
                                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000 currentLevel
    if (!v || v->type != ValueType::Uint) return false;
    // mapNumberRange(level, 0,255, 0,100) — round to nearest, like z2m.
    const std::uint32_t level = static_cast<std::uint32_t>(v->u);
    const std::uint32_t pos = (level * 100u + 127u) / 255u;
    Value p{}; p.type = ValueType::Uint; p.u = pos;
    out.put("position", p);
    Value s{}; s.type = ValueType::StringRef; s.str = pos > 0 ? "OPEN" : "CLOSE";
    out.put("state", s);
    return true;
}

extern const FzConverter kFzCoverPositionViaBrightness{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_cover_position_via_brightness },
    .user_config       = nullptr,
};

// ── fz_cover_state_via_onoff (genOnOff 0x0006) ──────────────────────
//
// z2m `fz.cover_state_via_onoff`: `onOff` attr (0x0000) 1 → "OPEN",
// 0 → "CLOSE". Complements fz_cover_position_via_brightness on covers
// that report open/close through the on/off cluster.

bool fz_cover_state_via_onoff(const DecodedMessage& msg,
                               const FzConverter&,
                               const PreparedDefinition&,
                               RuntimeContext&,
                               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000 onOff
    if (!v) return false;
    bool on;
    if (v->type == ValueType::Bool)      on = v->b;
    else if (v->type == ValueType::Uint) on = v->u != 0;
    else return false;
    Value s{}; s.type = ValueType::StringRef;
    s.str = on ? "OPEN" : "CLOSE";
    out.put("state", s);
    return true;
}

extern const FzConverter kFzCoverStateViaOnOff{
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
    .fn                = { .zcl_fn = fz_cover_state_via_onoff },
    .user_config       = nullptr,
};

// ── Meters: z2m fz.metering / fz.electrical_measurement — metering.hpp ──
//
// One mechanism for every meter: each reading scaled by its multiplier / divisor pair (pinned by the
// definition, else carried by the frame or kept by the host from an earlier frame), rounded as z2m rounds.
namespace {

constexpr std::uint8_t kMeterRound = 0x01;   // z2m's default precision 2 (calibrateAndPrecisionRoundOptions)
constexpr std::uint8_t kMeterSigned = 0x02;  // a signed attribute: the unscaled reading is an Int
constexpr std::uint8_t kMeterKw = 0x04;      // seMetering instantaneousDemand: kW -> W (x 1000 with a factor)

struct MeterRow {
    const char*   attr;       // decoded attribute id (decimal)
    const char*   key;
    std::uint16_t div_attr;   // the pair's divisor; its multiplier is div_attr - 1
    std::uint8_t  flags;
};

// fz.electrical_measurement's lookup, in its order (a later row wins a shared key, as z2m's payload object).
constexpr MeterRow kElectricalRows[] = {
    {"1291", "power", 0x0605, kMeterRound | kMeterSigned},                 // activePower 0x050B
    {"2315", "power_phase_b", 0x0605, kMeterRound | kMeterSigned},         // activePowerPhB 0x090B
    {"2571", "power_phase_c", 0x0605, kMeterRound | kMeterSigned},         // activePowerPhC 0x0A0B
    {"1295", "power_apparent", 0x0605, 0},                                 // apparentPower 0x050F
    {"2319", "power_apparent_phase_b", 0x0605, 0},                         // 0x090F
    {"2575", "power_apparent_phase_c", 0x0605, 0},                         // 0x0A0F
    {"1294", "power_reactive", 0x0605, kMeterSigned},                      // reactivePower 0x050E
    {"2318", "power_reactive_phase_b", 0x0605, kMeterSigned},              // 0x090E
    {"2574", "power_reactive_phase_c", 0x0605, kMeterSigned},              // 0x0A0E
    {"1288", "current", 0x0603, kMeterRound},                              // rmsCurrent 0x0508
    {"2312", "current_phase_b", 0x0603, kMeterRound},                      // 0x0908
    {"2568", "current_phase_c", 0x0603, kMeterRound},                      // 0x0A08
    {"771", "current_neutral", 0x0603, kMeterRound},                       // neutralCurrent 0x0303
    {"1285", "voltage", 0x0601, kMeterRound},                              // rmsVoltage 0x0505
    {"2309", "voltage_phase_b", 0x0601, kMeterRound},                      // 0x0905
    {"2565", "voltage_phase_c", 0x0601, kMeterRound},                      // 0x0A05
    {"768", "ac_frequency", 0x0401, kMeterRound},                          // acFrequency 0x0300
    {"262", "power", 0x0205, kMeterRound | kMeterSigned},                  // dcPower 0x0106
    {"259", "current", 0x0203, kMeterRound | kMeterSigned},                // dcCurrent 0x0103
    {"256", "voltage", 0x0201, kMeterRound | kMeterSigned},                // dcVoltage 0x0100
};
// powerFactor / PhB / PhC (0x0510 / 0x0910 / 0x0A10): precisionRound(raw / 100, 2), no pair.
constexpr MeterRow kPowerFactorRows[] = {
    {"1296", "power_factor", 0, 0}, {"2320", "power_factor_phase_b", 0, 0}, {"2576", "power_factor_phase_c", 0, 0},
};
// fz.metering, in its order.
constexpr MeterRow kMeteringRows[] = {
    {"1024", "power", 0x0302, kMeterRound | kMeterSigned | kMeterKw},      // instantaneousDemand 0x0400
    {"0", "energy", 0x0302, kMeterRound},                                  // currentSummDelivered 0x0000
    {"1", "produced_energy", 0x0302, 0},                                   // currentSummReceived 0x0001
    {"256", "energy_tier_1", 0x0302, 0},                                   // currentTier1SummDelivered 0x0100
    {"258", "energy_tier_2", 0x0302, 0},                                   // 0x0102
    {"260", "energy_tier_3", 0x0302, 0},                                   // 0x0104
    {"262", "energy_tier_4", 0x0302, 0},                                   // 0x0106
    {"257", "produced_energy_tier_1", 0x0302, 0},                          // currentTier1SummReceived 0x0101
    {"259", "produced_energy_tier_2", 0x0302, 0},                          // 0x0103
};

// The pairs' attributes a frame may carry: haElectricalMeasurement dc 0x0200-0x0205, acFrequency 0x0400-0x0401,
// ac 0x0600-0x0605; seMetering 0x0301-0x0302.
constexpr std::uint16_t kElectricalScaleAttrs[] = {0x0200, 0x0201, 0x0202, 0x0203, 0x0204, 0x0205, 0x0400, 0x0401,
                                                   0x0600, 0x0601, 0x0602, 0x0603, 0x0604, 0x0605};
constexpr std::uint16_t kMeteringScaleAttrs[] = {0x0301, 0x0302};

bool meter_num(const Value* v, double& out) {
    if (!v) return false;
    if (v->type == ValueType::Uint) { out = static_cast<double>(v->u); return true; }
    if (v->type == ValueType::Int)  { out = static_cast<double>(v->i); return true; }
    return false;
}

const Value* frame_attr(const DecodedMessage& m, std::uint16_t id) {
    char k[8];
    std::snprintf(k, sizeof k, "%u", static_cast<unsigned>(id));
    return m.payload.find(k);
}

// One value of a pair: the frame's (z2m's herdsman stores what it receives before the converter runs), else the
// one the host keeps for this endpoint; 0 when neither.
std::uint32_t scale_value(const DecodedMessage& m, RuntimeContext& ctx, std::uint16_t cluster, std::uint16_t attr) {
    double v = 0;
    if (meter_num(frame_attr(m, attr), v)) return v > 0 ? static_cast<std::uint32_t>(v) : 0;
    std::uint32_t kept = 0;
    const auto get = g_cluster_attr_store.get;
    return get && get(ctx.device_index, m.src_endpoint, cluster, attr, &kept) ? kept : 0;
}

// Keep every pair attribute the frame carries, for the frames after it (and after a restart). True when any.
bool keep_scale_attrs(const DecodedMessage& m, RuntimeContext& ctx, std::uint16_t cluster,
                      const std::uint16_t* ids, std::size_t n) {
    bool any = false;
    for (std::size_t i = 0; i < n; ++i) {
        double v = 0;
        if (!meter_num(frame_attr(m, ids[i]), v)) continue;
        any = true;
        if (g_cluster_attr_store.save)
            g_cluster_attr_store.save(ctx.device_index, m.src_endpoint, cluster, ids[i],
                                      v > 0 ? static_cast<std::uint32_t>(v) : 0);
    }
    return any;
}

// z2m's factor `multiplier / divisor` of the pair named by `div_attr`; 0 = none (either missing or 0). A pair the
// definition pins for this endpoint wins over the device's.
double meter_factor(const DecodedMessage& m, RuntimeContext& ctx, std::uint16_t cluster, std::uint16_t div_attr,
                    const MeterPins* pins) {
    for (std::uint8_t i = 0; pins && i < pins->count; ++i) {
        const MeterPin& p = pins->pins[i];
        if (p.divisor_attr != div_attr || (p.endpoint && p.endpoint != m.src_endpoint)) continue;
        return p.multiplier && p.divisor ? static_cast<double>(p.multiplier) / static_cast<double>(p.divisor) : 0.0;
    }
    const std::uint32_t mul = scale_value(m, ctx, cluster, static_cast<std::uint16_t>(div_attr - 1));
    const std::uint32_t div = scale_value(m, ctx, cluster, div_attr);
    return mul && div ? static_cast<double>(mul) / static_cast<double>(div) : 0.0;
}

// utils.precisionRound(v, 2): JavaScript's Math.round (halves toward +infinity) of v * 100, / 100.
double meter_round2(double v) {
    const double y = v * 100.0;
    double r = std::floor(y);
    if (y - r >= 0.5) r += 1.0;
    return r / 100.0;
}

// Last writer wins, as keys of z2m's payload object.
void meter_put(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, Value v) {
    for (std::uint8_t i = 0; i < out.count; ++i)
        if (std::strcmp(out.items[i].key, key) == 0) { out.items[i].value = v; return; }
    out.put(key, v);
}

// Every row the frame carries: no factor (or exactly 1 on a plain reading) = the reading as reported, an Int for a
// signed attribute; else raw x factor (x 1000 for kW, z2m's order of operations), rounded where z2m rounds.
bool meter_rows(const DecodedMessage& m, RuntimeContext& ctx, std::uint16_t cluster, const MeterRow* rows,
                std::size_t n, const MeterPins* pins, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;
    // Each pair looked up once per frame (a report carries several readings of one pair; 7 pairs at most).
    std::uint16_t pair_attr[8] = {};
    double pair_factor[8] = {};
    std::size_t pairs = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const MeterRow& row = rows[i];
        const Value* raw = m.payload.find(row.attr);
        double v = 0;
        if (!meter_num(raw, v)) continue;
        std::size_t p = 0;
        while (p < pairs && pair_attr[p] != row.div_attr) ++p;
        if (p == pairs && pairs < sizeof(pair_attr) / sizeof(pair_attr[0])) {
            pair_attr[pairs] = row.div_attr;
            pair_factor[pairs++] = meter_factor(m, ctx, cluster, row.div_attr, pins);
        }
        const double factor = p < pairs ? pair_factor[p] : meter_factor(m, ctx, cluster, row.div_attr, pins);
        const bool kw = row.flags & kMeterKw;
        Value o{};
        if (factor == 0.0 || (factor == 1.0 && !kw)) {
            o = *raw;
            if ((row.flags & kMeterSigned) && o.type == ValueType::Uint) {
                o.type = ValueType::Int;
                o.i = static_cast<std::int64_t>(raw->u);
            }
        } else {
            v = v * factor;
            if (kw) v = v * 1000.0;
            if (row.flags & kMeterRound) v = meter_round2(v);
            o.type = ValueType::Float;
            o.f = static_cast<float>(v);
        }
        meter_put(out, row.key, o);
        emitted = true;
    }
    return emitted;
}

}  // namespace

bool fz_metering(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const bool scale = keep_scale_attrs(msg, ctx, 0x0702, kMeteringScaleAttrs,
                                        sizeof(kMeteringScaleAttrs) / sizeof(kMeteringScaleAttrs[0]));
    const auto* pins = static_cast<const MeterPins*>(self.user_config);
    const bool rows = meter_rows(msg, ctx, 0x0702, kMeteringRows, sizeof(kMeteringRows) / sizeof(kMeteringRows[0]),
                                 pins, out);
    return rows || scale;   // a frame of only multiplier / divisor is this converter's too
}

extern const FzConverter kFzMetering{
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
    .fn                = { .zcl_fn = fz_metering },
    .user_config       = nullptr,
};

// z2m's S61SZBTPB total_energy_consumption (sonoff.ts:14187-14201): value * (multiplier || 1) / (divisor || 1000).
namespace {
bool fz_metering_total_energy_consumption(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                                          RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const bool scale = keep_scale_attrs(msg, ctx, 0x0702, kMeteringScaleAttrs,
                                        sizeof(kMeteringScaleAttrs) / sizeof(kMeteringScaleAttrs[0]));
    double raw = 0;
    if (!meter_num(msg.payload.find("0"), raw) || raw == 281474976710655.0) return scale;   // 0xFFFFFFFFFFFF
    const std::uint32_t mul = scale_value(msg, ctx, 0x0702, 0x0301);
    const std::uint32_t div = scale_value(msg, ctx, 0x0702, 0x0302);
    Value o{};
    o.type = ValueType::Float;
    o.f = static_cast<float>(raw * (mul ? mul : 1u) / (div ? div : 1000u));
    meter_put(out, "total_energy_consumption", o);
    return true;
}
}  // namespace

extern const FzConverter kFzMeteringTotalEnergyConsumption{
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
    .fn                = { .zcl_fn = fz_metering_total_energy_consumption },
    .user_config       = nullptr,
};

bool fz_electrical_measurement(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                               RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const bool scale = keep_scale_attrs(msg, ctx, 0x0B04, kElectricalScaleAttrs,
                                        sizeof(kElectricalScaleAttrs) / sizeof(kElectricalScaleAttrs[0]));
    const auto* pins = static_cast<const MeterPins*>(self.user_config);
    bool rows = meter_rows(msg, ctx, 0x0B04, kElectricalRows, sizeof(kElectricalRows) / sizeof(kElectricalRows[0]),
                           pins, out);
    for (const MeterRow& row : kPowerFactorRows) {
        double v = 0;
        if (!meter_num(msg.payload.find(row.attr), v)) continue;
        Value o{};
        o.type = ValueType::Float;
        o.f = static_cast<float>(meter_round2(v / 100.0));
        meter_put(out, row.key, o);
        rows = true;
    }
    return rows || scale;   // a frame of only multiplier / divisor is this converter's too
}

namespace {
// totalActivePower / totalReactivePower (int32), totalApparentPower (uint32): raw × the acPower pair, unrounded.
constexpr MeterRow kElectricalTotalRows[] = {
    {"772", "total_active_power", 0x0605, kMeterSigned},
    {"773", "total_reactive_power", 0x0605, kMeterSigned},
    {"774", "total_apparent_power", 0x0605, 0},
};
}  // namespace

bool fz_electrical_totals(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                          RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return meter_rows(msg, ctx, 0x0B04, kElectricalTotalRows,
                      sizeof(kElectricalTotalRows) / sizeof(kElectricalTotalRows[0]),
                      static_cast<const MeterPins*>(self.user_config), out);
}

extern const FzConverter kFzElectricalMeasurement{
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
    .fn                = { .zcl_fn = fz_electrical_measurement },
    .user_config       = nullptr,
};

// ── fz_binary_input (genBinaryInput 0x000F) ─────────────────────────
//
// Emits "input" (Bool) from presentValue (attr 0x0055 = decimal "85").
// Mirrors z2m's `m.binary({cluster:"genBinaryInput", attribute:
// "presentValue", valueOn:["ON",1], valueOff:["OFF",0]})`. Tolerates
// the present-value arriving as Bool (data-type 0x10) or as a numeric
// (Uint/Int) and normalises to Bool. On multi-endpoint devices the
// dispatch layer suffixes the bare key to `input_<label>` per the
// definition's endpoint_map.

bool fz_binary_input(const DecodedMessage& msg,
                      const FzConverter&,
                      const PreparedDefinition&,
                      RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // attr 0x0055 — PresentValue.
    const Value* v = msg.payload.find("85");
    if (v == nullptr) return false;
    bool state;
    if      (v->type == ValueType::Bool) state = v->b;
    else if (v->type == ValueType::Uint) state = v->u != 0;
    else if (v->type == ValueType::Int)  state = v->i != 0;
    else return false;
    Value o{}; o.type = ValueType::Bool; o.b = state;
    out.put("input", o);
    return true;
}

extern const FzConverter kFzBinaryInput{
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
    .fn                = { .zcl_fn = fz_binary_input },
    .user_config       = nullptr,
};

// ── fz_binary_output (genBinaryOutput 0x0010) ───────────────────────
//
// Emits "state" (Bool) from presentValue (attr 0x0055 = decimal "85").
// Mirror of fz_binary_input but on the genBinaryOutput cluster (0x0010),
// for devices whose channel state lives in the writable binary-output
// presentValue rather than a binary-input. Tolerates the present-value
// arriving as Bool (0x10) or numeric (Uint/Int) and normalises to Bool.
// On multi-endpoint devices the dispatch layer suffixes the bare key to
// `state_<label>` per the definition's endpoint_map.
//
// z2m faithfully maps presentValue===1 to a per-device activeText /
// inactiveText string (e.g. "heating"/"cooling"); those texts are only
// known at runtime from the device's cluster attributes, so the static
// port emits the decodable boolean half. Callers that need the enum
// labels read activeText/inactiveText on the device side.

bool fz_binary_output(const DecodedMessage& msg,
                       const FzConverter&,
                       const PreparedDefinition&,
                       RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // attr 0x0055 — PresentValue.
    const Value* v = msg.payload.find("85");
    if (v == nullptr) return false;
    bool state;
    if      (v->type == ValueType::Bool) state = v->b;
    else if (v->type == ValueType::Uint) state = v->u != 0;
    else if (v->type == ValueType::Int)  state = v->i != 0;
    else return false;
    Value o{}; o.type = ValueType::Bool; o.b = state;
    out.put("state", o);
    return true;
}

extern const FzConverter kFzBinaryOutput{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBinaryOutput",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_binary_output },
    .user_config       = nullptr,
};

// ── fz_thermostat (hvacThermostat 0x0201) ───────────────────────────
//
// z2m fz.thermostat for the attributes every generic port shares:
// "local_temperature" (0x0000) and "current_heating_setpoint" (0x0012)
// in °C, 0x8000 "invalid" dropped; "system_mode" (0x001C) as the raw u8
// enum. Vendors layer the other attributes with put_thermostat_celsius.

bool put_thermostat_celsius(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out,
                            const char* key, const Value* v,
                            int divisor, bool drop_invalid) {
    if (!v) return false;
    std::int64_t raw = 0;
    if (v->type == ValueType::Int)       raw = v->i;
    else if (v->type == ValueType::Uint) raw = static_cast<std::int64_t>(v->u);
    else return false;
    Value o{}; o.type = ValueType::Float;
    o.f = static_cast<float>(raw) / static_cast<float>(divisor);
    if (drop_invalid && o.f < -273.15f) return false;
    return out.put(key, o);
}

bool fz_thermostat(const DecodedMessage& msg,
                    const FzConverter&,
                    const PreparedDefinition&,
                    RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = put_thermostat_celsius(out, "local_temperature",
                                          msg.payload.find("0"), 100, true);
    if (put_thermostat_celsius(out, "current_heating_setpoint",
                               msg.payload.find("18"), 100, true)) emitted = true;
    // attr 0x001C — SystemMode (u8 enum).
    if (const Value* v = msg.payload.find("28")) {
        if (v->type == ValueType::Uint) {
            Value o{}; o.type = ValueType::Uint; o.u = v->u;
            out.put("system_mode", o); emitted = true;
        }
    }
    return emitted;
}

extern const FzConverter kFzThermostat{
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
    .fn                = { .zcl_fn = fz_thermostat },
    .user_config       = nullptr,
};

// ── z2m fz.thermostat names (modernExtend.thermostat) ───────────────

namespace {
// constants.thermostatSystemModes / thermostatRunningStates (numeric keys).
constexpr ZclWriteLookup kZ2mSystemModes[] = {
    {"off", 0}, {"auto", 1}, {"cool", 3}, {"heat", 4}, {"emergency_heating", 5}, {"precooling", 6},
    {"fan_only", 7}, {"dry", 8}, {"sleep", 9},
    {"emergency heating", 5}, {"Sleep", 9}};   // z2m legacy.thermostatSystemModes; decode keeps the first label
constexpr ZclWriteLookup kZ2mRunningStates[] = {
    {"idle", 0}, {"heat", 1}, {"cool", 2}, {"fan_only", 4}, {"heat", 5}, {"cool", 6}, {"heat", 8}, {"heat", 9},
    {"cool", 10}, {"cool", 12}, {"cool", 14}, {"cool", 15}, {"cool", 22}, {"heat", 33}, {"cool", 34},
    {"heat", 65}, {"cool", 66}, {"idle", 32768}, {"heat", 32769}};
bool put_label(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const Value* v,
               const ZclWriteLookup* lut, std::size_t n) {
    if (!v || v->type != ValueType::Uint) return false;
    for (std::size_t i = 0; i < n; ++i) {
        if (lut[i].value != v->u) continue;
        Value o{}; o.type = ValueType::StringRef; o.str = lut[i].label;
        return out.put(key, o);
    }
    return false;
}
}  // namespace

constexpr ZclWriteLookup kZ2mControlSequences[] = {   // constants.thermostatControlSequenceOfOperations
    {"cooling_only", 0}, {"cooling_with_reheat", 1}, {"heating_only", 2}, {"heating_with_reheat", 3},
    {"cooling_and_heating_4-pipes", 4}, {"cooling_and_heating_4-pipes_with_reheat", 5}};
constexpr ZclWriteLookup kZ2mProgrammingModes[] = {   // constants.thermostatProgrammingOperationModes
    {"setpoint", 0}, {"schedule", 1}, {"schedule_with_preheat", 3}, {"eco", 4}, {"schedule_with_eco", 5}};
constexpr ZclWriteLookup kZ2mRunningModes[] = {{"off", 0}, {"cool", 3}, {"heat", 4}};   // thermostatRunningMode
constexpr ZclWriteLookup kZ2mSetpointSources[] = {{"manual", 0}, {"schedule", 1}, {"externally", 2}};

// mapNumberRange(v, 0, 255 | 100, 0, 100), rounded to an integer.
bool put_demand(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const Value* v, bool unmapped) {
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint;
    o.u = unmapped ? v->u : static_cast<std::uint64_t>(std::lround(static_cast<double>(v->u) * 100.0 / 255.0));
    return out.put(key, o);
}

bool fz_thermostat_z2m(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Attribute ids in decimal (msg.payload keys). z2m fz.thermostat, in its order.
    bool any = put_thermostat_celsius(out, "local_temperature", msg.payload.find("0"), 100, true);
    any |= put_thermostat_celsius(out, "local_temperature_calibration", msg.payload.find("16"), 10, false);
    any |= put_thermostat_celsius(out, "outdoor_temperature", msg.payload.find("1"), 100, true);
    if (const Value* v = msg.payload.find("2"); v && v->type == ValueType::Uint) {   // occupancy bit 0
        Value o{}; o.type = ValueType::Bool; o.b = (v->u % 2) > 0;
        any |= out.put("occupancy", o);
    }
    any |= put_thermostat_celsius(out, "occupied_heating_setpoint", msg.payload.find("18"), 100, true);
    any |= put_thermostat_celsius(out, "unoccupied_heating_setpoint", msg.payload.find("20"), 100, false);
    any |= put_thermostat_celsius(out, "occupied_cooling_setpoint", msg.payload.find("17"), 100, false);
    any |= put_thermostat_celsius(out, "unoccupied_cooling_setpoint", msg.payload.find("19"), 100, false);
    any |= put_thermostat_celsius(out, "setpoint_change_amount", msg.payload.find("49"), 100, false);
    any |= put_label(out, "setpoint_change_source", msg.payload.find("48"), kZ2mSetpointSources,
                     std::size(kZ2mSetpointSources));
    any |= put_label(out, "control_sequence_of_operation", msg.payload.find("27"), kZ2mControlSequences,
                     std::size(kZ2mControlSequences));
    any |= put_label(out, "programming_operation_mode", msg.payload.find("37"), kZ2mProgrammingModes,
                     std::size(kZ2mProgrammingModes));
    any |= put_label(out, "system_mode", msg.payload.find("28"), kZ2mSystemModes, std::size(kZ2mSystemModes));
    any |= put_label(out, "running_mode", msg.payload.find("30"), kZ2mRunningModes, std::size(kZ2mRunningModes));
    any |= put_label(out, "running_state", msg.payload.find("41"), kZ2mRunningStates, std::size(kZ2mRunningStates));
    const bool unmapped = self.user_config != nullptr;   // meta.thermostat.dontMapPIHeatingDemand
    any |= put_demand(out, "pi_heating_demand", msg.payload.find("8"), unmapped);
    any |= put_demand(out, "pi_cooling_demand", msg.payload.find("7"), unmapped);
    any |= put_thermostat_celsius(out, "min_heat_setpoint_limit", msg.payload.find("21"), 100, true);
    any |= put_thermostat_celsius(out, "max_heat_setpoint_limit", msg.payload.find("22"), 100, true);
    any |= put_thermostat_celsius(out, "min_cool_setpoint_limit", msg.payload.find("23"), 100, true);
    any |= put_thermostat_celsius(out, "max_cool_setpoint_limit", msg.payload.find("24"), 100, true);
    any |= put_thermostat_celsius(out, "abs_min_heat_setpoint_limit", msg.payload.find("3"), 100, true);
    any |= put_thermostat_celsius(out, "abs_max_heat_setpoint_limit", msg.payload.find("4"), 100, true);
    any |= put_thermostat_celsius(out, "abs_min_cool_setpoint_limit", msg.payload.find("5"), 100, true);
    any |= put_thermostat_celsius(out, "abs_max_cool_setpoint_limit", msg.payload.find("6"), 100, true);
    if (const Value* v = msg.payload.find("35"); v && v->type == ValueType::Uint) {   // tempSetpointHold
        Value o{}; o.type = ValueType::Bool; o.b = v->u == 1;
        any |= out.put("temperature_setpoint_hold", o);
    }
    if (const Value* v = msg.payload.find("36"); v && v->type == ValueType::Uint)     // tempSetpointHoldDuration
        any |= out.put("temperature_setpoint_hold_duration", *v);
    return any;
}

extern const FzConverter kFzThermostatZ2m{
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
    .fn                = { .zcl_fn = fz_thermostat_z2m },
    .user_config       = nullptr,
};
constexpr bool kDontMapDemand = true;
extern const FzConverter kFzThermostatZ2mUnmapped{
    .family = FrameFamily::Zcl, .cluster = "hvacThermostat",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = {.zcl_fn = fz_thermostat_z2m}, .user_config = &kDontMapDemand};

namespace {
// z2m tz.thermostat_occupied_heating_setpoint (°C): rounded to half a degree,
// round((value * 2).toFixed(1)) / 2, sent in 0.01 °C.
// herdsman's occupied / unoccupied heating / cooling setpoints have no min / max: only INT16 bounds them (W6-H2).
constexpr ZclWriteSpec kSpecOccupiedHeatingSetpoint{"occupied_heating_setpoint", 0x0012, 0x29, 0, nullptr, 0, 0, 100};
// tz.thermostat_unoccupied_heating_setpoint: the same half-degree rounding on 0x0014.
constexpr ZclWriteSpec kSpecUnoccupiedHeatingSetpoint{"unoccupied_heating_setpoint", 0x0014, 0x29, 0, nullptr, 0, 0, 100};
constexpr ZclWriteSpec kSpecOccupiedCoolingSetpoint{"occupied_cooling_setpoint", 0x0011, 0x29, 0, nullptr, 0, 0, 100};
constexpr ZclWriteSpec kSpecUnoccupiedCoolingSetpoint{"unoccupied_cooling_setpoint", 0x0013, 0x29, 0, nullptr, 0, 0, 100};
constexpr ZclWriteSpec kSpecSystemModeZ2m{"system_mode", 0x001C, 0x30, 0, kZ2mSystemModes, std::size(kZ2mSystemModes), kZclWriteGetKey};
constexpr ZclWriteSpec kSpecProgrammingMode{"programming_operation_mode", 0x0025, 0x18, 0, kZ2mProgrammingModes, std::size(kZ2mProgrammingModes), kZclWriteExact};
}  // namespace
bool tz_thermostat_half_degree(std::string_view key, const Value& input, const TzConverter& self,
                               const PreparedDefinition& def, RuntimeContext& ctx,
                               std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    double d = 0;
    if (input.type == ValueType::Float)     d = input.f;
    else if (input.type == ValueType::Int)  d = static_cast<double>(input.i);
    else if (input.type == ValueType::Uint) d = static_cast<double>(input.u);
    else return false;
    if (!std::isfinite(d)) return false;
    // Number((Math.round(Number((v * 2).toFixed(1))) / 2).toFixed(1)): toFixed rounds a tie up, as Math.round.
    Value r{}; r.type = ValueType::Float;
    r.f = static_cast<float>(std::floor(std::floor(d * 2 * 10 + 0.5) / 10 + 0.5) / 2);
    return tz_zcl_write_attr(key, r, self, def, ctx, out_frame, out_size);
}
namespace {
// tz.thermostat_local_temperature_calibration: round(value * 10) as int8.
constexpr ZclWriteSpec kSpecLocalTempCalibration{"local_temperature_calibration", 0x0010, 0x28, 0, nullptr, 0, 0, 10, -25, 25};
// The same write where z2m's attribute keeps other limits (W6-H2, measured per model): ±5 °C (Bosch BTH-RA / RM /
// RM230Z, Aqara WT-A03E), ±10 °C (SONOFF TRV-ZBT / TRV-ZBL / TP-WGZBA, Namron 4512795), only int8 (SONOFF TRVZB,
// Slacky thermostats).
constexpr ZclWriteSpec kSpecLocalTempCalibrationPm5{"local_temperature_calibration", 0x0010, 0x28, 0, nullptr, 0, 0, 10, -50, 50};
constexpr ZclWriteSpec kSpecLocalTempCalibrationPm10{"local_temperature_calibration", 0x0010, 0x28, 0, nullptr, 0, 0, 10, -100, 100};
constexpr ZclWriteSpec kSpecLocalTempCalibrationInt8{"local_temperature_calibration", 0x0010, 0x28, 0, nullptr, 0, 0, 10};
// tz.thermostat_temperature_setpoint_hold (enum8) / _hold_duration (u16, minutes).
constexpr ZclWriteSpec kSpecSetpointHold{"temperature_setpoint_hold", 0x0023, 0x30, 0, nullptr, 0, kZclWriteRaw};
// herdsman tempSetpointHoldDuration: UINT16, min 0, max 1440 (z2m refuses above).
constexpr ZclWriteSpec kSpecSetpointHoldDuration{"temperature_setpoint_hold_duration", 0x0024, 0x21, 0, nullptr, 0, 0, 1, 0,
                                                 1440};
}  // namespace

extern const TzConverter kTzThermostatOccupiedHeatingSetpoint{
    .key = "occupied_heating_setpoint", .cluster = "hvacThermostat", .cluster_id = 0x0201, .command_id = 0x02,
    .fn = tz_thermostat_half_degree, .user_config = &kSpecOccupiedHeatingSetpoint};
extern const TzConverter kTzThermostatUnoccupiedHeatingSetpoint{
    .key = "unoccupied_heating_setpoint", .cluster = "hvacThermostat", .cluster_id = 0x0201, .command_id = 0x02,
    .fn = tz_thermostat_half_degree, .user_config = &kSpecUnoccupiedHeatingSetpoint};
extern const TzConverter kTzThermostatOccupiedCoolingSetpoint{
    .key = "occupied_cooling_setpoint", .cluster = "hvacThermostat", .cluster_id = 0x0201, .command_id = 0x02,
    .fn = tz_thermostat_half_degree, .user_config = &kSpecOccupiedCoolingSetpoint};
extern const TzConverter kTzThermostatUnoccupiedCoolingSetpoint{
    .key = "unoccupied_cooling_setpoint", .cluster = "hvacThermostat", .cluster_id = 0x0201, .command_id = 0x02,
    .fn = tz_thermostat_half_degree, .user_config = &kSpecUnoccupiedCoolingSetpoint};
extern const TzConverter kTzThermostatSystemModeZ2m = zcl_write_tz("hvacThermostat", 0x0201, &kSpecSystemModeZ2m);
extern const TzConverter kTzThermostatProgrammingOperationMode =
    zcl_write_tz("hvacThermostat", 0x0201, &kSpecProgrammingMode);
extern const TzConverter kTzThermostatLocalTemperatureCalibration =
    zcl_write_tz("hvacThermostat", 0x0201, &kSpecLocalTempCalibration);
extern const TzConverter kTzThermostatLocalTemperatureCalibrationPm5 =
    zcl_write_tz("hvacThermostat", 0x0201, &kSpecLocalTempCalibrationPm5);
extern const TzConverter kTzThermostatLocalTemperatureCalibrationPm10 =
    zcl_write_tz("hvacThermostat", 0x0201, &kSpecLocalTempCalibrationPm10);
extern const TzConverter kTzThermostatLocalTemperatureCalibrationInt8 =
    zcl_write_tz("hvacThermostat", 0x0201, &kSpecLocalTempCalibrationInt8);
extern const TzConverter kTzThermostatTemperatureSetpointHold = zcl_write_tz("hvacThermostat", 0x0201, &kSpecSetpointHold);
extern const TzConverter kTzThermostatTemperatureSetpointHoldDuration =
    type_range_write_tz("hvacThermostat", 0x0201, &kSpecSetpointHoldDuration);

// ── Lock programming/operation event decoders + PIN encoder ──────
//
// Closes z2m fz.lock_programming_event / fz.lock_operation_event /
// tz.pincode_lock. Used cross-vendor by datek 0402946, onesti
// easyCodeTouch_v1 / Nimly, and any future closuresDoorLock device.

namespace {

constexpr const char* kProgEventCodeLut[] = {
    "unknown",              "master_code_changed",
    "pin_code_added",       "pin_code_deleted",
    "pin_code_changed",     "rfid_code_added",
    "rfid_code_deleted",
};

constexpr const char* kOpEventCodeLut[] = {
    "unknown",                              "lock",
    "unlock",                               "lock_failure_invalid_pin_or_id",
    "lock_failure_invalid_schedule",        "unlock_failure_invalid_pin_or_id",
    "unlock_failure_invalid_schedule",      "one_touch_lock",
    "key_lock",                             "key_unlock",
    "auto_lock",                            "schedule_lock",
    "schedule_unlock",                      "manual_lock",
    "manual_unlock",                        "non_access_user_operational_event",
};

// constants.lockSourceName (source 4 = fingerprint).
constexpr const char* kLockSourceLut[] = {
    "keypad", "rf", "manual", "rfid", "fingerprint",
};

bool fz_lock_event_common(const DecodedMessage& msg,
                           const char* const* code_lut,
                           std::size_t code_lut_n,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Body: src:u8 code:u8 user_id:u16le ...  (rest unused).
    if (msg.raw_body.size() < 4) return false;
    const std::uint8_t  src  = msg.raw_body[0];
    const std::uint8_t  code = msg.raw_body[1];
    const std::uint16_t user_id =
        static_cast<std::uint16_t>(msg.raw_body[2]) |
        (static_cast<std::uint16_t>(msg.raw_body[3]) << 8);
    if (code < code_lut_n) {   // z2m lookup[code]: an unknown code publishes no action
        Value a{}; a.type = ValueType::StringRef;
        a.str = code_lut[code];
        out.put("action", a);
    }
    Value u{}; u.type = ValueType::Uint; u.u = user_id;
    out.put("action_user", u);
    Value sn{}; sn.type = ValueType::Uint; sn.u = src;
    out.put("action_source", sn);
    if (src < sizeof(kLockSourceLut)/sizeof(kLockSourceLut[0])) {
        Value s{}; s.type = ValueType::StringRef;
        s.str = kLockSourceLut[src];
        out.put("action_source_name", s);
    }
    return true;
}

bool fz_lock_programming_event(const DecodedMessage& msg,
                                const FzConverter&,
                                const PreparedDefinition&,
                                RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return fz_lock_event_common(msg, kProgEventCodeLut,
        sizeof(kProgEventCodeLut)/sizeof(kProgEventCodeLut[0]), out);
}

bool fz_lock_operation_event(const DecodedMessage& msg,
                              const FzConverter&,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return fz_lock_event_common(msg, kOpEventCodeLut,
        sizeof(kOpEventCodeLut)/sizeof(kOpEventCodeLut[0]), out);
}

// closuresDoorLock setPinCode (cmd 0x05) / clearPinCode (cmd 0x07) = z2m tz.pincode_lock.
// Inputs:
//   `pin_code` object (JSON text) {user, user_type = unrestricted, user_enabled = true, pin_code}; pin_code null
//     or absent → clearPinCode. userstatus = enabled ? 1 : 3, usertype from z2m's typeLookup, pincodevalue =
//     pin_code.toString() (ASCII octet string).
//   the flat features of one message (user, user_type, user_enabled, pin_code — any of them as the key, the
//     others taken with tz_take); user and pin_code required (a flat message never clears).
//   ZHAC's older text "<user>:<pin>" (empty pin clears), kept for rules / the SPA.
// Not checked: z2m's user < meta.pinCodeCount (no per-definition pin count here).
namespace {
constexpr const char* kPinUserTypes[] = {"unrestricted", "year_day_schedule", "week_day_schedule", "master",
                                         "non_access"};
int pin_user_type(const char* w) {
    for (std::size_t i = 0; i < sizeof(kPinUserTypes) / sizeof(kPinUserTypes[0]); ++i)
        if (std::strcmp(w, kPinUserTypes[i]) == 0) return static_cast<int>(i);
    return -1;
}
// A pin as text: a whole non-negative number (z2m toString()) or digits.
bool pin_text(double d, char* buf, std::size_t cap) {
    if (!(d >= 0) || d > 1e15 || d != std::floor(d)) return false;
    return std::snprintf(buf, cap, "%.0f", d) > 0;
}
bool value_number(const Value& v, double& d) {
    if (v.type == ValueType::Uint) d = static_cast<double>(v.u);
    else if (v.type == ValueType::Int) d = static_cast<double>(v.i);
    else if (v.type == ValueType::Float) d = v.f;
    else if (v.type == ValueType::StringRef && v.str && *v.str) {
        char* end = nullptr;
        d = std::strtod(v.str, &end);
        return end && *end == '\0';
    } else return false;
    return true;
}
bool pin_frame(std::uint16_t user, int status, int type, const char* pin, std::span<std::uint8_t> out,
               std::size_t& n) {
    const std::size_t pin_len = pin ? std::strlen(pin) : 0;
    if (!pin) {   // clearPinCode {userid}
        if (out.size() < 5) return false;
        out[0] = 0x01; out[1] = 0x00; out[2] = 0x07;
        out[3] = static_cast<std::uint8_t>(user & 0xFF);
        out[4] = static_cast<std::uint8_t>(user >> 8);
        n = 5; return true;
    }
    if (pin_len == 0 || pin_len > 32 || out.size() < 8 + pin_len) return false;
    std::size_t p = 0;
    out[p++] = 0x01; out[p++] = 0x00; out[p++] = 0x05;   // setPinCode
    out[p++] = static_cast<std::uint8_t>(user & 0xFF);
    out[p++] = static_cast<std::uint8_t>(user >> 8);
    out[p++] = static_cast<std::uint8_t>(status);
    out[p++] = static_cast<std::uint8_t>(type);
    out[p++] = static_cast<std::uint8_t>(pin_len);
    for (std::size_t i = 0; i < pin_len; ++i) out[p++] = static_cast<std::uint8_t>(pin[i]);
    n = p; return true;
}
}  // namespace

bool tz_lock_pin_code(std::string_view key, const Value& input,
                       const TzConverter&,
                       const PreparedDefinition&,
                       RuntimeContext& ctx,
                       std::span<std::uint8_t> out, std::size_t& n) {
    char pin[40];
    double d = 0;
    // The composite as an object.
    if (key == "pin_code" && input.type == ValueType::StringRef && input.str) {
        const char* s = input.str;
        while (*s == ' ') ++s;
        if (*s == '{') {
            JsonSpan obj, f;
            if (!json_parse(input.str, kTextMax + 1, obj) || obj.kind() != '{') return false;
            if (!json_member(obj, "user", f) || !json_number(f, d) || d < 0 || d > 0xFFFF || d != std::floor(d))
                return false;
            const auto user = static_cast<std::uint16_t>(d);
            int type = 0;
            char w[24];
            if (json_member(obj, "user_type", f) && !json_is_null(f)) {
                if (!json_string(f, w, sizeof w) || (type = pin_user_type(w)) < 0) return false;
            }
            bool enabled = true;
            if (json_member(obj, "user_enabled", f) && !json_is_null(f) && !json_bool(f, enabled)) return false;
            if (!json_member(obj, "pin_code", f) || json_is_null(f))
                return pin_frame(user, 0, 0, nullptr, out, n);
            if (json_number(f, d)) {
                if (!pin_text(d, pin, sizeof pin)) return false;
            } else if (!json_string(f, pin, sizeof pin) || !*pin) {
                return false;
            }
            return pin_frame(user, enabled ? 1 : 3, type, pin, out, n);
        }
        // ZHAC's "<user>:<pin>" text.
        if (const char* colon = std::strchr(s, ':')) {
            std::uint32_t user = 0;
            const char* q = s;
            for (; q < colon && *q >= '0' && *q <= '9'; ++q) user = user * 10 + static_cast<std::uint32_t>(*q - '0');
            if (q == s || q != colon || user > 0xFFFF) return false;
            const char* p = colon + 1;
            return pin_frame(static_cast<std::uint16_t>(user), 1, 0, *p ? p : nullptr, out, n);
        }
    }
    // The flat features of one message.
    if (key != "pin_code" && key != "user" && key != "user_type" && key != "user_enabled") return false;
    auto field = [&](const char* name) -> const Value* {
        return key == name ? &input : tz_take(ctx, name);
    };
    const Value* u = field("user");
    const Value* pc = field("pin_code");
    if (!u || !pc || !value_number(*u, d) || d < 0 || d > 0xFFFF || d != std::floor(d)) return false;
    const auto user = static_cast<std::uint16_t>(d);
    if (pc->type == ValueType::StringRef) {
        if (!pc->str || !*pc->str || std::strlen(pc->str) >= sizeof pin) return false;
        for (const char* c = pc->str; *c; ++c) if (*c < '0' || *c > '9') return false;
        std::strcpy(pin, pc->str);
    } else if (!value_number(*pc, d) || !pin_text(d, pin, sizeof pin)) {
        return false;
    }
    int type = 0;
    if (const Value* t = field("user_type")) {
        if (t->type != ValueType::StringRef || !t->str || (type = pin_user_type(t->str)) < 0) return false;
    }
    bool enabled = true;
    if (const Value* e = field("user_enabled")) {
        if (e->type == ValueType::Bool) enabled = e->b;
        else if (e->type == ValueType::Uint) enabled = e->u != 0;
        else if (e->type == ValueType::StringRef && e->str) enabled = std::strcmp(e->str, "false") != 0;
        else return false;
    }
    return pin_frame(user, enabled ? 1 : 3, type, pin, out, n);
}

// closuresDoorLock soundVolume (attr 0x0024, ENUM8). z2m lookup.
constexpr ZclWriteLookup kLockSoundVolumeLut[] = {   // constants.lockSoundVolume
    {"silent_mode", 0}, {"low_volume", 1}, {"high_volume", 2},
};
constexpr ZclWriteSpec kLockSoundVolumeSpec{"sound_volume", 0x0024, 0x20, 0, kLockSoundVolumeLut, sizeof(kLockSoundVolumeLut)/sizeof(kLockSoundVolumeLut[0]), kZclWriteExact};

}  // namespace

extern const FzConverter kFzLockProgrammingEvent{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresDoorLock",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x21  /* programmingEventNotification */,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lock_programming_event },
    .user_config       = nullptr,
};

extern const FzConverter kFzLockOperationEvent{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresDoorLock",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x20  /* operationEventNotification */,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lock_operation_event },
    .user_config       = nullptr,
};

extern const TzConverter kTzLockPinCode{
    .key         = nullptr,   // pin_code, or one of its flat features (user, user_type, user_enabled)
    .cluster     = "closuresDoorLock",
    .cluster_id  = 0x0101,
    .command_id  = 0x05,
    .fn          = tz_lock_pin_code,
    .user_config = nullptr,
};

extern const TzConverter kTzLockSoundVolume{
    .key         = "sound_volume",
    .cluster     = "closuresDoorLock",
    .cluster_id  = 0x0101,
    .command_id  = 0x02,
    .fn          = tz_zcl_write_attr,
    .user_config = &kLockSoundVolumeSpec,
};

// closuresDoorLock autoRelockTime (attr 0x0023, UINT32 seconds).
// z2m tz.lock_auto_relock_time + tz.easycode_auto_relock both write
// this attribute (the latter as bool→0/1; tz_zcl_write_attr's Bool
// coercion handles that automatically).
namespace {
constexpr ZclWriteSpec kLockAutoRelockTimeSpec{"auto_relock_time", 0x0023, 0x23 /* UINT32 */, 0, nullptr, 0, kZclWriteRaw};
}  // namespace

extern const TzConverter kTzLockAutoRelockTime{
    .key         = "auto_relock_time",
    .cluster     = "closuresDoorLock",
    .cluster_id  = 0x0101,
    .command_id  = 0x02,
    .fn          = tz_zcl_write_attr,
    .user_config = &kLockAutoRelockTimeSpec,
};

// closuresDoorLock commandGetUserStatusRsp (cmd 0x05 response).
// z2m fz.lock_user_status_response decodes via constants.lockUserStatus
// lookup. Body per ZCL spec:
//   userid     u16 LE
//   userstatus u8  enum
namespace {

bool fz_lock_user_status_response(const DecodedMessage& msg,
                                    const FzConverter&,
                                    const PreparedDefinition&,
                                    RuntimeContext&,
                                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.raw_body.size() < 3) return false;
    const std::uint16_t uid =
        static_cast<std::uint16_t>(msg.raw_body[0]) |
        (static_cast<std::uint16_t>(msg.raw_body[1]) << 8);
    const std::uint8_t status_raw = msg.raw_body[2];

    Value u{}; u.type = ValueType::Uint; u.u = uid;
    out.put("user_id", u);

    Value s{}; s.type = ValueType::Uint; s.u = status_raw;
    out.put("user_status_raw", s);

    // Common z2m statuses → friendly labels. Anything else stays
    // exposed via `user_status_raw` for the caller to interpret.
    const char* label = nullptr;
    if (status_raw == 0) label = "available";
    else if (status_raw == 1) label = "enabled";
    else if (status_raw == 3) label = "disabled";
    if (label) {
        Value sl{}; sl.type = ValueType::StringRef; sl.str = label;
        out.put("user_status", sl);
    }
    return true;
}

}  // namespace

extern const FzConverter kFzLockUserStatusResponse{
    .family            = FrameFamily::Zcl,
    .cluster           = "closuresDoorLock",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x05,   // commandGetUserStatusRsp
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_lock_user_status_response },
    .user_config       = nullptr,
};

// ssIasWd `maxDuration` (cluster 0x0502 attr 0x0000, UINT16 seconds).
// z2m tz.ias_max_duration / tz.ts0216_duration both write here.
// Also wire a read-side decoder for the same attribute.
namespace {
constexpr ZclWriteSpec kIasWdMaxDurationSpec{"max_duration", 0x0000, 0x21 /* UINT16 */, 0, nullptr, 0, kZclWriteRaw, 1, INT32_MIN, 65534};

bool fz_ias_wd_max_duration(const DecodedMessage& msg,
                              const FzConverter&,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = v->u;
    out.put("max_duration", o);
    return true;
}
}  // namespace

extern const TzConverter kTzIasWdMaxDuration{
    .key         = "max_duration",
    .cluster     = "ssIasWd",
    .cluster_id  = 0x0502,
    .command_id  = 0x02,   // writeAttributes
    .fn          = tz_zcl_write_attr,
    .user_config = &kIasWdMaxDurationSpec,
};

extern const FzConverter kFzIasWdMaxDuration{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasWd",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ias_wd_max_duration },
    .user_config       = nullptr,
};

// ── msOccupancySensing decoder ──────────────────────────────────────
//
// Closes z2m fz.occupancy. Attribute 0x0000 is `occupancy` (bitmap8).
// Bit 0 is the "currently occupied" flag; z2m emits
// `occupancy: (raw & 1) > 0`. Used cross-vendor on PIR / mmWave
// sensors (Shelly S4SN_0U61X, Phi_D9290030675, Owon PCT504,
// Bacchus Presence_Sensor_v2*, Wirenboard WB-MSW-ZIGBEE-v3/v4,
// imhotepcreation E-Ctrl).

namespace {

bool fz_occupancy(const DecodedMessage& msg,
                   const FzConverter&,
                   const PreparedDefinition&,
                   RuntimeContext&,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Bool; o.b = (v->u & 0x01u) != 0;
    out.put("occupancy", o);
    return true;
}

}  // namespace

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

// ── msCO2 decoder ───────────────────────────────────────────────────
//
// Closes z2m fz.co2. Attribute 0x0000 (MeasuredValue) on the standard
// msCO2 cluster (0x040D) is a single-precision float holding the CO2
// mole fraction (0.0004 == 400 ppm); z2m emits
// `co2: Math.floor(measuredValue * 1000000)` → ppm. We mirror that:
// read the Float, scale by 1e6, floor, emit `co2` as Uint ppm.
// A few firmwares report the value as an already-scaled integer ppm on
// the same attr — pass those through unscaled so we never report a
// wildly wrong 1e6× value. Used by Wirenboard WB-MSW-ZIGBEE-v3/v4 and
// any other vendor binding the standard msCO2 cluster.

namespace {

bool fz_co2(const DecodedMessage& msg,
             const FzConverter&,
             const PreparedDefinition&,
             RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000 MeasuredValue
    if (!v) return false;
    Value o{}; o.type = ValueType::Uint;
    if (v->type == ValueType::Float) {
        if (v->f < 0.0f) return false;        // invalid / unmeasured
        o.u = static_cast<std::uint64_t>(v->f * 1000000.0f);
    } else if (v->type == ValueType::Uint) {
        o.u = v->u;                           // already ppm
    } else if (v->type == ValueType::Int) {
        if (v->i < 0) return false;
        o.u = static_cast<std::uint64_t>(v->i);
    } else {
        return false;
    }
    out.put("co2", o);
    return true;
}

}  // namespace

extern const FzConverter kFzCO2{
    .family            = FrameFamily::Zcl,
    .cluster           = "msCO2",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_co2 },
    .user_config       = nullptr,
};

// ── msPM25Measurement + msCarbonMonoxide decoders ───────────────────
//
// Air-quality siblings of the msCO2 decoder above — two independent
// standard clusters, each carrying MeasuredValue on attr 0x0000:
//
//   pm25Measurement (0x042A) → "pm25". z2m `fz.pm25` returns the raw
//       `measuredValue` with NO scaling (the device already reports
//       µg/m³; the unit lives on the expose). The wire type is
//       preserved (u16 → Uint, single float → Float).
//
//   msCarbonMonoxide (0x040C) → "co" (ppm). z2m has no standalone
//       `fz.co`; the CO numeric is `m.numeric({name:"co",
//       cluster:"msCarbonMonoxide", attribute:"measuredValue",
//       scale:0.000001, unit:"ppm"})` (Heiman HM-722ESY-E / HS1CA-E /
//       HM-636THV). modernExtend divides the raw float by `scale`, i.e.
//       co = measuredValue * 1e6 → ppm — identical math to fz_co2.
//       Already-scaled integer ppm reports pass through unscaled. Key
//       is `co` (Numeric); NOT `carbon_monoxide` (z2m's IAS bool binary).
//
// NOTE: dispatch matches a converter's cluster name against the frame's
// cluster id (cluster_name_denotes) when the decoder leaves `msg.cluster`
// null; there is no null-is-any rule any more (D1). Keep 0x042A / 0x040C
// named in include/zhc/cluster_names.hpp so each converter sees only its
// own cluster's measuredValue frames.

namespace {

bool fz_pm25(const DecodedMessage& msg,
              const FzConverter&,
              const PreparedDefinition&,
              RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000 MeasuredValue
    if (!v) return false;
    Value o{};
    if (v->type == ValueType::Float)     { o.type = ValueType::Float; o.f = v->f; }
    else if (v->type == ValueType::Uint) { o.type = ValueType::Uint;  o.u = v->u; }
    else if (v->type == ValueType::Int)  { o.type = ValueType::Int;   o.i = v->i; }
    else return false;
    out.put("pm25", o);                       // raw µg/m³ (z2m fz.pm25)
    return true;
}

bool fz_co(const DecodedMessage& msg,
            const FzConverter&,
            const PreparedDefinition&,
            RuntimeContext&,
            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // attr 0x0000 MeasuredValue
    if (!v) return false;
    Value o{}; o.type = ValueType::Uint;
    if (v->type == ValueType::Float) {
        if (v->f < 0.0f) return false;        // invalid / unmeasured
        o.u = static_cast<std::uint64_t>(v->f * 1000000.0f);
    } else if (v->type == ValueType::Uint) {
        o.u = v->u;                           // already ppm
    } else if (v->type == ValueType::Int) {
        if (v->i < 0) return false;
        o.u = static_cast<std::uint64_t>(v->i);
    } else {
        return false;
    }
    out.put("co", o);
    return true;
}

}  // namespace

extern const FzConverter kFzPm25{
    .family            = FrameFamily::Zcl,
    .cluster           = "pm25Measurement",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_pm25 },
    .user_config       = nullptr,
};

extern const FzConverter kFzCO{
    .family            = FrameFamily::Zcl,
    .cluster           = "msCarbonMonoxide",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_co },
    .user_config       = nullptr,
};

// ── hvacThermostat setpoint-limit attribute writes ──────────────────
//
// Closes z2m tz.thermostat_min_heat_setpoint_limit /
// max_heat_setpoint_limit / min_cool_setpoint_limit /
// max_cool_setpoint_limit. Attributes are INT16 in 0.01 °C units; the
// input is °C rounded to half a degree as z2m does (10.3 → 1050).

namespace {
constexpr ZclWriteSpec kSpecMinHeatSetpointLimit =
    thermostat_celsius_spec("min_heat_setpoint_limit", 0x0015);
constexpr ZclWriteSpec kSpecMaxHeatSetpointLimit =
    thermostat_celsius_spec("max_heat_setpoint_limit", 0x0016);
constexpr ZclWriteSpec kSpecMinCoolSetpointLimit =
    thermostat_celsius_spec("min_cool_setpoint_limit", 0x0017);
constexpr ZclWriteSpec kSpecMaxCoolSetpointLimit =
    thermostat_celsius_spec("max_cool_setpoint_limit", 0x0018);
}  // namespace

extern const TzConverter kTzMinHeatSetpointLimit{
    .key = "min_heat_setpoint_limit", .cluster = "hvacThermostat",
    .cluster_id = 0x0201, .command_id = 0x02,
    .fn = tz_thermostat_half_degree, .user_config = &kSpecMinHeatSetpointLimit,
};
extern const TzConverter kTzMaxHeatSetpointLimit{
    .key = "max_heat_setpoint_limit", .cluster = "hvacThermostat",
    .cluster_id = 0x0201, .command_id = 0x02,
    .fn = tz_thermostat_half_degree, .user_config = &kSpecMaxHeatSetpointLimit,
};
extern const TzConverter kTzMinCoolSetpointLimit{
    .key = "min_cool_setpoint_limit", .cluster = "hvacThermostat",
    .cluster_id = 0x0201, .command_id = 0x02,
    .fn = tz_thermostat_half_degree, .user_config = &kSpecMinCoolSetpointLimit,
};
extern const TzConverter kTzMaxCoolSetpointLimit{
    .key = "max_cool_setpoint_limit", .cluster = "hvacThermostat",
    .cluster_id = 0x0201, .command_id = 0x02,
    .fn = tz_thermostat_half_degree, .user_config = &kSpecMaxCoolSetpointLimit,
};

// ── hvacThermostat setpointRaiseLower (cluster cmd 0x00) ────────────
//
// Closes z2m tz.thermostat_setpoint_raise_lower. Body: u8 mode +
// s8 amount-in-0.1°C-steps. mode lookup heat=0 / cool=1 / both=2.
// Input formats:
//   - Int / Uint: amount in 0.1°C steps, mode defaults to both (2)
//   - StringRef "heat:5" / "cool:-3" / "both:10" / "5" — explicit
//     mode prefix optional.

namespace {

bool tz_setpoint_raise_lower(std::string_view key, const Value& input,
                              const TzConverter&,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              std::span<std::uint8_t> out, std::size_t& n) {
    if (key != "setpoint_raise_lower") return false;
    std::uint8_t mode = 2;       // both
    int amount        = 0;

    if (input.type == ValueType::Int) {
        amount = static_cast<int>(input.i);
    } else if (input.type == ValueType::Uint) {
        amount = static_cast<int>(input.u);
    } else if (input.type == ValueType::StringRef && input.str) {
        const char* s = input.str;
        if (std::strncmp(s, "heat:", 5) == 0) { mode = 0; s += 5; }
        else if (std::strncmp(s, "cool:", 5) == 0) { mode = 1; s += 5; }
        else if (std::strncmp(s, "both:", 5) == 0) { mode = 2; s += 5; }
        bool neg = false;
        if (*s == '-') { neg = true; ++s; }
        else if (*s == '+') { ++s; }
        int v = 0;
        bool have_digit = false;
        while (*s >= '0' && *s <= '9') {
            v = v * 10 + (*s - '0');
            ++s; have_digit = true;
        }
        if (!have_digit) return false;
        amount = neg ? -v : v;
    } else {
        return false;
    }
    if (amount < -128 || amount > 127) return false;
    if (out.size() < 5) return false;
    out[0] = 0x01;        // fc: cluster-specific
    out[1] = 0x00;        // tsn placeholder
    out[2] = 0x00;        // cmd = setpointRaiseLower
    out[3] = mode;
    out[4] = static_cast<std::uint8_t>(static_cast<std::int8_t>(amount));
    n = 5;
    return true;
}

}  // namespace

extern const TzConverter kTzSetpointRaiseLower{
    .key         = "setpoint_raise_lower",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x00,
    .fn          = tz_setpoint_raise_lower,
    .user_config = nullptr,
};

}  // namespace zhc::generic
