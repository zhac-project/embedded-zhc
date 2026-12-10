// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SWV — Zigbee smart water valve (W6-T6b, hand port of z2m sonoff.ts #SWV).
// flow (fz.flow: msFlowMeasurement / 10), battery, state (on / off; z2m's on_time / 10 variant has no expose and is
// not ported), and the customClusterEwelink (0xFC11) attributes:
//   current_device_status 0x500C (normal_state / water_shortage / water_leakage / "water_shortage & water_leakage"),
//   auto_close_when_water_shortage 0x5011 (UINT16, ENABLE = 30 min, DISABLE = 0; true only for 30 as z2m),
//   cyclic_timed_irrigation 0x5008 / cyclic_quantitative_irrigation 0x5009 (z2m composites: published as one JSON
//   object, written from one object as z2m: CHAR_STR 0x42 of 0x0A 0x00 total duration-or-capacity(BE32)
//   interval(BE32), default response on), real_time_irrigation_duration 0x5006 / _volume 0x5007,
//   irrigation_start_time 0x500D, irrigation_end_time 0x500E, daily_irrigation_volume 0x500F, valve_work_state 0x5010.
// Deviation: z2m reads the composites at a fixed offset of the raw frame (right for a report, off by the status byte
// for a read response); the hub decodes the attribute's own bytes, so both give the device's values.
// Configure = z2m's: binds genPowerCfg / genOnOff / msFlowMeasurement, onOff reporting 1 / 1800 / 0 (the
// definition's) then 0 / 65000 / 1 (m.onOff's), battery reporting, reads 0x500C, 0x5011, battery and onOff.
// z2m-source: sonoff.ts #SWV.
#include <cmath>
#include <cstdio>
#include <cstring>
#include "definitions/_generic/on_off_skip_duplicate.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;
constexpr const char* kEw = "manuSpecificWoolley";   // z2m customClusterEwelink, 0xFC11

constexpr g::ZclAttrRow kFlowRows[] = { {0x0000, "flow", 10} };
constexpr g::ZclAttrMap kFlowMap{ kFlowRows, 1 };
constexpr FzConverter kFzFlow = g::zcl_attr_fz("msFlowMeasurement", &kFlowMap);

constexpr g::ZclWriteLookup kStatus[] = {
    {"normal_state", 0}, {"water_shortage", 1}, {"water_leakage", 2}, {"water_shortage & water_leakage", 3} };
constexpr g::ZclAttrRow kEwRows[] = {
    {0x500C, "current_device_status", 1, kStatus, sizeof(kStatus) / sizeof(kStatus[0])},
    {0x5006, "real_time_irrigation_duration"}, {0x5007, "real_time_irrigation_volume"},
    {0x500D, "irrigation_start_time"}, {0x500E, "irrigation_end_time"}, {0x500F, "daily_irrigation_volume"},
    {0x5010, "valve_work_state", 1, nullptr, 0, g::kZclAttrFlagBool} };
constexpr g::ZclAttrMap kEwMap{ kEwRows, sizeof(kEwRows) / sizeof(kEwRows[0]) };
constexpr FzConverter kFzEw = g::zcl_attr_fz(kEw, &kEwMap);

std::uint32_t be32(std::span<const std::uint8_t> b, std::size_t at) {
    return std::uint32_t(b[at]) << 24 | std::uint32_t(b[at + 1]) << 16 | std::uint32_t(b[at + 2]) << 8 | b[at + 3];
}
// auto_close_when_water_shortage (m.binary: ENABLE only for 30) and the two cyclic composites.
bool fz_swv(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = msg.payload.find("20497"); v && v->type == ValueType::Uint) {   // 0x5011
        Value b{}; b.type = ValueType::Bool; b.b = v->u == 30;
        any |= out.put("auto_close_when_water_shortage", b);
    }
    struct Cyclic { const char* id; const char* key; const char* amount; };
    static constexpr Cyclic kCyclic[] = { {"20488", "cyclic_timed_irrigation", "irrigation_duration"},
                                          {"20489", "cyclic_quantitative_irrigation", "irrigation_capacity"} };
    for (const Cyclic& c : kCyclic) {
        const Value* v = msg.payload.find(c.id);
        if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 10) continue;
        const auto a = v->bytes;
        char buf[160];
        const int n = std::snprintf(buf, sizeof buf, "%c{\"current_count\":%u,\"total_number\":%u,\"%s\":%lu,"
                                    "\"irrigation_interval\":%lu}", ::zhc::kJsonTextMark, unsigned(a[0]),
                                    unsigned(a[1]), c.amount, static_cast<unsigned long>(be32(a, 2)),
                                    static_cast<unsigned long>(be32(a, 6)));
        if (n <= 0 || std::size_t(n) >= sizeof buf) continue;
        const char* s = ctx.alloc_str(buf, std::size_t(n));
        if (!s) continue;
        Value t{}; t.type = ValueType::StringRef; t.str = s;
        any |= out.put(c.key, t);
    }
    return any;
}
constexpr FzConverter kFzSwv{
    .family = FrameFamily::Zcl, .cluster = kEw,
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_swv }, .user_config = nullptr };

// m.binary write: ENABLE -> 30, DISABLE -> 0 (UINT16, no default response).
constexpr g::ZclWriteLookup kAutoClose[] = { {"ENABLE", 30}, {"DISABLE", 0}, {"true", 30}, {"false", 0} };
constexpr g::ZclWriteSpec kAutoCloseSpec{"auto_close_when_water_shortage", 0x5011, 0x21, 0x0000, kAutoClose, sizeof(kAutoClose) / sizeof(kAutoClose[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzAutoClose = g::zcl_write_tz(kEw, 0xFC11, &kAutoCloseSpec);

// JavaScript `x & 0xff` / `x >> n` of a field: ToInt32 of the number (absent or not a number = 0).
std::uint32_t js_int(JsonSpan o, const char* key) {
    JsonSpan f;
    double d = 0;
    char b[24];
    if (!json_member(o, key, f)) return 0;
    if (!json_number(f, d)) {
        char* end = nullptr;
        if (!json_string(f, b, sizeof b) || !*b || ((d = std::strtod(b, &end)), *end)) return 0;
    }
    if (!std::isfinite(d)) return 0;
    const double t = std::fmod(std::trunc(d), 4294967296.0);
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(t < 0 ? t + 4294967296.0 : t));
}
// cyclic_timed_irrigation / cyclic_quantitative_irrigation: one object; z2m writes 0x5008 / 0x5009 as CHAR_STR whose
// bytes are its 11-byte array (length 0x0A, 0x00, total, value, interval), default response on.
bool tz_cyclic(std::string_view key, const Value& v, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
               std::span<std::uint8_t> out, std::size_t& n) {
    const bool timed = key == "cyclic_timed_irrigation";
    JsonSpan o;
    if (v.type != ValueType::StringRef || !v.str || !json_parse(v.str, kTextMax + 1, o) || o.kind() != '{' ||
        out.size() < 17) return false;
    const std::uint32_t total = js_int(o, "total_number");
    const std::uint32_t amount = js_int(o, timed ? "irrigation_duration" : "irrigation_capacity");
    const std::uint32_t interval = js_int(o, "irrigation_interval");
    const std::uint8_t f[] = { 0x00, 0x00, 0x02, std::uint8_t(timed ? 0x08 : 0x09), 0x50, 0x42, 0x0A, 0x00,
        std::uint8_t(total), std::uint8_t(amount >> 24), std::uint8_t(amount >> 16), std::uint8_t(amount >> 8),
        std::uint8_t(amount), std::uint8_t(interval >> 24), std::uint8_t(interval >> 16), std::uint8_t(interval >> 8),
        std::uint8_t(interval) };
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
constexpr TzConverter kTzTimed{ .key = "cyclic_timed_irrigation", .cluster = kEw, .cluster_id = 0xFC11,
                                .command_id = 0x02, .fn = tz_cyclic, .user_config = nullptr };
constexpr TzConverter kTzQuant{ .key = "cyclic_quantitative_irrigation", .cluster = kEw, .cluster_id = 0xFC11,
                                .command_id = 0x02, .fn = tz_cyclic, .user_config = nullptr };

const FzConverter* const kFz[] = { &::zhc::generic::kFzOnOffSkipDuplicate, &::zhc::generic::kFzBattery, &kFzFlow, &kFzEw, &kFzSwv };
const TzConverter* const kTz[] = { &::zhc::generic::kTzOnOff, &kTzAutoClose, &kTzTimed, &kTzQuant };
constexpr const char* kStatusValues[] = { "normal_state", "water_shortage", "water_leakage",
                                          "water_shortage & water_leakage" };
constexpr Expose kExp[] = {
    {"flow", ExposeType::Numeric, Access::State, "m\xC2\xB3/h", "Current water flow", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"current_device_status", ExposeType::Enum, Access::State, nullptr,
     "The water valve is in normal state, water shortage or water leakage", kStatusValues,
     sizeof(kStatusValues) / sizeof(kStatusValues[0])},
    {"auto_close_when_water_shortage", ExposeType::Binary, Access::StateSet, nullptr,
     "Automatically shut down the water valve after the water shortage exceeds 30 minutes", nullptr, 0},
    {"cyclic_timed_irrigation", ExposeType::String, Access::StateSet, nullptr,
     "One object {current_count (state), total_number 0-100 times, irrigation_duration 0-86400 s, "
     "irrigation_interval 0-86400 s}", nullptr, 0},
    {"cyclic_quantitative_irrigation", ExposeType::String, Access::StateSet, nullptr,
     "One object {current_count (state), total_number 0-100 times, irrigation_capacity 0-6500 L, "
     "irrigation_interval 0-86400 s}", nullptr, 0},
    {"real_time_irrigation_duration", ExposeType::Numeric, Access::State, "s",
     "Duration of the last/current irrigation session", nullptr, 0},
    {"real_time_irrigation_volume", ExposeType::Numeric, Access::State, "L",
     "Volume of the last/current irrigation session", nullptr, 0},
    {"irrigation_start_time", ExposeType::Numeric, Access::State, nullptr,
     "Start time of the last/current irrigation session (Unix timestamp)", nullptr, 0},
    {"irrigation_end_time", ExposeType::Numeric, Access::State, nullptr,
     "End time of the last irrigation session (Unix timestamp)", nullptr, 0},
    {"daily_irrigation_volume", ExposeType::Numeric, Access::State, "L", "Total irrigation volume today", nullptr, 0},
    {"valve_work_state", ExposeType::Binary, Access::State, nullptr,
     "Current valve work state (on while a cyclic program runs)", nullptr, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0006}, {1, 0x0404} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 1, 1800, 0, 0},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0} };
constexpr std::uint8_t kReadStatus[] = { 0x0C, 0x50 };
constexpr std::uint8_t kReadAutoClose[] = { 0x11, 0x50 };
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
constexpr std::uint8_t kReadOnOff[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0xFC11, 0x00, 0, kReadStatus, sizeof(kReadStatus), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0xFC11, 0x00, 0, kReadAutoClose, sizeof(kReadAutoClose), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kReadOnOff, sizeof(kReadOnOff), 0, 0x0000},
};
constexpr const char* kModels[] = { "SWV" };
}  // namespace

extern const PreparedDefinition kDef_SWV{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SWV", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sonoff
