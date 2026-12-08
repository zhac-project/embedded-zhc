// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Nova Digital EPJ-ZB smart sliding window pusher (z2m v26.139.0): zigbeeModel 5rta89nj + TS0601 /
// _TZ3210_emqmwtym. Replaces the empty match-only stub.
// z2m: tuyaBase({dp: true}), meta tuyaSendCommand "sendData" (every write is command 0x04, not setData 0x00).
//   DP4 battery (raw), DP102 state lookup {OPEN 0, CLOSE 1, STOP 2}, DP104 position (coverPosition: also
//   state CLOSE at 0 else OPEN), DP105 charge_state (trueFalse1: true only for 1), DP106 manual_mode
//   {Enable 0, Disable 1}, DP107 fault {Normal 0, None 1, Fault 2}, DP108 countdown (raw), DP109
//   motor_direction {left 1, right 0}, DP110 slow_mode (onOffEnumOn1), DP112 fixed_window_sash {Up 1, Down 0},
//   DP114 window_detection {Opened 0, Closed 1, Pending 2}.
//   The lookups use plain numbers, so z2m writes them as value datapoints (type 2); the device may report them
//   as value or enum, and z2m reads either — so each lookup has a Numeric and an Enum read row; charge_state and
//   slow_mode (z2m compares valueOf() with 1) have an Enum row and a Numeric row, both publishing true / false.
// Deferred: the invert_cover option, the mcuVersionRequest tuyaBase sends at configure.
// z2m-source: tuya.ts #EPJ-ZB
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::tuya {
namespace {
namespace t = ::zhc::tuya;
constexpr t::TuyaEnumEntry kState[] = { {0, "OPEN"}, {1, "CLOSE"}, {2, "STOP"} };
constexpr t::TuyaEnumEntry kManual[] = { {0, "Enable"}, {1, "Disable"} };
constexpr t::TuyaEnumEntry kFault[] = { {0, "Normal"}, {1, "None"}, {2, "Fault"} };
constexpr t::TuyaEnumEntry kSide[] = { {1, "left"}, {0, "right"} };
constexpr t::TuyaEnumEntry kSash[] = { {1, "Up"}, {0, "Down"} };
constexpr t::TuyaEnumEntry kWindow[] = { {0, "Opened"}, {1, "Closed"}, {2, "Pending"} };
constexpr t::TuyaEnumEntry kOne[] = { {1, "true"} };
constexpr t::TuyaEnumEntry kSlowOn[] = { {1, "ON"} };
constexpr t::TuyaEnumEntry kSlow[] = { {0, "OFF"}, {1, "ON"} };
#define N(a) a, sizeof(a) / sizeof(a[0])
constexpr t::TuyaDpMapEntry lookup(std::uint8_t dp, const char* key, const t::TuyaEnumEntry* tbl, std::uint8_t n) {
    return { dp, key, TuyaDpType::Numeric, 1, tbl, n, t::kTuyaDpFlagNumericLookup };
}
// A value datapoint read as a binary: true when it equals the entry's single table value (z2m trueFalse1 /
// onOffEnumOn1 over a type-2 datapoint; the Enum rows take type 4).
bool expand_is(const t::TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.enum_table || !e.out_key) return false;
    Value v{}; v.type = ValueType::Bool; v.b = raw.i == static_cast<std::int64_t>(e.enum_table[0].value);
    out.put(e.out_key, v);
    return true;
}
constexpr t::TuyaDpMapEntry is_value(std::uint8_t dp, const char* key, const t::TuyaEnumEntry* tbl, std::uint8_t n) {
    return { dp, key, TuyaDpType::Numeric, 1, tbl, n, 0, 0.0f, &expand_is, nullptr };
}
constexpr t::TuyaDpMapEntry kRead[] = {
    t::dp::numeric(4, "battery"),
    lookup(102, "state", N(kState)), t::dp::enum_lookup(102, "state", N(kState)),
    t::dp::cover_position(104, "position"),
    { 105, "charge_state", TuyaDpType::Enum, 1, N(kOne), t::kTuyaDpFlagEnumBool }, is_value(105, "charge_state", N(kOne)),
    lookup(106, "manual_mode", N(kManual)), t::dp::enum_lookup(106, "manual_mode", N(kManual)),
    lookup(107, "fault", N(kFault)), t::dp::enum_lookup(107, "fault", N(kFault)),
    t::dp::numeric(108, "countdown"),
    lookup(109, "motor_direction", N(kSide)), t::dp::enum_lookup(109, "motor_direction", N(kSide)),
    { 110, "slow_mode", TuyaDpType::Enum, 1, N(kSlowOn), t::kTuyaDpFlagEnumBool }, is_value(110, "slow_mode", N(kSlowOn)),
    lookup(112, "fixed_window_sash", N(kSash)), t::dp::enum_lookup(112, "fixed_window_sash", N(kSash)),
    lookup(114, "window_detection", N(kWindow)), t::dp::enum_lookup(114, "window_detection", N(kWindow)),
};
constexpr t::TuyaDpMapEntry kWrite[] = {
    lookup(102, "state", N(kState)),
    t::dp::numeric(104, "position"),
    lookup(106, "manual_mode", N(kManual)),
    t::dp::numeric(108, "countdown"),
    lookup(109, "motor_direction", N(kSide)),
    t::dp::enum_lookup(110, "slow_mode", N(kSlow)),
    lookup(112, "fixed_window_sash", N(kSash)),
};
constexpr t::TuyaDatapointMap kReadMap{ kRead, sizeof(kRead) / sizeof(kRead[0]) };
constexpr t::TuyaDatapointMap kWriteMap{ kWrite, sizeof(kWrite) / sizeof(kWrite[0]) };

constexpr FzConverter kFzDp{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &t::fz_tuya_datapoints }, .user_config = &kReadMap };
const FzConverter* const kFz[] = { &t::kFzTuyaMcuSyncTime, &kFzDp };

// The shared DP writer with z2m's sendData command byte (frame [fc tsn cmd …], no manufacturer code).
// slow_mode is a binary expose: true / false are its ON / OFF.
bool tz_send_data(std::string_view key, const Value& input, const TzConverter& self, const PreparedDefinition& def,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    Value v = input;
    if (key == "slow_mode" && input.type == ValueType::Bool) {
        v = Value{}; v.type = ValueType::StringRef; v.str = input.b ? "ON" : "OFF";
    }
    if (!t::tz_tuya_datapoints(key, v, self, def, ctx, out, out_size) || out_size < 3) return false;
    out[2] = 0x04;
    return true;
}
constexpr TzConverter kTzDp{ .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
                             .command_id = 0x04, .fn = &tz_send_data, .user_config = &kWriteMap };
const TzConverter* const kTz[] = { &kTzDp };

constexpr const char* kStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kManualOpts[] = { "Enable", "Disable" };
constexpr const char* kFaultOpts[] = { "Normal", "None", "Fault" };
constexpr const char* kSideOpts[] = { "left", "right" };
constexpr const char* kSashOpts[] = { "Up", "Down" };
constexpr const char* kWindowOpts[] = { "Opened", "Closed", "Pending" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kStates)},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0,
     ExposeCategory::State, 0, 100, 0},
    {"charge_state", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"manual_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kManualOpts)},
    {"fault", ExposeType::Enum, Access::State, nullptr, "Motor Fault", N(kFaultOpts)},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Motor timeout", nullptr, 0, ExposeCategory::State,
     10, 90, 0},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, "Motor side", N(kSideOpts),
     ExposeCategory::Config},
    {"slow_mode", ExposeType::Binary, Access::StateSet, nullptr, "Operate the motor slower and quieter than normal",
     nullptr, 0, ExposeCategory::Config},
    {"fixed_window_sash", ExposeType::Enum, Access::StateSet, nullptr, "Button position", N(kSashOpts)},
    {"window_detection", ExposeType::Enum, Access::State, nullptr, "Window detection status", N(kWindowOpts)},
};
#undef N
constexpr const char* kModels[] = { "5rta89nj" };
constexpr FingerprintPair kFp[] = { {"TS0601", "_TZ3210_emqmwtym"} };
}  // namespace

extern const PreparedDefinition kDefEPJ_ZB{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr, .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EPJ-ZB", .vendor="Nova Digital",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .fingerprints=kFp, .fingerprints_count=sizeof(kFp)/sizeof(kFp[0]),
};

}  // namespace zhc::devices::tuya
