// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Moes BHT-002 / BHT-006 thermostat — all nine TS0601 IDs of z2m's
// BHT-002, one definition per scaling group (a definition carries one DP map).
// z2m-source: moes.ts #BHT-002 (v26.105.0): legacy.fz.moes_thermostat,
// legacy.tz.moes_thermostat_*, tuyaBase({forceTimeUpdates, timeStart: "1970"}).
//
//   DP   key                            z2m
//    1   system_mode                    off/heat (z2m: value ? "heat" : "off"; write
//                                       value === "heat"); no `state` key
//    2   preset                         moesHold: truthy = program, else hold
//    3   preset                         moesScheduleEnable: truthy = hold (inverted)
//   16   current_heating_setpoint       ┐
//   18   max_temperature_limit          │ ÷10 on the 5toc8efa pair, raw elsewhere
//   19   max_temperature                │
//   20   deadzone_temperature           │
//   26   min_temperature_limit          ┘
//   24   local_temperature              5toc8efa ÷10; elsewhere a 16-bit sign wrap
//                                       (`v - 65536 + 1`, z2m's +1 kept), then ÷10
//                                       except ztvwu4nk / ye5jkfsb (raw); ≥ 100 dropped;
//                                       a 32-bit negative stays signed
//   27   local_temperature_calibration  > 4000 means v − 4096 (write: < 0 → 4096 + v)
//   36   running_state                  moesValve: truthy = idle, else heat
//   40   child_lock
//   43   sensor                         IN / AL / OU
//  101   program                        z2m's composite as JSON text {weekdays_p1_hour, …_minute,
//                                       …_temperature (byte / 2), … sunday_p4_temperature}; a write
//                                       merges into the kept program and sends all 36 bytes; a value
//                                       in neither is refused (z2m: none kept → nothing sent; here a
//                                       write of all 36 needs none)
//
// preset writes DP2 and DP3 in one setData frame (z2m sends two frames).
// Not ported: forceTimeUpdates (z2m pushes the time hourly), z2m's per-ID
// expose nits — setpoint step 0.5 on _TZE204_5toc8efa only (left unspecified
// on the pair, whose DP carries tenths), calibration step 0.1 (the DP is an
// integer, so 1 here), running_state `cool` (only BAC-002 reports it).
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/calibration_4096.hpp"
#include "definitions/tuya/extend.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::moes {
namespace {

using ::zhc::tuya::TuyaDatapointMap;
using ::zhc::tuya::TuyaDpExpandFn;
using ::zhc::tuya::TuyaDpMapEntry;
using ::zhc::tuya::TuyaEnumEntry;
using Payload = FixedPayload<ZHC_FIXED_PAYLOAD_CAP>;

static constexpr const auto& kSensor = ::zhc::shared_tables::kTbl_TuyaEnumEntry_f342a18bc2fc;
constexpr TuyaEnumEntry kHold[]    = { {0, "hold"}, {1, "program"} };   // DP2
constexpr TuyaEnumEntry kSchedEn[] = { {0, "program"}, {1, "hold"} };   // DP3
static constexpr const auto& kValve = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470;      // DP36
static constexpr const auto& kSysMode = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75;       // DP1

bool local_temp(const TuyaDpMapEntry& e, const Value& raw, bool wrap, Payload& out) {
    if (raw.type != ValueType::Int) return false;
    std::int64_t v = raw.i;
    // The DP is s32: a negative sent in all four bytes is already signed. z2m
    // (also signed) wraps it anyway and publishes -6554.5; only wrap 16-bit ones.
    if (wrap && v >= 0 && (v & 0x8000)) v = v - 0x10000 + 1;
    Value t{}; t.type = ValueType::Float;
    t.f = static_cast<float>(v) / static_cast<float>(e.divisor);
    if (t.f >= 100.0f) return false;
    out.put(e.out_key, t);
    return true;
}
bool local_temp_plain(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, Payload& out) {
    return local_temp(e, raw, false, out);
}
bool local_temp_wrapped(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, Payload& out) {
    return local_temp(e, raw, true, out);
}

// legacy.fz.moes_thermostat moesSchedule: the 36 bytes as z2m's program object (temperatures in half degrees).
constexpr const char* kProgramKeys[36] = {
    "weekdays_p1_hour", "weekdays_p1_minute", "weekdays_p1_temperature", "weekdays_p2_hour", "weekdays_p2_minute",
    "weekdays_p2_temperature", "weekdays_p3_hour", "weekdays_p3_minute", "weekdays_p3_temperature", "weekdays_p4_hour",
    "weekdays_p4_minute", "weekdays_p4_temperature", "saturday_p1_hour", "saturday_p1_minute", "saturday_p1_temperature",
    "saturday_p2_hour", "saturday_p2_minute", "saturday_p2_temperature", "saturday_p3_hour", "saturday_p3_minute",
    "saturday_p3_temperature", "saturday_p4_hour", "saturday_p4_minute", "saturday_p4_temperature", "sunday_p1_hour",
    "sunday_p1_minute", "sunday_p1_temperature", "sunday_p2_hour", "sunday_p2_minute", "sunday_p2_temperature",
    "sunday_p3_hour", "sunday_p3_minute", "sunday_p3_temperature", "sunday_p4_hour", "sunday_p4_minute",
    "sunday_p4_temperature"};
bool program_fz(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, Payload& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 36) return false;
    ZHC_PSRAM_BSS static char buf[::zhc::kTextMax + 1];   // ~900 bytes; .bss (PSRAM on the hub)
    std::size_t n = 0;
    buf[n++] = ::zhc::kJsonTextMark;
    buf[n++] = '{';
    for (std::size_t i = 0; i < 36; ++i) {
        const double v = i % 3 == 2 ? raw.bytes[i] / 2.0 : raw.bytes[i];
        const int w = std::snprintf(buf + n, sizeof buf - n, "%s\"%s\":%g", i ? "," : "", kProgramKeys[i], v);
        if (w < 0 || static_cast<std::size_t>(w) >= sizeof buf - n - 1) return false;
        n += static_cast<std::size_t>(w);
    }
    buf[n++] = '}';
    buf[n] = '\0';
    Value t{}; t.type = ValueType::StringRef; t.str = buf;
    out.put(e.out_key, t);
    return true;
}
// moes_thermostat_program_schedule: {...meta.state.program, ...value}, then Math.floor(hour / minute),
// Math.round(temperature * 2), Buffer.from (low byte). No kept program → z2m sends nothing; here a write that
// holds all 36 values goes out, as the hub forgets a long text at a restart and the thermostat may not report it again.
bool tz_program(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (in.type != ValueType::StringRef || !in.str) return false;
    ::zhc::JsonSpan set{}, kept{};
    if (!::zhc::json_parse(in.str, ::zhc::kTextMax + 1, set) || set.kind() != '{') return false;
    ZHC_PSRAM_BSS static char k[::zhc::kTextMax + 2];
    bool have = ctx.state_text && ctx.state_text(ctx.device_index, "program", k, sizeof k);
    if (have) {
        const char* kt = k[0] == ::zhc::kJsonTextMark ? k + 1 : k;
        have = ::zhc::json_parse(kt, sizeof k - static_cast<std::size_t>(kt - k), kept) && kept.kind() == '{';
    }
    if (out.size() < 9 + 36) return false;
    const std::uint8_t head[] = {0x01, 0x00, 0x00, 0x00, 0x01, 101, 0x00, 0x00, 36};
    std::memcpy(out.data(), head, sizeof head);
    for (std::size_t i = 0; i < 36; ++i) {
        ::zhc::JsonSpan m{};
        double d = NAN;
        // A value in neither, or not a number, is refused: never sent as 00:00 or 0 degrees.
        if ((!::zhc::json_member(set, kProgramKeys[i], m) && !(have && ::zhc::json_member(kept, kProgramKeys[i], m))) ||
            !::zhc::json_number(m, d) || !std::isfinite(d))
            return false;
        out[9 + i] = static_cast<std::uint8_t>(static_cast<std::int64_t>(i % 3 == 2 ? std::floor(d * 2 + 0.5) : std::floor(d)));
    }
    out_size = 9 + 36;
    return true;
}

// `div` scales DP16/18/19/20/26; DP24 gets its own divisor and decoder.
constexpr std::array<TuyaDpMapEntry, 14> entries(std::int32_t div, std::int32_t temp_div,
                                                 TuyaDpExpandFn temp) {
    using ::zhc::TuyaDpType;
    using ::zhc::tuya::kTuyaDpFlagBoolEnum;
    return {{
        { 1,   "system_mode",                   TuyaDpType::Bool,    1,        kSysMode, 2, kTuyaDpFlagBoolEnum },
        { 2,   "preset",                        TuyaDpType::Bool,    1,        kHold,    2, kTuyaDpFlagBoolEnum },
        { 3,   "preset",                        TuyaDpType::Bool,    1,        kSchedEn, 2, kTuyaDpFlagBoolEnum },
        { 16,  "current_heating_setpoint",      TuyaDpType::Numeric, div,      nullptr,  0 },
        { 18,  "max_temperature_limit",         TuyaDpType::Numeric, div,      nullptr,  0 },
        { 19,  "max_temperature",               TuyaDpType::Numeric, div,      nullptr,  0 },
        { 20,  "deadzone_temperature",          TuyaDpType::Numeric, div,      nullptr,  0 },
        { 24,  "local_temperature",             TuyaDpType::Numeric, temp_div, nullptr,  0, 0, 0.0f, temp },
        { 26,  "min_temperature_limit",         TuyaDpType::Numeric, div,      nullptr,  0 },
        { 27,  "local_temperature_calibration", TuyaDpType::Numeric, 1,        nullptr,  0, 0, 0.0f, &::zhc::tuya::fz_calibration_4096 },
        { 36,  "running_state",                 TuyaDpType::Bool,    1,        kValve,   2, kTuyaDpFlagBoolEnum },
        { 40,  "child_lock",                    TuyaDpType::Bool,    1,        nullptr,  0 },
        { 43,  "sensor",                        TuyaDpType::Enum,    1,        kSensor,  3 },
        { 101, "program",                       TuyaDpType::Raw,     1,        nullptr,  0, 0, 0.0f, &program_fz },
    }};
}

constexpr auto kE_tenths_temp = entries(1,  10, &local_temp_wrapped);   // aoclfnxz, u9bfwha0
constexpr auto kE_5toc8efa    = entries(10, 10, &local_temp_plain);
constexpr auto kE_raw_temp    = entries(1,  1,  &local_temp_wrapped);   // ztvwu4nk, ye5jkfsb
constexpr TuyaDatapointMap kMap_tenths_temp{ kE_tenths_temp.data(), kE_tenths_temp.size() };
constexpr TuyaDatapointMap kMap_5toc8efa{ kE_5toc8efa.data(), kE_5toc8efa.size() };
constexpr TuyaDatapointMap kMap_raw_temp{ kE_raw_temp.data(), kE_raw_temp.size() };

constexpr FzConverter fz_dp(const TuyaDatapointMap* map) {
    return { .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya",
             .type_mask = type_bit(MessageType::Command), .command_id = WILDCARD_CMD_ID,
             .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
             .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
             .fn = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints }, .user_config = map };
}
constexpr TzConverter tz_dp(const TuyaDatapointMap* map) {
    return { .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
             .command_id = 0x00, .fn = &::zhc::tuya::tz_tuya_datapoints, .user_config = map };
}

// preset → DP2 = (value === "hold" ? 0 : 1), DP3 = (value === "program" ? 0 : 1), both enums (z2m moes_thermostat_mode).
bool tz_preset(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
               RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    // z2m-source: v26.139.0 legacy.ts moes_thermostat_mode (W6-H3 fix 3, F2-2): hold = value === "hold" ? 0 : 1,
    // schedule = value === "program" ? 0 : 1, both sent as enums — any other value (Bool, number, "HOLD") sends 1 / 1.
    out_size = 0;
    const bool str = in.type == ValueType::StringRef && in.str;
    const bool hold = str && std::strcmp(in.str, "hold") == 0;
    const bool program = str && std::strcmp(in.str, "program") == 0;
    // z2m sends two dataRequests: DP2 (moesHold), then DP3 (moesScheduleEnable) — frame 0 and the frame after it
    // (W6-H3 fix 5).
    if (ctx.tz_frame > 1) return false;
    if (ctx.tz_frame == 0) ctx.tz_frames_after = 1;
    constexpr auto kEnum = static_cast<std::uint8_t>(::zhc::TuyaDpType::Enum);
    const bool second = ctx.tz_frame == 1;
    const std::uint8_t frame[] = {
        0x01, 0x00, 0x00, 0x00, 0x01,              // fc, tsn (platform patches), setData, seq
        static_cast<std::uint8_t>(second ? 3 : 2), kEnum, 0x00, 0x01,
        static_cast<std::uint8_t>(second ? (program ? 0 : 1) : (hold ? 0 : 1)),
    };
    if (out.size() < sizeof(frame)) return false;
    std::memcpy(out.data(), frame, sizeof(frame));
    out_size = sizeof(frame);
    return true;
}

// Negative offsets go out as 4096 + value; the DP27 row does the framing.
constexpr TuyaDpMapEntry kCalibEntry[] = {
    { 27, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0 },
};
constexpr TuyaDatapointMap kCalibMap{ kCalibEntry, sizeof(kCalibEntry)/sizeof(kCalibEntry[0]) };

// z2m-source: v26.139.0 legacy.ts moes_thermostat_standby: sendDataPointBool(state = 1, value === "heat") — any
// other value (true, a number, "HEAT") sends false (W6-H3 fix 4).
bool tz_system_mode(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    const std::uint8_t heat = in.type == ValueType::StringRef && in.str && std::strcmp(in.str, "heat") == 0;
    const std::uint8_t frame[] = {0x01, 0x00, 0x00, 0x00, 0x01, 1, static_cast<std::uint8_t>(::zhc::TuyaDpType::Bool),
                                  0x00, 0x01, heat};
    if (out.size() < sizeof(frame)) return false;
    std::memcpy(out.data(), frame, sizeof(frame));
    out_size = sizeof(frame);
    return true;
}
constexpr TzConverter kTzSystemMode{
    .key = "system_mode", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
    .command_id = 0x00, .fn = &tz_system_mode, .user_config = nullptr };
constexpr TzConverter kTzPreset{
    .key = "preset", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
    .command_id = 0x00, .fn = &tz_preset, .user_config = nullptr };
constexpr TzConverter kTzCalibration{
    .key = "local_temperature_calibration", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
    .command_id = 0x00, .fn = &::zhc::tuya::tz_calibration_4096, .user_config = &kCalibMap };
constexpr TzConverter kTzProgram{
    .key = "program", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
    .command_id = 0x00, .fn = &tz_program, .user_config = nullptr };

constexpr FzConverter kFzDp_tenths_temp = fz_dp(&kMap_tenths_temp);
constexpr FzConverter kFzDp_5toc8efa    = fz_dp(&kMap_5toc8efa);
constexpr FzConverter kFzDp_raw_temp    = fz_dp(&kMap_raw_temp);
constexpr TzConverter kTzDp_tenths_temp = tz_dp(&kMap_tenths_temp);
constexpr TzConverter kTzDp_5toc8efa    = tz_dp(&kMap_5toc8efa);
constexpr TzConverter kTzDp_raw_temp    = tz_dp(&kMap_raw_temp);

const FzConverter* const kFz_tenths_temp[] = { &::zhc::tuya::kFzTuyaMcuSyncTime, &kFzDp_tenths_temp };
const FzConverter* const kFz_5toc8efa[]    = { &::zhc::tuya::kFzTuyaMcuSyncTime, &kFzDp_5toc8efa };
const FzConverter* const kFz_raw_temp[]    = { &::zhc::tuya::kFzTuyaMcuSyncTime, &kFzDp_raw_temp };
// Keyed converters first: the DP writer would send a negative offset as s32.
const TzConverter* const kTz_tenths_temp[] = { &kTzSystemMode, &kTzPreset, &kTzCalibration, &kTzProgram, &kTzDp_tenths_temp };
const TzConverter* const kTz_5toc8efa[]    = { &kTzSystemMode, &kTzPreset, &kTzCalibration, &kTzProgram, &kTzDp_5toc8efa };
const TzConverter* const kTz_raw_temp[]    = { &kTzSystemMode, &kTzPreset, &kTzCalibration, &kTzProgram, &kTzDp_raw_temp };

constexpr const char* kPresetValues[]  = { "hold", "program" };
constexpr const char* kRunningValues[] = { "idle", "heat" };
constexpr const char* kSysModeValues[] = { "off", "heat" };
constexpr const char* kSensorValues[]  = { "IN", "AL", "OU" };

// z2m ranges: setpoint 5-90, deadzone 0-5 step 1, max limit 0-80, min limit 1-10
// (max 5 until z2m v26.126.0..v26.133.0 widened it, #33715),
// calibration -30..30.
constexpr std::array<Expose, 12> exposes(std::int16_t setpoint_step) {
    using ::zhc::Access;
    using ::zhc::ExposeCategory;
    return {{
        { "current_heating_setpoint",      ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0,
          ExposeCategory::State, 5, 90, setpoint_step },
        { "local_temperature",             ExposeType::Numeric, Access::State,    "°C", nullptr, nullptr, 0 },
        { "local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0,
          ExposeCategory::State, -30, 30, 1 },
        { "max_temperature_limit",         ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0,
          ExposeCategory::State, 0, 80, 0 },
        { "min_temperature_limit",         ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0,
          ExposeCategory::State, 1, 10, 0 },
        { "deadzone_temperature",          ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0,
          ExposeCategory::State, 0, 5, 1 },
        { "child_lock",                    ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0 },
        { "preset",                        ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kPresetValues, 2 },
        { "sensor",                        ExposeType::Enum,    Access::StateSet, nullptr, "Select temperature sensor to use",
          kSensorValues, 3, ExposeCategory::Config },
        { "system_mode",                   ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kSysModeValues, 2 },
        { "running_state",                 ExposeType::Enum,    Access::State,    nullptr, nullptr, kRunningValues, 2 },
        { "program",                       ExposeType::String,  Access::StateSet, nullptr,
          "Time of day and setpoint to use when in program mode", nullptr, 0 },
    }};
}
constexpr auto kExposes        = exposes(1);
constexpr auto kExposes_tenths = exposes(0);   // 5toc8efa: the DP carries tenths

constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus_tenths_temp[] = {
    "_TZE200_aoclfnxz", "_TZE204_aoclfnxz", "_TZE200_u9bfwha0", "_TZE204_u9bfwha0" };
constexpr const char* kManus_5toc8efa[] = { "_TZE200_5toc8efa", "_TZE204_5toc8efa" };
constexpr const char* kManus_raw_temp[] = { "_TZE200_ztvwu4nk", "_TZE200_ye5jkfsb", "_TZE284_ye5jkfsb" };

static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
constexpr WhiteLabel kWhiteLabels[] = { {"Moes", "BHT-002/BHT-006"} };   // z2m: _TZE204_aoclfnxz

}  // namespace

#define ZHC_BHT_002_DEF(var, manus, fz, tz, exp, wl, wl_count)                               \
    extern const PreparedDefinition var{                                                     \
        .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),     \
        .manufacturer_name_prefix=nullptr,                                                   \
        .manufacturer_names=manus, .manufacturer_names_count=sizeof(manus)/sizeof(manus[0]), \
        .model="BHT-002", .vendor="Moes",                                                    \
        .meta=nullptr, .exposes=exp.data(), .exposes_count=exp.size(),                       \
        .white_labels=wl, .white_labels_count=wl_count,                                      \
        .from_zigbee=fz, .from_zigbee_count=sizeof(fz)/sizeof(fz[0]),                        \
        .to_zigbee=tz, .to_zigbee_count=sizeof(tz)/sizeof(tz[0]),                            \
        .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,            \
        .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),         \
        .tuya_time_start=1,                                                                  \
        .tuya_legacy_datapoints=true, /* z2m legacy fz: no datapoint retransmit filter */      \
    };
ZHC_BHT_002_DEF(kDef_BHT_002, kManus_tenths_temp, kFz_tenths_temp, kTz_tenths_temp, kExposes,
                kWhiteLabels, sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]))
ZHC_BHT_002_DEF(kDef_BHT_002_5toc8efa, kManus_5toc8efa, kFz_5toc8efa, kTz_5toc8efa, kExposes_tenths,
                nullptr, 0)
ZHC_BHT_002_DEF(kDef_BHT_002_rawtemp, kManus_raw_temp, kFz_raw_temp, kTz_raw_temp, kExposes,
                nullptr, 0)
#undef ZHC_BHT_002_DEF

}  // namespace zhc::devices::moes
