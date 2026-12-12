// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_z5jz7wpo).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <span>
#include <string_view>
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_z5jz7wpo_power_on_behavior_dp11 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b8cb041a84ba;

static constexpr const auto& kEnum__TZE284_z5jz7wpo_light_mode_dp12 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc;

// z2m tuya.ts:27287-27309. DP2 countdown_hours: read +(seconds / 3600).toFixed(2), write min(43200, round(hours * 3600)) (a value datapoint). DP3 speed (an
// ENUM datapoint 0..4): read (value + 1) * 51 (51 .. 255), write the nearest step: max(0, min(4, round(v / 51) - 1)) as an enum. The rows have no key (the
// decode is an expander); the writes are the two converters below, one-row maps of their own.
bool expand_z5_countdown(const ::zhc::tuya::TuyaDpMapEntry&, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int) return false;
    Value v{}; v.type = ValueType::Float;
    v.f = static_cast<float>(std::floor(static_cast<double>(raw.i) / 3600.0 * 100.0 + 0.5) / 100.0);
    return out.put("countdown_hours", v);
}
bool expand_z5_speed(const ::zhc::tuya::TuyaDpMapEntry&, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Uint || raw.u > 0xFF) return false;   // an enum datapoint (a Uint)
    Value v{}; v.type = ValueType::Int; v.i = static_cast<std::int64_t>(raw.u + 1) * 51;
    return out.put("speed", v);
}
constexpr ::zhc::tuya::TuyaDpMapEntry kZ5Count[1] = { { 2, "countdown_hours", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 } };
constexpr ::zhc::tuya::TuyaDatapointMap kZ5CountMap{ kZ5Count, 1 };
constexpr ::zhc::tuya::TuyaDpMapEntry kZ5Speed[1] = { { 3, "speed", ::zhc::TuyaDpType::Enum, 1, nullptr, 0, 0 } };
constexpr ::zhc::tuya::TuyaDatapointMap kZ5SpeedMap{ kZ5Speed, 1 };
bool tz_z5_number(std::string_view key, const Value& in, double& v) {
    (void)key;
    if      (in.type == ValueType::Int)   v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint)  v = static_cast<double>(in.u);
    else if (in.type == ValueType::Float) v = static_cast<double>(in.f);
    else return false;
    return v == v;   // not NaN
}
bool tz_z5_countdown(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                     std::span<std::uint8_t> out, std::size_t& out_size) {
    double h = 0;
    if (!tz_z5_number(key, in, h)) return false;
    Value w{}; w.type = ValueType::Int;
    w.i = static_cast<std::int64_t>(std::min(43200.0, std::max(0.0, std::floor(h * 3600.0 + 0.5))));
    return ::zhc::tuya::tz_tuya_datapoints(key, w, self, def, ctx, out, out_size);
}
bool tz_z5_speed(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                 std::span<std::uint8_t> out, std::size_t& out_size) {
    double p = 0;
    if (!tz_z5_number(key, in, p)) return false;
    Value w{}; w.type = ValueType::Int;
    w.i = static_cast<std::int64_t>(std::max(0.0, std::min(4.0, std::floor(p / 51.0 + 0.5) - 1.0)));
    return ::zhc::tuya::tz_tuya_datapoints(key, w, self, def, ctx, out, out_size);
}
constexpr TzConverter kTzZ5Countdown{ .key = "countdown_hours", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_z5_countdown, .user_config = &kZ5CountMap };
constexpr TzConverter kTzZ5Speed{ .key = "speed", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_z5_speed, .user_config = &kZ5SpeedMap };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_z5jz7wpo[] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, nullptr, ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &expand_z5_countdown, nullptr },
    { 3, nullptr, ::zhc::TuyaDpType::Enum, 1, nullptr, 0, 0, 0.0f, &expand_z5_speed, nullptr },
    { 11, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_z5jz7wpo_power_on_behavior_dp11, sizeof(kEnum__TZE284_z5jz7wpo_power_on_behavior_dp11)/sizeof(kEnum__TZE284_z5jz7wpo_power_on_behavior_dp11[0]) },
    { 12, "light_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_z5jz7wpo_light_mode_dp12, sizeof(kEnum__TZE284_z5jz7wpo_light_mode_dp12)/sizeof(kEnum__TZE284_z5jz7wpo_light_mode_dp12[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_z5jz7wpo{ kEntries__TZE284_z5jz7wpo, sizeof(kEntries__TZE284_z5jz7wpo)/sizeof(kEntries__TZE284_z5jz7wpo[0]) };
constexpr FzConverter kFzDp__TZE284_z5jz7wpo{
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
    .user_config       = &kMap__TZE284_z5jz7wpo,
};
const FzConverter* const kFz__TZE284_z5jz7wpo[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_z5jz7wpo,
};
constexpr TzConverter kTzDp__TZE284_z5jz7wpo{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_z5jz7wpo,
};
const TzConverter* const kTz__TZE284_z5jz7wpo[] = { &kTzZ5Countdown, &kTzZ5Speed, &kTzDp__TZE284_z5jz7wpo };
constexpr const char* kM__TZE284_z5jz7wpo[] = { "TS0601" };
constexpr const char* kN__TZE284_z5jz7wpo[] = { "_TZE284_z5jz7wpo" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_z5jz7wpo_2[] = {"off", "on", "restore"};
constexpr const char* kAutoOpts__TZE284_z5jz7wpo_4[] = {"none", "relay", "pos"};
constexpr Expose kAutoExposes__TZE284_z5jz7wpo[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"speed", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 254, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_z5jz7wpo_2, 3, ExposeCategory::Config},
    {"countdown_hours", ExposeType::Numeric, Access::StateSet, "h", "Fan ON time in hours (15 min increments)", nullptr, 0, ExposeCategory::State, 25, 1200, 25, 2},   // z2m 0.25 .. 12 h, step 0.25 (hundredths)
    {"light_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_z5jz7wpo_4, 3},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_z5jz7wpo{
    .zigbee_models=kM__TZE284_z5jz7wpo,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_z5jz7wpo,.manufacturer_names_count=1,
    .model="_TZE284_z5jz7wpo",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_z5jz7wpo,.exposes_count=sizeof(kAutoExposes__TZE284_z5jz7wpo)/sizeof(kAutoExposes__TZE284_z5jz7wpo[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_z5jz7wpo,
    .from_zigbee_count=sizeof(kFz__TZE284_z5jz7wpo)/sizeof(kFz__TZE284_z5jz7wpo[0]),
    .to_zigbee=kTz__TZE284_z5jz7wpo,
    .to_zigbee_count=sizeof(kTz__TZE284_z5jz7wpo)/sizeof(kTz__TZE284_z5jz7wpo[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
