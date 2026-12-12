// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601 temperature/humidity sensors, z2m TS0601_temperature_humidity_sensor_1 (tuya.ts:4446-4476), decoded by the
// legacy converter tuya_temperature_humidity_sensor (lib/legacy.ts:3110-3135):
//   DP1 temperature (the legacy sign quirk: `(v > 0x2000 ? v - 0xffff : v) / 10`), DP2 humidity (raw; /10 for _TZE200_bjawzodf and
//   _TZE200_zl1kmjqx, so those two are the second definition below), DP3 battery_level {low, middle, high} and battery_low (`value === 0`),
//   DP4 battery %.
// No tuyaBase and no configure (legacy fromZigbee). z2m lists battery_low / battery_level only for the qyflbnbj ids (tuya.ts:4460-4470) but publishes them
// for all; the hub lists them for every id (the superset).
// z2m-source: tuya.ts #TS0601_temperature_humidity_sensor_1.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kBattLvl_th1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163;
constexpr ::zhc::tuya::TuyaEnumEntry kBattLow_th1[] = { { 0, "low" } };   // battery_low = (DP3 === 0)
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::temperature_legacy_sign(1,"temperature"),     // DP1 /10, legacy sign quirk
    ::zhc::tuya::dp::numeric(2,"humidity",1),                      // DP2 raw
    ::zhc::tuya::dp::enum_lookup(3,"battery_level",kBattLvl_th1,3),// DP3
    { 3, "battery_low", ::zhc::TuyaDpType::Enum, 1, kBattLow_th1, 1, ::zhc::tuya::kTuyaDpFlagEnumBool | ::zhc::tuya::kTuyaDpFlagDecodeOnly },   // DP3 === 0, twin of battery_level: decode only
    ::zhc::tuya::dp::numeric(4,"battery",1)};                      // DP4 %
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
// _TZE200_bjawzodf / _TZE200_zl1kmjqx: humidity / 10.
struct cfgZl { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::temperature_legacy_sign(1,"temperature"),     // DP1 /10, legacy sign quirk
    ::zhc::tuya::dp::numeric(2,"humidity",10),                     // DP2 /10
    ::zhc::tuya::dp::enum_lookup(3,"battery_level",kBattLvl_th1,3),// DP3
    { 3, "battery_low", ::zhc::TuyaDpType::Enum, 1, kBattLow_th1, 1, ::zhc::tuya::kTuyaDpFlagEnumBool | ::zhc::tuya::kTuyaDpFlagDecodeOnly },   // DP3 === 0, twin of battery_level: decode only
    ::zhc::tuya::dp::numeric(4,"battery",1)};                      // DP4 %
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaOnOff<cfg>;
using FXzl=::zhc::tuya::factory::TuyaOnOff<cfgZl>;
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={
    "_TZE200_44af8vyi","_TZE200_qyflbnbj","_TZE204_qyflbnbj","_TZE284_qyflbnbj","_TZE200_bq5c8xfe"};
constexpr const char* kNzl[]={"_TZE200_zl1kmjqx","_TZE200_bjawzodf"};
constexpr const char* const kLmh_th1[] = { "low", "middle", "high" };
// z2m: e.temperature(), e.humidity(), e.battery(), e.battery_low(), e.enum("battery_level", STATE, [low, middle, high]).
constexpr Expose kExp[] = {
    { "temperature",   ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0 },
    { "humidity",      ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0 },
    { "battery",       ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0 },
    { "battery_low",   ExposeType::Binary,  Access::State, nullptr, "Indicates if the battery of this device is almost empty", nullptr, 0, ExposeCategory::Diagnostic },
    { "battery_level", ExposeType::Enum,    Access::State, nullptr, "Battery level state", kLmh_th1, 3 },
};
}
extern const PreparedDefinition kDefTS0601_th_sensor_1{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="TS0601_temperature_humidity_sensor_1",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
extern const PreparedDefinition kDefTS0601_th_sensor_zl{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNzl,.manufacturer_names_count=sizeof(kNzl)/sizeof(kNzl[0]),
    .model="TS0601_temperature_humidity_sensor_1",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FXzl::fz_list,.from_zigbee_count=FXzl::fz_count,
    .to_zigbee=FXzl::tz_list,.to_zigbee_count=FXzl::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
