// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: HOCH DIN-rail energy meter (_TZE200_hkdl5fmv, legacy hoch_din).
// CUSTOM converter: voltage/current/power arrive as PACKED multi-byte buffers
// (e.g. voltage = bytes[0:2] big-endian / 10) that the declarative DP map
// cannot express, so this is a hand-written fz that byte-slices them.
// Core readings — state, voltage, current, power, temperature, energy,
// child_lock, countdown_timer, trip, alarm (DP26), power_on_behavior (DP27), power_l1..3 (DP103), energy_consumed
// (DP113), meter_number (DP114), voltage_rms (DP118), current_average (DP119) — and the packed protection settings (DP109
// leakage + self test, DP110 over / under voltage, DP111 over current, DP112 over temperature): z2m legacy fz `hoch_din`,
// lib/legacy.ts:2718-2829.
//
// WRITE path (z2m `legacy.toZigbee.hoch_din`): the three plain scalar DPs are wired through the generic Tuya-DP writer
// (`tz_tuya_datapoints`, manuSpecificTuya 0xEF00 cmd setData / dataRequest 0x00):
//   state(DP1, bool)  child_lock(DP29, bool)  countdown_timer(DP9, value)
// power_on_behavior (DP27, enum off/on/previous) goes out as command sendData 0x04 like the threshold records
// (`sendDataPointEnum(entity, hochRelayStatus, lookup[value], "sendData")`, lib/legacy.ts:6626): its row is in kRcboRows.
// The momentary command DPs go out as z2m sends them (command sendData 0x04, lib/legacy.ts:6606-6640):
//   trip "clear" -> DP116 bool true (the hub never trips the breaker: "trip" sends nothing, as in z2m)
//   clear_device_data -> DP115 bool true (erases the energy data: only "" / "clear" is taken)
// The 15 `over_*` / `under_*` threshold / trip / alarm keys (z2m `tzLocal.TS0601_rcbo_threshold`,
// tuya.ts:1441-1495) write the packed settings of their datapoint in sendData 0x04, the settings the
// write does not touch from the same message or the kept state (raw_write.cpp). z2m falls back to defaults for a
// setting it has not seen (and so switches a trip OFF); here such a write is refused.
// BEST-EFFORT, not hardware-verified.
// z2m-source: tuya.ts #TS0601_rcbo (tzLocal.TS0601_rcbo_threshold); lib/legacy.ts fromZigbee.hoch_din / toZigbee.hoch_din.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/send_data.hpp"
#include <cctype>
#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

bool fz_hoch_din(std::span<const TuyaDpRecord> dps,
                 const DecodedMessage&,
                 const FzConverter&,
                 const PreparedDefinition&,
                 RuntimeContext& ctx,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    auto be = [](std::span<const std::uint8_t> b) -> std::int64_t {
        std::int64_t v = 0; for (auto x : b) v = (v << 8) | x; return v; };
    auto putF = [&](const char* k, float f) {
        Value v{}; v.type = ValueType::Float; v.f = f; out.put(k, v); any = true; };
    auto putI = [&](const char* k, std::int64_t i) {
        Value v{}; v.type = ValueType::Int; v.i = i; out.put(k, v); any = true; };
    auto putB = [&](const char* k, bool b) {
        Value v{}; v.type = ValueType::Bool; v.b = b; out.put(k, v); any = true; };
    auto putS = [&](const char* k, const char* s) {
        Value v{}; v.type = ValueType::StringRef; v.str = s; out.put(k, v); any = true; };
    for (const auto& r : dps) {
        const auto b = r.value;
        switch (r.dp_id) {
            case 1:   // relay: z2m also publishes trip "clear" with every ON (lib/legacy.ts:2731-2733)
                if (!b.empty()) { const bool on = b[b.size()-1] != 0; putB("state", on); if (on) putS("trip", "clear"); }
                break;
            case 26: {   // hochFaultCode lookup (lib/legacy.ts:2782-2794): a value it does not name publishes nothing
                static constexpr struct { std::int64_t code; const char* text; } kAlarm[] = {
                    {0, "clear"}, {1, "over voltage threshold"}, {2, "under voltage threshold"}, {4, "over current threshold"},
                    {8, "over temperature threshold"}, {10, "over leakage current threshold"}, {16, "trip test"}, {128, "safety lock"} };
                const std::int64_t v = be(b);
                for (const auto& a : kAlarm) if (a.code == v) { putS("alarm", a.text); break; }
                any = true;   // claimed even when the lookup has no word: z2m's `alarm: undefined` publishes nothing, the hub must not show a raw dp_26
                break;
            }
            case 27: any = true; break;   // power_on_behavior: kRcboRows decodes the three words; any other code is claimed here (z2m lookup[value] is undefined), not shown as dp_27
            case 9:   putI("countdown_timer", be(b)); break;                            // DP9
            case 29:  if (!b.empty()) putB("child_lock", b[b.size()-1] != 0); break;    // DP29
            case 101: if (b.size() >= 2) putF("voltage", static_cast<float>((b[1] | (b[0] << 8))) / 10.0f); break;
            case 102: if (b.size() >= 3) putF("current", static_cast<float>((b[2] | (b[1] << 8))) / 1000.0f); break;
            case 103:   // power; the longer records add the phases (z2m: length > 3 / > 6 / > 9; a payload cut short of its record publishes nothing)
                if (b.size() >= 3) putF("power",   static_cast<float>((b[2] | (b[1] << 8))) / 10.0f);
                if (b.size() >= 6)  putF("power_l1", static_cast<float>((b[5] | (b[4] << 8))) / 10.0f);
                if (b.size() >= 9)  putF("power_l2", static_cast<float>((b[8] | (b[7] << 8))) / 10.0f);
                if (b.size() >= 12) putF("power_l3", static_cast<float>((b[11] | (b[10] << 8))) / 10.0f);
                break;
            case 105: putI("temperature", be(b)); break;                                // DP105
            case 113: putF("energy", static_cast<float>(be(b)) / 100.0f); putF("energy_consumed", static_cast<float>(be(b)) / 100.0f); break;   // DP113 /100 kWh
            case 114: {   // hochEquipmentNumberType: the string, trimmed (lib/legacy.ts:2795-2797)
                std::size_t a = 0, e = b.size();
                while (a < e && std::isspace(b[a])) ++a;
                while (e > a && std::isspace(b[e - 1])) --e;
                if (const char* s = ctx.alloc_str(reinterpret_cast<const char*>(b.data()) + a, e - a)) putS("meter_number", s);
                break;
            }
            case 118: if (b.size() >= 2) putF("voltage_rms", static_cast<float>((b[1] | (b[0] << 8))) / 10.0f); break;       // hochHistoricalVoltage
            case 119: if (b.size() >= 3) putF("current_average", static_cast<float>((b[2] | (b[1] << 8))) / 1000.0f); break;  // hochHistoricalCurrent (z2m reads bytes 1-2)
            case 116: if (!b.empty()) putS("trip", b[b.size()-1] != 0 ? "trip" : "clear"); break;   // hochLocking
            default: break;
        }
    }
    return any;
}

constexpr FzConverter kFzHoch{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &fz_hoch_din },
    .user_config       = nullptr,
};

// The packed settings DP109-112 decode through their rows (raw_write.cpp); the same rows route the threshold writes.
// power_on_behavior (DP27 enum, off / on / previous) is read back through its row and written as sendData with them.
static constexpr const auto& kPowerOnBehaviorLut = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;
constexpr ::zhc::tuya::TuyaDpMapEntry kRcboRows[] = {
    ::zhc::tuya::dp::enum_lookup(27, "power_on_behavior", kPowerOnBehaviorLut, 3),   // lib/legacy.ts:2774-2781 fz, :6626 tz (sendData)
    ::zhc::tuya::dp::rcbo_settings(109),   // leakage + self test
    ::zhc::tuya::dp::rcbo_settings(110),   // over / under voltage
    ::zhc::tuya::dp::rcbo_settings(111),   // over current
    ::zhc::tuya::dp::rcbo_settings(112),   // over temperature
};
constexpr ::zhc::tuya::TuyaDatapointMap kRcboMap{ kRcboRows, sizeof(kRcboRows) / sizeof(kRcboRows[0]) };
constexpr FzConverter kFzHochRcbo{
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
    .user_config       = &kRcboMap,
};
const FzConverter* const kFz[]={ &::zhc::tuya::kFzTuyaMcuSyncTime, &kFzHoch, &kFzHochRcbo };

// ── Write path ─────────────────────────────────────────────────────
constexpr ::zhc::tuya::TuyaDpMapEntry kWriteEntries[] = {
    ::zhc::tuya::dp::binary(1, "state"),                 // sendDataPointBool DP1
    ::zhc::tuya::dp::numeric(9, "countdown_timer"),      // sendDataPointValue DP9
    ::zhc::tuya::dp::binary(29, "child_lock"),           // sendDataPointBool DP29
};
constexpr ::zhc::tuya::TuyaDatapointMap kWriteMap{ kWriteEntries,
    sizeof(kWriteEntries) / sizeof(kWriteEntries[0]) };

// manuSpecificTuya (0xEF00) cmd 0x00 setData. key=nullptr → claims any
// key the map lists. Shares the generic encoder with every other
// DP-stream Tuya device.
constexpr TzConverter kTzHoch{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kWriteMap,
};
// Threshold / trip / alarm keys: the packed settings of kRcboMap, command sendData (0x04) like z2m's sendDataPointRaw(..., "sendData").
// A key no row of that map names (state, child_lock, ...) is left to kTzHoch below.
constexpr TzConverter kTzHochRcbo = ::zhc::tuya::send_data_tz(&kRcboMap);

// trip / clear_device_data: a bool true on DP116 / DP115, sendData (lib/legacy.ts:6620-6638).
//   trip: only "clear" sends (z2m sends nothing for "trip": the hub never trips the breaker).
//   clear_device_data: it erases the energy data, so only z2m's one value "" (and the word "clear" the hub shows) sends.
bool tz_hoch_pulse(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                   std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (in.type != ValueType::StringRef || !in.str || out.size() < 10) return false;
    std::uint8_t dp = 0;
    if (key == "trip" && std::strcmp(in.str, "clear") == 0) dp = 116;
    else if (key == "clear_device_data" && (in.str[0] == '\0' || std::strcmp(in.str, "clear") == 0)) dp = 115;
    else return false;
    const std::uint8_t frame[10] = { 0x01, 0x00, 0x04, 0x00, 0x01, dp, 0x01, 0x00, 0x01, 0x01 };   // fc tsn sendData seq dp bool len 1 true
    std::memcpy(out.data(), frame, sizeof frame);
    out_size = sizeof frame;
    return true;
}
constexpr TzConverter kTzHochTrip{ .key = "trip", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x04,
                                   .fn = &tz_hoch_pulse, .user_config = nullptr };
constexpr TzConverter kTzHochClear{ .key = "clear_device_data", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x04,
                                    .fn = &tz_hoch_pulse, .user_config = nullptr };
const TzConverter* const kTz[] = { &kTzHochTrip, &kTzHochClear, &kTzHochRcbo, &kTzHoch };

// Exposes: what the definition decodes or writes, with the protection settings (tuya.ts:16901-17015; `under_voltage_threshold` goes down to 50 V:
// z2m's minimum is 100 V except for _TZE200_hkdl5fmv, which has been seen reporting 50, so the hub keeps the lower one).
constexpr const char* kTripVals[]  = { "trip", "clear" };
constexpr const char* kClearVals[] = { "clear" };
constexpr const char* kTestVals[]  = { "test", "clear" };
constexpr const char* kPowerOnVals[] = { "off", "on", "previous" };
constexpr Expose kExposes[] = {
    // What the definition already decoded and wrote (tuya.ts:16903-16920).
    { "state", ExposeType::Binary, Access::StateSet, nullptr, "State", nullptr, 0 },
    { "child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Child lock", nullptr, 0 },
    { "countdown_timer", ExposeType::Numeric, Access::StateSet, "s", "Countdown timer", nullptr, 0, ExposeCategory::State, 0, 86400 },
    { "voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0 },
    { "current", ExposeType::Numeric, Access::State, "A", "Current", nullptr, 0 },
    { "power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0 },
    { "energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0 },
    { "temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0 },
    // The read side Task 36 added (tuya.ts:16903-16925; lib/legacy.ts:2718-2829).
    { "meter_number", ExposeType::String, Access::State, nullptr, "Meter number", nullptr, 0 },
    { "alarm", ExposeType::String, Access::State, nullptr, "Alarm text", nullptr, 0 },
    { "power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Power on behavior", kPowerOnVals, 3 },
    { "voltage_rms", ExposeType::Numeric, Access::State, "V", "Voltage RMS", nullptr, 0 },
    { "current_average", ExposeType::Numeric, Access::State, "A", "Current average", nullptr, 0 },
    { "power_l1", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power on phase 1", nullptr, 0 },
    { "power_l2", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power on phase 2", nullptr, 0 },
    { "power_l3", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power on phase 3", nullptr, 0 },
    { "energy_consumed", ExposeType::Numeric, Access::State, "kWh", "Consumed energy", nullptr, 0 },
    { "trip", ExposeType::Enum, Access::StateSet, nullptr, "Trip", kTripVals, 2 },
    { "clear_device_data", ExposeType::Enum, Access::Set, nullptr, "Clear device data", kClearVals, 1 },
    { "self_test_auto_days",  ExposeType::Numeric, Access::State, "d", "Days between automatic self tests", nullptr, 0 },
    { "self_test_auto_hours", ExposeType::Numeric, Access::State, "h", "Hour of the day at which the automatic self test runs", nullptr, 0 },
    { "self_test_auto", ExposeType::Binary, Access::State, nullptr, "Automatic self test enabled", nullptr, 0 },
    { "self_test", ExposeType::Enum, Access::State, nullptr, "Self test running", kTestVals, 2 },
    { "over_temperature_threshold", ExposeType::Numeric, Access::StateSet, "°C", "Over temperature threshold", nullptr, 0, ExposeCategory::Config, 30, 100, 1 },
    { "over_temperature_trip",  ExposeType::Binary, Access::StateSet, nullptr, "Trip on over temperature", nullptr, 0, ExposeCategory::Config },
    { "over_temperature_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Alarm on over temperature", nullptr, 0, ExposeCategory::Config },
    { "over_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Over voltage threshold", nullptr, 0, ExposeCategory::Config, 200, 300, 1 },
    { "over_voltage_trip",  ExposeType::Binary, Access::StateSet, nullptr, "Trip on over voltage", nullptr, 0, ExposeCategory::Config },
    { "over_voltage_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Alarm on over voltage", nullptr, 0, ExposeCategory::Config },
    { "under_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Under voltage threshold", nullptr, 0, ExposeCategory::Config, 50, 215, 1 },
    { "under_voltage_trip",  ExposeType::Binary, Access::StateSet, nullptr, "Trip on under voltage", nullptr, 0, ExposeCategory::Config },
    { "under_voltage_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Alarm on under voltage", nullptr, 0, ExposeCategory::Config },
    { "over_current_threshold", ExposeType::Numeric, Access::StateSet, "A", "Over current threshold", nullptr, 0, ExposeCategory::Config, 1, 100, 1 },
    { "over_current_trip",  ExposeType::Binary, Access::StateSet, nullptr, "Trip on over current", nullptr, 0, ExposeCategory::Config },
    { "over_current_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Alarm on over current", nullptr, 0, ExposeCategory::Config },
    { "over_leakage_current_threshold", ExposeType::Numeric, Access::StateSet, "mA", "Over leakage current threshold", nullptr, 0, ExposeCategory::Config, 10, 100, 1 },
    { "over_leakage_current_trip",  ExposeType::Binary, Access::StateSet, nullptr, "Trip on over leakage current", nullptr, 0, ExposeCategory::Config },
    { "over_leakage_current_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Alarm on over leakage current", nullptr, 0, ExposeCategory::Config },
};

constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE200_hkdl5fmv", "_TZE284_hkdl5fmv"};
}  // namespace
static constexpr const auto& kWL_kDefHochDin = ::zhc::tuya::z2m_white_labels::kTS0601_rcbo;
extern const PreparedDefinition kDefHochDin{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),.model="TS0601_rcbo",
    .vendor="Tuya",.meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWL_kDefHochDin, .white_labels_count=sizeof(kWL_kDefHochDin)/sizeof(kWL_kDefHochDin[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
