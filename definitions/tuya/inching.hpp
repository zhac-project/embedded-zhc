// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once
// z2m-source: lib/tuya.ts tuyaOnOff({inchingSwitch}) — tuyaExposes.inchingSwitch(quantity),
//   tuyaTz.inchingSwitch, valueConverter.inchingSwitch.to; cluster addTuyaCommonPrivateCluster.
//
// Tuya inching (auto-off after each turn-on): manuSpecificTuya4 (0xE000) command setInchingSwitch (0xFB) on
// endpoint 1, payload = the ASCII of base64([state, secs_hi, secs_lo]) per endpoint i (state = ENABLE ? 1 : 0, plus
// 2^(i-1) from endpoint 2 on), the way z2m builds it (Buffer.from(<base64 string>)).
//
// Keys (z2m composite inching_control_set, set-only, features inching_control_<i> ENABLE/DISABLE +
// inching_time_<i> 1..65535 s):
//   inching_control_set — the object as z2m takes it (JSON text, C10 object values); an endpoint goes into the
//                         frame only when both its fields are present, as z2m's `to`.
//   inching_control_<i> / inching_time_<i> — the flat features; the sibling comes from the same message
//                         (tz_take) or the kept state, else the write is refused.
// Deviation (W6-T3 ruling M-2): on FZB-1, TS0003_switch_3_gang_with_backlight, TS0003_switch_module_2,
// TS0001_switch_module and TS0004_switch_module_2 z2m omits addTuyaCommonPrivateCluster, so its write fails
// (UNSUPPORTED_CLUSTER) and sends nothing; ZHAC sends the frame z2m's encoder builds.
// The device's inching attribute (0xE000 / 0xD003, base64 text) is not decoded: 0xE000 has no cluster label in
// the library (cluster_names.hpp, a wide header) and z2m never reads it.
#include "zhc/runtime/definition.hpp"
#include "zhc/types.hpp"

namespace zhc::tuya {

bool tz_tuya_inching(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition& def,
                     RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n);

constexpr TzConverter inching_tz(const char* key) {
    return TzConverter{.key = key, .cluster = "manuSpecificTuya4", .cluster_id = 0xE000, .command_id = 0xFB,
                       .fn = &tz_tuya_inching, .user_config = nullptr, .endpoint = 1};
}
inline constexpr TzConverter kTzInchingSet = inching_tz("inching_control_set");
inline constexpr TzConverter kTzInchingControl1 = inching_tz("inching_control_1");
inline constexpr TzConverter kTzInchingTime1 = inching_tz("inching_time_1");
inline constexpr TzConverter kTzInchingControl2 = inching_tz("inching_control_2");
inline constexpr TzConverter kTzInchingTime2 = inching_tz("inching_time_2");
inline constexpr TzConverter kTzInchingControl3 = inching_tz("inching_control_3");
inline constexpr TzConverter kTzInchingTime3 = inching_tz("inching_time_3");
inline constexpr TzConverter kTzInchingControl4 = inching_tz("inching_control_4");
inline constexpr TzConverter kTzInchingTime4 = inching_tz("inching_time_4");

// Binary, values ENABLE / DISABLE in z2m; the writer takes those words or true / false.
constexpr Expose inching_control_expose(const char* name) {
    return Expose{name, ExposeType::Binary, Access::Set, nullptr, "Enable/disable inching function", nullptr, 0,
                  ExposeCategory::Config};
}
constexpr Expose inching_time_expose(const char* name) {
    return Expose{name, ExposeType::Numeric, Access::Set, "seconds", "Delay time for executing a inching action",
                  nullptr, 0, ExposeCategory::Config, 1, 65535, 1};
}

}  // namespace zhc::tuya

// Rows for a definition with `n` gangs (1..4): to-zigbee pointers and exposes.
#define ZHC_TUYA_INCHING_TZ_1 &::zhc::tuya::kTzInchingSet, &::zhc::tuya::kTzInchingControl1, &::zhc::tuya::kTzInchingTime1
#define ZHC_TUYA_INCHING_TZ_2 ZHC_TUYA_INCHING_TZ_1, &::zhc::tuya::kTzInchingControl2, &::zhc::tuya::kTzInchingTime2
#define ZHC_TUYA_INCHING_TZ_3 ZHC_TUYA_INCHING_TZ_2, &::zhc::tuya::kTzInchingControl3, &::zhc::tuya::kTzInchingTime3
#define ZHC_TUYA_INCHING_TZ_4 ZHC_TUYA_INCHING_TZ_3, &::zhc::tuya::kTzInchingControl4, &::zhc::tuya::kTzInchingTime4
#define ZHC_TUYA_INCHING_EXPOSES_1 \
    ::zhc::tuya::inching_control_expose("inching_control_1"), ::zhc::tuya::inching_time_expose("inching_time_1")
#define ZHC_TUYA_INCHING_EXPOSES_2 ZHC_TUYA_INCHING_EXPOSES_1, \
    ::zhc::tuya::inching_control_expose("inching_control_2"), ::zhc::tuya::inching_time_expose("inching_time_2")
#define ZHC_TUYA_INCHING_EXPOSES_3 ZHC_TUYA_INCHING_EXPOSES_2, \
    ::zhc::tuya::inching_control_expose("inching_control_3"), ::zhc::tuya::inching_time_expose("inching_time_3")
#define ZHC_TUYA_INCHING_EXPOSES_4 ZHC_TUYA_INCHING_EXPOSES_3, \
    ::zhc::tuya::inching_control_expose("inching_control_4"), ::zhc::tuya::inching_time_expose("inching_time_4")
