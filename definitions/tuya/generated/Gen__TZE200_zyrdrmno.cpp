// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #ZB-Sm (:17516-17538): TS0601 / _TZE200_zyrdrmno, _TZE200_osmxri8y — Tuya "Tubular motor" (Zemismart AM0/AM1 -Sm motors).
// Legacy converters: fromZigbee legacy.fromZigbee.zb_sm_cover (lib/legacy.ts:1474), toZigbee legacy.toZigbee.zb_sm_cover (:4141) + tuyaBase().
//
// THE POSITION IS INVERTED, ALWAYS. Both converters take `invert = meta.state ? !meta.state.invert_cover : false`, and z2m always hands them a state object
// (no `invert_cover` key in it), so `invert` is true: DP2 / DP3 give position = 100 - (value & 0xff) (published only for 0..100: state OPEN above 0, CLOSE at 0),
// and a `position` write sends 100 - position (refused outside 0..100, as z2m throws). The motor's 0 is open. `goto_positon` goes through tuya_cover_control
// instead, whose own invert is the `invert_cover` OPTION (off here: `_TZE200_zyrdrmno` is not in coverPositionInvert, lib/legacy.ts:513): 25 / 50 / 75 reach
// DP2 as they are, and FAVORITE sends the kept favorite_position as it is (after the device cleared it, DP115 = 101, the hub sends the last stored value where z2m sends 0). That is z2m's own (inconsistent) behaviour and it is ported as it is; both writes
// are pinned in the test (t41_zb_sm) and listed in the report for a hardware check.
//
// DP1 `state` {0 OPEN, 1 STOP, 2 CLOSE} (also the write: OPEN 0, CLOSE 2, STOP 1; coverStateOverride has no entry for these ids), DP5 `reverse_direction` = (value === 1)
// (write: enum 1 / 0), DP10 `cycle_time`, DP101 `motor_type` (six names), DP102 `cycle_count`, DP103 `bottom_limit` / DP104 `top_limit` {0 SET, 1 CLEAR} (written),
// DP109 `active_power`, DP115 `favorite_position` (101 = unset: z2m publishes null, nothing here), DP116 report confirmation (ignored; `report` writes DP116 false),
// DP121 `motor_state` {0 opening, 1 stopped, 2 closing}. z2m also publishes `running` (DP121 != 1) next to `motor_state`: it is in no expose and not ported.
// The legacy converter never drops a repeated transaction number (tuya_legacy_datapoints). Configure: tuyaBase's magic packet only.
// The registered definition was the generator's placeholder (state / battery / voltage, no datapoint decoded, no writer, binds genOnOff + 0xEF00).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include <cmath>
#include <cstring>
#include <cstdlib>
namespace zhc::devices::tuya {
namespace {
using ::zhc::tuya::TuyaDpMapEntry;
using ::zhc::tuya::TuyaEnumEntry;

// DP2 / DP3 (coverPosition / coverArrived): position = 100 - (value & 0xff), published (with the state) only when it is 0..100.
bool expand_zb_sm_position(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    const std::int64_t p = 100 - (raw.i & 0xff);
    if (p < 0 || p > 100) return true;   // claimed, nothing published (z2m publishes neither position nor state)
    Value v{}; v.type = ValueType::Int; v.i = p;
    out.put(e.out_key, v);
    Value st{}; st.type = ValueType::StringRef; st.str = p == 0 ? "CLOSE" : "OPEN";
    out.put("state", st);
    return true;
}
// DP115: 101 means "no favorite position" (z2m publishes null); every other value as it is.
bool expand_zb_sm_favorite(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    if (raw.i == 101) return true;
    out.put(e.out_key, raw);
    return true;
}

constexpr TuyaEnumEntry kState[] = { {0, "OPEN"}, {1, "STOP"}, {2, "CLOSE"} };
constexpr TuyaEnumEntry kReverse[] = { {1, "reverse"} };                                   // EnumBool: the raw value that means true
constexpr TuyaEnumEntry kMotorType[] = { {0, ""}, {1, "AM0/6-28R-Sm"}, {2, "AM0/10-19R-Sm"}, {3, "AM1/10-13R-Sm"}, {4, "AM1/20-13R-Sm"}, {5, "AM1/30-13R-Sm"} };
constexpr TuyaEnumEntry kLimit[] = { {0, "SET"}, {1, "CLEAR"} };
constexpr TuyaEnumEntry kMotorState[] = { {0, "opening"}, {1, "stopped"}, {2, "closing"} };
using namespace ::zhc::tuya;   // dp::, kTuyaDpFlag*
// The twins are lookup_twin_enum_wire: the legacy zb_sm_cover writes state / top_limit / bottom_limit with sendDataPointEnum (lib/legacy.ts:4163-4188; this definition has no
// tuyaDatapoints, so F3's "plain-number lookup writes a value datapoint" does not apply), and the twin only lets a value report of the datapoint decode.
constexpr TuyaDpMapEntry kEntries[] = {
    dp::enum_lookup(1, "state", kState, 3),
    dp::lookup_twin_enum_wire(1, "state", kState, 3),
    // decode only: the writer of `position` is the converter below (100 - position, refused outside 0..100)
    { 2, "position", TuyaDpType::Numeric, 1, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &expand_zb_sm_position, nullptr },
    { 3, "position", TuyaDpType::Numeric, 1, nullptr, 0, kTuyaDpFlagDecodeOnly, 0.0f, &expand_zb_sm_position, nullptr },
    { 5, "reverse_direction", TuyaDpType::Enum, 1, kReverse, 1, kTuyaDpFlagEnumBool },
    dp::numeric(10, "cycle_time", 1),
    dp::enum_lookup(101, "motor_type", kMotorType, 6),
    dp::lookup_twin_enum_wire(101, "motor_type", kMotorType, 6),
    dp::numeric(102, "cycle_count", 1),
    dp::enum_lookup(103, "bottom_limit", kLimit, 2),
    dp::lookup_twin_enum_wire(103, "bottom_limit", kLimit, 2),
    dp::enum_lookup(104, "top_limit", kLimit, 2),
    dp::lookup_twin_enum_wire(104, "top_limit", kLimit, 2),
    dp::numeric(109, "active_power", 1),
    { 115, "favorite_position", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &expand_zb_sm_favorite, nullptr },
    dp::ignored(116),
    dp::enum_lookup(121, "motor_state", kMotorState, 3),
    dp::lookup_twin_enum_wire(121, "motor_state", kMotorState, 3),
};
constexpr TuyaDatapointMap kMap{ kEntries, sizeof(kEntries) / sizeof(kEntries[0]) };
constexpr FzConverter kFzDp{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap,
};
const FzConverter* const kFz[] = { &::zhc::tuya::kFzTuyaMcuSyncTime, &kFzDp };

// A setData frame (0xEF00 command 0x00) of one datapoint: the header the hub writes `01 00 00 00 01`, then {dp, type, len_hi, len_lo, data...}.
bool put_dp(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t dp, TuyaDpType type, std::uint32_t value, std::uint8_t len) {
    if (out.size() < 9u + len) return false;
    const std::uint8_t h[] = { 0x01, 0x00, 0x00, 0x00, 0x01, dp, static_cast<std::uint8_t>(type), 0x00, len };
    std::memcpy(out.data(), h, sizeof h);
    for (std::uint8_t i = 0; i < len; ++i) out[9 + i] = static_cast<std::uint8_t>(value >> (8 * (len - 1 - i)));
    n = 9u + len;
    return true;
}
bool number_of(const Value& v, double& d) {
    if (v.type == ValueType::Uint) d = static_cast<double>(v.u);
    else if (v.type == ValueType::Int) d = static_cast<double>(v.i);
    else if (v.type == ValueType::Float) d = v.f;
    else return false;
    return true;
}
// `position`: value >= 0 && value <= 100 else z2m throws; invert is true (see the header): the datapoint gets 100 - value.
bool tz_position(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    double d = 0;
    if (!number_of(in, d) || !(d >= 0 && d <= 100)) return false;
    return put_dp(out, n, 2, TuyaDpType::Numeric, static_cast<std::uint32_t>(100 - std::lround(d)), 4);
}
// `goto_positon`: 25 / 50 / 75 (any whole number, parseInt) or FAVORITE (the kept favorite_position): tuya_cover_control's `position` with its own invert,
// the `invert_cover` option, which is off: the value goes to DP2 as it is.
// FAVORITE after the device cleared its favorite (DP115 = 101): z2m publishes null and FAVORITE then sends DP2 0 (null >= 0 is true in JS); the hub publishes nothing for 101 (it keeps the last
// favorite_position it stored), so FAVORITE sends that last stored value. A favorite never reported: both refuse (z2m: undefined >= 0 is false, it throws).
bool tz_goto(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    char kept[48] = {};
    const char* text = nullptr;
    if (in.type == ValueType::StringRef && in.str) text = in.str;
    double d = 0;
    if (text && std::strcmp(text, "FAVORITE") == 0) {
        if (!ctx.state_text || !ctx.state_text(ctx.device_index, "favorite_position", kept, sizeof kept)) return false;   // z2m: undefined >= 0 is false, it throws
        kept[sizeof kept - 1] = '\0';
        text = kept;
    }
    if (text) {
        char* end = nullptr;
        d = std::strtod(text, &end);
        if (end == text) return false;   // parseInt of a word is NaN
        d = std::trunc(d);
    } else if (!number_of(in, d)) {
        return false;
    }
    if (!(d >= 0 && d <= 100)) return false;
    return put_dp(out, n, 2, TuyaDpType::Numeric, static_cast<std::uint32_t>(d), 4);
}
// `report`: DP116 bool false, whatever the value.
bool tz_report(std::string_view, const Value&, const TzConverter&, const PreparedDefinition&, RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    return put_dp(out, n, 116, TuyaDpType::Bool, 0, 1);
}
constexpr TzConverter tz_row(const char* key, ToZigbeeFn fn) {
    return TzConverter{ .key = key, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = fn, .user_config = nullptr };
}
constexpr TzConverter kTzPosition = tz_row("position", &tz_position);
constexpr TzConverter kTzGoto = tz_row("goto_positon", &tz_goto);
constexpr TzConverter kTzReport = tz_row("report", &tz_report);
constexpr TzConverter kTzDp{
    .key         = nullptr,                // wildcard: state, reverse_direction, top_limit, bottom_limit, favorite_position
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap,
};
const TzConverter* const kTz[] = { &kTzPosition, &kTzGoto, &kTzReport, &kTzDp };

constexpr const char* kMGen[]  = { "TS0601" };
constexpr const char* kNGen[]  = { "_TZE200_zyrdrmno", "_TZE200_osmxri8y" };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kGotoOpts[] = { "25", "50", "75", "FAVORITE" };
constexpr const char* kMotorStateOpts[] = { "opening", "closing", "stopped" };
constexpr const char* kLimitOpts[] = { "SET", "CLEAR" };
constexpr const char* kReportOpts[] = { "" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, sizeof(kCoverStates) / sizeof(kCoverStates[0]), ExposeCategory::State},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"goto_positon", ExposeType::Enum, Access::Set, nullptr, nullptr, kGotoOpts, sizeof(kGotoOpts) / sizeof(kGotoOpts[0]), ExposeCategory::State},
    {"motor_state", ExposeType::Enum, Access::State, nullptr, "Current motor movement status", kMotorStateOpts, sizeof(kMotorStateOpts) / sizeof(kMotorStateOpts[0]), ExposeCategory::Diagnostic},
    {"active_power", ExposeType::Numeric, Access::State, "mWt", "Active power", nullptr, 0, ExposeCategory::State},
    {"cycle_count", ExposeType::Numeric, Access::State, nullptr, "Cycle count", nullptr, 0, ExposeCategory::State},
    {"cycle_time", ExposeType::Numeric, Access::State, "ms", "Cycle time", nullptr, 0, ExposeCategory::State},
    {"top_limit", ExposeType::Enum, Access::StateSet, nullptr, "Setup or clear top limit", kLimitOpts, sizeof(kLimitOpts) / sizeof(kLimitOpts[0]), ExposeCategory::State},
    {"bottom_limit", ExposeType::Enum, Access::StateSet, nullptr, "Setup or clear bottom limit", kLimitOpts, sizeof(kLimitOpts) / sizeof(kLimitOpts[0]), ExposeCategory::State},
    {"favorite_position", ExposeType::Numeric, Access::StateSet, nullptr, "Favorite position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"reverse_direction", ExposeType::Binary, Access::StateSet, nullptr, "Inverts the cover direction", nullptr, 0, ExposeCategory::State},
    {"motor_type", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State},
    {"report", ExposeType::Enum, Access::Set, nullptr, nullptr, kReportOpts, sizeof(kReportOpts) / sizeof(kReportOpts[0]), ExposeCategory::State},
};
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_zyrdrmno{
    .zigbee_models=kMGen,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNGen,.manufacturer_names_count=sizeof(kNGen)/sizeof(kNGen[0]),
    .model="ZB-Sm",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: the legacy zb_sm_cover fz, no datapoint retransmit filter
};
}
