// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_mul9abs3).
#include <cstring>

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_mul9abs3_system_mode_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2d11b8c78597;

static constexpr const auto& kEnum__TZE284_mul9abs3_fan_mode_dp28 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb;

// The shared table (AE-940K, AE-669K, AE-720K) plus DP24: z2m maps `local_temperature` only on AE-720K, `v > 60 ? v / 10 : v` (tuya.ts:25996-26003).
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_mul9abs3[] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_mul9abs3_system_mode_dp2, sizeof(kEnum__TZE284_mul9abs3_system_mode_dp2)/sizeof(kEnum__TZE284_mul9abs3_system_mode_dp2[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::div10_above(24, "local_temperature", 60),
    { 28, "fan_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_mul9abs3_fan_mode_dp28, sizeof(kEnum__TZE284_mul9abs3_fan_mode_dp28)/sizeof(kEnum__TZE284_mul9abs3_fan_mode_dp28[0]) },
    { 40, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_mul9abs3{ kEntries__TZE284_mul9abs3, sizeof(kEntries__TZE284_mul9abs3)/sizeof(kEntries__TZE284_mul9abs3[0]) };
constexpr FzConverter kFzDp__TZE284_mul9abs3{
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
    .user_config       = &kMap__TZE284_mul9abs3,
};
const FzConverter* const kFz__TZE284_mul9abs3[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_mul9abs3,
};
constexpr TzConverter kTzDp__TZE284_mul9abs3{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_mul9abs3,
};
// tuya acmelec_ae720k_state_double_on (z2m toZigbee of this device): String(value).toLowerCase() === "on" -> DP1 true,
// utils.sleep(220), DP1 true again ("AE-720K requires ON twice, similar to pressing ON twice on device"); any other
// value -> DP1 false (W6-H4 fix 1). Ahead of the datapoint writer, which would send DP1 once. z2m only ever gets the
// words; the hub's web UI sends a Bool, so a Bool, the number 1 and the words ON / on all mean on (value_as_bool). A
// value value_as_bool does not read (a word like "toggle", the number 2) stays off, as in z2m: anything but "on" is false.
bool tz_ae720k_state(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                     std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    bool on = false;
    if (!::zhc::tuya::value_as_bool(in, on)) on = false;
    if (ctx.tz_frame == 0 && on) ctx.tz_frames_after = 1;
    else if (ctx.tz_frame != 0 && (!on || ctx.tz_frame != 1)) return false;
    if (ctx.tz_frame == 1) ctx.tz_gap_ms = 220;
    const std::uint8_t f[] = {0x01, 0x00, 0x00, 0x00, 0x01, 1, static_cast<std::uint8_t>(::zhc::TuyaDpType::Bool), 0x00, 0x01,
                              static_cast<std::uint8_t>(on)};
    if (out.size() < sizeof f) return false;
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
constexpr TzConverter kTzState__TZE284_mul9abs3{
    .key = "state", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_ae720k_state, .user_config = nullptr };
const TzConverter* const kTz__TZE284_mul9abs3[] = { &kTzState__TZE284_mul9abs3, &kTzDp__TZE284_mul9abs3 };
constexpr const char* kM__TZE284_mul9abs3[] = { "TS0601" };
constexpr const char* kN__TZE284_mul9abs3[] = { "_TZE284_mul9abs3" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_mul9abs3_1[] = {"cool", "heat", "fan_only", "dry"};
constexpr const char* kAutoOpts__TZE284_mul9abs3_3[] = {"low", "medium", "high", "auto"};
constexpr Expose kAutoExposes__TZE284_mul9abs3[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_mul9abs3_1, 4},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 16, 32, 1},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_mul9abs3_3, 4},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_mul9abs3{
    .zigbee_models=kM__TZE284_mul9abs3,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_mul9abs3,.manufacturer_names_count=1,
    .model="AE-720K",.vendor="ACMELEC",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_mul9abs3,.exposes_count=sizeof(kAutoExposes__TZE284_mul9abs3)/sizeof(kAutoExposes__TZE284_mul9abs3[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_mul9abs3,
    .from_zigbee_count=sizeof(kFz__TZE284_mul9abs3)/sizeof(kFz__TZE284_mul9abs3[0]),
    .to_zigbee=kTz__TZE284_mul9abs3,
    .to_zigbee_count=sizeof(kTz__TZE284_mul9abs3)/sizeof(kTz__TZE284_mul9abs3[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
