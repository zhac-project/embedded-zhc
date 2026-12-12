// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #HY08WE
// Tuya HY08WE wall-mount thermostat (TS0601 / _TZE200_znzs7yaw). z2m legacy `hy_thermostat` converters (tuya.ts:15527-15543; lib/legacy.ts:3248-3347 fz,
// :5976-6075 tz; datapoints :708-733). Task 43: this was a "fill in DP map" placeholder (`TS0601__TZE200_znzs7yaw`: state / battery / voltage, no writer).
//   DP125 state (bool, write ON / OFF)     DP126 current_heating_setpoint /10      DP127 local_temperature /10 (read only)
//   DP128 system_mode {0 manual, 1 auto, 2 away}   DP129 child_lock (bool)         DP130 alarm (true when above 0; read only)
//   DP102 heating (bool, read only)         DP103 external_temperature /10 (read only)
//   DP104 away_preset_days   DP105 away_preset_temperature   DP106 / DP107 max_ / min_temperature_protection (bool)
//   DP109 local_temperature_calibration /10 (signed)   DP110 hysteresis /10   DP111 hysteresis_for_protection
//   DP112 / DP113 max_ / min_temperature_for_protection   DP114 / DP115 max_ / min_temperature
//   DP116 sensor_type {internal, external, both}   DP117 power_on_behavior {restore, off, on}   DP118 week {5+2, 6+1, 7}
// OWNER RULING Q9 (HY08WE words follow z2m): the expose list is z2m's four (setpoint 5..30 step 0.5, local_temperature, system_mode [off, auto, heat],
// running_state [idle, heat]) and the converter is z2m's too, and the two do not match: the decode publishes system_mode manual / auto / away, never
// off / heat, and z2m's `hy_thermostat` never publishes `running_state` (DP102 goes to the hidden `heating`; nothing feeds the running_state expose, here
// as in z2m). The exposed word "heat" is in no z2m table: z2m's `{manual: 0, auto: 1, away: 2}[value]` is undefined -> byte 0 = manual, which heats to the
// manual setpoint, so "heat" writes enum 0 (the table lists it after the three real words: it encodes and never decodes). The exposed word "off" would send the
// same byte and keep the heating on, so it is REFUSED (task 43 fix round 1, controller ruling on review I1; the owner can choose "off" -> `state` OFF, DP125, later):
// the unit has no off mode on this datapoint, switch it off with `state`. Any other word is refused too (z2m sends 0).
// Flat exposes, no climate composite (owner ruling). The write controls heating: host-tested against z2m's own converters, the device is UNVERIFIED.
// Not ported (the hub has no object values): the four schedule datapoints DP119-122 (`workdays` / `holidays` arrays and `range`; in no expose).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
namespace zhc::devices::tuya {
namespace {
using ::zhc::TuyaDpType;
using ::zhc::tuya::TuyaDpMapEntry;
using ::zhc::tuya::TuyaEnumEntry;
constexpr std::uint16_t kRo = ::zhc::tuya::kTuyaDpFlagDecodeOnly;   // z2m has no converter for the key: decode only, a write is refused
// DP128 (hyMode). Decode takes the first row with the value; "heat" (an exposed word z2m's table lacks) only encodes: enum 0 (manual). "off" is not here: refused.
constexpr TuyaEnumEntry kMode[] = {{0, "manual"}, {1, "auto"}, {2, "away"}, {0, "heat"}};
constexpr TuyaEnumEntry kSensor[] = {{0, "internal"}, {1, "external"}, {2, "both"}};
constexpr TuyaEnumEntry kPowerOn[] = {{0, "restore"}, {1, "off"}, {2, "on"}};
constexpr TuyaEnumEntry kWeek[] = {{0, "5+2"}, {1, "6+1"}, {2, "7"}};   // legacy thermostatWeekFormat (lib/legacy.ts:275)
struct cfg { static constexpr TuyaDpMapEntry e[]={
    {102, "heating", TuyaDpType::Bool, 1, nullptr, 0, kRo},
    {103, "external_temperature", TuyaDpType::Numeric, 10, nullptr, 0, kRo},
    ::zhc::tuya::dp::numeric(104,"away_preset_days",1),
    ::zhc::tuya::dp::numeric(105,"away_preset_temperature",1),
    ::zhc::tuya::dp::binary(106,"max_temperature_protection"),
    ::zhc::tuya::dp::binary(107,"min_temperature_protection"),
    ::zhc::tuya::dp::numeric(109,"local_temperature_calibration",10),
    ::zhc::tuya::dp::numeric(110,"hysteresis",10),
    ::zhc::tuya::dp::numeric(111,"hysteresis_for_protection",1),
    ::zhc::tuya::dp::numeric(112,"max_temperature_for_protection",1),
    ::zhc::tuya::dp::numeric(113,"min_temperature_for_protection",1),
    ::zhc::tuya::dp::numeric(114,"max_temperature",1),
    ::zhc::tuya::dp::numeric(115,"min_temperature",1),
    ::zhc::tuya::dp::enum_lookup(116,"sensor_type",kSensor,sizeof(kSensor)/sizeof(kSensor[0])),
    ::zhc::tuya::dp::enum_lookup(117,"power_on_behavior",kPowerOn,sizeof(kPowerOn)/sizeof(kPowerOn[0])),
    ::zhc::tuya::dp::enum_lookup(118,"week",kWeek,sizeof(kWeek)/sizeof(kWeek[0])),
    ::zhc::tuya::dp::binary(125,"state"),
    ::zhc::tuya::dp::numeric(126,"current_heating_setpoint",10),
    {127, "local_temperature", TuyaDpType::Numeric, 10, nullptr, 0, kRo},
    ::zhc::tuya::dp::enum_lookup(128,"system_mode",kMode,sizeof(kMode)/sizeof(kMode[0])),
    ::zhc::tuya::dp::binary(129,"child_lock"),
    {130, "alarm", TuyaDpType::Bool, 1, nullptr, 0, kRo}};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE200_znzs7yaw" };
constexpr const char* kSystemModeWords[] = {"off", "auto", "heat"};
constexpr const char* kRunningWords[] = {"idle", "heat"};
// z2m's exposes in its order, the climate composite listed flat (tuya.ts:15534-15540; descriptions from lib/exposes.ts).
constexpr Expose kExp[] = {
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kSystemModeWords, sizeof(kSystemModeWords)/sizeof(kSystemModeWords[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunningWords, sizeof(kRunningWords)/sizeof(kRunningWords[0])},
};
}
extern const PreparedDefinition kDefGen__TZE200_znzs7yaw{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="HY08WE",.vendor="Tuya",
    .meta=nullptr,.exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}
