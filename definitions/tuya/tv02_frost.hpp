// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m tuya.valueConverter.TV02FrostProtection (TV02 family, DP 10): the device reports a bool datapoint (published
// as is, a plain Bool row in the definition's map); ON writes DP 10 bool true, OFF writes DP 2 enum 1 (manual mode)
// — z2m leaves frost protection by switching the preset. Takes every Bool form the hub stores (true / false, 1 / 0,
// "1" / "0", "true" / "false", "on" / "off" any case); anything else is refused (W6-T7c2 fix round 1, review I-1).
// z2m valueConverter.TV02SystemMode (lib/tuya.ts:2863-2883, DP 107): system_mode "off" / heating_stop ON write DP 107 bool true, anything else
// DP 2 enum 1 (manual): "heat" is not DP 107 false, it takes the thermostat out of its stop by switching the preset (Task 12 review M2, Task 31).
// The hub offers system_mode [off, heat] (tuya.ts:11967), so another word is refused here; heating_stop takes every Bool form (value_as_bool).
// Header-only; the TV02 definitions' datapoint writer uses tz_tv02_datapoints as its fn.
// z2m-source: lib/tuya.ts valueConverter.TV02FrostProtection / valueConverter.TV02SystemMode

#include <cctype>
#include <string_view>
#include "definitions/tuya/_shared.hpp"

namespace zhc::tuya {

inline constexpr TuyaEnumEntry kTv02Manual[] = { { 1, "manual" } };
inline constexpr TuyaDpMapEntry kTv02FrostOnRow[] = {
    { 10, "frost_protection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 } };
inline constexpr TuyaDpMapEntry kTv02FrostOffRow[] = {
    { 2, "frost_protection", ::zhc::TuyaDpType::Enum, 1, kTv02Manual, 1 } };
inline constexpr TuyaDatapointMap kTv02FrostOn{ kTv02FrostOnRow, 1 };
inline constexpr TuyaDatapointMap kTv02FrostOff{ kTv02FrostOffRow, 1 };

// The definition's wildcard datapoint writer with frost_protection taken here: an input that is no Bool form is
// refused, not passed on to the map's bool row (which would read 2 as true).
inline bool tz_tv02_datapoints(std::string_view key, const Value& input, const TzConverter& self,
                               const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out,
                               std::size_t& out_size) {
    out_size = 0;
    if (key == "system_mode" || key == "heating_stop") {
        bool stop = false;   // the heating is stopped: DP 107 true; else the preset goes to manual
        if (key == "system_mode") {
            if (input.type != ValueType::StringRef || !input.str) return false;
            const std::string_view w = input.str;
            if (w == "off") stop = true;
            else if (w != "heat") return false;
        } else if (!value_as_bool(input, stop)) {
            return false;
        }
        if (out.size() < 10) return false;
        out[0] = 0x01; out[1] = 0x00; out[2] = 0x00; out[3] = 0x00; out[4] = 0x01;   // as tz_tuya_datapoints: setData, tuya seq 1
        out[5] = stop ? 107 : 2;
        out[6] = static_cast<std::uint8_t>(stop ? TuyaDpType::Bool : TuyaDpType::Enum);
        out[7] = 0x00; out[8] = 0x01;
        out[9] = 1;
        out_size = 10;
        return true;
    }
    if (key != "frost_protection") return tz_tuya_datapoints(key, input, self, def, ctx, out, out_size);
    int on = -1;
    if (input.type == ValueType::Bool) on = input.b ? 1 : 0;
    else if (input.type == ValueType::Uint && input.u <= 1) on = static_cast<int>(input.u);
    else if (input.type == ValueType::Int && (input.i == 0 || input.i == 1)) on = static_cast<int>(input.i);
    else if (input.type == ValueType::StringRef && input.str) {
        const std::string_view w = input.str;
        auto is = [&](std::string_view a) {
            if (a.size() != w.size()) return false;
            for (std::size_t i = 0; i < a.size(); ++i)   // `a` is lower case
                if (std::tolower(static_cast<unsigned char>(w[i])) != a[i]) return false;
            return true;
        };
        if (is("on") || is("true") || is("1")) on = 1;
        else if (is("off") || is("false") || is("0")) on = 0;
    }
    if (on < 0) return false;
    TzConverter inner = self;
    Value v{};
    if (on) {
        inner.user_config = &kTv02FrostOn;
        v.type = ValueType::Bool;
        v.b = true;
    } else {
        inner.user_config = &kTv02FrostOff;
        v.type = ValueType::StringRef;
        v.str = "manual";
    }
    return tz_tuya_datapoints(key, v, inner, def, ctx, out, out_size);
}


// _TZE200_mudxchsu (z2m tv02Preset, lib/tuya.ts:2593-2608, z2m#20486): the preset "holiday" is written as enum 2, every other TV02 id writes enum 3 (the shared table's
// first holiday row). Every other key and word goes to tz_tv02_datapoints.
inline bool tz_tv02_mudxchsu_datapoints(std::string_view key, const Value& input, const TzConverter& self,
                                        const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out,
                                        std::size_t& out_size) {
    if (key == "preset" && input.type == ValueType::StringRef && input.str && std::string_view(input.str) == "holiday") {
        out_size = 0;
        if (out.size() < 10) return false;
        out[0] = 0x01; out[1] = 0x00; out[2] = 0x00; out[3] = 0x00; out[4] = 0x01;
        out[5] = 2; out[6] = static_cast<std::uint8_t>(TuyaDpType::Enum); out[7] = 0x00; out[8] = 0x01; out[9] = 2;
        out_size = 10;
        return true;
    }
    return tz_tv02_datapoints(key, input, self, def, ctx, out, out_size);
}

}  // namespace zhc::tuya
