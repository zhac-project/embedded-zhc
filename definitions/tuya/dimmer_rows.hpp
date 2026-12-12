// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_dimmer_3 (:6972-7022), #TS0601_knob_dimmer_switch (:26743-26792).
// Datapoint tables of two Tuya dimmers whose shared table (tables_tuya.hpp, every def includes it) could not grow without a rebuild of every def:
//   kDimmer3Dp: kTbl_TuyaDpMapEntry_ddb652c61db0 (the 5 TS0601_dimmer_3 ids: _TZE200_vm1gyrso, _TZE200_vizxbhco, _TZE204_1v1dxkck, _TZE204_znvwzxkq,
//     _TZE284_znvwzxkq) plus DP101 `backlight_color` (tuya.enum lookup, BacklightColorEnum lib/tuya.ts:1506-1515: red 0 .. warm_white 7).
//   kKnobDimmerDp: kTbl_TuyaDpMapEntry_c5261bc57e18 (the 2 TS0601_knob_dimmer_switch ids) plus DP103 `brightness` scale(0, 254, 0, 1000) and
//     DP107 `color_temp` scale(154, 370, 0, 1000) (read here; the write is tz_knob_color_temp, an offset scale has no float-divisor encode).
#pragma once
#include <cmath>
#include <cstring>
#include <span>
#include <string_view>
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::tuya {
inline constexpr TuyaEnumEntry kBacklightColor[8] = {
    {0, "red"}, {1, "blue"}, {2, "green"}, {3, "white"}, {4, "yellow"}, {5, "magenta"}, {6, "cyan"}, {7, "warm_white"} };
inline constexpr TuyaDpMapEntry kDimmer3Dp[25] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(2, "brightness_l1"),
    ::zhc::tuya::dp::scale_0_254(3, "min_brightness_l1"),
    { 4, "light_type_l1", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]) },
    ::zhc::tuya::dp::lookup_twin(4, "light_type_l1", ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]), ::zhc::TuyaDpType::Numeric),
    ::zhc::tuya::dp::scale_0_254(5, "max_brightness_l1"),
    { 6, "countdown_l1", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 7, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(8, "brightness_l2"),
    ::zhc::tuya::dp::scale_0_254(9, "min_brightness_l2"),
    { 10, "light_type_l2", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]) },
    ::zhc::tuya::dp::lookup_twin(10, "light_type_l2", ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]), ::zhc::TuyaDpType::Numeric),
    ::zhc::tuya::dp::scale_0_254(11, "max_brightness_l2"),
    { 12, "countdown_l2", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 14, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    { 15, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(16, "brightness_l3"),
    ::zhc::tuya::dp::scale_0_254(17, "min_brightness_l3"),
    { 18, "light_type_l3", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]) },
    ::zhc::tuya::dp::lookup_twin(18, "light_type_l3", ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25[0]), ::zhc::TuyaDpType::Numeric),
    ::zhc::tuya::dp::scale_0_254(19, "max_brightness_l3"),
    { 20, "countdown_l3", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 21, "backlight_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d[0]) },
    { 103, "backlight_brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    dp::enum_lookup(101, "backlight_color", kBacklightColor, 8),
};

// z2m valueConverterBasic.scale(154, 370, 0, 1000): the device counts 0..1000, the hub publishes 154..370 mired. Both ways utils.mapNumberRange
// (Math.round, halves up): read 154 + v * 216 / 1000, write (v - 154) * 1000 / 216.
inline bool expand_knob_color_temp(const TuyaDpMapEntry&, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int) return false;
    Value v{}; v.type = ValueType::Int;
    v.i = static_cast<std::int64_t>(std::floor(154.0 + static_cast<double>(raw.i) * 216.0 / 1000.0 + 0.5));
    return out.put("color_temp", v);
}
inline constexpr TuyaDpMapEntry kKnobDimmerDp[13] = {
    { 102, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 121, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 122, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 131, "switch_mode_l1", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6[0]) },
    { 132, "switch_mode_l2", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_80bf7cb645a6[0]) },
    { 105, "adjustment_mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_302f4d607864, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_302f4d607864)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_302f4d607864[0]) },
    { 106, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]) },
    ::zhc::tuya::dp::lookup_twin(106, "power_on_behavior", ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10[0]), ::zhc::TuyaDpType::Numeric),
    { 111, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_b34af3727d17, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_b34af3727d17)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_b34af3727d17[0]) },
    { 112, "action", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_c11bd98961b9, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c11bd98961b9)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_c11bd98961b9[0]) },
    { 141, "mode", ::zhc::TuyaDpType::Enum, 1, ::zhc::shared_tables::kTbl_TuyaEnumEntry_1e8b6f5dd7f5, sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1e8b6f5dd7f5)/sizeof(::zhc::shared_tables::kTbl_TuyaEnumEntry_1e8b6f5dd7f5[0]) },
    dp::scale_0_254(103, "brightness"),
    { 107, nullptr, TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &expand_knob_color_temp, nullptr },
};
inline constexpr TuyaDpMapEntry kKnobColorTempRow[1] = { { 107, "color_temp", TuyaDpType::Numeric, 1, nullptr, 0, 0 } };
inline constexpr TuyaDatapointMap kKnobColorTempMap{ kKnobColorTempRow, 1 };
// `color_temp` write: wire = round((v - 154) * 1000 / 216), the mired value z2m's expose range (154..370) allows kept in range.
inline bool tz_knob_color_temp(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                               RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    double v = 0;
    if      (in.type == ValueType::Int)   v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint)  v = static_cast<double>(in.u);
    else if (in.type == ValueType::Float) v = static_cast<double>(in.f);
    else return false;
    if (v != v) return false;   // NaN
    if (v < 154.0) v = 154.0;
    if (v > 370.0) v = 370.0;
    Value w{}; w.type = ValueType::Int; w.i = static_cast<std::int64_t>(std::floor((v - 154.0) * 1000.0 / 216.0 + 0.5));
    return tz_tuya_datapoints(key, w, self, def, ctx, out, out_size);
}
inline constexpr TzConverter kTzKnobColorTemp{
    .key = "color_temp", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
    .command_id = 0x00, .fn = &tz_knob_color_temp, .user_config = &kKnobColorTempMap };
}  // namespace zhc::tuya
