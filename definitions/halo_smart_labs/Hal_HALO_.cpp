// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: HaloSmartLabs HALO+ — graduated from generated/ for a parity fix.
// Halo+ smart smoke & CO detector with weather radio
// W6-T7b manual merge: the hand port's IAS / environment / light rows kept; + z2m's haloDeviceStatus /
// haloControl / haloSensors (0xFD00..0xFD02, code 0x1201, endpoint 4: alert / test / hush states, room, co_ppm,
// the room write, the hush / test_cycle commands; halo_smart_labs/_shared.cpp). The light's exposes carry z2m's
// `_light` names (the keys were already published so). Deferred: color_light (composite).
// W6-T7c3: z2m haloWeather (cluster 0xFD03, code 0x1201, endpoint 5): current_weather_alert (+ weather_alert),
// weather_playing_state (weatherMute 1 = playing), weather_location (6 digits), weather_station 1-7 +
// weather_frequency, weather_alerts_interest (the three event bitmaps, kept per device as z2m's meta.state, as the
// sorted code list); writes weather_playback (weatherRadioPlay), weather_station, weather_location,
// weather_alerts_interest (a list, or codes in a text); configure binds and reads the cluster on endpoint 5.
// ponytail: the kept bitmaps live in the runtime slot (lost on restart until the next report / configure read).
// z2m-source: halo_smart_labs.ts #HALO+ (haloCommonExtend + haloWeather).
//
// Parity fix — identical to HALO (was a battery+on/off stub). z2m's
// `haloCommonExtend` surfaces, via STANDARD clusters / the existing Halo
// IAS demux converter:
//   * ssIasZone (0x0500) — smoke / tamper / battery_low / test /
//     mains_power_connected on EP1, carbon_monoxide on EP3
//     (decoded by `kFzHaloIasZone`, already implemented in _shared.cpp).
//   * msTemperatureMeasurement (0x0402) → temperature  (kFzTemperature)
//   * msRelativeHumidity       (0x0405) → humidity     (kFzHumidity)
//   * msPressureMeasurement    (0x0403) → pressure     (kFzPressure)
//   * the EP2 colour light (m.light HS, endpointNames:["light"]) →
//     state/brightness/hue/saturation, suffixed `_light` via endpoint_map.
//
// HALO+ additionally has the `haloWeather` (0xFD03) manuSpecific cluster
// (weatherAlertStatus / weatherMute / weather-station RSSI, severe-storm
// radio) on top of the manuSpecific clusters shared with HALO
// (haloDeviceStatus 0xFD00, haloControl 0xFD01, haloSensors 0xFD02
// [co_ppm]); the shared ones are wired since W6-T7b (see the top of this file).
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/halo_smart_labs/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::halo_smart_labs {
namespace {


constexpr const char* kModels_HALO_[] = { "halo+", "haloWX", "SABDA1" };

// ── haloWeather ──
// WEATHER_ALERT_CODES (index = the device's alert id) + "UNKNOWN" (the state word for an id past the list).
constexpr const char* kWeatherCodes[] = {
    "NONE", "AVA", "AVW", "BZW", "CFA", "CFW", "DSW", "EQW", "FFA", "FFS", "FFW", "FLA", "FLS", "FLW", "FRW", "FSW",
    "FZW", "HLS", "HUA", "HUW", "HWA", "HWW", "SPS", "SVA", "SVR", "SVS", "TOA", "TOR", "TRA", "TRW", "TSA", "TSW",
    "VOW", "WSA", "WSW", "ADR", "NIC", "NMN", "CAE", "LAE", "TOE", "DMO", "NAT", "NPT", "NST", "RMT", "RWT", "CDW",
    "CEM", "EAN", "EAT", "EVI", "HMW", "NUW", "RHW", "SPW", "LEW", "SMW", "??S", "??M", "??E", "??A", "??W", "BHW",
    "BWW", "CHW", "CWW", "DBA", "DBW", "DEW", "EVA", "FCW", "IBW", "IFW", "LSW", "POS", "WFA", "WFW", "EWW", "SSA",
    "SSW", "UNKNOWN" };
constexpr std::size_t kCodes = sizeof(kWeatherCodes) / sizeof(kWeatherCodes[0]) - 1;   // without UNKNOWN
constexpr const char* kFrequencies[] = { "162.400 MHz", "162.425 MHz", "162.450 MHz", "162.475 MHz", "162.500 MHz",
                                         "162.525 MHz", "162.550 MHz" };
constexpr std::uint16_t kHalo = 0x1201;
// The three weatherEvent bitmaps as last reported (z2m meta.state.haloWeather), in the device's runtime slot.
struct WeatherSlot { std::uint8_t tag; std::uint8_t seen; std::uint8_t pad[2]; std::uint32_t event[3]; };
static_assert(sizeof(WeatherSlot) <= sizeof(DeviceRuntimeState{}.scratch));
constexpr std::uint8_t kWeatherTag = 0xA5;
bool put_text(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value v{}; v.type = ValueType::StringRef; v.str = s; return out.put(key, v);
}
bool uint_of(const DecodedMessage& msg, const char* id, std::uint64_t& u) {
    const Value* v = msg.payload.find(id);
    if (!v || (v->type != ValueType::Uint && v->type != ValueType::Bool)) return false;
    u = v->type == ValueType::Bool ? (v->b ? 1 : 0) : v->u;
    return true;
}
bool fz_weather(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    std::uint64_t u = 0;
    if (uint_of(msg, "0", u)) {   // weatherAlertStatus
        any |= put_text(out, "current_weather_alert", kWeatherCodes[u < kCodes ? u : kCodes]);
        Value b{}; b.type = ValueType::Bool; b.b = u != 0;
        any |= out.put("weather_alert", b);
    }
    if (uint_of(msg, "1", u)) any |= put_text(out, "weather_playing_state", u == 1 ? "playing" : "quiet");
    if (uint_of(msg, "2", u)) {   // weatherLocation, padStart(6, "0")
        char b[24];
        const int w = std::snprintf(b, sizeof b, "%06llu", static_cast<unsigned long long>(u));
        if (w > 0 && static_cast<std::size_t>(w) < sizeof b)
            if (const char* t = ctx.alloc_str(b, static_cast<std::size_t>(w))) any |= put_text(out, "weather_location", t);
    }
    if (uint_of(msg, "6", u) && u >= 1 && u <= 7) {   // weatherStation
        Value n{}; n.type = ValueType::Uint; n.u = u;
        any |= out.put("weather_station", n);
        any |= put_text(out, "weather_frequency", kFrequencies[u - 1]);
    }
    WeatherSlot slot{};
    DeviceRuntimeState* st = ctx.device_state();
    if (st) std::memcpy(&slot, st->scratch.data(), sizeof slot);
    if (slot.tag != kWeatherTag) slot = WeatherSlot{kWeatherTag, 0, {0, 0}, {0, 0, 0}};
    bool events = false;
    static constexpr const char* kEventIds[] = { "3", "4", "5" };
    for (int i = 0; i < 3; ++i)
        if (uint_of(msg, kEventIds[i], u)) {
            slot.event[i] = static_cast<std::uint32_t>(u);
            slot.seen = static_cast<std::uint8_t>(slot.seen | 1u << i);
            events = true;
        }
    if (!events) return any;
    if (st) std::memcpy(st->scratch.data(), &slot, sizeof slot);
    // decodeWeatherAlertBitmaps: event1 bit n = id n + 1, event2 = id n + 33, event3 = id n + 63; ids sorted.
    ZHC_PSRAM_BSS static char buf[512];   // 80 codes of at most 7 bytes; .bss
    std::size_t n = 0;
    buf[n++] = kJsonTextMark;
    buf[n++] = '[';
    static constexpr std::uint32_t kStart[] = { 1, 33, 63 };
    for (std::uint32_t id = 1; id < kCodes; ++id) {
        bool set = false;
        for (int i = 0; i < 3; ++i)
            if ((slot.seen >> i & 1) && id >= kStart[i] && id < kStart[i] + 32 && (slot.event[i] >> (id - kStart[i]) & 1))
                set = true;
        if (!set) continue;
        const int w = std::snprintf(buf + n, sizeof buf - n, "%s\"%s\"", buf[n - 1] == '[' ? "" : ",", kWeatherCodes[id]);
        if (w < 0 || n + static_cast<std::size_t>(w) + 2 >= sizeof buf) return any;
        n += static_cast<std::size_t>(w);
    }
    buf[n++] = ']';
    buf[n] = '\0';
    return put_text(out, "weather_alerts_interest", buf) || any;
}
constexpr FzConverter kFzWeather{
    .family = FrameFamily::Zcl, .cluster = "haloWeather",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ServerToClient, .fn = {.zcl_fn = fz_weather}, .user_config = nullptr};

// The alert id of a code (normalizeWeatherAlertCode: upper-cased, must be listed); -1 unknown.
int code_id(const char* s, std::size_t len) {
    char b[8];
    if (len == 0 || len >= sizeof b) return -1;
    for (std::size_t i = 0; i < len; ++i) b[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[i])));
    b[len] = '\0';
    for (std::size_t i = 0; i < kCodes; ++i) if (!std::strcmp(b, kWeatherCodes[i])) return static_cast<int>(i);
    return -1;
}
// A write to haloWeather (fc 0x14: manufacturer-specific, no default response, as herdsman's write) of records.
bool weather_write(std::span<std::uint8_t> out, std::size_t& size, const std::uint8_t* rec, std::size_t n) {
    static constexpr std::uint8_t kHead[] = { 0x14, std::uint8_t(kHalo), std::uint8_t(kHalo >> 8), 0x00, 0x02 };
    if (out.size() < sizeof kHead + n) return false;
    std::memcpy(out.data(), kHead, sizeof kHead);
    std::memcpy(out.data() + sizeof kHead, rec, n);
    size = sizeof kHead + n;
    return true;
}
bool number_of(const Value& v, double& d) {   // Number(value) of a number or a numeric text
    if (v.type == ValueType::Uint) { d = static_cast<double>(v.u); return true; }
    if (v.type == ValueType::Int) { d = static_cast<double>(v.i); return true; }
    if (v.type == ValueType::Float) { d = v.f; return std::isfinite(d); }
    if (v.type != ValueType::StringRef || !v.str || !*v.str) return false;
    char* end = nullptr;
    d = std::strtod(v.str, &end);
    return *end == '\0' && std::isfinite(d);
}
bool tz_weather(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (key == "weather_playback") {   // weatherRadioPlay 0x03 {value}, disableDefaultResponse
        int play = -1;
        if (v.type == ValueType::Bool) play = v.b ? 1 : 0;
        else if (v.type == ValueType::StringRef && v.str) {
            char b[8] = {};
            std::size_t i = 0;
            for (; v.str[i] && i + 1 < sizeof b; ++i) b[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(v.str[i])));
            if (!v.str[i]) play = !std::strcmp(b, "play") ? 1 : !std::strcmp(b, "stop") ? 0 : -1;
        }
        if (play < 0 || out.size() < 6) return false;
        const std::uint8_t f[] = { 0x15, std::uint8_t(kHalo), std::uint8_t(kHalo >> 8), 0x00, 0x03, std::uint8_t(play) };
        std::memcpy(out.data(), f, sizeof f);
        n = sizeof f;
        return true;
    }
    if (key == "weather_station") {   // normalizeWeatherStation: an integer 1-7
        double d = 0;
        if (!number_of(v, d) || d != std::floor(d) || d < 1 || d > 7) return false;
        const std::uint8_t rec[] = { 0x06, 0x00, 0x20, std::uint8_t(d) };
        return weather_write(out, n, rec, sizeof rec);
    }
    if (key == "weather_location") {   // normalizeWeatherLocation: 1 to 6 digits (a number as its text)
        char b[24];
        if (v.type == ValueType::Uint) {
            std::snprintf(b, sizeof b, "%llu", static_cast<unsigned long long>(v.u));
        } else if (v.type == ValueType::StringRef && v.str && std::strlen(v.str) < sizeof b) {
            const char* p = v.str;
            while (std::isspace(static_cast<unsigned char>(*p))) ++p;
            std::size_t len = std::strlen(p);
            while (len && std::isspace(static_cast<unsigned char>(p[len - 1]))) --len;
            std::memcpy(b, p, len);
            b[len] = '\0';
        } else {
            return false;
        }
        const std::size_t len = std::strlen(b);
        if (len < 1 || len > 6) return false;
        std::uint32_t loc = 0;
        for (std::size_t i = 0; i < len; ++i) {
            if (!std::isdigit(static_cast<unsigned char>(b[i]))) return false;
            loc = loc * 10 + static_cast<std::uint32_t>(b[i] - '0');
        }
        const std::uint8_t rec[] = { 0x02, 0x00, 0x23, std::uint8_t(loc), std::uint8_t(loc >> 8), std::uint8_t(loc >> 16),
                                     std::uint8_t(loc >> 24) };
        return weather_write(out, n, rec, sizeof rec);
    }
    if (key != "weather_alerts_interest" || v.type != ValueType::StringRef || !v.str) return false;
    // parseWeatherAlertList: a JSON list (each entry as its text), else codes split by commas / blanks.
    std::uint32_t ev[3] = {};
    const auto add = [&](int id) {   // encodeWeatherAlertBitmaps
        if (id < 0) return false;
        if (id >= 1 && id <= 32) ev[0] |= 1u << (id - 1);
        else if (id >= 33 && id <= 62) ev[1] |= 1u << (id - 33);
        else if (id >= 63 && id <= 80) ev[2] |= 1u << (id - 63);
        return true;
    };
    const char* t = v.str[0] == kJsonTextMark ? v.str + 1 : v.str;
    while (std::isspace(static_cast<unsigned char>(*t))) ++t;
    JsonSpan list{};
    if (*t == '[' && json_parse(t, kTextMax + 1, list) && list.kind() == '[') {
        JsonSpan e{};
        char b[16];
        for (std::size_t i = 0; json_at(list, i, e); ++i)
            if (!json_string(e, b, sizeof b) || !add(code_id(b, std::strlen(b)))) return false;
    } else {
        for (const char* p = t; *p;) {
            while (*p == ',' || std::isspace(static_cast<unsigned char>(*p))) ++p;
            const char* q = p;
            while (*q && *q != ',' && !std::isspace(static_cast<unsigned char>(*q))) ++q;
            if (q > p && !add(code_id(p, static_cast<std::size_t>(q - p)))) return false;
            p = q;
        }
    }
    std::uint8_t rec[21];
    for (int i = 0; i < 3; ++i) {
        std::uint8_t* r = rec + 7 * i;
        r[0] = std::uint8_t(0x03 + i); r[1] = 0x00; r[2] = 0x1B;   // weatherEvent1..3, BITMAP32
        for (int k = 0; k < 4; ++k) r[3 + k] = std::uint8_t(ev[i] >> (8 * k));
    }
    return weather_write(out, n, rec, sizeof rec);
}
#define WTZ(k, cmd) TzConverter{.key = k, .cluster = "haloWeather", .cluster_id = 0xFD03, .command_id = cmd, \
                                .fn = tz_weather, .user_config = nullptr, .endpoint = 5}
constexpr TzConverter kTzWeather[] = { WTZ("weather_playback", 0x03), WTZ("weather_station", 0x02),
                                       WTZ("weather_location", 0x02), WTZ("weather_alerts_interest", 0x02) };
#undef WTZ
constexpr const char* kPlayingStates[] = { "quiet", "playing" };
constexpr const char* kPlayback[] = { "play", "stop" };

const FzConverter* const kFz_HALO_[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzPressure,
    &kFzHaloIasZone,
    // EP2 colour light.
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    // W6-T7b: z2m haloDeviceStatus / haloControl / haloSensors (endpoint 4).
    &kFzHaloStatus,
    &kFzHaloControl,
    &kFzHaloSensors,
    &kFzWeather,   // W6-T7c3
};
const TzConverter* const kTz_HALO_[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColor,
    &kTzHaloRoom,
    &kTzHaloHush,
    &kTzHaloTestCycle,
    &kTzWeather[0], &kTzWeather[1], &kTzWeather[2], &kTzWeather[3],
};
constexpr const char* kHushWords[] = { "start", "stop" };
constexpr const char* kTestWords[] = { "start", "cancel" };
constexpr Expose kExp_HALO_[] = {
    // Safety sensors (ssIasZone demux — EP1/EP3, bare keys).
    { "smoke",                 ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "carbon_monoxide",       ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "tamper",                ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "battery_low",           ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "test",                  ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "mains_power_connected", ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    // Environmental sensors (standard clusters on EP1, bare keys).
    { "temperature",           ExposeType::Numeric, ::zhc::Access::State, "°C", nullptr, nullptr, 0 },
    { "humidity",              ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0 },
    { "pressure",              ExposeType::Numeric, ::zhc::Access::State, "hPa",nullptr, nullptr, 0 },
    { "battery",               ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0 },
    { "voltage",               ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0 },
    // EP2 colour light — runtime-suffixed `_light` via endpoint_map.
    { "state_light",           ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness_light",      ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue_light",             ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation_light",      ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    // W6-T7b: custom clusters (endpoint 4).
    { "halo_alert_state", ExposeType::Enum, ::zhc::Access::State, nullptr, "Device state reported by the manufacturer cluster",
      kHaloAlertStates, 15, ::zhc::ExposeCategory::Diagnostic },
    { "room", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, "Spoken room name used in Halo announcements", kHaloRooms, 18 },
    { "halo_test_result", ExposeType::Enum, ::zhc::Access::State, nullptr, "Result of the most recent self-test",
      kHaloTestStates, 9, ::zhc::ExposeCategory::Diagnostic },
    { "test_in_progress", ExposeType::Binary, ::zhc::Access::State, nullptr, "Indicates whether a test is running", nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "halo_hush_state", ExposeType::Enum, ::zhc::Access::State, nullptr, "Current hush status", kHaloHushStates, 4,
      ::zhc::ExposeCategory::Diagnostic },
    { "hush_active", ExposeType::Binary, ::zhc::Access::State, nullptr, "Indicates whether the alarm is hushed", nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "hush", ExposeType::Enum, ::zhc::Access::Set, nullptr, "Start or cancel hush mode", kHushWords, 2 },
    { "test_cycle", ExposeType::Enum, ::zhc::Access::Set, nullptr, "Start or cancel the built-in test", kTestWords, 2 },
    { "co_ppm", ExposeType::Numeric, ::zhc::Access::State, "ppm", "Carbon monoxide level", nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "weather_alert", ExposeType::Binary, ::zhc::Access::State, nullptr, "Indicates whether a weather alert is active", nullptr, 0 },
    // W6-T7c3: haloWeather (endpoint 5).
    { "current_weather_alert", ExposeType::Enum, ::zhc::Access::State, nullptr,
      "Current NOAA/SAME event code reported by the detector", kWeatherCodes,
      sizeof(kWeatherCodes) / sizeof(kWeatherCodes[0]), ::zhc::ExposeCategory::Diagnostic },
    { "weather_alerts_interest", ExposeType::String, ::zhc::Access::StateSet, nullptr,
      "NOAA/SAME event codes that should trigger the Halo+ speaker (a list of codes)", nullptr, 0,
      ::zhc::ExposeCategory::Config },
    { "weather_location", ExposeType::String, ::zhc::Access::StateSet, nullptr,
      "SAME location code (000000-999999) announced by the weather radio", nullptr, 0, ::zhc::ExposeCategory::Config },
    { "weather_station", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, "Weather radio preset (1-7)", nullptr, 0,
      ::zhc::ExposeCategory::Config, 1, 7, 0 },
    { "weather_frequency", ExposeType::String, ::zhc::Access::State, nullptr,
      "Frequency of the selected weather radio preset", nullptr, 0, ::zhc::ExposeCategory::Diagnostic },
    { "weather_playing_state", ExposeType::Enum, ::zhc::Access::State, nullptr,
      "Current playback state of the weather radio", kPlayingStates, sizeof(kPlayingStates) / sizeof(kPlayingStates[0]),
      ::zhc::ExposeCategory::Diagnostic },
    { "weather_playback", ExposeType::Enum, ::zhc::Access::Set, nullptr, "Start or stop the weather radio audio",
      kPlayback, sizeof(kPlayback) / sizeof(kPlayback[0]) },
};
constexpr BindingSpec kBind_HALO_[] = {
    { 1, 0x0001 },  // genPowerCfg (battery)
    { 1, 0x0402 },  // msTemperatureMeasurement
    { 1, 0x0405 },  // msRelativeHumidity
    { 1, 0x0403 },  // msPressureMeasurement
    { 1, 0x0500 },  // ssIasZone (smoke + diagnostics)
    { 3, 0x0500 },  // ssIasZone (carbon_monoxide)
    { 2, 0x0006 },  // genOnOff   (light)
    { 2, 0x0008 },  // genLevelCtrl (light)
    { 2, 0x0300 },  // lightingColorCtrl (light)
    { 4, 0xFD00 },  // haloDeviceStatus (W6-T7b)
    { 4, 0xFD01 },  // haloControl
    { 4, 0xFD02 },  // haloSensors
    { 5, 0xFD03 },  // haloWeather (W6-T7c3)
};
// z2m configure reads on endpoint 4 (code 0x1201): deviceStatus / room, testStatus / hushStatus, coPpm.
constexpr std::uint8_t kReadStatus[] = { 0x00, 0x00, 0x02, 0x00 };
constexpr std::uint8_t kReadControl[] = { 0x00, 0x00, 0x01, 0x00 };
constexpr std::uint8_t kReadSensors[] = { 0x02, 0x00 };
// haloWeather: weatherAlertStatus, weatherMute, weatherLocation, weatherEvent1..3, weatherStation (endpoint 5).
constexpr std::uint8_t kReadWeather[] = { 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x05, 0x00,
                                          0x06, 0x00 };
// W6-T7b fix 1: z2m setupAttributes haloSensors coPpm (INT16) 10 s / 1 h / 1, code 0x1201.
static constexpr const auto& kRep_HALO_ = ::zhc::shared_tables::kTbl_ReportingSpec_4076d5c7a7ae;
constexpr ConfigStep kSteps_HALO_[] = {
    {ConfigStepOp::Read, 4, 0xFD00, 0x00, 0, kReadStatus, sizeof(kReadStatus), 0, 0x1201},
    {ConfigStepOp::Read, 4, 0xFD01, 0x00, 0, kReadControl, sizeof(kReadControl), 0, 0x1201},
    {ConfigStepOp::Read, 4, 0xFD02, 0x00, 0, kReadSensors, sizeof(kReadSensors), 0, 0x1201},
    {ConfigStepOp::Read, 5, 0xFD03, 0x00, 0, kReadWeather, sizeof(kReadWeather), 0, 0x1201},
};
static constexpr const auto& kEndpoints_HALO_ = ::zhc::shared_tables::kTbl_EndpointLabel_7f796e9de49f;

}  // namespace

extern const PreparedDefinition kDef_HALO_{
    .zigbee_models=kModels_HALO_, .zigbee_models_count=sizeof(kModels_HALO_)/sizeof(kModels_HALO_[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HALO+", .vendor="HaloSmartLabs",
    .meta=nullptr, .exposes=kExp_HALO_, .exposes_count=sizeof(kExp_HALO_)/sizeof(kExp_HALO_[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HALO_, .from_zigbee_count=sizeof(kFz_HALO_)/sizeof(kFz_HALO_[0]),
    .to_zigbee=kTz_HALO_, .to_zigbee_count=sizeof(kTz_HALO_)/sizeof(kTz_HALO_[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBind_HALO_,
    .bindings_count           = sizeof(kBind_HALO_)/sizeof(kBind_HALO_[0]),
    .reports                  = kRep_HALO_,
    .reports_count            = sizeof(kRep_HALO_)/sizeof(kRep_HALO_[0]),
    .config_steps             = kSteps_HALO_,
    .config_steps_count       = sizeof(kSteps_HALO_)/sizeof(kSteps_HALO_[0]),
    .endpoint_map             = kEndpoints_HALO_,
    .endpoint_map_count       = sizeof(kEndpoints_HALO_)/sizeof(kEndpoints_HALO_[0]),
    .default_endpoint         = 2,
};

}  // namespace zhc::devices::halo_smart_labs
