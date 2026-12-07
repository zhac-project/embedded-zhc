// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ensystec Leak-Protect-Zigbee — hand port (z2m v26.139.0 parity).
// Leak protect controller with Zigbee module.
// z2m-source: ensystec.ts #Ensystec-Leak-Protect-Zigbee
//   m.deviceEndpoints({"1": 1 … "26": 26})
//   custom clusters: EnsystecLeakProtect 0x6604 (manufacturerCode 0x6666: onLine 0x6601,
//     leakDetect 0x6602, inputConfig 0x6607, batteryLow 0x6612, command resetAlarm 0x00),
//     genOnOff positionPercent 0x6600 / electricValveConnection 0x6601 (manu 0x6666),
//     seMetering currentSummDelivered 0x0000 (uint48) / multiplier 0x0301 / divisor 0x0302 (uint24)
//   m.onOff on "1" (power), "2" / "3" (the valves on OUT1 / OUT2)
//   m.iasZoneAlarm({zoneType: "water_leak", zoneAttributes: ["alarm_1"]})  -> water_leak
//   m.binary battery_low on "1"; m.enumLookup power (genBasic powerSource)
//   elpcResetAlarm (alarm_reset), elpcForceOpen on "6" (genOnOff on)
//   elpcCurrentSummDelivered on "7" … "16"  -> input_N_water_meter / _divisor / _multiplier
//   m.binary / m.enumLookup per endpoint: inputs 1-10 on 7-16 (config, leak_detect,
//   wire_break_control), wireless channels 1-10 on 17-26 (connection_control, leak_detect,
//   battery_low), valves on 2 / 3 (position_percent, electric_valve_connection_out1 / _out2)
//
// Every per-endpoint value is published as z2m names it, the feature's own name followed by
// the endpoint (`input_1_leak_detect_7`): the converters below name the feature from the
// endpoint (input N = endpoint N + 6, channel N = endpoint N + 16), dispatch adds `_<ep>`.
// battery_low is suffixed too (endpoint_suffix_globals), water_leak and power stay bare.
// The meters scale currentSummDelivered by the multiplier / divisor of the same report or,
// as z2m's globalStore does, the last ones seen, kept in the device's runtime state.
// Configure: genOnOff bind + onOff report on 1-3 as m.onOff; the custom attributes' and
// meters' binds and reports z2m makes per endpoint are optional rows (z2m finds those
// endpoints at run time), then the meters' multiplier / divisor / currentSummDelivered read.
// Not ported: the configure-time reads of the m.binary / m.enumLookup attributes (access
// GET); ota.
// Hub limit (task C2): this definition has 102 keys; the hub keeps 32 per device and cuts a
// key at 27 characters (input_N_wire_break_control_<ep>, channel_N_connection_control_<ep>,
// electric_valve_connection_out1_2 / _out2_3 are longer).
#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace zhc::devices::ensystec {
namespace {

using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;

constexpr std::uint16_t kManu = 0x6666;

// The input / channel number of an endpoint: inputs 1-10 on endpoints 7-16, wireless
// channels 1-10 on 17-26; 0 elsewhere.
unsigned input_of(unsigned ep)   { return ep >= 7 && ep <= 16 ? ep - 6 : 0; }
unsigned channel_of(unsigned ep) { return ep >= 17 && ep <= 26 ? ep - 16 : 0; }

const char* key_for(RuntimeContext& ctx, const char* group, unsigned n, const char* feature) {
    char b[40];
    const int len = std::snprintf(b, sizeof(b), "%s_%u_%s", group, n, feature);
    return len > 0 && static_cast<std::size_t>(len) < sizeof(b) ? ctx.alloc_str(b, static_cast<std::size_t>(len))
                                                                 : nullptr;
}

bool as_flag(const Value* v, bool& out) {
    if (!v) return false;
    if (v->type == ValueType::Bool) { out = v->b; return true; }
    if (v->type == ValueType::Uint) { out = v->u != 0; return true; }
    return false;
}

constexpr ZclWriteLookup kInputConfigs[] = { {"deactivated", 0}, {"sensor", 1}, {"meter", 2} };

// EnsystecLeakProtect: batteryLow on endpoint 1; leakDetect / onLine / inputConfig of the
// wired inputs; onLine / leakDetect / batteryLow of the wireless channels.
bool fz_leak_protect(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                     RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const unsigned ep = msg.src_endpoint;
    const unsigned in = input_of(ep), ch = channel_of(ep);
    const Value* on_line = msg.payload.find("26113");      // 0x6601
    const Value* leak    = msg.payload.find("26114");      // 0x6602
    const Value* config  = msg.payload.find("26119");      // 0x6607
    const Value* low     = msg.payload.find("26130");      // 0x6612
    bool any = false;
    auto put_flag = [&](const char* key, const Value* v) {
        bool b = false;
        if (!key || !as_flag(v, b)) return;
        Value o{}; o.type = ValueType::Bool; o.b = b;
        any = out.put(key, o) || any;
    };
    if (ep == 1) {
        put_flag("battery_low", low);
    } else if (in) {
        if (leak) put_flag(key_for(ctx, "input", in, "leak_detect"), leak);
        if (on_line) put_flag(key_for(ctx, "input", in, "wire_break_control"), on_line);
        if (config && config->type == ValueType::Uint) {
            for (const ZclWriteLookup& l : kInputConfigs) {
                if (l.value != config->u) continue;
                if (const char* k = key_for(ctx, "input", in, "config")) {
                    Value o{}; o.type = ValueType::StringRef; o.str = l.label;
                    any = out.put(k, o) || any;
                }
            }
        }
    } else if (ch) {
        if (on_line) put_flag(key_for(ctx, "channel", ch, "connection_control"), on_line);
        if (leak) put_flag(key_for(ctx, "channel", ch, "leak_detect"), leak);
        if (low) put_flag(key_for(ctx, "channel", ch, "battery_low"), low);
    }
    return any;
}

// z2m keeps each meter's last divisor / multiplier in globalStore (memory, per endpoint) and
// scales by 1 while it has none. Here they live in the device's runtime scratch, 3 bytes per
// input — multiplier (1 … 255), divisor (1 … 65535) little-endian, 0 = not known — so no shadow
// key the hub may drop is needed while it runs. ponytail: a larger multiplier / divisor (z2m
// allows 16777215) is not kept; for it, and after a hub restart until the device reports it
// again, the persisted key stands in, then 1 as in z2m.
constexpr unsigned kInputs = 10;
static_assert(sizeof(DeviceRuntimeState{}.scratch) >= 3 * kInputs, "3 bytes per input");
std::uint8_t* scale_slot(RuntimeContext& ctx, unsigned in) {
    DeviceRuntimeState* st = ctx.device_state();
    return st && in >= 1 && in <= kInputs ? st->scratch.data() + 3 * (in - 1) : nullptr;
}
void keep_multiplier(RuntimeContext& ctx, unsigned in, std::uint64_t m) {
    if (std::uint8_t* s = scale_slot(ctx, in)) s[0] = m <= 0xFF ? static_cast<std::uint8_t>(m) : 0;
}
void keep_divisor(RuntimeContext& ctx, unsigned in, std::uint64_t d) {
    if (std::uint8_t* s = scale_slot(ctx, in)) {
        const std::uint64_t v = d <= 0xFFFF ? d : 0;
        s[1] = static_cast<std::uint8_t>(v & 0xFF);
        s[2] = static_cast<std::uint8_t>(v >> 8);
    }
}
bool kept_multiplier(RuntimeContext& ctx, unsigned in, std::uint64_t& m) {
    const std::uint8_t* s = scale_slot(ctx, in);
    if (!s || !s[0]) return false;
    m = s[0];
    return true;
}
bool kept_divisor(RuntimeContext& ctx, unsigned in, std::uint64_t& d) {
    const std::uint8_t* s = scale_slot(ctx, in);
    if (!s || !(s[1] | s[2])) return false;
    d = static_cast<std::uint64_t>(s[1] | (s[2] << 8));
    return true;
}

// A number the hub persisted for `key`.
bool stored_number(RuntimeContext& ctx, const char* key, std::uint64_t& out) {
    char b[24];
    if (!key || !ctx.state_text || !ctx.state_text(ctx.device_index, key, b, sizeof(b))) return false;
    const auto r = std::from_chars(b, b + std::strlen(b), out);
    return r.ec == std::errc{};
}

// elpcCurrentSummDelivered fz: divisor / multiplier as they are, the meter as
// currentSummDelivered * multiplier / divisor: the frame's, else the kept ones, else the
// persisted keys, else 1.
bool fz_water_meter(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                    RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const unsigned ep = msg.src_endpoint, in = input_of(ep);
    if (!in) return false;
    const Value* sum = msg.payload.find("0");
    const Value* mul = msg.payload.find("769");    // 0x0301
    const Value* div = msg.payload.find("770");    // 0x0302
    bool any = false;
    std::uint64_t divisor = 1, multiplier = 1;
    auto put_uint = [&](const char* feature, const Value* v, std::uint64_t& keep) {
        if (!v || v->type != ValueType::Uint) return false;
        keep = v->u;
        if (const char* k = key_for(ctx, "input", in, feature)) any = out.put(k, *v) || any;
        return true;
    };
    char stored[40];
    if (put_uint("divisor", div, divisor) || kept_divisor(ctx, in, divisor)) {
        keep_divisor(ctx, in, divisor);
    } else {
        std::snprintf(stored, sizeof(stored), "input_%u_divisor_%u", in, ep);
        if (stored_number(ctx, stored, divisor)) keep_divisor(ctx, in, divisor);
    }
    if (put_uint("multiplier", mul, multiplier) || kept_multiplier(ctx, in, multiplier)) {
        keep_multiplier(ctx, in, multiplier);
    } else {
        std::snprintf(stored, sizeof(stored), "input_%u_multiplier_%u", in, ep);
        if (stored_number(ctx, stored, multiplier)) keep_multiplier(ctx, in, multiplier);
    }
    if (sum && sum->type == ValueType::Uint) {
        if (divisor == 0) divisor = 1;   // z2m would publish Infinity
        Value o{};
        const std::uint64_t scaled = sum->u * multiplier;
        if (scaled % divisor == 0) { o.type = ValueType::Uint; o.u = scaled / divisor; }
        else { o.type = ValueType::Float; o.f = static_cast<float>(static_cast<double>(scaled) / divisor); }
        if (const char* k = key_for(ctx, "input", in, "water_meter")) any = out.put(k, o) || any;
    }
    return any;
}

constexpr FzConverter kFzLeakProtect{
    .family            = FrameFamily::Zcl,
    .cluster           = "ensystecLeakProtect",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_leak_protect },
    .user_config       = nullptr,
};
constexpr FzConverter kFzWaterMeter{
    .family            = FrameFamily::Zcl,
    .cluster           = "seMetering",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_water_meter },
    .user_config       = nullptr,
};

// The valves: genOnOff positionPercent / electricValveConnection, OUT1 on 2, OUT2 on 3.
constexpr ZclAttrRow kValve1Rows[] = {
    {0x6600, "position_percent"},
    {0x6601, "electric_valve_connection_out1", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool},
};
constexpr ZclAttrRow kValve2Rows[] = {
    {0x6600, "position_percent"},
    {0x6601, "electric_valve_connection_out2", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool},
};
constexpr ZclAttrMap kValve1Map{kValve1Rows, sizeof(kValve1Rows) / sizeof(kValve1Rows[0])};
constexpr ZclAttrMap kValve2Map{kValve2Rows, sizeof(kValve2Rows) / sizeof(kValve2Rows[0])};
constexpr FzConverter on_endpoint(FzConverter c, std::uint8_t ep) { c.endpoint = ep; return c; }
constexpr FzConverter kFzValve1 = on_endpoint(::zhc::generic::zcl_attr_fz("genOnOff", &kValve1Map), 2);
constexpr FzConverter kFzValve2 = on_endpoint(::zhc::generic::zcl_attr_fz("genOnOff", &kValve2Map), 3);

// m.enumLookup power: genBasic powerSource.
constexpr ZclWriteLookup kPowerSources[] = {
    {"unknown", 0}, {"mains (single phase)", 1}, {"mains (3 phase)", 2}, {"battery", 3},
};
constexpr ZclAttrRow kPowerRows[] = {
    {0x0007, "power", 1, kPowerSources, sizeof(kPowerSources) / sizeof(kPowerSources[0])},
};
constexpr ZclAttrMap kPowerMap{kPowerRows, sizeof(kPowerRows) / sizeof(kPowerRows[0])};
constexpr FzConverter kFzPower = ::zhc::generic::zcl_attr_fz("genBasic", &kPowerMap);

// `input_<1..10>_<feature>` (the adapter took the endpoint suffix off): the feature.
bool input_feature(std::string_view key, std::string_view& feature, unsigned* input = nullptr) {
    if (key.substr(0, 6) != "input_") return false;
    std::size_t i = 6;
    unsigned n = 0;
    while (i < key.size() && key[i] >= '0' && key[i] <= '9' && n <= 10) n = n * 10 + unsigned(key[i++] - '0');
    if (n < 1 || n > 10 || i >= key.size() || key[i] != '_') return false;
    feature = key.substr(i + 1);
    if (input) *input = n;
    return true;
}

bool whole_number(const Value& v, std::uint64_t& out) {
    if (v.type == ValueType::Uint) { out = v.u; return true; }
    if (v.type == ValueType::Int && v.i >= 0) { out = static_cast<std::uint64_t>(v.i); return true; }
    if (v.type == ValueType::Float && v.f >= 0 && v.f < 1.8e19f) {
        out = static_cast<std::uint64_t>(std::llround(static_cast<double>(v.f)));   // Math.round
        return true;
    }
    return false;
}

// input_N_config: EnsystecLeakProtect inputConfig (uint8, manu 0x6666), the lookup only.
bool tz_input_config(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                     RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    std::string_view feature;
    if (!input_feature(key, feature) || feature != "config" || input.type != ValueType::StringRef || !input.str ||
        out.size() < 9) return false;
    for (const ZclWriteLookup& l : kInputConfigs) {
        if (std::strcmp(l.label, input.str) != 0) continue;
        // writeAttributes, manufacturer-specific: fc, manu LE, tsn, 0x02, attr LE, uint8, value.
        const std::uint8_t frame[] = {0x14, kManu & 0xFF, kManu >> 8, 0x00, 0x02, 0x07, 0x66, 0x20,
                                      static_cast<std::uint8_t>(l.value)};
        std::memcpy(out.data(), frame, sizeof(frame));
        out_size = sizeof(frame);
        return true;
    }
    return false;
}

// input_N_divisor / _multiplier (uint24, 1 … 16777215, then read currentSummDelivered back)
// and input_N_water_meter (uint48, sets currentSummDelivered), rounded as z2m does.
bool tz_water_meter(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    std::string_view feature;
    std::uint64_t v = 0;
    unsigned in = 0;
    if (!input_feature(key, feature, &in) || !whole_number(input, v)) return false;
    std::uint16_t attr = 0;
    std::uint8_t type = 0x22, len = 3;
    if (feature == "divisor")         attr = 0x0302;
    else if (feature == "multiplier") attr = 0x0301;
    else if (feature == "water_meter") { attr = 0x0000; type = 0x25; len = 6; }
    else return false;
    if (len == 3 ? (v < 1 || v > 0xFFFFFF) : v > 0xFFFFFFFFFFFFull) return false;
    if (out.size() < 6u + len) return false;
    const std::uint8_t head[] = {0x10, 0x00, 0x02, static_cast<std::uint8_t>(attr & 0xFF),
                                 static_cast<std::uint8_t>(attr >> 8), type};
    std::memcpy(out.data(), head, sizeof(head));
    for (std::uint8_t i = 0; i < len; ++i) out[sizeof(head) + i] = static_cast<std::uint8_t>(v >> (8 * i));
    out_size = sizeof(head) + len;
    // As z2m's globalStore.putValue, the new scale holds for the read-back below.
    if (attr == 0x0302) keep_divisor(ctx, in, v);
    if (attr == 0x0301) keep_multiplier(ctx, in, v);
    if (len == 3) {
        ctx.read_back.cluster[0] = 0x0702;
        ctx.read_back.attr[0] = 0x0000;
        ctx.read_back.count = 1;
    }
    return true;
}

// elpcResetAlarm: EnsystecLeakProtect command 0x00 (the cluster's manufacturer code).
bool tz_alarm_reset(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "alarm_reset" || input.type != ValueType::StringRef || !input.str ||
        std::strcmp(input.str, "reset") != 0 || out.size() < 5) return false;
    const std::uint8_t frame[] = {0x15, kManu & 0xFF, kManu >> 8, 0x00, 0x00};
    std::memcpy(out.data(), frame, sizeof(frame));
    out_size = sizeof(frame);
    return true;
}

// elpcForceOpen on endpoint 6: genOnOff command on (0x01).
bool tz_force_open(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                   RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "force_open" || input.type != ValueType::StringRef || !input.str ||
        std::strcmp(input.str, "Force open") != 0 || out.size() < 3) return false;
    out[0] = 0x11; out[1] = 0x00; out[2] = 0x01;
    out_size = 3;
    return true;
}

constexpr TzConverter kTzInputConfig{
    .key = nullptr, .cluster = "ensystecLeakProtect", .cluster_id = 0x6604, .command_id = 0x02,
    .fn = tz_input_config, .user_config = nullptr,
};
constexpr TzConverter kTzWaterMeter{
    .key = nullptr, .cluster = "seMetering", .cluster_id = 0x0702, .command_id = 0x02,
    .fn = tz_water_meter, .user_config = nullptr,
};
constexpr TzConverter kTzAlarmReset{
    .key = "alarm_reset", .cluster = "ensystecLeakProtect", .cluster_id = 0x6604, .command_id = 0x00,
    .fn = tz_alarm_reset, .user_config = nullptr, .endpoint = 1,
};
constexpr TzConverter kTzForceOpen{
    .key = "force_open", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x01,
    .fn = tz_force_open, .user_config = nullptr, .endpoint = 6,
};

const FzConverter* const kFz_Ensystec_Leak_Protect_Zigbee[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzIasWaterLeakAlarmOnly,
    &kFzLeakProtect,
    &kFzValve1,
    &kFzValve2,
    &kFzPower,
    &kFzWaterMeter,
};
const TzConverter* const kTz_Ensystec_Leak_Protect_Zigbee[] = {
    &::zhc::generic::kTzOnOff,
    &kTzInputConfig,
    &kTzWaterMeter,
    &kTzAlarmReset,
    &kTzForceOpen,
};

constexpr const char* kModels_Ensystec_Leak_Protect_Zigbee[] = { "Ensystec.ELPC" };

constexpr ::zhc::EndpointLabel kEndpoints_Ensystec_Leak_Protect_Zigbee[] = {
    {"1", 1},   {"2", 2},   {"3", 3},   {"4", 4},   {"5", 5},   {"6", 6},   {"7", 7},
    {"8", 8},   {"9", 9},   {"10", 10}, {"11", 11}, {"12", 12}, {"13", 13}, {"14", 14},
    {"15", 15}, {"16", 16}, {"17", 17}, {"18", 18}, {"19", 19}, {"20", 20}, {"21", 21},
    {"22", 22}, {"23", 23}, {"24", 24}, {"25", 25}, {"26", 26},
};
constexpr const char* kSkipKeys_Ensystec[] = { "water_leak", "power" };

constexpr const char* kAlarmReset[] = { "reset" };
constexpr const char* kForceOpen[] = { "Force open" };
constexpr const char* kInputConfigLabels[] = { "deactivated", "sensor", "meter" };
constexpr const char* kPowerLabels[] = { "unknown", "mains (single phase)", "mains (3 phase)", "battery" };

#define ELPC_INPUT(n, ep) \
    {"input_" #n "_water_meter_" #ep, ExposeType::Numeric, Access::StateSet, "m3", nullptr, nullptr, 0}, \
    {"input_" #n "_divisor_" #ep, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::Config, 1, 16777215}, \
    {"input_" #n "_multiplier_" #ep, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::Config, 1, 16777215}, \
    {"input_" #n "_config_" #ep, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kInputConfigLabels, \
     sizeof(kInputConfigLabels) / sizeof(kInputConfigLabels[0]), ExposeCategory::Config}, \
    {"input_" #n "_leak_detect_" #ep, ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0}, \
    {"input_" #n "_wire_break_control_" #ep, ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0}
#define ELPC_CHANNEL(n, ep) \
    {"channel_" #n "_connection_control_" #ep, ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0}, \
    {"channel_" #n "_leak_detect_" #ep, ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0}, \
    {"channel_" #n "_battery_low_" #ep, ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0}

}  // namespace

constexpr Expose kExposes_Ensystec_Leak_Protect_Zigbee[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, "Power on/off", nullptr, 0},
    {"water_leak", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low_1", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Enum, Access::State, nullptr, "Power indicator", kPowerLabels,
     sizeof(kPowerLabels) / sizeof(kPowerLabels[0])},
    {"alarm_reset", ExposeType::Enum, Access::Set, nullptr, "Reset alarm", kAlarmReset,
     sizeof(kAlarmReset) / sizeof(kAlarmReset[0])},
    {"force_open_6", ExposeType::Enum, Access::Set, nullptr, "Force open electric valves", kForceOpen,
     sizeof(kForceOpen) / sizeof(kForceOpen[0])},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, "Open/close control of electric valve(-s) on OUT1",
     nullptr, 0},
    {"position_percent_2", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"electric_valve_connection_out1_2", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_3", ExposeType::Binary, Access::StateSet, nullptr, "Open/close control of electric valves on OUT2",
     nullptr, 0},
    {"position_percent_3", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"electric_valve_connection_out2_3", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    ELPC_INPUT(1, 7), ELPC_INPUT(2, 8), ELPC_INPUT(3, 9), ELPC_INPUT(4, 10), ELPC_INPUT(5, 11),
    ELPC_INPUT(6, 12), ELPC_INPUT(7, 13), ELPC_INPUT(8, 14), ELPC_INPUT(9, 15), ELPC_INPUT(10, 16),
    ELPC_CHANNEL(1, 17), ELPC_CHANNEL(2, 18), ELPC_CHANNEL(3, 19), ELPC_CHANNEL(4, 20), ELPC_CHANNEL(5, 21),
    ELPC_CHANNEL(6, 22), ELPC_CHANNEL(7, 23), ELPC_CHANNEL(8, 24), ELPC_CHANNEL(9, 25), ELPC_CHANNEL(10, 26),
};
#undef ELPC_INPUT
#undef ELPC_CHANNEL

#define ELPC_OPT(ep, cl) {ep, cl}
// m.onOff's genOnOff binds come first and are mandatory; the rest are optional
// (bindings_optional_count). m.iasZoneAlarm without zoneStatusReporting configures nothing,
// so ssIasZone is not bound (the port's guessed endpoint-1 bind is gone).
constexpr std::uint8_t kMandatoryBinds_Ensystec = 3;
constexpr BindingSpec kBindings_Ensystec_Leak_Protect_Zigbee[] = {
    {1, 0x0006}, {2, 0x0006}, {3, 0x0006},
    ELPC_OPT(1, 0x0000), ELPC_OPT(1, 0x6604),
    ELPC_OPT(7, 0x6604),  ELPC_OPT(8, 0x6604),  ELPC_OPT(9, 0x6604),  ELPC_OPT(10, 0x6604), ELPC_OPT(11, 0x6604),
    ELPC_OPT(12, 0x6604), ELPC_OPT(13, 0x6604), ELPC_OPT(14, 0x6604), ELPC_OPT(15, 0x6604), ELPC_OPT(16, 0x6604),
    ELPC_OPT(17, 0x6604), ELPC_OPT(18, 0x6604), ELPC_OPT(19, 0x6604), ELPC_OPT(20, 0x6604), ELPC_OPT(21, 0x6604),
    ELPC_OPT(22, 0x6604), ELPC_OPT(23, 0x6604), ELPC_OPT(24, 0x6604), ELPC_OPT(25, 0x6604), ELPC_OPT(26, 0x6604),
    ELPC_OPT(7, 0x0702),  ELPC_OPT(8, 0x0702),  ELPC_OPT(9, 0x0702),  ELPC_OPT(10, 0x0702), ELPC_OPT(11, 0x0702),
    ELPC_OPT(12, 0x0702), ELPC_OPT(13, 0x0702), ELPC_OPT(14, 0x0702), ELPC_OPT(15, 0x0702), ELPC_OPT(16, 0x0702),
};
#undef ELPC_OPT
static_assert(kBindings_Ensystec_Leak_Protect_Zigbee[kMandatoryBinds_Ensystec - 1].cluster_id == 0x0006 &&
              kBindings_Ensystec_Leak_Protect_Zigbee[kMandatoryBinds_Ensystec].cluster_id == 0x0000,
              "mandatory binds first");
constexpr std::uint8_t kOptionalBinds_Ensystec = sizeof(kBindings_Ensystec_Leak_Protect_Zigbee) /
    sizeof(kBindings_Ensystec_Leak_Protect_Zigbee[0]) - kMandatoryBinds_Ensystec;

// m.binary reporting {min 0, max 65000, change 0}; the meters {5, 3600, 1}.
#define ELPC_FLAG(ep, attr) {ep, 0x6604, attr, 0x10, 0, 65000, 0, 0x6666, kReportFlagOptional}
#define ELPC_INPUT_REPORTS(ep) ELPC_FLAG(ep, 0x6602), ELPC_FLAG(ep, 0x6601), \
    {ep, 0x0702, 0x0000, 0x25, 5, 3600, 1, 0, kReportFlagOptional}
#define ELPC_CHANNEL_REPORTS(ep) ELPC_FLAG(ep, 0x6602), ELPC_FLAG(ep, 0x6612)
constexpr ReportingSpec kReports_Ensystec_Leak_Protect_Zigbee[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ELPC_FLAG(1, 0x6612),
    {1, 0x0000, 0x0007, 0x30, 0, 65000, 0, 0, kReportFlagOptional},
    ELPC_INPUT_REPORTS(7),  ELPC_INPUT_REPORTS(8),  ELPC_INPUT_REPORTS(9),  ELPC_INPUT_REPORTS(10),
    ELPC_INPUT_REPORTS(11), ELPC_INPUT_REPORTS(12), ELPC_INPUT_REPORTS(13), ELPC_INPUT_REPORTS(14),
    ELPC_INPUT_REPORTS(15), ELPC_INPUT_REPORTS(16),
    ELPC_CHANNEL_REPORTS(17), ELPC_CHANNEL_REPORTS(18), ELPC_CHANNEL_REPORTS(19), ELPC_CHANNEL_REPORTS(20),
    ELPC_CHANNEL_REPORTS(21), ELPC_CHANNEL_REPORTS(22), ELPC_CHANNEL_REPORTS(23), ELPC_CHANNEL_REPORTS(24),
    ELPC_CHANNEL_REPORTS(25), ELPC_CHANNEL_REPORTS(26),
};
#undef ELPC_FLAG
#undef ELPC_INPUT_REPORTS
#undef ELPC_CHANNEL_REPORTS

// setupConfigureForReading("seMetering", ["multiplier", "divisor", "currentSummDelivered"]).
constexpr std::uint8_t kMeterAttrs[] = { 0x01, 0x03, 0x02, 0x03, 0x00, 0x00 };
#define ELPC_READ(ep) { ConfigStepOp::Read, ep, 0x0702, 0, 0, kMeterAttrs, sizeof(kMeterAttrs), 0, 0 }
constexpr ConfigStep kSteps_Ensystec_Leak_Protect_Zigbee[] = {
    ELPC_READ(7), ELPC_READ(8), ELPC_READ(9), ELPC_READ(10), ELPC_READ(11),
    ELPC_READ(12), ELPC_READ(13), ELPC_READ(14), ELPC_READ(15), ELPC_READ(16),
};
#undef ELPC_READ

extern const PreparedDefinition kDef_Ensystec_Leak_Protect_Zigbee{
    .zigbee_models=kModels_Ensystec_Leak_Protect_Zigbee, .zigbee_models_count=sizeof(kModels_Ensystec_Leak_Protect_Zigbee)/sizeof(kModels_Ensystec_Leak_Protect_Zigbee[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Ensystec-Leak-Protect-Zigbee", .vendor="Ensystec",
    .meta=nullptr, .exposes=kExposes_Ensystec_Leak_Protect_Zigbee, .exposes_count=sizeof(kExposes_Ensystec_Leak_Protect_Zigbee)/sizeof(kExposes_Ensystec_Leak_Protect_Zigbee[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_Ensystec_Leak_Protect_Zigbee, .from_zigbee_count=sizeof(kFz_Ensystec_Leak_Protect_Zigbee)/sizeof(kFz_Ensystec_Leak_Protect_Zigbee[0]),
    .to_zigbee=kTz_Ensystec_Leak_Protect_Zigbee, .to_zigbee_count=sizeof(kTz_Ensystec_Leak_Protect_Zigbee)/sizeof(kTz_Ensystec_Leak_Protect_Zigbee[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_Ensystec_Leak_Protect_Zigbee, .bindings_count=sizeof(kBindings_Ensystec_Leak_Protect_Zigbee)/sizeof(kBindings_Ensystec_Leak_Protect_Zigbee[0]),
    .bindings_optional_count=kOptionalBinds_Ensystec,
    .reports=kReports_Ensystec_Leak_Protect_Zigbee, .reports_count=sizeof(kReports_Ensystec_Leak_Protect_Zigbee)/sizeof(kReports_Ensystec_Leak_Protect_Zigbee[0]),
    .config_steps=kSteps_Ensystec_Leak_Protect_Zigbee,
    .config_steps_count=sizeof(kSteps_Ensystec_Leak_Protect_Zigbee)/sizeof(kSteps_Ensystec_Leak_Protect_Zigbee[0]),
    .endpoint_map=kEndpoints_Ensystec_Leak_Protect_Zigbee,
    .endpoint_map_count=sizeof(kEndpoints_Ensystec_Leak_Protect_Zigbee)/sizeof(kEndpoints_Ensystec_Leak_Protect_Zigbee[0]),
    .endpoint_skip_keys=kSkipKeys_Ensystec,
    .endpoint_skip_keys_count=sizeof(kSkipKeys_Ensystec)/sizeof(kSkipKeys_Ensystec[0]),
    .endpoint_suffix_globals=kEpSuffixBatteryLow,
};

}  // namespace zhc::devices::ensystec
