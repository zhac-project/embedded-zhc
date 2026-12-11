// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0216 sound and flash siren (z2m v26.139.0 tuya.ts:15505-15522), hand-edited from the generated stub.
// z2m-source: tuya.ts #TS0216
// z2m: fromZigbee [tuya.fz.ts0216_siren (lib/tuya.ts:4336), fz.battery], toZigbee [ts0216_alarm, ts0216_duration, ts0216_volume
//   (lib/tuya.ts:3831-3871)], exposes [battery, alarm (binary, true / false), volume (0..100)], configure binds genPowerCfg.
//   ssIasWd (0x0502): attr 0x0000 maxDuration -> `duration` (hidden in z2m), attr 0x0002 -> `volume`, attr 0xF000 -> `alarm` (raw != 0).
//   The volume scale is mapNumberRange(raw, 100, 10, 0, 100); _TYZB01_sbpc1zrb (Hejhome GKZ-SA141) has raw 0 -> 0 and
//   mapNumberRange(raw, 100, 33, 1, 100) instead, and the same on the way out: a second definition, as the hub's converters
//   do not see the manufacturer name (the pointer in `user_config` tells them apart).
// battery / voltage, the genPowerCfg bind and its reports come from the hub supplement (as for every definition that leaves
//   genPowerCfg alone). Heiman HS2WD-E (_TYZB01_8scntis1, _TYZB01_4obovpbi) keeps its own definition (heiman.ts:2708).
// Deferred (hub cannot): `device.type = "EndDevice"` (tuya.ts:15521).
#include <algorithm>
#include <cmath>

#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
namespace g = ::zhc::generic;

// z2m utils.mapNumberRange(value, fromLow, fromHigh, toLow, toHigh) with precision 0: Math.round of the straight line, no clamping.
double map_range(double v, double from_low, double from_high, double to_low, double to_high) {
    return std::floor(to_low + ((v - from_low) * (to_high - to_low)) / (from_high - from_low) + 0.5);
}
bool number_of(const Value& v, double& out) {
    if (v.type == ValueType::Uint)  { out = static_cast<double>(v.u); return true; }
    if (v.type == ValueType::Int)   { out = static_cast<double>(v.i); return true; }
    if (v.type == ValueType::Float) { out = static_cast<double>(v.f); return true; }
    return false;
}
// `user_config` non-null = _TYZB01_sbpc1zrb's volume scale.
constexpr int kSbpc1zrb = 1;

bool fz_ts0216_siren(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&, RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    double n = 0;
    // maxDuration is a u16: a negative or larger value (a malformed frame) is not published, and never cast to unsigned.
    if (const Value* v = msg.payload.find("0"); v && number_of(*v, n) && n >= 0 && n <= 65535) {
        Value o{}; o.type = ValueType::Uint; o.u = static_cast<std::uint64_t>(n);
        any = out.put("duration", o) || any;
    }
    if (const Value* v = msg.payload.find("2"); v && number_of(*v, n)) {
        const double raw = self.user_config ? (n == 0 ? 0 : map_range(n, 100, 33, 1, 100)) : map_range(n, 100, 10, 0, 100);
        Value o{}; o.type = ValueType::Int; o.i = static_cast<std::int64_t>(raw);
        any = out.put("volume", o) || any;
    }
    if (const Value* v = msg.payload.find("61440")) {   // 0xF000: alarm = (value !== 0)
        Value o{}; o.type = ValueType::Bool;
        if (v->type == ValueType::Bool)      o.b = v->b;
        else if (v->type == ValueType::Uint) o.b = v->u != 0;
        else if (v->type == ValueType::Int)  o.b = v->i != 0;
        else return any;
        any = out.put("alarm", o) || any;
    }
    return any;
}
constexpr FzConverter mk_fz(const void* cfg) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = "ssIasWd",
        .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
        .fn = { .zcl_fn = fz_ts0216_siren }, .user_config = cfg };
}
constexpr FzConverter kFzTuyaTs0216Siren = mk_fz(nullptr);
constexpr FzConverter kFzTuyaTs0216SirenSbpc1zrb = mk_fz(&kSbpc1zrb);
const FzConverter* const kFz[] = { &kFzTuyaTs0216Siren };
const FzConverter* const kFzSbpc1zrb[] = { &kFzTuyaTs0216SirenSbpc1zrb };

// ts0216_alarm: startWarning {startwarninginfo: value ? (2 << 4) + (1 << 2) + 0 : 0, warningduration: 0, strobedutycycle: 0,
// strobelevel: 3}, default response on (no disableDefaultResponse in tuya.ts:15505).
bool tz_ts0216_alarm(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                     std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    bool on = false;
    if (key != "alarm" || !::zhc::tuya::value_as_bool(input, on) || out.size() < 8) return false;
    const std::uint8_t frame[8] = { 0x01, 0x00, 0x00, on ? std::uint8_t(0x24) : std::uint8_t(0x00), 0x00, 0x00, 0x00, 0x03 };
    std::copy(frame, frame + 8, out.begin());
    n = 8;
    return true;
}
// ts0216_volume: assertNumber, then write attr 0x0002 type 0x20 the mapped value.
constexpr g::ZclWriteSpec kVolumeSpec{"volume", 0x0002, 0x20, 0, nullptr, 0, g::kZclWriteRaw, 1, 0, 0};
bool tz_ts0216_volume(std::string_view key, const Value& input, const TzConverter& self, const PreparedDefinition& def,
                      RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double v = 0;
    if (key != "volume" || !number_of(input, v)) return false;
    const double raw = self.user_config ? (v == 0 ? 0 : map_range(v, 1, 100, 100, 33)) : map_range(v, 0, 100, 100, 10);
    if (!(raw >= 0 && raw <= 255)) return false;   // a byte; the device's write would fail on anything else
    Value mapped{}; mapped.type = ValueType::Uint; mapped.u = static_cast<std::uint64_t>(raw);
    TzConverter with_spec = self;
    with_spec.user_config = &kVolumeSpec;
    return g::tz_zcl_write_attr(key, mapped, with_spec, def, ctx, out, n);
}
// ts0216_duration: write ssIasWd maxDuration (u16, herdsman max 0xFFFE).
constexpr g::ZclWriteSpec kDurationSpec{"duration", 0x0000, 0x21, 0, nullptr, 0, g::kZclWriteRaw, 1, INT32_MIN, 65534};
constexpr TzConverter kTzTuyaTs0216Alarm{ .key = "alarm", .cluster = "ssIasWd", .cluster_id = 0x0502, .command_id = 0x00,
                                          .fn = tz_ts0216_alarm, .user_config = nullptr };
constexpr TzConverter kTzTuyaTs0216Volume{ .key = "volume", .cluster = "ssIasWd", .cluster_id = 0x0502, .command_id = 0x02,
                                           .fn = tz_ts0216_volume, .user_config = nullptr };
constexpr TzConverter kTzTuyaTs0216VolumeSbpc1zrb{ .key = "volume", .cluster = "ssIasWd", .cluster_id = 0x0502, .command_id = 0x02,
                                                   .fn = tz_ts0216_volume, .user_config = &kSbpc1zrb };
constexpr TzConverter kTzTuyaTs0216Duration = g::zcl_write_tz("ssIasWd", 0x0502, &kDurationSpec);
const TzConverter* const kTzTuyaTs0216[] = { &kTzTuyaTs0216Alarm, &kTzTuyaTs0216Duration, &kTzTuyaTs0216Volume };
const TzConverter* const kTzTuyaTs0216Sbpc1zrb[] = { &kTzTuyaTs0216Alarm, &kTzTuyaTs0216Duration, &kTzTuyaTs0216VolumeSbpc1zrb };

// e.binary("alarm", ea.STATE_SET, true, false); e.numeric("volume", ea.ALL).withValueMin(0).withValueMax(100).withDescription(...)
// (the hub has no GET access bit).
constexpr Expose kExposes[] = {
    {"alarm", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"volume", ExposeType::Numeric, Access::StateSet, nullptr, "Volume of siren", nullptr, 0, ExposeCategory::State, 0, 100, 0},
};
constexpr const char* kModelsGen_TS0216[] = { "TS0216" };
constexpr const char* kManusSbpc1zrb[] = { "_TYZB01_sbpc1zrb" };
}

// z2m attaches the Hejhome GKZ-SA141 label to _TYZB01_sbpc1zrb only (tuya.ts:15515).
constexpr WhiteLabel kWhiteLabels_Gen_TS0216_sbpc1zrb[] = {
    {"Hejhome","GKZ-SA141"},
};
extern const PreparedDefinition kDefGen_TS0216{
    .zigbee_models=kModelsGen_TS0216,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0216",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTzTuyaTs0216,.to_zigbee_count=sizeof(kTzTuyaTs0216)/sizeof(kTzTuyaTs0216[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
};
// The Hejhome GKZ-SA141 (_TYZB01_sbpc1zrb): the same siren with its own volume scale (lib/tuya.ts:3845, :4345).
extern const PreparedDefinition kDefGen_TS0216_sbpc1zrb{
    .zigbee_models=kModelsGen_TS0216,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=kManusSbpc1zrb,
    .manufacturer_names_count=sizeof(kManusSbpc1zrb)/sizeof(kManusSbpc1zrb[0]),
    .model="TS0216",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_Gen_TS0216_sbpc1zrb, .white_labels_count=sizeof(kWhiteLabels_Gen_TS0216_sbpc1zrb)/sizeof(kWhiteLabels_Gen_TS0216_sbpc1zrb[0]),
    .from_zigbee=kFzSbpc1zrb,.from_zigbee_count=sizeof(kFzSbpc1zrb)/sizeof(kFzSbpc1zrb[0]),
    .to_zigbee=kTzTuyaTs0216Sbpc1zrb,.to_zigbee_count=sizeof(kTzTuyaTs0216Sbpc1zrb)/sizeof(kTzTuyaTs0216Sbpc1zrb[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
};
}
