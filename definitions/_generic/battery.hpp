// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m battery variants that sit next to fz.battery (kFzBattery, _shared.cpp, which stays as it is: hundreds of
// definitions of every vendor use it). Header-only, as light_configure.hpp: only the Tuya sensors below include it.
//
//   kFzBattery3V1500_2800     fz.battery with meta.battery.voltageToPercentage "3V_1500_2800" (fromZigbee.ts:431-452,
//                             lib/utils.ts:312-316): the device's own batteryPercentageRemaining is NOT used ("usually
//                             incorrect"), `battery` = round(clamp(235 - 370000 / (mV + 1), 0, 100)) from batteryVoltage
//                             x 100 (so a report without a voltage publishes no battery). TS0203, HOBEIAN ZG-102ZA.
//   kFzTuyaTs0201Battery      fzLocal.TS0201_battery (tuya.ts:1912-1927): a message that carries batteryPercentageRemaining
//                             == 200 AND a batteryVoltage under 30 (3.0 V) is dropped whole, otherwise fz.battery.
//                             TS0201 (not `_TZ3000_lqmvrwa2`, which z2m exempts: its own definition keeps kFzBattery).
//   kFzTuyaTs0201Battery3V1500_2800
//                             the same filter in front of the curve above (WSD500A: meta.battery 3V_1500_2800).
//   kFzTuyaTs0201BatteryKeepPercentage
//                             the filter plus m.battery() (IH-K009, modernExtend.ts:393-470): that extend's own fz.battery
//                             runs as well and publishes the percentage / 2 unfiltered, so a dropped message still
//                             publishes `battery` (no `voltage`: m.battery() has voltage: false).
//   kConfigReadBatteryPctVolt reporting.batteryPercentageRemaining / batteryVoltage read the attribute back after their
//                             Configure Reporting (reporting.ts:60-69): genPowerCfg 0x0021, then 0x0020. The first step alone
//                             (count 1, kConfigReadBatteryPctCount) is the percentage-only defs (TS0202_1, SM0202, IH-K009).
//                             Every-endpoint reads, as TS0202.cpp: a failed read does not abort configure.
// z2m-source: converters/fromZigbee.ts battery, lib/utils.ts batteryVoltageToPercentage, devices/tuya.ts fzLocal.TS0201_battery,
//             lib/reporting.ts batteryPercentageRemaining / batteryVoltage.

#include <cmath>
#include <cstdint>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::generic {

// utils.ts batteryVoltageToPercentage(voltage, "3V_1500_2800"): Math.round(Math.min(Math.max(235 - 370000 / (voltage + 1), 0), 100)).
inline std::uint64_t battery_3v_1500_2800(std::uint64_t mv) {
    const double p = 235.0 - 370000.0 / (static_cast<double>(mv) + 1.0);
    return static_cast<std::uint64_t>(std::floor(std::fmin(std::fmax(p, 0.0), 100.0) + 0.5));
}

// fz.battery with voltageToPercentage: voltage (x 100 mV) -> `voltage` and the curve's `battery`; the alarm state as fz_battery
// (bank-1 bits 0..3, bank-2 10..13, bank-3 20..23 -> battery_low). batteryPercentageRemaining is ignored.
inline bool fz_battery_3v_1500_2800(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (const Value* v = msg.payload.find("32"); v && v->type == ValueType::Uint && v->u < 255) {
        Value volt{}; volt.type = ValueType::Uint; volt.u = v->u * 100;
        Value bat{};  bat.type  = ValueType::Uint; bat.u  = battery_3v_1500_2800(volt.u);
        out.put("voltage", volt);
        out.put("battery", bat);
    }
    if (const Value* v = msg.payload.find("62"); v && v->type == ValueType::Uint) {
        const std::uint32_t st = static_cast<std::uint32_t>(v->u);
        Value bl{}; bl.type = ValueType::Bool;
        bl.b = (st & 0x0000000Fu) || (st & 0x00003C00u) || (st & 0x00F00000u);
        out.put("battery_low", bl);
    }
    // Always handled: z2m's converter matches every genPowerCfg report and returns {} for one it ignores (the percentage only), so
    // the frame must not reach the hub's unhandled ring (a Diagnostics entry and a ZCL_RAW event every hour).
    return true;
}

inline constexpr FzConverter kFzBattery3V1500_2800{
    .family = FrameFamily::Zcl, .cluster = "genPowerCfg",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_battery_3v_1500_2800 }, .user_config = nullptr,
};

// What follows the TS0201_battery filter (`user_config` of the three converters below).
struct Ts0201BatteryMode {
    bool curve;             // meta.battery.voltageToPercentage "3V_1500_2800" behind the filter
    bool keep_percentage;   // m.battery() beside the filter: a dropped message still publishes percentage / 2
};
inline constexpr Ts0201BatteryMode kTs0201BatteryPlain{false, false};
inline constexpr Ts0201BatteryMode kTs0201BatteryCurve{true, false};
inline constexpr Ts0201BatteryMode kTs0201BatteryKeepPercentage{false, true};

inline bool fz_tuya_ts0201_battery(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                                   RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* mode = static_cast<const Ts0201BatteryMode*>(self.user_config);
    const Value* pct  = msg.payload.find("33");   // batteryPercentageRemaining
    const Value* volt = msg.payload.find("32");   // batteryVoltage
    // https://github.com/Koenkk/zigbee2mqtt/issues/11470: 100 % (raw 200) with a voltage under 3.0 V is not believed.
    if (pct && pct->type == ValueType::Uint && pct->u == 200 && volt && volt->type == ValueType::Uint && volt->u < 30) {
        // Dropped, but handled: z2m's converter returns undefined for a message it takes (the frame is not "unhandled").
        if (!(mode && mode->keep_percentage)) return true;
        Value bat{}; bat.type = ValueType::Uint; bat.u = 100;
        return out.put("battery", bat);
    }
    return mode && mode->curve ? fz_battery_3v_1500_2800(msg, self, def, ctx, out) : fz_battery(msg, self, def, ctx, out);
}

constexpr FzConverter ts0201_battery_fz(const Ts0201BatteryMode* mode) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = "genPowerCfg",
        .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
        .fn = { .zcl_fn = fz_tuya_ts0201_battery }, .user_config = mode,
    };
}
inline constexpr FzConverter kFzTuyaTs0201Battery               = ts0201_battery_fz(&kTs0201BatteryPlain);
inline constexpr FzConverter kFzTuyaTs0201Battery3V1500_2800    = ts0201_battery_fz(&kTs0201BatteryCurve);
inline constexpr FzConverter kFzTuyaTs0201BatteryKeepPercentage = ts0201_battery_fz(&kTs0201BatteryKeepPercentage);

inline constexpr std::uint8_t kReadBatteryPercentageAttr[] = {0x21, 0x00};
inline constexpr std::uint8_t kReadBatteryVoltageAttr[]    = {0x20, 0x00};
inline constexpr ConfigStep kConfigReadBatteryPctVolt[] = {
    {ConfigStepOp::Read, 0, 0x0001, 0, kStepFlagEveryEndpoint, kReadBatteryPercentageAttr, sizeof(kReadBatteryPercentageAttr), 0, 0},
    {ConfigStepOp::Read, 0, 0x0001, 0, kStepFlagEveryEndpoint, kReadBatteryVoltageAttr, sizeof(kReadBatteryVoltageAttr), 0, 0},
};
inline constexpr std::uint8_t kConfigReadBatteryPctVoltCount = sizeof(kConfigReadBatteryPctVolt) / sizeof(kConfigReadBatteryPctVolt[0]);
inline constexpr std::uint8_t kConfigReadBatteryPctCount = 1;   // the first step of kConfigReadBatteryPctVolt

}  // namespace zhc::generic
