// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara FP400 presence sensor (lumi.models.4447_8295).
// z2m: m.deviceEndpoints "1".."10" (1 the room, 2 the light sensor, 3..10 the sensor's own zones);
//   m.occupancy({endpointNames: ["1"]}) -> occupancy_1, m.illuminance on endpoint 2 -> illuminance_2 (z2m's lux
//   formula, library decoder); the zone endpoints' msOccupancySensing -> occupancy_3 … occupancy_10.
//   Reporting as fp400ShareReporting sets it: room occupancy {0, 3600, 0} on 1, light {10, 3600, 5} on 2.
// The private protocol (lib/lumi.ts fp400*, manufacturer code 0x115F): 0xFC0A aqaraFp400Config, 0xFC0B
//   aqaraFp400Radar, 0xFC0C aqaraFp400Location, 0x0080 aqaraFp400Sensitivity.
//   - fp400Settings: installation / AI / detection settings and presence_sensitivity, read and written on
//     endpoint 1; absence_timeout (msOccupancySensing 0x0003) on 1 and on each zone endpoint.
//   - fp400Room: installation_status / _angle / _height_min / _max, human_count, activity_state; the
//     absence_timeout_bounds composite (msOccupancySensing 0x0004, a structure) as its features minimum /
//     maximum / default; the sensor's 0x8A attribute-sync frames (occupancy, light, people, activity — every
//     record known or none taken); the pairing write 0xFCC0 0x00A0 = 1; zone discovery: the childEndpointList
//     answer (0xFC0B 0x0000) binds and reports occupancy on the zone endpoints it lists (fp400ShareReporting).
//   - fp400Areas: entry_exit / interference / edge masks (80 hex characters, octet string), spatial_learning.
//   - fp400NativeZones: zone_id_N, human_count_N, presence_sensitivity_N, absence_timeout_N on 3..10;
//     native_zone (z2m's composite; the set's object value arrives as its JSON text): update (0x06), and when the
//     sensor refuses it, append (0x04) the same zone from the reply's decoder (C9 reply path, the manufacturer
//     code with it), as z2m; native_zone_remove (0x08); a zone reply with success reads the zone list again
//     (0xFC0A 0x0010); native_zones, the zone list as JSON (only a whole list is published).
//   - The polls (C10 phase B): fp400_room (60 s) reads people and activity (the light's reporting entry is a
//     mandatory configure row, so it is not read); fp400_zones runs every 15 s with at most five frames a call
//     (cb_poll_zones): it reads which endpoints carry zones, and two zone endpoints a call (zone id, people, and
//     occupancy where a zone has no reporting entry), so 3..10 every 60 s; when the zones changed, its next call
//     frees the entries of zones gone, shares the first three zones (the sensor's five entries hold room, light and
//     three zones; later zones stay polled) and lists the zones. The reported / listed zones are kept per device in
//     the runtime store, not persisted (z2m keeps the reported ones in device meta): after a restart they are
//     shared again.
// Not ported, with the reason:
//   - targets and the tracking option: z2m publishes targets only while the `tracking` definition option is on
//     (default off: nothing is published) and subscribes every 60 s meanwhile; the hub has no definition options;
//   - identify (round-level class), OTA, m.skipDefaultResponse (a hub-side reply policy).
// z2m-source: lumi.ts #FP400 (lib/lumi.ts fp400*)
#include <atomic>
#include <bit>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "zhc/runtime/poll.hpp"
#include "zhc/zcl/foundation.hpp"

namespace zhc::devices::lumi {
namespace {
namespace g = ::zhc::generic;
constexpr std::uint16_t kLumiCode = 0x115F;

bool zone_ep(std::uint8_t ep) { return ep >= 3 && ep <= 10; }
// Runtime-store bytes (DeviceRuntimeState::scratch), zone masks with bit i = endpoint 3 + i: the zones that got a
// reporting entry (the sensor has five: room presence, the light and three zones), the zones last listed, the
// fp400_zones cursor, and the last childEndpointList answer (its zones, and the three lowest of them).
// kScTried: zones whose bind + report went out since the zones last changed (one try each, as z2m's configure).
enum : std::uint8_t { kScKnown = 0, kScReported = 1, kScListed = 2, kScCursor = 3, kScZones = 4, kScFirst3 = 5,
                      kScTried = 6 };
constexpr std::uint8_t kKnownListed = 0x02, kKnownZones = 0x04;
constexpr int kZoneEntries = 3;   // reporting entries left for zones
constexpr int kPollFrames = 5;    // frames one fp400_zones call sends at most
// Bytes one value of `type` takes at `p`, -1 when unknown or cut (the fixed types and 1-byte-length strings).
int value_size(std::span<const std::uint8_t> p, std::uint8_t type) {
    if (type == 0x41 || type == 0x42) return p.empty() || p[0] + 1u > p.size() ? -1 : p[0] + 1;
    const int n = zcl_type_fixed_size(type);
    return n < 0 || static_cast<std::size_t>(n) > p.size() ? -1 : n;
}
std::uint32_t le(std::span<const std::uint8_t> p, int n) {
    std::uint32_t v = 0;
    for (int i = 0; i < n && i < 4; ++i) v |= static_cast<std::uint32_t>(p[i]) << (8 * i);
    return v;
}
bool put_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value o{}; o.type = ValueType::StringRef; o.str = s; return out.put(key, o);
}
bool put_num(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::uint64_t v) {
    Value o{}; o.type = ValueType::Uint; o.u = v; return out.put(key, o);
}

#define LK(t) t, sizeof(t) / sizeof(t[0])
constexpr g::ZclWriteLookup kInstMode[] = { {"unknown", 0}, {"wall", 1}, {"ceiling", 2} };
constexpr g::ZclWriteLookup kSide[] = { {"unknown", 0}, {"wall", 1}, {"left_corner", 2}, {"right_corner", 3} };
constexpr g::ZclWriteLookup kCoord[] = { {"disabled", 0}, {"enabled", 1}, {"auto", 2} };
constexpr g::ZclWriteLookup kDirection[] = { {"omnidirectional", 0}, {"left_right", 1} };
constexpr g::ZclWriteLookup kProximity[] = { {"far", 0}, {"medium", 1}, {"near", 2} };
constexpr g::ZclWriteLookup kSensitivity[] = { {"low", 0}, {"medium", 1}, {"high", 2} };
constexpr g::ZclWriteLookup kOnOff[] = { {"ON", 1}, {"OFF", 0}, {"true", 1}, {"false", 0} };
constexpr g::ZclWriteLookup kStatus[] = {
    {"level_facing_up", 0}, {"level_tilted_facing_up", 1}, {"level_reverse_tilted_facing_up", 2},
    {"side_facing_forward", 3}, {"side_reverse_facing_forward", 4}, {"top_facing_down", 5},
    {"tilted_facing_down", 6}, {"reverse_tilted_facing_down", 7}, {"invalid", 8} };
constexpr const char* kActivity[] = { "none", "active", "still" };

// ── From the sensor ──
constexpr FzConverter room(FzConverter c) { c.endpoint = 1; return c; }   // fp400FromRoom
constexpr g::ZclAttrRow kConfigRows[] = {
    {0x0000, "installation_mode", 1, LK(kInstMode)},
    {0x0002, "side_installation", 1, LK(kSide)},
    {0x0004, "installation_height"},
    {0x0005, "installation_height_min"},
    {0x0006, "installation_height_max"},
    {0x0007, "installation_status", 1, LK(kStatus)},
    {0x0008, "installation_angle"},
    {0x0023, "human_count_enabled", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x0029, "ai_high_precision", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x002A, "ai_adaptive_sensitivity", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x002B, "ai_entry_exit_recognition", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x002C, "ai_interference_recognition", 1, nullptr, 0, g::kZclAttrFlagBool},
    {0x002D, "coordinate_reverse", 1, LK(kCoord)},
    {0x002E, "detection_direction", 1, LK(kDirection)},
    {0x002F, "proximity_distance", 1, LK(kProximity)},
};
constexpr g::ZclAttrMap kConfigMap{ kConfigRows, sizeof(kConfigRows) / sizeof(kConfigRows[0]) };
constexpr FzConverter kFzConfig = room(g::zcl_attr_fz("aqaraFp400Config", &kConfigMap));
constexpr g::ZclAttrRow kSensRows[] = { {0x0000, "presence_sensitivity", 1, LK(kSensitivity)} };
constexpr g::ZclAttrMap kSensMap{ kSensRows, sizeof(kSensRows) / sizeof(kSensRows[0]) };
constexpr FzConverter kFzSensitivity = g::zcl_attr_fz("aqaraFp400Sensitivity", &kSensMap);

#define FZ(name, cl, types, cmd, F) constexpr FzConverter name{ \
    .family = FrameFamily::Zcl, .cluster = cl, .type_mask = types, .command_id = cmd, \
    .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, \
    .direction = Direction::ServerToClient, .fn = { .zcl_fn = F }, .user_config = nullptr }
#define ATTRS (type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse))

// The area masks (0x0012..0x0014, octet strings) as lower-case hex padded to 80 characters (endpoint 1).
bool fz_masks(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr struct { const char* attr; const char* key; } kMasks[] = {
        {"18", "entry_exit_mask_hex"}, {"19", "interference_mask_hex"}, {"20", "edge_mask_hex"} };
    bool any = false;
    for (const auto& m : kMasks) {
        const Value* v = msg.payload.find(m.attr);
        if (!v || v->type != ValueType::BytesRef || v->bytes.size() > 48) continue;
        char hex[97];
        std::size_t n = 0;
        for (std::uint8_t b : v->bytes) n += static_cast<std::size_t>(std::snprintf(hex + n, sizeof hex - n, "%02x", b));
        while (n < 80) hex[n++] = '0';
        hex[n] = '\0';
        if (const char* s = ctx.alloc_str(hex, n)) any |= put_str(out, m.key, s);
    }
    return any;
}
FZ(kFzMasksRaw, "aqaraFp400Config", ATTRS, WILDCARD_CMD_ID, fz_masks);
constexpr FzConverter kFzMasks = room(kFzMasksRaw);

// The zone list (0x0010: an array of structures {zone id uint8, type enum8, cells octet string of 40, enabled
// bool}, further fields ignored) as native_zones, in the fields native_zone takes (fp400DecodeZones). A record that
// is not a whole zone, or a list past the text bound, publishes nothing: a cut list would read as zones gone.
bool fz_zones(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("16");
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 3 || v->bytes[0] != 0x4C) return false;
    const auto b = v->bytes;
    const unsigned count = static_cast<unsigned>(b[1] | (b[2] << 8));
    ZHC_PSRAM_BSS static char text[kTextMax + 1];   // no initialiser: .bss (PSRAM on the hub); only the radio task decodes
    std::size_t n = 0;
    text[n++] = kJsonTextMark;
    text[n++] = '[';
    std::size_t off = 3;
    for (unsigned i = 0; i < count; ++i) {
        if (off + 2 > b.size()) return false;
        const unsigned fields = static_cast<unsigned>(b[off] | (b[off + 1] << 8));
        off += 2;
        if (fields < 4) return false;
        unsigned id = 0;
        bool enabled = false;
        std::span<const std::uint8_t> cells;
        for (unsigned f = 0; f < fields; ++f) {
            if (off >= b.size()) return false;
            const std::uint8_t t = b[off++];
            Value fv{};
            const int used = parse_zcl_value(b.subspan(off), t, fv);
            if (used < 1) return false;
            const auto d = b.subspan(off, static_cast<std::size_t>(used));
            if ((f == 0 && t != 0x20) || (f == 1 && t != 0x30) || (f == 2 && (t != 0x41 || used != 41)) ||
                (f == 3 && t != 0x10)) return false;
            if (f == 0) id = d[0];
            if (f == 2) cells = d.subspan(1);
            if (f == 3) enabled = d[0] != 0;
            off += static_cast<std::size_t>(used);
        }
        int w = std::snprintf(text + n, sizeof text - n, "%s{\"zone_id\":%u,\"mask_hex\":\"", i ? "," : "", id);
        if (w < 0 || n + static_cast<std::size_t>(w) + 80 >= sizeof text) return false;
        n += static_cast<std::size_t>(w);
        for (std::uint8_t c : cells) n += static_cast<std::size_t>(std::snprintf(text + n, sizeof text - n, "%02x", c));
        w = std::snprintf(text + n, sizeof text - n, "\",\"enabled\":%s}", enabled ? "true" : "false");
        if (w < 0 || n + static_cast<std::size_t>(w) >= sizeof text) return false;
        n += static_cast<std::size_t>(w);
    }
    if (n + 2 > sizeof text) return false;
    text[n++] = ']';
    text[n] = '\0';
    return put_str(out, "native_zones", text);
}
FZ(kFzZonesRaw, "aqaraFp400Config", ATTRS, WILDCARD_CMD_ID, fz_zones);
constexpr FzConverter kFzZones = room(kFzZonesRaw);

// The zone the last native_zone sent as updateZone, for the appendZone z2m sends when the sensor refuses it.
// ponytail: one slot hub-wide (a zone is 50 bytes, past the 32-byte scratch); a second sensor's zone change
// before the first one's reply takes it, and the first then gets no append. Per-device slots if that matters.
// The encoder (the sender's task) writes it, the reply's decoder (the radio task) takes it: `busy` guards it for
// one 50-byte copy (review C9 M3). Neither side waits (a spin could starve a lower-priority holder on one core):
// when the other side holds it, the decoder drops the stale append (a newer zone is being sent) and the encoder
// sends its update without one.
struct PendingZone { std::atomic_flag busy; std::uint16_t device = 0xFFFF; std::uint8_t zone[50]{}; };
constinit PendingZone g_pending_zone{};

// appendZone / updateZone / removeZone responses (0x05 / 0x07 / 0x09, status enum8).
bool fz_zone_reply(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    if (msg.raw_body.empty() || (msg.command_id != 0x05 && msg.command_id != 0x07 && msg.command_id != 0x09)) return false;
    const bool ok = msg.raw_body[0] == 0x00;
    if (msg.command_id == 0x07 && !g_pending_zone.busy.test_and_set(std::memory_order_acquire)) {
        std::uint8_t zone[sizeof(g_pending_zone.zone)];
        const bool mine = g_pending_zone.device == ctx.device_index;
        if (mine) {
            std::memcpy(zone, g_pending_zone.zone, sizeof(zone));
            g_pending_zone.device = 0xFFFF;
        }
        g_pending_zone.busy.clear(std::memory_order_release);
        // status = updateZone(...); if (status !== 0) status = appendZone(...)
        if (mine && !ok && ctx.configure_cmd)
            ctx.configure_cmd(ctx.device_index, 1, 0xFC0A, 0x04, zone, sizeof(zone), kStepFlagDisableDefaultResponse,
                              kLumiCode, 0);
    }
    if (ok && ctx.configure_read) {
        static constexpr std::uint8_t kZoneList[] = { 0x10, 0x00 };
        ctx.configure_read(ctx.device_index, 1, 0xFC0A, kZoneList, 1, kLumiCode);
    }
    return false;
}
FZ(kFzZoneReply, "aqaraFp400Config", type_bit(MessageType::Command), WILDCARD_CMD_ID, fz_zone_reply);

// msOccupancySensing: occupancy (room -> occupancy_1, zones), absence_timeout (room, zones), the bounds
// structure 0x0004 (room) as minimum / maximum / default.
bool fz_occupancy(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::uint8_t ep = msg.src_endpoint;
    const bool room_or_zone = ep == 1 || zone_ep(ep);
    bool any = false;
    if (const Value* v = msg.payload.find("0"); v && v->type == ValueType::Uint && room_or_zone) {
        Value o{}; o.type = ValueType::Bool; o.b = (v->u & 1u) != 0;
        any |= out.put(ep == 1 ? "occupancy_1" : "occupancy", o);
    }
    if (const Value* v = msg.payload.find("3"); v && v->type == ValueType::Uint && room_or_zone)
        any |= put_num(out, "absence_timeout", v->u);
    if (const Value* v = msg.payload.find("4"); v && v->type == ValueType::BytesRef && ep == 1 && v->bytes.size() >= 2) {
        const auto b = v->bytes;
        const unsigned fields = static_cast<unsigned>(b[0] | (b[1] << 8));
        std::size_t off = 2;
        static constexpr const char* kKeys[] = { "minimum", "maximum", "default" };
        for (unsigned f = 0; f < fields && f < 3 && off < b.size(); ++f) {
            const std::uint8_t t = b[off++];
            const int n = value_size(b.subspan(off), t);
            if (n < 1 || n > 4 || t == 0x41 || t == 0x42) break;
            any |= put_num(out, kKeys[f], le(b.subspan(off), n));
            off += static_cast<std::size_t>(n);
        }
    }
    return any;
}
FZ(kFzFpOccupancy, "msOccupancySensing", ATTRS, WILDCARD_CMD_ID, fz_occupancy);

// aqaraFp400Radar: zone_id (zones), human_count (room, zones); childEndpointList (room): the zone endpoints, kept in
// the runtime store for the next fp400_zones call, which shares the reporting entries and lists the zones (nothing is
// sent from the receive path).
bool fz_radar(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::uint8_t ep = msg.src_endpoint;
    bool any = false;
    if (const Value* v = msg.payload.find("1"); v && v->type == ValueType::Uint && zone_ep(ep))
        any |= put_num(out, "zone_id", v->u);
    if (const Value* v = msg.payload.find("2"); v && v->type == ValueType::Uint && (ep == 1 || zone_ep(ep)))
        any |= put_num(out, "human_count", v->u);
    if (const Value* v = msg.payload.find("0"); v && v->type == ValueType::BytesRef && ep == 1 && v->bytes.size() >= 3) {
        const auto b = v->bytes;
        const int size = zcl_type_fixed_size(b[0]);
        const unsigned count = static_cast<unsigned>(b[1] | (b[2] << 8));
        std::uint8_t zones = 0, first3 = 0;
        for (unsigned i = 0; size > 0 && i < count && 3 + (i + 1) * static_cast<unsigned>(size) <= b.size(); ++i) {
            const std::uint32_t zone = le(b.subspan(3 + i * static_cast<unsigned>(size)), size);
            if (zone >= 3 && zone <= 10) zones |= static_cast<std::uint8_t>(1u << (zone - 3));
        }
        // z2m fp400ReadZoneEndpoints: FP400_ZONE_ENDPOINTS.filter(listed) — endpoint order, so the first three are
        // the three lowest zone endpoints, whatever order the sensor lists them in (C10 ledger, W6-T7c2).
        for (std::uint8_t i = 0, n = 0; i < 8 && n < kZoneEntries; ++i)
            if (zones & (1u << i)) { first3 |= static_cast<std::uint8_t>(1u << i); ++n; }
        if (DeviceRuntimeState* st = ctx.device_state()) {
            if (!(st->scratch[kScKnown] & kKnownZones) || st->scratch[kScZones] != zones) st->scratch[kScTried] = 0;
            st->scratch[kScZones] = zones;
            st->scratch[kScFirst3] = first3;
            st->scratch[kScKnown] |= kKnownZones;
        }
    }
    return any;
}
FZ(kFzRadar, "aqaraFp400Radar", ATTRS, WILDCARD_CMD_ID, fz_radar);
bool fz_location(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("7");
    if (!v || v->type != ValueType::Uint || v->u >= sizeof(kActivity) / sizeof(kActivity[0])) return false;
    return put_str(out, "activity_state", kActivity[v->u]);
}
FZ(kFzLocationRaw, "aqaraFp400Location", ATTRS, WILDCARD_CMD_ID, fz_location);
constexpr FzConverter kFzLocation = room(kFzLocationRaw);

// 0x8A attribute sync (fp400DecodeAttributeSync): records laid out as in Report Attributes, each one in the
// cluster's schema with its type, or the frame is not taken. Handed on as the ordinary report would be.
struct SyncSchema { std::uint16_t attr; std::uint8_t type; };
bool fz_sync(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* sc = static_cast<const SyncSchema*>(self.user_config);
    const auto b = msg.raw_body;
    if (!sc || !msg.manufacturer_specific || msg.manufacturer_code != kLumiCode || b.empty()) return false;
    std::uint32_t value = 0;
    for (std::size_t off = 0; off < b.size();) {
        if (off + 3 > b.size()) return false;
        const std::uint16_t attr = static_cast<std::uint16_t>(b[off] | (b[off + 1] << 8));
        const std::uint8_t type = b[off + 2];
        const int n = zcl_type_fixed_size(type);
        if (attr != sc->attr || type != sc->type || n < 1 || off + 3 + static_cast<std::size_t>(n) > b.size()) return false;
        value = le(b.subspan(off + 3), n);
        off += 3 + static_cast<std::size_t>(n);
    }
    const std::uint8_t ep = msg.src_endpoint;
    switch (sc->attr) {
        case 0x0000:
            if (sc->type == 0x18) {   // msOccupancySensing occupancy
                if (ep != 1 && !zone_ep(ep)) return false;
                Value o{}; o.type = ValueType::Bool; o.b = (value & 1u) != 0;
                return out.put(ep == 1 ? "occupancy_1" : "occupancy", o);
            }
            {                         // msIlluminanceMeasurement measuredValue
                Value o{}; o.type = ValueType::Float; o.f = g::lux_from_measured_value(value);
                return out.put("illuminance", o);
            }
        case 0x0002:                  // aqaraFp400Radar humanCount
            return (ep == 1 || zone_ep(ep)) && put_num(out, "human_count", value);
        case 0x0007:                  // aqaraFp400Location activityState
            return ep == 1 && value < sizeof(kActivity) / sizeof(kActivity[0]) &&
                   put_str(out, "activity_state", kActivity[value]);
        default:
            return false;
    }
}
constexpr SyncSchema kSyncOccupancy{0x0000, 0x18}, kSyncLight{0x0000, 0x21}, kSyncPeople{0x0002, 0x21},
                     kSyncActivity{0x0007, 0x30};
#define FZ_SYNC(name, cl, schema) constexpr FzConverter name{ \
    .family = FrameFamily::Zcl, .cluster = cl, .type_mask = type_bit(MessageType::Raw), .command_id = 0x8A, \
    .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, \
    .direction = Direction::ServerToClient, .fn = { .zcl_fn = fz_sync }, .user_config = &schema }
FZ_SYNC(kFzSyncOccupancy, "msOccupancySensing", kSyncOccupancy);
FZ_SYNC(kFzSyncLight, "msIlluminanceMeasurement", kSyncLight);
FZ_SYNC(kFzSyncPeople, "aqaraFp400Radar", kSyncPeople);
FZ_SYNC(kFzSyncActivity, "aqaraFp400Location", kSyncActivity);
#undef FZ_SYNC
#undef FZ
#undef ATTRS

const FzConverter* const kFz[] = {
    &kFzFpOccupancy, &g::kFzIlluminance, &kFzConfig, &kFzSensitivity, &kFzMasks, &kFzZones, &kFzZoneReply,
    &kFzRadar, &kFzLocation, &kFzSyncOccupancy, &kFzSyncLight, &kFzSyncPeople, &kFzSyncActivity };

// ── To the sensor ──
constexpr g::ZclWriteSpec kSpecs[] = {
    {"installation_mode", 0x0000, 0x30, kLumiCode, LK(kInstMode)},
    {"side_installation", 0x0002, 0x30, kLumiCode, LK(kSide)},
    {"installation_height", 0x0004, 0x21, kLumiCode, nullptr, 0},
    {"human_count_enabled", 0x0023, 0x10, kLumiCode, LK(kOnOff), ::zhc::generic::kZclWriteBinary},
    {"ai_high_precision", 0x0029, 0x10, kLumiCode, LK(kOnOff), ::zhc::generic::kZclWriteBinary},
    {"ai_adaptive_sensitivity", 0x002A, 0x10, kLumiCode, LK(kOnOff), ::zhc::generic::kZclWriteBinary},
    {"ai_entry_exit_recognition", 0x002B, 0x10, kLumiCode, LK(kOnOff), ::zhc::generic::kZclWriteBinary},
    {"ai_interference_recognition", 0x002C, 0x10, kLumiCode, LK(kOnOff), ::zhc::generic::kZclWriteBinary},
    {"coordinate_reverse", 0x002D, 0x30, kLumiCode, LK(kCoord)},
    {"detection_direction", 0x002E, 0x30, kLumiCode, LK(kDirection)},
    {"proximity_distance", 0x002F, 0x30, kLumiCode, LK(kProximity)},
};
constexpr g::ZclWriteSpec kSensSpec{"presence_sensitivity", 0x0000, 0x20, 0, LK(kSensitivity)};
constexpr g::ZclWriteSpec kTimeoutSpec{"absence_timeout", 0x0003, 0x21, 0, nullptr, 0};
#undef LK

// The masks: 80 hex characters -> a 40-byte octet string, on endpoint 1.
bool tz_mask(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
             std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    const std::uint16_t attr = key == "entry_exit_mask_hex" ? 0x0012 : key == "interference_mask_hex" ? 0x0013 : 0x0014;
    if (in.type != ValueType::StringRef || !in.str || std::strlen(in.str) != 80 || f.size() < 9 + 40) return false;
    const std::uint8_t head[] = { 0x14, kLumiCode & 0xFF, kLumiCode >> 8, 0x00, 0x02,
                                  static_cast<std::uint8_t>(attr & 0xFF), static_cast<std::uint8_t>(attr >> 8), 0x41, 40 };
    std::size_t p = 0;
    for (std::uint8_t b : head) f[p++] = b;
    for (int i = 0; i < 40; ++i) {
        unsigned byte = 0;
        if (std::sscanf(in.str + 2 * i, "%2x", &byte) != 1 || !std::isxdigit(static_cast<unsigned char>(in.str[2 * i])) ||
            !std::isxdigit(static_cast<unsigned char>(in.str[2 * i + 1]))) return false;
        f[p++] = static_cast<std::uint8_t>(byte);
    }
    n = p;
    return true;
}
// A cluster-specific command on 0xFC0A with the manufacturer code. herdsman turns the default response off for
// a command that has a response (appendZone / updateZone / removeZone: FC 0x15); startLearning keeps it (0x05).
std::size_t cmd_head(std::span<std::uint8_t> f, std::uint8_t cmd) {
    f[0] = cmd == 0x03 ? 0x05 : 0x15; f[1] = kLumiCode & 0xFF; f[2] = kLumiCode >> 8; f[3] = 0x00; f[4] = cmd;
    return 5;
}
bool tz_learning(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                 std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    if (in.type != ValueType::StringRef || !in.str || std::strcmp(in.str, "start") != 0) return false;
    n = cmd_head(f, 0x03);   // startLearning
    return true;
}
bool tz_zone_remove(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                    std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    std::uint64_t id = 0;
    if (in.type == ValueType::Uint) id = in.u;
    else if (in.type == ValueType::Int && in.i > 0) id = static_cast<std::uint64_t>(in.i);
    else if (in.type == ValueType::Float && in.f >= 1 && in.f <= 8 && in.f == static_cast<float>(static_cast<int>(in.f)))
        id = static_cast<std::uint64_t>(in.f);
    if (id < 1 || id > 8) return false;
    std::size_t p = cmd_head(f, 0x08);   // removeZone
    f[p++] = static_cast<std::uint8_t>(id);
    n = p;
    return true;
}
// The value of "name" in JSON object text: the start of a number / true / false, or the inside of a string.
const char* json_field(const char* text, const char* name, std::size_t& len) {
    char pat[24];
    std::snprintf(pat, sizeof pat, "\"%s\"", name);
    const char* p = std::strstr(text, pat);
    if (!p) return nullptr;
    p += std::strlen(pat);
    while (*p == ' ') ++p;
    if (*p++ != ':') return nullptr;
    while (*p == ' ') ++p;
    if (*p == '"') {
        const char* e = std::strchr(++p, '"');
        if (!e) return nullptr;
        len = static_cast<std::size_t>(e - p);
        return p;
    }
    const char* e = p;
    while (*e && *e != ',' && *e != '}' && *e != ' ') ++e;
    len = static_cast<std::size_t>(e - p);
    return p;
}
// native_zone {zone_id 1..8, mask_hex 80 hex, enabled (default true)}: updateZone 0x06 (appendZone 0x04 follows
// from fz_zone_reply when refused); the zone as a structure, its type tagged enum8 as the sensor wants it.
bool tz_native_zone(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext& ctx, std::span<std::uint8_t> f, std::size_t& n) {
    n = 0;
    if (in.type != ValueType::StringRef || !in.str || f.size() < 5 + 50) return false;
    std::size_t len = 0;
    const char* id_s = json_field(in.str, "zone_id", len);
    if (!id_s || len != 1 || *id_s < '1' || *id_s > '8') return false;
    const std::uint8_t id = static_cast<std::uint8_t>(*id_s - '0');
    const char* mask = json_field(in.str, "mask_hex", len);
    if (!mask || len != 80) return false;
    bool enabled = true;
    if (const char* en = json_field(in.str, "enabled", len)) {
        if (len == 4 && std::strncmp(en, "true", 4) == 0) enabled = true;
        else if (len == 5 && std::strncmp(en, "false", 5) == 0) enabled = false;
        else return false;
    }
    std::size_t p = cmd_head(f, 0x06);
    const std::uint8_t zone[] = { 0x04, 0x00, 0x20, id, 0x30, 0x00, 0x41, 40 };
    for (std::uint8_t b : zone) f[p++] = b;
    for (int i = 0; i < 40; ++i) {
        if (!std::isxdigit(static_cast<unsigned char>(mask[2 * i])) ||
            !std::isxdigit(static_cast<unsigned char>(mask[2 * i + 1]))) return false;
        unsigned byte = 0;
        std::sscanf(mask + 2 * i, "%2x", &byte);
        f[p++] = static_cast<std::uint8_t>(byte);
    }
    f[p++] = 0x10;
    f[p++] = enabled ? 1 : 0;
    static_assert(sizeof(g_pending_zone.zone) == 50);
    if (!g_pending_zone.busy.test_and_set(std::memory_order_acquire)) {
        std::memcpy(g_pending_zone.zone, f.data() + 5, sizeof(g_pending_zone.zone));
        g_pending_zone.device = ctx.device_index;
        g_pending_zone.busy.clear(std::memory_order_release);
    }
    n = p;
    return true;
}

#define W(i) g::zcl_write_tz("aqaraFp400Config", 0xFC0A, &kSpecs[i], 1)
#define TZ(k, F, cmd) TzConverter{k, "aqaraFp400Config", 0xFC0A, cmd, F, nullptr, 1}
const TzConverter kTzAll[] = {
    W(0), W(1), W(2), W(3), W(4), W(5), W(6), W(7), W(8), W(9), W(10),
    g::zcl_write_tz("aqaraFp400Sensitivity", 0x0080, &kSensSpec),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &kTimeoutSpec),
    TZ("entry_exit_mask_hex", tz_mask, 0x02), TZ("interference_mask_hex", tz_mask, 0x02),
    TZ("edge_mask_hex", tz_mask, 0x02), TZ("spatial_learning", tz_learning, 0x03),
    TZ("native_zone", tz_native_zone, 0x04), TZ("native_zone_remove", tz_zone_remove, 0x08),
};
#undef W
#undef TZ
const TzConverter* const kTz[] = {
    &kTzAll[0], &kTzAll[1], &kTzAll[2], &kTzAll[3], &kTzAll[4], &kTzAll[5], &kTzAll[6], &kTzAll[7], &kTzAll[8],
    &kTzAll[9], &kTzAll[10], &kTzAll[11], &kTzAll[12], &kTzAll[13], &kTzAll[14], &kTzAll[15], &kTzAll[16],
    &kTzAll[17], &kTzAll[18] };

// ── Exposes ──
constexpr const char* kInstModeV[] = { "unknown", "wall", "ceiling" };
constexpr const char* kSideV[] = { "unknown", "wall", "left_corner", "right_corner" };
constexpr const char* kCoordV[] = { "disabled", "enabled", "auto" };
constexpr const char* kDirectionV[] = { "omnidirectional", "left_right" };
constexpr const char* kProximityV[] = { "far", "medium", "near" };
constexpr const char* kSensitivityV[] = { "low", "medium", "high" };
constexpr const char* kStatusV[] = {
    "level_facing_up", "level_tilted_facing_up", "level_reverse_tilted_facing_up", "side_facing_forward",
    "side_reverse_facing_forward", "top_facing_down", "tilted_facing_down", "reverse_tilted_facing_down", "invalid" };
constexpr const char* kLearningV[] = { "start" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define CFG ExposeCategory::Config
#define DIAG ExposeCategory::Diagnostic
#define OCC(n) {"occupancy_" n, ExposeType::Binary, Access::State, nullptr, \
    "Indicates whether the device detected occupancy", nullptr, 0}
#define BIN(k, d) {k, ExposeType::Binary, Access::StateSet, nullptr, d, nullptr, 0, CFG}
#define MASK(k, d) {k, ExposeType::String, Access::StateSet, nullptr, d " (80 hexadecimal characters, one bit per cell)", \
    nullptr, 0, CFG}
#define ZONE(n) \
    {"zone_id_" n, ExposeType::Numeric, Access::State, nullptr, "Zone carried by this endpoint", nullptr, 0, DIAG}, \
    OCC(n), \
    {"human_count_" n, ExposeType::Numeric, Access::State, nullptr, "People the sensor counts in this zone", nullptr, 0}, \
    {"presence_sensitivity_" n, ExposeType::Enum, Access::StateSet, nullptr, \
     "Presence detection sensitivity in this zone", N(kSensitivityV), CFG}, \
    {"absence_timeout_" n, ExposeType::Numeric, Access::StateSet, "s", \
     "Seconds without any detection before this zone is reported empty", nullptr, 0, CFG, 0, 300, 0}
constexpr Expose kExp[] = {
    OCC("1"),
    {"illuminance_2", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"installation_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Whether the sensor hangs on a wall or on the ceiling", N(kInstModeV), CFG},
    {"side_installation", ExposeType::Enum, Access::StateSet, nullptr,
     "On a wall, whether the sensor sits flat on it or across a corner, seen from the room", N(kSideV), CFG},
    {"installation_height", ExposeType::Numeric, Access::StateSet, "mm",
     "Height of the sensor above the floor; installation_height_min and _max give the range it accepts", nullptr, 0,
     CFG, 0, 65535, 0},
    BIN("human_count_enabled", "Count the people in the room (human_count)"),
    BIN("ai_high_precision", "Recognise people with the AI model's higher-precision mode"),
    BIN("ai_adaptive_sensitivity", "Let the AI model adjust the detection sensitivity to the room"),
    BIN("ai_entry_exit_recognition", "Let the AI model find the room's doorways"),
    BIN("ai_interference_recognition", "Let the AI model find sources of false movement such as fans"),
    {"coordinate_reverse", ExposeType::Enum, Access::StateSet, nullptr,
     "Swap left and right in the target positions; auto leaves it to the sensor", N(kCoordV), CFG},
    {"detection_direction", ExposeType::Enum, Access::StateSet, nullptr,
     "Which movements the sensor reports: left_right adds left_in, left_out, right_in and right_out", N(kDirectionV),
     CFG},
    {"proximity_distance", ExposeType::Enum, Access::StateSet, nullptr,
     "How close someone has to come before the sensor reports them approaching", N(kProximityV), CFG},
    {"presence_sensitivity", ExposeType::Enum, Access::StateSet, nullptr,
     "How readily the sensor takes movement for presence", N(kSensitivityV), CFG},
    {"absence_timeout", ExposeType::Numeric, Access::StateSet, "s",
     "Seconds without any detection before the room is reported empty", nullptr, 0, CFG, 0, 300, 1},
    {"installation_status", ExposeType::Enum, Access::State, nullptr, "Orientation measured by the sensor's tilt sensor",
     N(kStatusV), DIAG},
    {"installation_angle", ExposeType::Numeric, Access::State, "\xC2\xB0", "Tilt from horizontal measured by the sensor",
     nullptr, 0, DIAG},
    {"installation_height_min", ExposeType::Numeric, Access::State, "mm",
     "Lowest mounting height the sensor accepts (0: it gives no limit)", nullptr, 0, DIAG},
    {"installation_height_max", ExposeType::Numeric, Access::State, "mm",
     "Highest mounting height the sensor accepts (0: it gives no limit)", nullptr, 0, DIAG},
    {"human_count", ExposeType::Numeric, Access::State, nullptr,
     "People in the room as the radar counts them; a pet can count too", nullptr, 0},
    {"activity_state", ExposeType::Enum, Access::State, nullptr,
     "Whether people in the room are moving; none when nobody is there", N(kActivity)},
    // absence_timeout_bounds (composite) as its features.
    {"minimum", ExposeType::Numeric, Access::State, "s", "Absence timeout limits the sensor reports: minimum",
     nullptr, 0, DIAG},
    {"maximum", ExposeType::Numeric, Access::State, "s", "Absence timeout limits the sensor reports: maximum",
     nullptr, 0, DIAG},
    {"default", ExposeType::Numeric, Access::State, "s", "Absence timeout limits the sensor reports: default",
     nullptr, 0, DIAG},
    MASK("entry_exit_mask_hex", "Entrances and exits: targets are picked up and dropped faster here"),
    MASK("interference_mask_hex", "Interference sources (a fan, a curtain): movement here is ignored"),
    MASK("edge_mask_hex", "Cells outside the monitored area: everything here is ignored"),
    {"spatial_learning", ExposeType::Enum, Access::Set, nullptr,
     "Have the sensor learn the empty room; keep everyone out", N(kLearningV), CFG},
    {"native_zones", ExposeType::String, Access::State, nullptr,
     "Zones the sensor has, also those made in the Aqara app, as native_zone takes them (a JSON list)", nullptr, 0},
    {"native_zone", ExposeType::String, Access::Set, nullptr,
     "Create a zone, or change one the sensor has: {\"zone_id\": 1-8, \"mask_hex\": 80 hexadecimal characters as in "
     "the area masks, \"enabled\": true / false}", nullptr, 0, CFG},
    {"native_zone_remove", ExposeType::Numeric, Access::Set, nullptr, "Remove a zone", nullptr, 0, CFG, 1, 8, 1},
    ZONE("3"), ZONE("4"), ZONE("5"), ZONE("6"), ZONE("7"), ZONE("8"), ZONE("9"), ZONE("10"),
};
#undef ZONE
#undef MASK
#undef BIN
#undef OCC
#undef DIAG
#undef CFG
#undef N

// ── Configure ──
constexpr BindingSpec kBind[] = { {1, 0x0406}, {2, 0x0400} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0},
    {2, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0},
};
#define A(x) std::uint8_t((x) & 0xFF), std::uint8_t((x) >> 8)
constexpr std::uint8_t kPairing[] = { 0x01 };
constexpr std::uint8_t kReadZones[] = { A(0x0000) };   // childEndpointList
constexpr std::uint8_t kReadConfigA[] = { A(0x0000), A(0x0002), A(0x0004), A(0x0023), A(0x0029), A(0x002A), A(0x002B),
                                          A(0x002C) };
constexpr std::uint8_t kReadConfigB[] = { A(0x002D), A(0x002E), A(0x002F), A(0x0007), A(0x0008), A(0x0005), A(0x0006) };
constexpr std::uint8_t kReadSensitivity[] = { A(0x0000) };
constexpr std::uint8_t kReadTimeout[] = { A(0x0003) };
constexpr std::uint8_t kReadPeople[] = { A(0x0002) };
constexpr std::uint8_t kReadActivity[] = { A(0x0007) };
#undef A
// Configure shares the reporting entries again (fp400ConfigureReporting): the next fp400_zones call does.
bool cb_reshare(std::uint16_t, std::uint8_t, RuntimeContext& ctx) {
    if (DeviceRuntimeState* st = ctx.device_state()) st->scratch[kScReported] = st->scratch[kScTried] = 0;
    return true;
}
bool poll_read(RuntimeContext& ctx, std::uint8_t ep, std::uint16_t cluster, const std::uint8_t* ids, std::uint8_t n,
          std::uint16_t manu) {
    return ctx.configure_read && ctx.configure_read(ctx.device_index, ep, cluster, ids, n, manu);
}
// fp400_room: people count and activity (the light has its reporting entry).
bool cb_poll_room(std::uint16_t, std::uint8_t, RuntimeContext& ctx) {
    const bool a = poll_read(ctx, 1, 0xFC0B, kReadPeople, 1, kLumiCode);
    const bool b = poll_read(ctx, 1, 0xFC0C, kReadActivity, 1, kLumiCode);
    return a || b;
}
// fp400_zones, paced (z2m awaits each endpoint): every 15 s one call of at most kPollFrames frames.
// - After a childEndpointList answer that changed the zones (fp400ShareReporting): first the entries of zones gone
//   are freed (max 0xFFFF stops a report), then the three lowest zone endpoints get a bind and an occupancy report
//   {0, 3600, 0} (the sensor's table holds three zone entries; a later zone stays polled), then the zone list is read
//   (on the first answer and on each change). Such a call does only that.
// - Otherwise the sweep: cursor 0 reads childEndpointList; each call reads zone id and people on two zone endpoints,
//   and occupancy where the zone has no reporting entry, so 3..10 are covered every 60 s as in z2m.
bool cb_poll_zones(std::uint16_t, std::uint8_t, RuntimeContext& ctx) {
    DeviceRuntimeState* st = ctx.device_state();
    if (!st || !ctx.configure_read) return false;
    auto& sc = st->scratch;
    int budget = kPollFrames;
    if (sc[kScKnown] & kKnownZones) {
        const std::uint8_t zones = sc[kScZones];
        for (std::uint8_t i = 0; i < 8 && budget > 0; ++i) {
            const std::uint8_t bit = static_cast<std::uint8_t>(1u << i);
            if (!(sc[kScReported] & bit) || (zones & bit)) continue;
            if (ctx.configure_report)
                ctx.configure_report(ctx.device_index, std::uint8_t(3 + i), 0x0406, 0x0000, 0x18, 0, 0xFFFF, 0, 0);
            sc[kScReported] &= static_cast<std::uint8_t>(~bit);
            --budget;
        }
        for (std::uint8_t i = 0; i < 8 && budget >= 2; ++i) {
            const std::uint8_t bit = static_cast<std::uint8_t>(1u << i);
            if (!(sc[kScFirst3] & ~sc[kScReported] & ~sc[kScTried] & bit) || std::popcount(sc[kScReported]) >= kZoneEntries)
                continue;
            // A zone counts as reported only when both the bind and the report went out (z2m: a failed configure
            // leaves the endpoint polled); one try per zones change.
            sc[kScTried] |= bit;
            const bool bound = ctx.configure_bind && ctx.configure_bind(ctx.device_index, std::uint8_t(3 + i), 0x0406);
            const bool reported = bound && ctx.configure_report &&
                ctx.configure_report(ctx.device_index, std::uint8_t(3 + i), 0x0406, 0x0000, 0x18, 0, 3600, 0, 0);
            if (reported) sc[kScReported] |= bit;
            budget -= 2;
        }
        if (budget > 0 && (!(sc[kScKnown] & kKnownListed) || sc[kScListed] != zones)) {
            static constexpr std::uint8_t kZoneList[] = { 0x10, 0x00 };
            poll_read(ctx, 1, 0xFC0A, kZoneList, 1, kLumiCode);
            sc[kScListed] = zones;
            sc[kScKnown] |= kKnownListed;
            --budget;
        }
        if (budget < kPollFrames) return true;
    }
    static constexpr std::uint8_t kIdPeople[] = { 0x01, 0x00, 0x02, 0x00 };
    static constexpr std::uint8_t kOccupancy[] = { 0x00, 0x00 };
    const std::uint8_t c = sc[kScCursor] % 4;
    sc[kScCursor] = static_cast<std::uint8_t>((c + 1) % 4);
    bool any = c == 0 && poll_read(ctx, 1, 0xFC0B, kReadZones, 1, kLumiCode);
    for (std::uint8_t i = std::uint8_t(2 * c); i < 2 * c + 2; ++i) {
        any |= poll_read(ctx, std::uint8_t(3 + i), 0xFC0B, kIdPeople, 2, kLumiCode);
        if (!(sc[kScReported] & (1u << i))) any |= poll_read(ctx, std::uint8_t(3 + i), 0x0406, kOccupancy, 1, 0);
    }
    return any;
}
constexpr ConfigCallbackFn kCallbacks[] = { cb_reshare, cb_poll_room, cb_poll_zones };
#define READ(ep, cl, ids, manu) {ConfigStepOp::Read, ep, cl, 0, 0, ids, sizeof(ids), 0, manu}
constexpr ConfigStep kSteps[] = {
    // The Aqara hub's pairing write (manuSpecificLumi 0x00A0 = 1, default response on), then zone discovery.
    {ConfigStepOp::Write, 1, 0xFCC0, 0, 0, kPairing, sizeof(kPairing), 0, kLumiCode, 0x00A0, 0x20},
    {ConfigStepOp::Callback, 1, 0, 0, 0, nullptr, 0, 0, 0},   // cb_reshare
    READ(1, 0xFC0B, kReadZones, kLumiCode),
    READ(1, 0xFC0A, kReadConfigA, kLumiCode), READ(1, 0xFC0A, kReadConfigB, kLumiCode),
    READ(1, 0x0080, kReadSensitivity, 0), READ(1, 0x0406, kReadTimeout, 0),
    READ(1, 0xFC0B, kReadPeople, kLumiCode), READ(1, 0xFC0C, kReadActivity, kLumiCode),
    // The polls (z2m m.poll, 60 s), run by the hub, not at configure.
    {ConfigStepOp::Callback, 1, 0, 1, kStepFlagPoll, nullptr, 0, 60, 0},   // fp400_room
    {ConfigStepOp::Callback, 1, 0, 2, kStepFlagPoll, nullptr, 0, 15, 0},   // fp400_zones, a quarter per call
};
#undef READ
// Endpoint 1's keys are the room's and stay bare (occupancy_1 is written as such): only 2..10 are suffixed.
constexpr ::zhc::EndpointLabel kEp[] = {
    {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10} };
constexpr const char* kModels[] = { "lumi.models.4447_8295" };
}  // namespace

extern const PreparedDefinition kDef_FP400{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FP400", .vendor="Aqara",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .config_callbacks=kCallbacks, .config_callbacks_count=sizeof(kCallbacks)/sizeof(kCallbacks[0]),
    .endpoint_map=kEp, .endpoint_map_count=sizeof(kEp)/sizeof(kEp[0]),
    .default_endpoint=1,
};

}  // namespace zhc::devices::lumi
