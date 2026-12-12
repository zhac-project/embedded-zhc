// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #X5H-GB-B
// Tier 3: X5H-GB-B wall thermostat for floor heating (TS0601 / _TZE200_2ekuz3dz; white labels Beok TGR85-ZB, AVATTO ZWT-100-16A). z2m legacy `x5h_thermostat`
// converters (tuya.ts:15862-15920; lib/legacy.ts:1554-1666 fz, :4210-4350 tz; datapoints :962-980). Task 43: this was a 3-row stub (`TS0601_floor_ctrl`: a
// switch-like `state`, a temperature, the setpoint and, since Task 23, the schedule).
//   DP1  system_mode {off, heat} (bool)      DP2  preset {manual, program}          DP3  running_state {idle, heat} (bool, read only)
//   DP7  sound (bool)    DP10 frost_protection (bool)    DP16 current_heating_setpoint /10    DP19 upper_temp (value)
//   DP24 local_temperature /10 (read only; z2m's sign rule below)    DP27 local_temperature_calibration /10 (signed)    DP30 schedule (Task 23)
//   DP31 week {5+2, 6+1, 7}    DP39 factory_reset (bool)    DP40 child_lock (bool)    DP43 sensor {internal, external, both}
//   DP101 deadzone_temperature /10    DP102 heating_temp_limit    DP103 output_reverse (published, in no expose; read only)    DP104 brightness_state
// Writes z2m refuses are refused here: setpoint 5..60, calibration -9.9..9.9, heating_temp_limit 5..60, deadzone 0.5..9.5, upper_temp 35..95 (lib/legacy.ts:
// 4235-4290 throw), a word outside a table (z2m throws for preset / sensor / brightness_state; for week it would send enum 0) and `system_mode` "auto" (z2m sends
// false for it: only "off" / "heat" are exposed). `upper_temp` is two frames, as z2m: DP19, then 500 ms later the setpoint again (DP16 = Math.round(kept * 10)),
// the kept setpoint being the one the hub holds (the last DP16 report); the second frame goes only when the first one went, and with NO setpoint held there is
// no second frame (z2m would set the device to its default 20 degrees: task 43 fix round 1, review M2).
// Deviations (the visible state is the same): DP104 values above 3 publish nothing (z2m re-publishes the last brightness it saw, which the hub already holds;
// after "off" it shows "low", a quirk not ported); DP39 `factory_reset` ON is not turned back to OFF after 60 s (z2m's setTimeout; the hub has no timer
// hook for a published key: the switch stays ON, and writing ON again resets the thermostat again; OWNER HARDWARE CHECK LIST). Flat exposes, no climate composite (owner ruling). The write controls floor heating: the encode is host-tested
// against z2m's own converters, the device behaviour is UNVERIFIED (no hardware).
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "definitions/_generic/zcl_extend.hpp"   // float_as_decimal
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/raw_write.hpp"
namespace zhc::devices::tuya {
namespace {
using ::zhc::TuyaDpType;
using ::zhc::tuya::TuyaDpMapEntry;
using ::zhc::tuya::TuyaEnumEntry;
constexpr std::uint16_t kRo = ::zhc::tuya::kTuyaDpFlagDecodeOnly;   // z2m has no converter for the key: decode only, a write is refused
constexpr TuyaEnumEntry kSystemMode[] = {{0, "off"}, {1, "heat"}};
constexpr TuyaEnumEntry kRunning[] = {{0, "idle"}, {1, "heat"}};
constexpr TuyaEnumEntry kPreset[] = {{0, "manual"}, {1, "program"}};
constexpr TuyaEnumEntry kWeek[] = {{0, "5+2"}, {1, "6+1"}, {2, "7"}};   // legacy thermostatWeekFormat (lib/legacy.ts:275)
constexpr TuyaEnumEntry kSensor[] = {{0, "internal"}, {1, "external"}, {2, "both"}};
constexpr TuyaEnumEntry kBrightness[] = {{0, "off"}, {1, "low"}, {2, "medium"}, {3, "high"}};

// z2m x5hCurrentTemp: `value & (1 << 15) ? value - (1 << 16) + 1 : value`, / 10 (lib/legacy.ts:1638-1641). Not the two's complement the datapoint looks like:
// 0xFFFF reads 0.0, 0x8000 -3276.7. A value datapoint only.
bool expand_x5h_temperature(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int || !e.out_key) return false;
    const std::int64_t t = (raw.i & 0x8000) ? raw.i - 65536 + 1 : raw.i;
    Value v{}; v.type = ValueType::Float; v.f = static_cast<float>(t) / 10.0f;
    out.put(e.out_key, v);
    return true;
}

struct cfg { static constexpr TuyaDpMapEntry e[]={
    {1, "system_mode", TuyaDpType::Bool, 1, kSystemMode, sizeof(kSystemMode)/sizeof(kSystemMode[0]), ::zhc::tuya::kTuyaDpFlagBoolEnum},
    ::zhc::tuya::dp::enum_lookup(2,"preset",kPreset,sizeof(kPreset)/sizeof(kPreset[0])),
    {3, "running_state", TuyaDpType::Bool, 1, kRunning, sizeof(kRunning)/sizeof(kRunning[0]),
     static_cast<std::uint16_t>(::zhc::tuya::kTuyaDpFlagBoolEnum | kRo)},
    ::zhc::tuya::dp::binary(7,"sound"),
    ::zhc::tuya::dp::binary(10,"frost_protection"),
    ::zhc::tuya::dp::numeric(16,"current_heating_setpoint",10),
    ::zhc::tuya::dp::numeric(19,"upper_temp",1),
    {24, "local_temperature", TuyaDpType::Numeric, 10, nullptr, 0, kRo, 0.0f, &expand_x5h_temperature, nullptr},
    ::zhc::tuya::dp::numeric(27,"local_temperature_calibration",10),
    ::zhc::tuya::dp::schedule_x5h(30,"schedule"),   // x5hWeeklyProcedure (legacy.ts:1608-1626): eight periods, written whole
    ::zhc::tuya::dp::enum_lookup(31,"week",kWeek,sizeof(kWeek)/sizeof(kWeek[0])),
    ::zhc::tuya::dp::binary(39,"factory_reset"),
    ::zhc::tuya::dp::binary(40,"child_lock"),
    ::zhc::tuya::dp::enum_lookup(43,"sensor",kSensor,sizeof(kSensor)/sizeof(kSensor[0])),
    ::zhc::tuya::dp::numeric(101,"deadzone_temperature",10),
    ::zhc::tuya::dp::numeric(102,"heating_temp_limit",1),
    {103, "output_reverse", TuyaDpType::Numeric, 1, nullptr, 0, kRo},
    ::zhc::tuya::dp::enum_lookup(104,"brightness_state",kBrightness,sizeof(kBrightness)/sizeof(kBrightness[0]))};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;

// x5h_thermostat toZigbee (lib/legacy.ts:4235-4290): the one converter of the definition. The five numeric keys z2m range-checks (a value outside throws; here it
// is refused, and no other converter takes the key) and `upper_temp`'s second frame are its own; every other key, and every checked value in range, goes to the
// generic Tuya datapoint writer on the same map.
struct Limit { const char* key; double lo, hi; };
constexpr Limit kLimits[] = {{"current_heating_setpoint", 5, 60}, {"local_temperature_calibration", -9.9, 9.9}, {"heating_temp_limit", 5, 60},
                             {"deadzone_temperature", 0.5, 9.5}, {"upper_temp", 35, 95}};
bool number_of(const Value& v, double& out) {
    if      (v.type == ValueType::Uint)  out = static_cast<double>(v.u);
    else if (v.type == ValueType::Int)   out = static_cast<double>(v.i);
    else if (v.type == ValueType::Float) out = ::zhc::generic::float_as_decimal(v.f);   // -9.9f is -9.9, as typed
    else return false;
    return out == out;   // not NaN
}
// The setpoint the hub holds (the last DP16 report): z2m's `globalStore.getValue(entity, "currentHeatingSetpoint", 20)` without its default 20 (review M2: a unit
// the hub has not heard a setpoint from would be set to 20 degrees by a write of `upper_temp`). False when none is held or the text is no number.
bool kept_setpoint(const RuntimeContext& ctx, double& out) {
    char b[48];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, "current_heating_setpoint", b, sizeof b)) return false;
    b[sizeof b - 1] = '\0';
    char* end = nullptr;
    out = std::strtod(b, &end);
    return end != b && out == out;
}
bool tz_x5h(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const Limit* lim = nullptr;
    for (const Limit& l : kLimits) if (key == l.key) lim = &l;
    double v = 0;
    if (lim && (!number_of(in, v) || !(v >= lim->lo && v <= lim->hi))) return false;   // z2m throws
    if (key == "upper_temp" && ctx.tz_frame != 0) {
        if (ctx.tz_frame != 1) return false;
        ctx.tz_gap_ms = 500;   // z2m: await utils.sleep(500), then the cached setpoint again
        std::uint8_t b[4];
        double sp = 0;
        if (out.size() < 13 || !kept_setpoint(ctx, sp) || !::zhc::tuya::legacy_dp_value_bytes(std::floor(sp * 10 + 0.5), b)) return false;
        const std::uint8_t f[] = {0x01, 0x00, 0x00, 0x00, 0x01, 16, static_cast<std::uint8_t>(TuyaDpType::Numeric), 0x00, 0x04, b[0], b[1], b[2], b[3]};
        std::memcpy(out.data(), f, sizeof f);
        n = sizeof f;
        return true;
    }
    double held = 0;
    if (key == "upper_temp" && kept_setpoint(ctx, held)) ctx.tz_frames_after = 1;   // no setpoint held: DP19 alone
    return ::zhc::tuya::tz_tuya_datapoints(key, in, *FX::tz_list[0], def, ctx, out, n);
}
constexpr TzConverter kTzX5h{
    .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_x5h, .user_config = nullptr };
const TzConverter* const kTz[] = { &kTzX5h };

constexpr const char* kM[]={"TS0601"}; constexpr const char* kN[]={"_TZE200_2ekuz3dz"};
constexpr const char* kSystemModeWords[] = {"off", "heat"};
constexpr const char* kRunningWords[] = {"idle", "heat"};
constexpr const char* kPresetWords[] = {"manual", "program"};
constexpr const char* kSensorWords[] = {"internal", "external", "both"};
constexpr const char* kWeekWords[] = {"5+2", "6+1", "7"};
constexpr const char* kBrightnessWords[] = {"off", "low", "medium", "high"};
// z2m's exposes in its order, the climate composite listed flat (tuya.ts:15872-15913; descriptions from lib/exposes.ts).
constexpr Expose kExp[] = {
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 600, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -99, 99, 1, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kSystemModeWords, sizeof(kSystemModeWords)/sizeof(kSystemModeWords[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunningWords, sizeof(kRunningWords)/sizeof(kRunningWords[0])},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kPresetWords, sizeof(kPresetWords)/sizeof(kPresetWords[0])},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kSensorWords, sizeof(kSensorWords)/sizeof(kSensorWords[0]), ExposeCategory::Config},
    {"schedule", ExposeType::String, Access::StateSet, nullptr,
     "There are 8 periods in the schedule in total. 6 for workdays and 2 for holidays. It should be set in the following format for each of the periods: "
     "`hours:minutes/temperature`. All periods should be set at once and delimited by the space symbol. "
     "For example: `06:00/20.5 08:00/15 11:30/15 13:30/15 17:00/22 22:00/15 06:00/20 22:00/15`. "
     "The thermostat doesn't report the schedule by itself even if you change it manually from device", nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"week", ExposeType::Enum, Access::StateSet, nullptr, "Week format user for schedule", kWeekWords, sizeof(kWeekWords)/sizeof(kWeekWords[0])},
    {"brightness_state", ExposeType::Enum, Access::StateSet, nullptr, "Screen brightness", kBrightnessWords, sizeof(kBrightnessWords)/sizeof(kBrightnessWords[0])},
    {"sound", ExposeType::Binary, Access::StateSet, nullptr, "Switches beep sound when interacting with thermostat", nullptr, 0},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, "Antifreeze function", nullptr, 0},
    {"factory_reset", ExposeType::Binary, Access::StateSet, nullptr, "Resets all settings to default. Doesn't unpair device.", nullptr, 0},
    {"heating_temp_limit", ExposeType::Numeric, Access::StateSet, "°C", "Heating temperature limit", nullptr, 0, ExposeCategory::State, 5, 60, 1},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "The delta between local_temperature and current_heating_setpoint to trigger Heat", nullptr, 0,
     ExposeCategory::State, 5, 95, 5, 1},
    {"upper_temp", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 35, 95, 1},
};
}  // namespace

constexpr WhiteLabel kWhiteLabels_TZE200_floor_ctrl[] = {
    {"Beok","TGR85-ZB"},
    {"AVATTO","ZWT-100-16A"},
};
extern const PreparedDefinition kDefTZE200_floor_ctrl{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,.model="X5H-GB-B",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWhiteLabels_TZE200_floor_ctrl, .white_labels_count=sizeof(kWhiteLabels_TZE200_floor_ctrl)/sizeof(kWhiteLabels_TZE200_floor_ctrl[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}
