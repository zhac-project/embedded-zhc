// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_thermostat
// Tier 3: Tuya TS0601 thermostats / TRVs on z2m's legacy tuya_thermostat converters (lib/legacy.ts:2377-2481 fz, :5395-5680 tz; meta
// tuyaThermostatPreset / tuyaThermostatSystemMode). One definition for the whole family: z2m's zigbeeModel `kud7u2l` and 20 TS0601 manufacturers,
// among them `_TZE200_cwnjrr72`, `_TZE200_cpmgn2cf` and `_TZE200_xby0s3ta`, which were placeholder definitions that decoded none of it (Task 42).
//   DP2  current_heating_setpoint /10        DP3  local_temperature /10 (read only)
//   DP4  preset {0 away, 1 schedule, 2 manual, 3 comfort, 4 eco, 5 boost, 6 complex} + away_mode (true = away)
//   DP5  fan_mode {0 low, 1 medium, 2 high, 3 auto} (read only, no expose; z2m reads an enum or a value datapoint)
//   DP7  child_lock (bool)                   DP18 window_detection (any wire type, read only: Siterwell-style report; the write is DP104)
//   DP20 valve_detection (bool)
//   DP21 battery (read only; z2m has no expose for it)
//   DP44 local_temperature_calibration /10   DP102 min_temperature   DP103 max_temperature
//   DP104 window_detection (raw [on, temperature, minutes]; the write sends [on] only, as z2m)
//   DP105 boost_time   DP106 system_mode {0 auto, 1 heat, 2 off} + force {0 normal, 1 open, 2 close}
//   DP107 comfort_temperature   DP108 eco_temperature
//   DP109 position + running_state (idle at 0, heat above; read only)   DP110 battery_low (read only)
//   DP111 week {5+2, 6+1, 7}   DP112 workdays_schedule, DP113 holidays_schedule (lib/legacy.ts:2395-2418, :5628-5654; Task 24)
//   DP114 away_preset_temperature   DP115 window_open (read only)   DP116 auto_lock (true = AUTO)   DP117 away_preset_days
// Flat exposes, no climate composite (owner ruling): z2m's 20 expose entries, one of them a 6-key climate composite, are 25 keys. READ + WRITE through factory::TuyaRw. WARNING: the setpoint write controls
// heating; the encode is host-tested against z2m's own converters, the device behaviour is UNVERIFIED (no hardware).
// Not ported (the hub has no object values): `window_detection_params` {temperature, minutes} (published next to window_detection, in no expose), the
// `window_detect` writer ({detect, temperature, minutes}, in no expose) and the `workdays` / `holidays` arrays (the `*_schedule` texts carry them). An
// enum 7 or more on DP4 publishes `away_mode` false (z2m publishes nothing for it; no unit sends one).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
using ::zhc::TuyaDpType;
using ::zhc::tuya::TuyaDpMapEntry;
using ::zhc::tuya::TuyaEnumEntry;
constexpr std::uint16_t kRo = ::zhc::tuya::kTuyaDpFlagDecodeOnly;   // z2m has no converter for the key: decode only, a write is refused
constexpr TuyaEnumEntry kPreset[] = {{0, "away"}, {1, "schedule"}, {2, "manual"}, {3, "comfort"}, {4, "eco"}, {5, "boost"}, {6, "complex"}};
constexpr TuyaEnumEntry kAway[] = {{0, "away"}};   // away_mode: true when the preset is away; a write is enum 0 (true) or 1 (false: the schedule preset)
constexpr TuyaEnumEntry kSystemMode[] = {{0, "auto"}, {1, "heat"}, {2, "off"}};
constexpr TuyaEnumEntry kForce[] = {{0, "normal"}, {1, "open"}, {2, "close"}};
constexpr TuyaEnumEntry kRunning[] = {{0, "idle"}, {1, "heat"}};   // z2m `value ? "heat" : "idle"`: any other value is the last label
constexpr TuyaEnumEntry kWeek[] = {{0, "5+2"}, {1, "6+1"}, {2, "7"}};
constexpr TuyaEnumEntry kFan[] = {{0, "low"}, {1, "medium"}, {2, "high"}, {3, "auto"}};   // legacy fanModes (lib/legacy.ts:310)
struct cfg { static constexpr TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::numeric(2,"current_heating_setpoint",10),
    {3, "local_temperature", TuyaDpType::Numeric, 10, nullptr, 0, kRo},
    ::zhc::tuya::dp::enum_lookup(4,"preset",kPreset,sizeof(kPreset)/sizeof(kPreset[0])),
    {4, "away_mode", TuyaDpType::Enum, 1, kAway, sizeof(kAway)/sizeof(kAway[0]), ::zhc::tuya::kTuyaDpFlagEnumBool},
    {5, "fan_mode", TuyaDpType::Enum, 1, kFan, sizeof(kFan)/sizeof(kFan[0]), kRo},
    ::zhc::tuya::dp::lookup_twin(5,"fan_mode",kFan,sizeof(kFan)/sizeof(kFan[0]),TuyaDpType::Numeric),   // z2m `fanModes[value]` of either wire type
    ::zhc::tuya::dp::binary(7,"child_lock"),
    {18, "window_detection", TuyaDpType::Bool, 1, nullptr, 0, kRo},   // z2m siterwellWindowDetection: `value ? ON : OFF`; the key writes DP104 (first row)
    ::zhc::tuya::dp::binary(20,"valve_detection"),
    {21, "battery", TuyaDpType::Numeric, 1, nullptr, 0, kRo},
    ::zhc::tuya::dp::numeric(44,"local_temperature_calibration",10),
    ::zhc::tuya::dp::numeric(102,"min_temperature",1),
    ::zhc::tuya::dp::numeric(103,"max_temperature",1),
    ::zhc::tuya::dp::window_detection_legacy(104,"window_detection"),
    ::zhc::tuya::dp::numeric(105,"boost_time",1),
    ::zhc::tuya::dp::enum_lookup(106,"system_mode",kSystemMode,sizeof(kSystemMode)/sizeof(kSystemMode[0])),
    ::zhc::tuya::dp::enum_lookup(106,"force",kForce,sizeof(kForce)/sizeof(kForce[0])),
    ::zhc::tuya::dp::numeric(107,"comfort_temperature",1),
    ::zhc::tuya::dp::numeric(108,"eco_temperature",1),
    {109, "position", TuyaDpType::Numeric, 1, nullptr, 0, kRo},
    {109, "running_state", TuyaDpType::Numeric, 1, kRunning, sizeof(kRunning)/sizeof(kRunning[0]),
     static_cast<std::uint16_t>(::zhc::tuya::kTuyaDpFlagNumericLookup | ::zhc::tuya::kTuyaDpFlagLookupFallback | kRo)},
    {110, "battery_low", TuyaDpType::Bool, 1, nullptr, 0, kRo},
    ::zhc::tuya::dp::enum_lookup(111,"week",kWeek,sizeof(kWeek)/sizeof(kWeek[0])),
    ::zhc::tuya::dp::schedule_legacy(112,"workdays_schedule"),
    ::zhc::tuya::dp::schedule_legacy(113,"holidays_schedule"),
    ::zhc::tuya::dp::numeric(114,"away_preset_temperature",1),
    {115, "window_open", TuyaDpType::Bool, 1, nullptr, 0, kRo},
    ::zhc::tuya::dp::binary(116,"auto_lock"),
    ::zhc::tuya::dp::numeric(117,"away_preset_days",1)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"TS0601"};
// z2m's fingerprint list (tuya.ts:11504-11522), sorted.
constexpr const char* kN[]={
    "_TZE200_2atgpdho","_TZE200_4eeyebrt","_TZE200_7fqkphoq","_TZE200_8thwkzxl",
    "_TZE200_8whxpsiw","_TZE200_9sfg7gm0","_TZE200_ckud7u2l","_TZE200_cpmgn2cf",
    "_TZE200_cwnjrr72","_TZE200_do5qy8zo","_TZE200_lpwgshtl","_TZE200_pvvbommb",
    "_TZE200_qjp4ynvi","_TZE200_rk1wojce","_TZE200_rndg81sf","_TZE200_rufdtfyv",
    "_TZE200_xby0s3ta","_TZE200_ywdxldoj","_TZE200_znlqjmih","_TZE284_znlqjmih"};
constexpr const char* kSystemModeWords[]={"heat","auto","off"};
constexpr const char* kPresetWords[]={"schedule","manual","boost","complex","comfort","eco","away"};
constexpr const char* kRunningWords[]={"idle","heat"};
constexpr const char* kForceWords[]={"normal","open","close"};
constexpr const char* kWeekWords[]={"5+2","6+1","7"};
// z2m's exposes in its order, the climate composite listed flat (tuya.ts:11568-11608; descriptions from lib/exposes.ts).
constexpr Expose kExp[]={
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables window detection on the device", nullptr, 0},
    {"window_open", ExposeType::Binary, Access::State, nullptr, "Window open?", nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates if the battery of this device is almost empty", nullptr, 0, ExposeCategory::Diagnostic},
    {"valve_detection", ExposeType::Binary, Access::StateSet, nullptr, "Valve detection", nullptr, 0},
    {"position", ExposeType::Numeric, Access::State, "%", "Position", nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Mode of this device, in the `heat` mode the TS0601 will remain continuously heating, i.e. it does not regulate to the desired temperature. "
     "If you want TRV to properly regulate the temperature you need to use mode `auto` instead setting the desired temperature.",
     kSystemModeWords, sizeof(kSystemModeWords)/sizeof(kSystemModeWords[0])},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -90, 90, 5, 1},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kPresetWords, sizeof(kPresetWords)/sizeof(kPresetWords[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunningWords, sizeof(kRunningWords)/sizeof(kRunningWords[0])},
    {"auto_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable auto lock", nullptr, 0},
    {"away_mode", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable away mode", nullptr, 0},
    {"away_preset_days", ExposeType::Numeric, Access::StateSet, nullptr, "Away preset days", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"boost_time", ExposeType::Numeric, Access::StateSet, "s", "Boost time", nullptr, 0, ExposeCategory::State, 0, 900, 0},
    {"comfort_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Comfort temperature", nullptr, 0, ExposeCategory::State, 0, 30, 0},
    {"eco_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Eco temperature", nullptr, 0, ExposeCategory::State, 0, 35, 0},
    {"force", ExposeType::Enum, Access::StateSet, nullptr, "Force the valve position", kForceWords, sizeof(kForceWords)/sizeof(kForceWords[0])},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Maximum temperature", nullptr, 0, ExposeCategory::State, 16, 70, 0},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Minimum temperature", nullptr, 0, ExposeCategory::State, 1, 15, 0},
    {"away_preset_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Away preset temperature", nullptr, 0, ExposeCategory::Config, -10, 35, 0},
    {"week", ExposeType::Enum, Access::StateSet, nullptr, "Week format user for schedule", kWeekWords, sizeof(kWeekWords)/sizeof(kWeekWords[0])},
    {"workdays_schedule", ExposeType::String, Access::StateSet, nullptr, "Workdays schedule, 6 entries max, example: \"00:20/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C\"", nullptr, 0},
    {"holidays_schedule", ExposeType::String, Access::StateSet, nullptr, "Holidays schedule, 6 entries max, example: \"00:20/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C\"", nullptr, 0}};
}
// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDefTS0601_thermostat[] = { {"kud7u2l", nullptr} };
static constexpr const auto& kWL_kDefTS0601_thermostat = ::zhc::tuya::z2m_white_labels::kTS0601_thermostat;
extern const PreparedDefinition kDefTS0601_thermostat{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),.model="TS0601_thermostat",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL_kDefTS0601_thermostat, .white_labels_count=sizeof(kWL_kDefTS0601_thermostat)/sizeof(kWL_kDefTS0601_thermostat[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .fingerprints=kAnyManu_kDefTS0601_thermostat, .fingerprints_count=sizeof(kAnyManu_kDefTS0601_thermostat)/sizeof(kAnyManu_kDefTS0601_thermostat[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::tuya
