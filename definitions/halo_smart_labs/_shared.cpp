// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Halo Smart Labs shared converters — see _shared.hpp.
//
// z2m-source: zigbee-herdsman-converters/src/devices/halo_smart_labs.ts
//             (`haloZoneStatus` ModernExtend).

#include "definitions/halo_smart_labs/_shared.hpp"

#include "zhc/types.hpp"
#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include <cstring>

#include <cstdint>

namespace zhc::devices::halo_smart_labs {

namespace {

bool fz_halo_ias_zone(const ::zhc::DecodedMessage& msg,
                      const ::zhc::FzConverter&,
                      const ::zhc::PreparedDefinition&,
                      ::zhc::RuntimeContext&,
                      ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // attr 0x0002 — ZoneStatus (u16). We accept only attribute reports
    // / read responses on this path; the generic IAS zone-status-change
    // command is intentionally not handled here because Halo also sends
    // it but with the same demuxing (z2m treats both alike via
    // commandStatusChangeNotification + attributeReport).
    const ::zhc::Value* v = msg.payload.find("2");
    if (!v || v->type != ::zhc::ValueType::Uint) return false;
    const std::uint32_t s = static_cast<std::uint32_t>(v->u);

    if (msg.src_endpoint == 1) {
        ::zhc::Value smoke{};   smoke.type   = ::zhc::ValueType::Bool;
        smoke.b   = (s & (1u << 0)) != 0;
        ::zhc::Value tamper{};  tamper.type  = ::zhc::ValueType::Bool;
        tamper.b  = (s & (1u << 2)) != 0;
        ::zhc::Value batlow{};  batlow.type  = ::zhc::ValueType::Bool;
        batlow.b  = (s & (1u << 3)) != 0;
        ::zhc::Value test{};    test.type    = ::zhc::ValueType::Bool;
        test.b    = (s & (1u << 8)) != 0;
        ::zhc::Value mains{};   mains.type   = ::zhc::ValueType::Bool;
        // mains_power_connected = !ac_fault, ac_fault is bit 7.
        mains.b   = (s & (1u << 7)) == 0;
        out.put("smoke",                  smoke);
        out.put("tamper",                 tamper);
        out.put("battery_low",            batlow);
        out.put("test",                   test);
        out.put("mains_power_connected",  mains);
        return true;
    }
    if (msg.src_endpoint == 3) {
        ::zhc::Value co{}; co.type = ::zhc::ValueType::Bool;
        co.b = (s & (1u << 0)) != 0;
        out.put("carbon_monoxide", co);
        return true;
    }
    return false;
}

}  // namespace

extern const ::zhc::FzConverter kFzHaloIasZone{
    .family            = ::zhc::FrameFamily::Zcl,
    .cluster           = "ssIasZone",
    .type_mask         = ::zhc::type_bit(::zhc::MessageType::AttributeReport) |
                         ::zhc::type_bit(::zhc::MessageType::ReadResponse) |
                         ::zhc::type_bit(::zhc::MessageType::Command),
    .command_id        = ::zhc::WILDCARD_CMD_ID,
    .attr_id           = ::zhc::WILDCARD_ATTR_ID,
    .endpoint          = ::zhc::WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = ::zhc::Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_halo_ias_zone },
    .user_config       = nullptr,
};

// ── W6-T7b: z2m haloDeviceStatus / haloControl / haloSensors ──
// z2m-source: halo_smart_labs.ts haloDeviceStatus() / haloControl() / haloSensors() and their lookups.
extern const char* const kHaloAlertStates[15] = { "safe", "pre_smoke", "smoke", "carbon_monoxide", "weather",
    "interconnect_smoke", "interconnect_carbon_monoxide", "silenced", "low_battery", "very_low_battery",
    "failed_battery", "end_of_life", "other", "co_test", "smoke_test" };
extern const char* const kHaloTestStates[9] = { "idle", "running", "success", "fail_ion", "fail_photo", "fail_co",
    "fail_temperature", "fail_weather", "fail_other" };
extern const char* const kHaloHushStates[4] = { "ready", "success", "timeout", "disabled" };
extern const char* const kHaloRooms[18] = { "none", "basement", "bedroom", "den", "dining_room", "downstairs",
    "entryway", "family_room", "game_room", "guest_bedroom", "hallway", "kids_bedroom", "living_room",
    "master_bedroom", "office", "study", "upstairs", "workout_room" };

namespace {
using ::zhc::Value;
using ::zhc::ValueType;
struct Word { std::uint8_t id; const char* word; };
// DEVICE_STATUS_LOOKUP (an unknown id is "other"), TEST_STATUS_LOOKUP ("idle"), HUSH_STATUS_LOOKUP ("ready");
// rooms: HALO_ROOM_ID_BY_NAME, 0xFF = none (an unknown id is "none").
constexpr Word kStatus[] = { {0, "safe"}, {1, "low_battery"}, {2, "end_of_life"}, {4, "pre_smoke"}, {5, "weather"},
    {6, "carbon_monoxide"}, {7, "smoke"}, {8, "other"}, {9, "silenced"}, {10, "very_low_battery"},
    {11, "failed_battery"}, {14, "co_test"}, {16, "smoke_test"}, {18, "interconnect_carbon_monoxide"},
    {19, "interconnect_smoke"} };
constexpr Word kTest[] = { {0, "success"}, {1, "fail_ion"}, {2, "fail_photo"}, {3, "fail_co"}, {4, "fail_temperature"},
    {5, "fail_weather"}, {6, "fail_other"}, {7, "running"} };
constexpr Word kHush[] = { {0, "success"}, {1, "timeout"}, {2, "ready"}, {3, "disabled"} };
template <std::size_t N>
const char* word_of(const Word (&t)[N], std::uint64_t id, const char* fallback) {
    for (const Word& w : t) if (w.id == id) return w.word;
    return fallback;
}
const char* room_of(std::uint64_t id) {
    if (id == 0xFF || id > 0x10) return "none";
    return kHaloRooms[id + 1];
}
bool put_word(::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* w) {
    Value v{}; v.type = ValueType::StringRef; v.str = w; return out.put(key, v);
}
bool put_bool(::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value v{}; v.type = ValueType::Bool; v.b = b; return out.put(key, v);
}

bool fz_halo_status(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
                    ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = msg.payload.find("0"); v && v->type == ValueType::Uint) {
        const char* w = word_of(kStatus, v->u, "other");
        any |= put_word(out, "halo_alert_state", w);
        any |= put_bool(out, "weather_alert", std::strcmp(w, "weather") == 0);
    }
    if (const Value* v = msg.payload.find("2"); v && v->type == ValueType::Uint) any |= put_word(out, "room", room_of(v->u));
    return any;
}
bool fz_halo_control(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
                     ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = msg.payload.find("0"); v && v->type == ValueType::Uint) {
        const char* w = word_of(kTest, v->u, "idle");
        any |= put_word(out, "halo_test_result", w);
        any |= put_bool(out, "test_in_progress", std::strcmp(w, "running") == 0);
    }
    if (const Value* v = msg.payload.find("1"); v && v->type == ValueType::Uint) {
        const char* w = word_of(kHush, v->u, "ready");
        any |= put_word(out, "halo_hush_state", w);
        any |= put_bool(out, "hush_active", std::strcmp(w, "success") == 0);
    }
    return any;
}

// z2m endpoint.command("haloControl", haloHush / haloTest, {value}, {manufacturerCode 0x1201, disableDefaultResponse})
// on endpoint 4: the word (lower-cased) picks the u8 value.
struct HaloCmd { const char* key; std::uint8_t cmd; const char* a; std::uint8_t va; const char* b; std::uint8_t vb; };
constexpr HaloCmd kHushCmd{"hush", 0x01, "start", 0x00, "stop", 0x01};
constexpr HaloCmd kTestCmd{"test_cycle", 0x00, "start", 0x01, "cancel", 0x00};
bool tz_halo_cmd(std::string_view key, const Value& in, const ::zhc::TzConverter& self, const ::zhc::PreparedDefinition&,
                 ::zhc::RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* c = static_cast<const HaloCmd*>(self.user_config);
    if (!c || key != c->key || in.type != ValueType::StringRef || !in.str || out.size() < 7) return false;
    char w[8] = {};
    std::size_t i = 0;
    for (; in.str[i] && i + 1 < sizeof(w); ++i) w[i] = static_cast<char>(in.str[i] >= 'A' && in.str[i] <= 'Z' ? in.str[i] + 32 : in.str[i]);
    if (in.str[i]) return false;
    std::uint8_t value;
    if (std::strcmp(w, c->a) == 0) value = c->va;
    else if (std::strcmp(w, c->b) == 0) value = c->vb;
    else return false;
    const std::uint8_t f[] = { 0x15, 0x01, 0x12, 0x00, c->cmd, value };   // cluster cmd | manu | no default rsp
    std::memcpy(out.data(), f, sizeof(f));
    n = sizeof(f);
    return true;
}
constexpr ::zhc::generic::ZclWriteLookup kRoomIds[] = { {"none", 0xFF}, {"basement", 0x00}, {"bedroom", 0x01},
    {"den", 0x02}, {"dining_room", 0x03}, {"downstairs", 0x04}, {"entryway", 0x05}, {"family_room", 0x06},
    {"game_room", 0x07}, {"guest_bedroom", 0x08}, {"hallway", 0x09}, {"kids_bedroom", 0x0A}, {"living_room", 0x0B},
    {"master_bedroom", 0x0C}, {"office", 0x0D}, {"study", 0x0E}, {"upstairs", 0x0F}, {"workout_room", 0x10} };
constexpr ::zhc::generic::ZclWriteSpec kRoomSpec{"room", 0x0002, 0x30, 0x1201, kRoomIds, sizeof(kRoomIds) / sizeof(kRoomIds[0])};
constexpr ::zhc::generic::ZclAttrRow kSensorRows[] = { {0x0002, "co_ppm"} };
constexpr ::zhc::generic::ZclAttrMap kSensorMap{kSensorRows, sizeof(kSensorRows) / sizeof(kSensorRows[0])};

constexpr ::zhc::FzConverter halo_fz(const char* cluster, ::zhc::FromZigbeeFn fn) {
    return ::zhc::FzConverter{
        .family = ::zhc::FrameFamily::Zcl, .cluster = cluster,
        .type_mask = ::zhc::type_bit(::zhc::MessageType::AttributeReport) | ::zhc::type_bit(::zhc::MessageType::ReadResponse),
        .command_id = ::zhc::WILDCARD_CMD_ID, .attr_id = ::zhc::WILDCARD_ATTR_ID, .endpoint = ::zhc::WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = ::zhc::Direction::ServerToClient,
        .fn = { .zcl_fn = fn }, .user_config = nullptr,
    };
}
}  // namespace

extern const ::zhc::FzConverter kFzHaloStatus = halo_fz("haloDeviceStatus", fz_halo_status);
extern const ::zhc::FzConverter kFzHaloControl = halo_fz("haloControl", fz_halo_control);
extern const ::zhc::FzConverter kFzHaloSensors = ::zhc::generic::zcl_attr_fz("haloSensors", &kSensorMap);
extern const ::zhc::TzConverter kTzHaloRoom = ::zhc::generic::zcl_write_tz("haloDeviceStatus", 0xFD00, &kRoomSpec, 4);
extern const ::zhc::TzConverter kTzHaloHush{
    .key = "hush", .cluster = "haloControl", .cluster_id = 0xFD01, .command_id = 0x01, .fn = tz_halo_cmd,
    .user_config = &kHushCmd, .endpoint = 4 };
extern const ::zhc::TzConverter kTzHaloTestCycle{
    .key = "test_cycle", .cluster = "haloControl", .cluster_id = 0xFD01, .command_id = 0x00, .fn = tz_halo_cmd,
    .user_config = &kTestCmd, .endpoint = 4 };

}  // namespace zhc::devices::halo_smart_labs
