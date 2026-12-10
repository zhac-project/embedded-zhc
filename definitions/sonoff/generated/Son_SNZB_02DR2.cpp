// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sonoff SNZB-02DR2 temperature and humidity sensor with display and relay control, hand-kept (was
// auto-generated); SONOFF/MiBoxer parity round (2026-12-10). z2m: m.battery({voltage: true, voltageReporting: true}),
// m.temperature(), m.humidity() (reporting {10 s, 1 h, 100}), m.bindCluster genPollCtrl and the seven 0xFC11 settings of
// the SNZB-02D (shared table in ewelink.hpp). Every GET attribute is read at configure.
// Also the remote source (sonoffExtend.snzb02dr2RemoteSource, sonoff.ts:1972, firmware 1.0.5 and later): remote_source_status
// (0xFC11 0x600E) and the four items source_1 / 2 temperature / humidity with their states, carried by the array 0x601E. The
// legacy keys of older firmware (temperature_sensor_select, external_temperature, external_humidity) are not ported: the hub
// does not know the firmware version z2m gates them by. Differences from z2m, all from what a hub write cannot do: an
// unbound item's value is not set to null (the hub keeps no null, the stale value stays beside state unbound), the state z2m
// returns with a write is what the read-back after it reports, and z2m's retry when the device answers INVALID_VALUE to the
// items write (a stale cached `using`) is not made.
// z2m-source: sonoff.ts #SNZB-02DR2.
#include <cmath>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
constexpr const char* kModels_SNZB_02DR2[] = { "SNZB-02DR2" };

constexpr ::zhc::generic::ZclAttrRow kEweRows[] = {
    s::kEwRowComfortTMin, s::kEwRowComfortTMax, s::kEwRowComfortHMin, s::kEwRowComfortHMax, s::kEwRowUnits,
    s::kEwRowTempCal, s::kEwRowHumCal,
};
constexpr ::zhc::generic::ZclAttrMap kEweMap{ kEweRows, sizeof(kEweRows) / sizeof(kEweRows[0]) };
constexpr FzConverter kFzEwe = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kEweMap);   // 0xFC11

// ── Remote source ────────────────────────────────────────────────────
constexpr const char* kStatusWords[] = { "unbound", "using", "offline" };
constexpr const char* kStateWords[] = { "unbound", "online", "offline", "restored" };
struct Source { std::uint8_t type, id; const char* value_key; const char* state_key; };
// z2m's snzb02dr2RemoteSourceItemDefinitions: item type 0 temperature (INT16 x100), 1 humidity (UINT16 x100); id 0 / 1.
constexpr Source kSources[4] = {
    { 0, 0, "source_1_temperature", "source_1_temperature_state" }, { 0, 1, "source_2_temperature", "source_2_temperature_state" },
    { 1, 0, "source_1_humidity", "source_1_humidity_state" },       { 1, 1, "source_2_humidity", "source_2_humidity_state" },
};
struct Item { std::uint8_t type, id, state; std::uint8_t value_len; std::uint8_t value[2]; };   // value_len 0 or 2
int word_index(const char* const* words, std::size_t n, const char* w) {
    for (std::size_t i = 0; w && i < n; ++i) if (!std::strcmp(w, words[i])) return static_cast<int>(i);
    return -1;
}
double round2(double x) { const double r = std::floor(x * 100 + 0.5) / 100; return r == 0 ? 0.0 : r; }

// parseSonoffSnzb02dr2RemoteSourceElements (sonoff.ts:1898): the TLV [01 01 00 03, L, count, items]; false for anything z2m's
// parser refuses (the whole list is dropped).
bool parse_items(std::span<const std::uint8_t> el, Item (&items)[4], std::size_t& count) {
    count = 0;
    if (el.size() < 6 || el[0] != 0x01 || el[1] != 0x01 || el[2] != 0x00 || el[3] != 0x03 || el[4] + 5u != el.size()) return false;
    const std::size_t n = el[5];
    if (n > 4) return false;
    std::size_t off = 6;
    std::uint8_t seen = 0;
    for (std::size_t i = 0; i < n; ++i) {
        if (off + 4 > el.size()) return false;
        const std::uint8_t type = el[off], id = el[off + 1], state = el[off + 2], vl = el[off + 3];
        if (type > 1 || id > 1 || state > 3 || (vl != 0 && vl != 2) || off + 4 + vl > el.size()) return false;
        const std::uint8_t bit = static_cast<std::uint8_t>(1u << (type * 2 + id));
        if (seen & bit) return false;
        seen |= bit;
        off += 4;
        Item it{ type, id, state, vl, { 0, 0 } };
        if (vl == 2) {
            it.value[0] = el[off]; it.value[1] = el[off + 1];
            if (type == 1 && (it.value[0] | (it.value[1] << 8)) > 10000) return false;
        }
        off += vl;
        items[count++] = it;
    }
    return off == el.size();
}
bool put_word(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* w) {
    Value v{}; v.type = ValueType::StringRef; v.str = w;
    return out.put(key, v);
}
bool fz_remote_source(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false, status_set = false;
    if (const Value* v = msg.payload.find("24590"); v && v->type == ValueType::Uint && v->u <= 2) {   // 0x600E
        any |= put_word(out, "remote_source_status", kStatusWords[v->u]);
        status_set = true;
    }
    const Value* a = msg.payload.find("24606");   // 0x601E: BytesRef [element type, count lo, count hi, elements]
    if (!a || a->type != ValueType::BytesRef || a->bytes.size() < 3 || a->bytes[0] != 0x20) return any;
    Item items[4];
    std::size_t n = 0;
    if (!parse_items(a->bytes.subspan(3), items, n)) return any;
    if (n == 0) {
        // 0x600E is authoritative when it came with this list; an empty list alone means nothing is bound.
        if (!status_set) any |= put_word(out, "remote_source_status", kStatusWords[0]);
        for (const Source& s : kSources) any |= put_word(out, s.state_key, kStateWords[0]);   // z2m also nulls the values
        return any;
    }
    for (std::size_t i = 0; i < n; ++i) {
        const Item& it = items[i];
        const Source& src = kSources[it.type * 2 + it.id];
        any |= put_word(out, src.state_key, kStateWords[it.state]);
        if (!status_set && (it.state == 1 || it.state == 3)) { any |= put_word(out, "remote_source_status", kStatusWords[1]); status_set = true; }
        if (it.state == 0 || it.value_len != 2) continue;   // unbound: z2m nulls the value (no null here)
        const unsigned raw = it.value[0] | (it.value[1] << 8);
        const double d = (it.type == 0 ? static_cast<std::int16_t>(raw) : static_cast<int>(raw)) / 100.0;
        Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(round2(d));
        any |= out.put(src.value_key, v);
    }
    return any;
}
constexpr FzConverter kFzRemoteSource = s::ewelink_zcl_fz("manuSpecificWoolley", fz_remote_source);

// encodeRemoteSourceValue: Math.round(value * 100) inside -20..60 °C / 0..99.9 %, two bytes little endian.
bool encode_value(std::uint8_t type, double v, std::uint8_t (&out)[2]) {
    const double raw = std::floor(v * 100 + 0.5);
    if (!std::isfinite(raw) || (type == 0 ? (raw < -2000 || raw > 6000) : (raw < 0 || raw > 9990))) return false;
    const auto u = static_cast<std::uint16_t>(static_cast<std::int32_t>(raw));
    out[0] = static_cast<std::uint8_t>(u & 0xFF);
    out[1] = static_cast<std::uint8_t>(u >> 8);
    return true;
}
// buildCachedRemoteSourceSnapshot (sonoff.ts:2065): the overrides, then every other item the kept state still has (a word of
// state, else a kept value = online), without the unbound ones; a value only for online / restored. False when a kept value
// no longer encodes (z2m's encodeRemoteSourceValue throws).
bool cached_snapshot(const RuntimeContext& ctx, const Item* over, std::size_t n_over, Item (&out)[4], std::size_t& count) {
    count = 0;
    std::uint8_t over_mask = 0;
    for (std::size_t i = 0; i < n_over; ++i) {
        out[count++] = over[i];
        over_mask |= static_cast<std::uint8_t>(1u << (over[i].type * 2 + over[i].id));
    }
    for (const Source& src : kSources) {
        if (over_mask & (1u << (src.type * 2 + src.id))) continue;
        double value = 0;
        char word[16];
        const bool has_value = s::ew_kept_number(ctx, src.value_key, value);
        int state = -1;
        if (s::ew_kept_text(ctx, src.state_key, word, sizeof word)) state = word_index(kStateWords, 4, word);
        else if (has_value) state = 1;
        if (state <= 0) continue;
        Item it{ src.type, src.id, static_cast<std::uint8_t>(state), 0, { 0, 0 } };
        if (has_value && (state == 1 || state == 3)) {
            if (!encode_value(src.type, value, it.value)) return false;
            it.value_len = 2;
        }
        out[count++] = it;
    }
    return true;
}
bool put_items(std::span<std::uint8_t> out, std::size_t& n, const Item* items, std::size_t count) {
    if (count == 0 || count > 4) return false;
    std::uint8_t el[6 + 4 * 6];
    std::size_t p = 6;
    for (std::size_t i = 0; i < count; ++i) {
        el[p++] = items[i].type; el[p++] = items[i].id; el[p++] = items[i].state; el[p++] = items[i].value_len;
        for (std::uint8_t k = 0; k < items[i].value_len; ++k) el[p++] = items[i].value[k];
    }
    el[0] = 0x01; el[1] = 0x01; el[2] = 0x00; el[3] = 0x03;
    el[4] = static_cast<std::uint8_t>(p - 5);   // 1 + the items' bytes
    el[5] = static_cast<std::uint8_t>(count);
    return s::ew_array_write(out, n, 0x601E, el, p);
}
bool put_status(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t status) {
    if (out.size() < 7) return false;
    const std::uint8_t f[] = { 0x10, 0x00, 0x02, 0x0E, 0x60, 0x20, status };
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
struct SourceKey { enum Kind : std::uint8_t { Status, Value, State } kind; std::uint8_t src; };
// The convertSet of all nine keys (sonoff.ts:2186): one or two writes, then a read of 0x600E + 0x601E. Frame 1, when there is
// one, is the status write that goes first; frame 0 (the main one) is the items, or the status when there are no items.
bool tz_remote_source(std::string_view, const Value& in, const TzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                      std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* k = static_cast<const SourceKey*>(self.user_config);
    if (!k) return false;
    Item items[4];
    std::size_t count = 0;
    std::uint8_t status = 1;     // the 0x600E value to write, when one is written
    bool write_status = true;
    if (k->kind == SourceKey::Status) {
        const int w = in.type == ValueType::StringRef ? word_index(kStatusWords, 3, in.str) : -1;
        if (w < 0) return false;
        status = static_cast<std::uint8_t>(w);
        if (w == 1 && !cached_snapshot(ctx, nullptr, 0, items, count)) return false;   // using: the kept items follow
    } else {
        const Source& src = kSources[k->src];
        Item over{ src.type, src.id, 0, 0, { 0, 0 } };
        if (k->kind == SourceKey::Value) {
            double v = 0;
            if (in.type == ValueType::Float) v = in.f;
            else if (in.type == ValueType::Uint) v = static_cast<double>(in.u);
            else if (in.type == ValueType::Int) v = static_cast<double>(in.i);
            else return false;
            if (!encode_value(src.type, v, over.value)) return false;
            over.state = 1;   // online
            over.value_len = 2;
        } else {
            const int w = in.type == ValueType::StringRef ? word_index(kStateWords, 4, in.str) : -1;
            if (w < 0) return false;
            over.state = static_cast<std::uint8_t>(w);
        }
        // writeRemoteSource: a closed gate (the kept status is neither using nor offline) is opened first (status using)
        // and the kept items go along with the new one; an open gate takes the new item alone.
        char kept[16];
        const bool open = s::ew_kept_text(ctx, "remote_source_status", kept, sizeof kept) && (!std::strcmp(kept, "using") || !std::strcmp(kept, "offline"));
        write_status = !open;
        if (open) { items[0] = over; count = 1; }
        else if (!cached_snapshot(ctx, &over, 1, items, count)) return false;
    }
    // Status-only keys write just the status (unbound, offline, or using with nothing kept); the others always have items.
    const bool with_items = count > 0;
    const std::uint8_t before = (write_status && with_items) ? 1 : 0;
    ctx.tz_frames_before = before;
    ctx.read_back = TzReadBack{};
    ctx.read_back.cluster[0] = 0xFC11;
    ctx.read_back.cluster[1] = 0xFC11;
    ctx.read_back.attr[0]    = 0x600E;
    ctx.read_back.attr[1]    = 0x601E;
    ctx.read_back.count      = 2;
    ctx.read_back.delay_ms   = 500;
    if (before && ctx.tz_frame == 1) return put_status(out, n, status);
    if (with_items) return put_items(out, n, items, count);
    return put_status(out, n, status);
}
constexpr SourceKey kKeyStatus{ SourceKey::Status, 0 };
constexpr SourceKey kKeyValue[4] = { { SourceKey::Value, 0 }, { SourceKey::Value, 1 }, { SourceKey::Value, 2 }, { SourceKey::Value, 3 } };
constexpr SourceKey kKeyState[4] = { { SourceKey::State, 0 }, { SourceKey::State, 1 }, { SourceKey::State, 2 }, { SourceKey::State, 3 } };
constexpr TzConverter source_tz(const char* key, const SourceKey* k) {
    return TzConverter{ .key = key, .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11, .command_id = 0x02,
                        .fn = tz_remote_source, .user_config = k };
}
constexpr TzConverter kTzRemote[9] = {
    source_tz("remote_source_status", &kKeyStatus),
    source_tz("source_1_temperature", &kKeyValue[0]), source_tz("source_1_temperature_state", &kKeyState[0]),
    source_tz("source_2_temperature", &kKeyValue[1]), source_tz("source_2_temperature_state", &kKeyState[1]),
    source_tz("source_1_humidity", &kKeyValue[2]), source_tz("source_1_humidity_state", &kKeyState[2]),
    source_tz("source_2_humidity", &kKeyValue[3]), source_tz("source_2_humidity_state", &kKeyState[3]),
};

const FzConverter* const kFz_SNZB_02DR2[] = {
    &::zhc::generic::kFzBattery, &::zhc::generic::kFzTemperature, &::zhc::generic::kFzHumidity, &kFzEwe, &kFzRemoteSource,
};
const TzConverter* const kTz_SNZB_02DR2[] = {
    &s::kTzEwComfortTMin, &s::kTzEwComfortTMax, &s::kTzEwComfortHMin, &s::kTzEwComfortHMax, &s::kTzEwUnits,
    &s::kTzEwTempCal, &s::kTzEwHumCal,
    &kTzRemote[0], &kTzRemote[1], &kTzRemote[2], &kTzRemote[3], &kTzRemote[4], &kTzRemote[5], &kTzRemote[6], &kTzRemote[7], &kTzRemote[8],
};
// z2m's remote source exposes (all `ea.ALL`; only the status has the config category).
#define ZHC_SOURCE_TEMP(n) { "source_" #n "_temperature", ExposeType::Numeric, Access::StateSet, "°C", \
    "Displays the bound remote sensor's temperature on the device screen, updating automatically every 30 minutes or manually " \
    "by briefly pressing the button on the back of the SNZB-02DR2.", nullptr, 0, ExposeCategory::State, -200, 600, 1, 1 }
#define ZHC_SOURCE_HUM(n) { "source_" #n "_humidity", ExposeType::Numeric, Access::StateSet, "%", \
    "Displays the bound remote sensor's humidity on the device screen, updating automatically every 30 minutes or manually " \
    "by briefly pressing the button on the back of the SNZB-02DR2.", nullptr, 0, ExposeCategory::State, 0, 999, 1, 1 }
#define ZHC_SOURCE_STATE(n, m) { "source_" #n "_" #m "_state", ExposeType::Enum, Access::StateSet, nullptr, \
    "State of the source " #n " " #m " item. State-only online/restored updates do not overwrite the stored measurement.", \
    kStateWords, 4 }
constexpr Expose kExposes[] = {
    s::kEwBatteryExpose, s::kEwVoltageExpose, s::kEwTemperatureExpose, s::kEwHumidityExpose,
    {"remote_source_status", ExposeType::Enum, Access::StateSet, nullptr,
     "Overall remote source status. Setting unbound clears all items, offline marks every bound item offline.",
     kStatusWords, 3, ExposeCategory::Config},
    ZHC_SOURCE_TEMP(1), ZHC_SOURCE_STATE(1, temperature), ZHC_SOURCE_HUM(1), ZHC_SOURCE_STATE(1, humidity),
    ZHC_SOURCE_TEMP(2), ZHC_SOURCE_STATE(2, temperature), ZHC_SOURCE_HUM(2), ZHC_SOURCE_STATE(2, humidity),
    s::ew_setting("comfort_temperature_min", "°C", ZHC_EW_DESC_TMIN_02D, -10, 60),
    s::ew_setting("comfort_temperature_max", "°C", ZHC_EW_DESC_TMAX_02D, -10, 60),
    s::ew_setting("comfort_humidity_min", "%", ZHC_EW_DESC_HMIN_02D, 5, 95),
    s::ew_setting("comfort_humidity_max", "%", ZHC_EW_DESC_HMAX_02D, 5, 95),
    s::kEwUnitsExpose,
    s::ew_setting("temperature_calibration", "°C", s::kEwDescTempCal, -50, 50),
    s::ew_setting("humidity_calibration", "%", s::kEwDescHumCal, -50, 50),
};
constexpr BindingSpec kBindings[] = { {1, 0x0001}, {1, 0x0402}, {1, 0x0405}, {1, 0x0020} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {1, 0x0001, 0x0020, 0x20, 3600, 65000, 10, 0},
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0},
};
constexpr ConfigStep kSteps[] = {
    s::kEwReadPctStep, s::kEwReadVoltStep, s::kEwReadTempStep, s::kEwReadHumStep,
    s::ew_read<0x600E>(),   // z2m's legacy temperature_sensor_select read, whose value the remote source shows as remote_source_status
    s::ew_read<0x0004, 0x0003, 0x0005, 0x0006>(), s::ew_read<0x0007, 0x2003, 0x2004>(),
};
}  // namespace

extern const PreparedDefinition kDef_SNZB_02DR2{
    .zigbee_models=kModels_SNZB_02DR2, .zigbee_models_count=sizeof(kModels_SNZB_02DR2)/sizeof(kModels_SNZB_02DR2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-02DR2", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_02DR2, .from_zigbee_count=sizeof(kFz_SNZB_02DR2)/sizeof(kFz_SNZB_02DR2[0]),
    .to_zigbee=kTz_SNZB_02DR2, .to_zigbee_count=sizeof(kTz_SNZB_02DR2)/sizeof(kTz_SNZB_02DR2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_override=3,   // ZCL Basic 0x0007 = Battery (z2m m.battery() / device.powerSource = "Battery")
};

}  // namespace zhc::devices::sonoff
