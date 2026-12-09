// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Easyiot ZB-ZL01 smart door lock.
// z2m-source: easyiot.ts #ZB-ZL01
//
// The PIN commands (W6-T7b5) on closuresDoorLock (0x0101) with z2m's custom-cluster layout, each cluster-specific,
// client to server, disableDefaultResponse (fc 0x11), no manufacturer code:
//   unlock_door (text PIN)            -> unlockDoor 0x01 {pincodevalue OCTET_STR = [JS length][PIN UTF-8]}
//   unlock_door_with_timeout {timeout, pin_code}
//                                     -> unlockDoorWithTimeout 0x03 {timeout UINT32, pincodevalue as above}
//   ephemeral_pin_code {start_time, end_time, userid, valid_times, pincode}
//                                     -> setEphemeralPin 0xB6 {start - 2000-01-01 UINT32, end UINT32, userid UINT16,
//                                        validTimes UINT8, pincodevalue OCTET_STR = [PIN UTF-8]}
//   ephemeral_clear_pin_code {userid} -> clearEphemeralPin 0xB8 {userid UINT16}
//   ephemeral_clear_all_pin_code      -> clearAllEphemeralPins 0xB9 (any value, as z2m)
// Composites arrive as JSON text (C10); an object that is malformed, misses a field, has a field of the wrong type
// or out of herdsman's range is refused whole. PINs are never logged and never kept as state: z2m publishes nothing
// for these keys (no fromZigbee, convertSet returns no state), so unlock_door_with_timeout stays Set although z2m
// declares it ALL — StateSet would make the hub keep the object, PIN included.
// lock_status: z2m exposes it without a converter (fromZigbee []); kept as before. Battery reporting as z2m's
// m.battery({percentageReportingConfig: {min: 30, max: 1800, change: 1}}).
#include <cmath>
#include <cstdlib>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/json_text.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::easyiot {
namespace {

constexpr double kYear2000Utc = 946684800.0;   // z2m lib/sonoff.ts YEAR_2000_IN_UTC

// [fc 0x11, tsn, cmd, body...].
bool lock_cmd(std::uint8_t cmd, const std::uint8_t* body, std::size_t len, std::span<std::uint8_t> out,
              std::size_t& n) {
    if (out.size() < 3 + len) return false;
    out[0] = 0x11;
    out[1] = 0x00;   // TSN, patched by the sender
    out[2] = cmd;
    if (len) std::memcpy(out.data() + 3, body, len);
    n = 3 + len;
    return true;
}
// JS String.prototype.length of UTF-8 text: UTF-16 code units (a 4-byte sequence is a surrogate pair).
std::size_t js_length(const char* s, std::size_t bytes) {
    std::size_t units = 0;
    for (std::size_t i = 0; i < bytes; ++i) {
        const auto c = static_cast<unsigned char>(s[i]);
        if ((c & 0xC0) != 0x80) units += c >= 0xF0 ? 2 : 1;
    }
    return units;
}
// Body bytes in a bounded buffer: every append checks the room left.
struct Body {
    std::uint8_t b[64];
    std::size_t n = 0;
    bool ok = true;
    void u8(std::uint8_t v) { if (n + 1 > sizeof b) { ok = false; return; } b[n++] = v; }
    void u16(std::uint32_t v) { u8(std::uint8_t(v)); u8(std::uint8_t(v >> 8)); }
    void u32(std::uint32_t v) { u16(v & 0xFFFF); u16(v >> 16); }
    // herdsman OCTET_STR: [byte length][bytes]; z2m's unlock buffers carry their own [JS length] first.
    void octets(const char* pin, std::size_t bytes, bool js_len_prefix) {
        const std::size_t total = bytes + (js_len_prefix ? 1 : 0);
        if (total > 255 || n + 1 + total > sizeof b) { ok = false; return; }
        u8(static_cast<std::uint8_t>(total));
        if (js_len_prefix) u8(static_cast<std::uint8_t>(js_length(pin, bytes) & 0xFF));   // Buffer.from([len])
        std::memcpy(b + n, pin, bytes);
        n += bytes;
    }
};

bool object_of(const Value& in, JsonSpan& obj) {
    return in.type == ValueType::StringRef && in.str && json_parse(in.str, kTextMax + 1, obj) && obj.kind() == '{';
}
// typeof member === "number" (a JSON number), then herdsman's writeUInt<bits>: outside 0..max refused, a fraction
// truncated.
bool member_uint(JsonSpan obj, const char* key, double offset, double max, std::uint32_t& out) {
    JsonSpan f{};
    double d;
    if (!json_member(obj, key, f) || !json_number(f, d) || !std::isfinite(d)) return false;
    d -= offset;
    if (!(d >= 0 && d <= max)) return false;
    out = static_cast<std::uint32_t>(std::trunc(d));
    return true;
}
// A JSON string member (the PIN), unescaped into buf.
bool member_text(JsonSpan obj, const char* key, char* buf, std::size_t cap) {
    JsonSpan f{};
    return json_member(obj, key, f) && json_string(f, buf, cap);
}

// unlockDoor: assertString(value).
bool tz_unlock_door(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                    std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (v.type != ValueType::StringRef || !v.str) return false;
    const std::size_t bytes = ::strnlen(v.str, 256);
    Body b;
    b.octets(v.str, bytes, true);
    return b.ok && lock_cmd(0x01, b.b, b.n, out, n);
}
// unlockDoorWithTimeout {timeout, pin_code}: the timeout goes to Buffer.writeUInt32LE(+value) — a JSON number, a
// numeric text or a bool (1 / 0); a missing / null timeout is herdsman's "parameter missing"; a text that is no number
// (z2m would send 0) is refused. pin_code: a string (Buffer.from(number) throws).
bool tz_unlock_with_timeout(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&,
                            RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    JsonSpan o{}, f{};
    if (!object_of(v, o) || !json_member(o, "timeout", f)) return false;
    double t;
    bool flag;
    char num[32];
    if (json_bool(f, flag)) t = flag ? 1 : 0;
    else if (!json_number(f, t)) {
        char* end = nullptr;
        if (!json_string(f, num, sizeof num) || !num[0]) return false;
        t = std::strtod(num, &end);
        if (!end || *end) return false;
    }
    if (!std::isfinite(t) || !(t >= 0 && t <= 4294967295.0)) return false;
    char pin[64];
    if (!member_text(o, "pin_code", pin, sizeof pin)) return false;
    Body b;
    b.u32(static_cast<std::uint32_t>(std::trunc(t)));
    b.octets(pin, std::strlen(pin), true);
    return b.ok && lock_cmd(0x03, b.b, b.n, out, n);
}
// setEphemeralPin: each field typeof-checked as z2m; times converted to 2000-based seconds (UTC offset 0).
bool tz_ephemeral_pin(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                      std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    JsonSpan o{};
    std::uint32_t start = 0, end = 0, user = 0, times = 0;
    char pin[64];
    if (!object_of(v, o) || !member_uint(o, "start_time", kYear2000Utc, 4294967295.0, start) ||
        !member_uint(o, "end_time", kYear2000Utc, 4294967295.0, end) || !member_uint(o, "userid", 0, 65535, user) ||
        !member_uint(o, "valid_times", 0, 255, times) || !member_text(o, "pincode", pin, sizeof pin))
        return false;
    Body b;
    b.u32(start);
    b.u32(end);
    b.u16(user);
    b.u8(static_cast<std::uint8_t>(times));
    b.octets(pin, std::strlen(pin), false);
    return b.ok && lock_cmd(0xB6, b.b, b.n, out, n);
}
bool tz_clear_ephemeral_pin(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&,
                            RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    JsonSpan o{};
    std::uint32_t user = 0;
    if (!object_of(v, o) || !member_uint(o, "userid", 0, 65535, user)) return false;
    const std::uint8_t b[] = {static_cast<std::uint8_t>(user), static_cast<std::uint8_t>(user >> 8)};
    return lock_cmd(0xB8, b, sizeof b, out, n);
}
bool tz_clear_all_ephemeral_pins(std::string_view, const Value&, const TzConverter&, const PreparedDefinition&,
                                 RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    return lock_cmd(0xB9, nullptr, 0, out, n);
}

constexpr TzConverter lock_tz(const char* key, std::uint16_t cmd, ToZigbeeFn fn) {
    return TzConverter{.key = key, .cluster = "closuresDoorLock", .cluster_id = 0x0101, .command_id = cmd, .fn = fn,
                       .user_config = nullptr};
}
constexpr TzConverter kTzLock[] = {
    lock_tz("unlock_door", 0x01, &tz_unlock_door),
    lock_tz("unlock_door_with_timeout", 0x03, &tz_unlock_with_timeout),
    lock_tz("ephemeral_pin_code", 0xB6, &tz_ephemeral_pin),
    lock_tz("ephemeral_clear_pin_code", 0xB8, &tz_clear_ephemeral_pin),
    lock_tz("ephemeral_clear_all_pin_code", 0xB9, &tz_clear_all_ephemeral_pins),
};
const TzConverter* const kTz_ZB_ZL01[] = {&kTzLock[0], &kTzLock[1], &kTzLock[2], &kTzLock[3], &kTzLock[4]};

const FzConverter* const kFz_ZB_ZL01[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzLock,
};

constexpr Expose kExposes_ZB_ZL01[] = {
    {"lock_status",                ExposeType::Numeric, Access::State, nullptr,
     "Lock status reported by the lock, 0 means locked, 1 means unlocked", nullptr, 0},
    {"battery",                    ExposeType::Numeric, Access::State, "%",     nullptr, nullptr, 0},
    {"voltage",                    ExposeType::Numeric, Access::State, "mV",    nullptr, nullptr, 0},
    {"unlock_door",                ExposeType::String,  Access::Set,   nullptr, "Enter password to unlock door", nullptr, 0},
    {"unlock_door_with_timeout",   ExposeType::String,  Access::Set,   nullptr,
     "{timeout (seconds the PIN code is valid, 0 = re-lock), pin_code}", nullptr, 0},
    {"ephemeral_pin_code",         ExposeType::String,  Access::Set,   nullptr,
     "Temporary PIN: {start_time, end_time (UNIX seconds), userid (1-20), valid_times (0-255, 0 = unlimited), "
     "pincode}", nullptr, 0},
    {"ephemeral_clear_pin_code",   ExposeType::String,  Access::Set,   nullptr, "{userid (1-20)}", nullptr, 0},
    {"ephemeral_clear_all_pin_code", ExposeType::String, Access::Set,  nullptr, "Clear every temporary PIN", nullptr, 0},
};

static constexpr const auto& kBindings_ZB_ZL01 = ::zhc::shared_tables::kTbl_BindingSpec_f4028fdd2ebe;
constexpr ReportingSpec kReports_ZB_ZL01[] = {
    {1, 0x0001, 0x0021, 0x20, 30, 1800, 1, 0},   // batteryPercentageRemaining
};

}  // namespace

constexpr FingerprintPair kFp_ZB_ZL01[] = { {"ZB-ZL01", "easyiot"} };

extern const PreparedDefinition kDef_ZB_ZL01{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-ZL01", .vendor="Easyiot",
    .meta=nullptr, .exposes=kExposes_ZB_ZL01, .exposes_count=sizeof(kExposes_ZB_ZL01)/sizeof(kExposes_ZB_ZL01[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZB_ZL01, .from_zigbee_count=sizeof(kFz_ZB_ZL01)/sizeof(kFz_ZB_ZL01[0]),
    .to_zigbee=kTz_ZB_ZL01, .to_zigbee_count=sizeof(kTz_ZB_ZL01)/sizeof(kTz_ZB_ZL01[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZB_ZL01, .bindings_count=sizeof(kBindings_ZB_ZL01)/sizeof(kBindings_ZB_ZL01[0]),
    .reports=kReports_ZB_ZL01, .reports_count=sizeof(kReports_ZB_ZL01)/sizeof(kReports_ZB_ZL01[0]),
    .fingerprints=kFp_ZB_ZL01, .fingerprints_count=sizeof(kFp_ZB_ZL01)/sizeof(kFp_ZB_ZL01[0]),
};

}  // namespace zhc::devices::easyiot
