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
//     native_zone (z2m's composite, given as its JSON text — the hub's attr.set takes no object value): one
//     update (0x06) when the zone list read has the zone, else append (0x04) — z2m tries update then append, a
//     second manufacturer-specific command the hub cannot send from the reply (its configure command hook has no
//     manufacturer code), so a refused one flips the choice for the next try; native_zone_remove (0x08); a zone
//     reply with success reads the zone list again (0xFC0A 0x0010).
//     Configure does not read the zone list: z2m leaves it out of configure and reads it on its first 60 s poll
//     (not ported), so until a zone change succeeds an edit of an app-made zone goes out as append first.
// Not ported, with the reason (hub capabilities):
//   - targets and the tracking option: z2m subscribes every 60 s (subscribeLocationData) while the option is on;
//     the hub has neither definition options nor a periodic command, and a target list is a list of objects;
//   - native_zones: a list of objects (one zone is about 115 characters of JSON), past the hub's 95-byte text
//     value (device_shadow ATTR_STR_MAX);
//   - the polls fp400_room / fp400_zones (60 s reads of people / activity / light and of the zone endpoints, and
//     re-sharing the reporting entries when zones change): the hub has no periodic read beyond meter_poll;
//   - identify (round-level class), OTA, m.skipDefaultResponse (a hub-side reply policy).
// z2m-source: lumi.ts #FP400 (lib/lumi.ts fp400*)
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/zcl/foundation.hpp"

namespace zhc::devices::lumi {
namespace {
namespace g = ::zhc::generic;
constexpr std::uint16_t kLumiCode = 0x115F;

bool zone_ep(std::uint8_t ep) { return ep >= 3 && ep <= 10; }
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

// The zone list (0xFC0A 0x0010: an array of structures id u8, type enum8, cells octet[40], enabled bool) is
// not published (see the header); it tells native_zone which zones the sensor has: scratch[0] = 1 once a whole
// list was read, scratch[1] = a bit per zone id 1..8, scratch[2] / [3] = the zone and command of the last zone
// change (fp400NativeZones).
constexpr std::size_t kKnown = 0, kZones = 1, kPendingZone = 2, kPendingCmd = 3;
bool fz_zone_list(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    const Value* v = msg.payload.find("16");
    DeviceRuntimeState* st = ctx.device_state();
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 3 || v->bytes[0] != 0x4C || !st) return false;
    const auto b = v->bytes;
    const unsigned count = static_cast<unsigned>(b[1] | (b[2] << 8));
    std::size_t off = 3;
    std::uint8_t bits = 0;
    for (unsigned z = 0; z < count; ++z) {   // fp400DecodeZones: every record a whole zone, or nothing
        if (off + 2 > b.size()) return false;
        const unsigned fields = static_cast<unsigned>(b[off] | (b[off + 1] << 8));
        off += 2;
        static constexpr std::uint8_t kTypes[] = { 0x20, 0x30, 0x41, 0x10 };
        std::uint32_t id = 0;
        for (unsigned f = 0; f < fields; ++f) {
            if (off >= b.size()) return false;
            const std::uint8_t t = b[off++];
            const int n = value_size(b.subspan(off), t);
            if (n < 0) return false;
            if (f < 4 && (t != kTypes[f] || (f == 2 && n != 41))) return false;
            if (f == 0) id = le(b.subspan(off), 1);
            off += static_cast<std::size_t>(n);
        }
        if (fields < 4) return false;
        if (id >= 1 && id <= 8) bits = static_cast<std::uint8_t>(bits | (1u << (id - 1)));
    }
    st->scratch[kKnown] = 1;
    st->scratch[kZones] = bits;
    return false;
}
FZ(kFzZoneListRaw, "aqaraFp400Config", ATTRS, WILDCARD_CMD_ID, fz_zone_list);
constexpr FzConverter kFzZoneList = room(kFzZoneListRaw);

// appendZone / updateZone / removeZone responses (0x05 / 0x07 / 0x09, status enum8).
bool fz_zone_reply(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    DeviceRuntimeState* st = ctx.device_state();
    if (msg.raw_body.empty() || (msg.command_id != 0x05 && msg.command_id != 0x07 && msg.command_id != 0x09)) return false;
    const bool ok = msg.raw_body[0] == 0x00;
    if (st && st->scratch[kPendingZone] >= 1 && st->scratch[kPendingZone] <= 8 &&
        st->scratch[kPendingCmd] + 1 == msg.command_id) {
        const std::uint8_t bit = static_cast<std::uint8_t>(1u << (st->scratch[kPendingZone] - 1));
        // Success: the zone now is (append / update) or is not (remove). Refused: an update finds no zone, an
        // append finds one, so the next native_zone tries the other command.
        const bool has = msg.command_id == 0x09 ? !ok : (ok ? true : msg.command_id == 0x05);
        st->scratch[kZones] = static_cast<std::uint8_t>(has ? (st->scratch[kZones] | bit) : (st->scratch[kZones] & ~bit));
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

// aqaraFp400Radar: zone_id (zones), human_count (room, zones); childEndpointList (room) shares the reporting
// entries: the zones it lists get a bind and an occupancy report {0, 3600, 0} (fp400ShareReporting; room presence
// and the light took theirs at configure; the sensor has five, a zone without one is the polls' — not ported).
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
        for (unsigned i = 0; size > 0 && i < count && 3 + (i + 1) * static_cast<unsigned>(size) <= b.size(); ++i) {
            const std::uint32_t zone = le(b.subspan(3 + i * static_cast<unsigned>(size)), size);
            if (zone < 3 || zone > 10) continue;
            const std::uint8_t z = static_cast<std::uint8_t>(zone);
            if (ctx.configure_bind) ctx.configure_bind(ctx.device_index, z, 0x0406);
            if (ctx.configure_report) ctx.configure_report(ctx.device_index, z, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0);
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
    &kFzFpOccupancy, &g::kFzIlluminance, &kFzConfig, &kFzSensitivity, &kFzMasks, &kFzZoneList, &kFzZoneReply,
    &kFzRadar, &kFzLocation, &kFzSyncOccupancy, &kFzSyncLight, &kFzSyncPeople, &kFzSyncActivity };

// ── To the sensor ──
constexpr g::ZclWriteSpec kSpecs[] = {
    {"installation_mode", 0x0000, 0x30, kLumiCode, LK(kInstMode)},
    {"side_installation", 0x0002, 0x30, kLumiCode, LK(kSide)},
    {"installation_height", 0x0004, 0x21, kLumiCode, nullptr, 0},
    {"human_count_enabled", 0x0023, 0x10, kLumiCode, LK(kOnOff)},
    {"ai_high_precision", 0x0029, 0x10, kLumiCode, LK(kOnOff)},
    {"ai_adaptive_sensitivity", 0x002A, 0x10, kLumiCode, LK(kOnOff)},
    {"ai_entry_exit_recognition", 0x002B, 0x10, kLumiCode, LK(kOnOff)},
    {"ai_interference_recognition", 0x002C, 0x10, kLumiCode, LK(kOnOff)},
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
void remember(RuntimeContext& ctx, std::uint8_t zone, std::uint8_t cmd) {
    if (DeviceRuntimeState* st = ctx.device_state()) { st->scratch[kPendingZone] = zone; st->scratch[kPendingCmd] = cmd; }
}
bool tz_zone_remove(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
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
    remember(ctx, static_cast<std::uint8_t>(id), 0x08);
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
// native_zone {zone_id 1..8, mask_hex 80 hex, enabled (default true)}: updateZone 0x06 when the zone list has
// the zone, else appendZone 0x04; the zone as a structure, its type tagged enum8 as the sensor wants it.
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
    const DeviceRuntimeState* st = ctx.device_state();
    const bool listed = st && st->scratch[kKnown] && (st->scratch[kZones] & (1u << (id - 1)));
    const std::uint8_t cmd = listed ? 0x06 : 0x04;
    std::size_t p = cmd_head(f, cmd);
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
    remember(ctx, id, cmd);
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
#define READ(ep, cl, ids, manu) {ConfigStepOp::Read, ep, cl, 0, 0, ids, sizeof(ids), 0, manu}
constexpr ConfigStep kSteps[] = {
    // The Aqara hub's pairing write (manuSpecificLumi 0x00A0 = 1, default response on), then zone discovery.
    {ConfigStepOp::Write, 1, 0xFCC0, 0, 0, kPairing, sizeof(kPairing), 0, kLumiCode, 0x00A0, 0x20},
    READ(1, 0xFC0B, kReadZones, kLumiCode),
    READ(1, 0xFC0A, kReadConfigA, kLumiCode), READ(1, 0xFC0A, kReadConfigB, kLumiCode),
    READ(1, 0x0080, kReadSensitivity, 0), READ(1, 0x0406, kReadTimeout, 0),
    READ(1, 0xFC0B, kReadPeople, kLumiCode), READ(1, 0xFC0C, kReadActivity, kLumiCode),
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
    .endpoint_map=kEp, .endpoint_map_count=sizeof(kEp)/sizeof(kEp[0]),
    .default_endpoint=1,
};

}  // namespace zhc::devices::lumi
