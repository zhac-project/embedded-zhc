// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601 air-quality sensors that decode through z2m's legacy.fromZigbee.tuya_air_quality (lib/legacy.ts:2052-2097) on its DEFAULT
// branch, i.e. every manufacturer NOT special-cased as dwcarsat / mja3fuja / ryfmq5rl. Default mapping:
//   DP18 temperature (the legacy sign quirk: `(v > 0x2000 ? v - 0xffff : v) / 10`)   DP19 humidity /10   DP21 voc (raw)
//   DP2 co2 (raw)   DP22 formaldehyd (raw)   DP20 formaldehyd (raw; tuyaSahkFormaldehyd, every manufacturer)
// One datapoint map, four z2m definitions that differ only in what they expose (the converter decodes the same for all four):
//   TS0601_air_quality_sensor (tuya.ts:4880-4903): temperature, humidity, co2, voc (ppb), formaldehyd (µg/m³);
//   TS0601_temperature_humidity_co2_sensor (:5013): temperature, humidity, co2; TS0601_co2_sensor (:5022): co2;
//   and the remap of `_TZE200_ryfmq5rl` (:4890): DP22 co2, DP2 formaldehyd / 100, DP21 voc / 10, the rest as the default.
// The Smart Air Housekeeper (dwcarsat, blfcpsxz) is TS0601_air_house_keeper.cpp, `_TZE200_mja3fuja` TZE200_mja3fuja.cpp. Devices send only the
// datapoints they support; an unused row never fires. No tuyaBase, no configure.
// z2m-source: tuya.ts #TS0601_air_quality_sensor / #TS0601_temperature_humidity_co2_sensor / #TS0601_co2_sensor.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::temperature_legacy_sign(18,"temperature"),  // DP18 tuyaSabTemp,        /10, legacy sign quirk
    ::zhc::tuya::dp::numeric(19,"humidity",10),     // DP19 tuyaSabHumidity,    /10
    ::zhc::tuya::dp::numeric(21,"voc",1),           // DP21 tuyaSabVOC,         raw
    ::zhc::tuya::dp::numeric(2,"co2",1),            // DP2  tuyaSabCO2,         raw (default)
    ::zhc::tuya::dp::numeric(22,"formaldehyd",1),   // DP22 tuyaSabFormaldehyd, raw (default)
    ::zhc::tuya::dp::numeric(20,"formaldehyd",1)};  // DP20 tuyaSahkFormaldehyd, raw
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
// _TZE200_ryfmq5rl (lib/legacy.ts:2066, :2079-2081, :2087-2089): DP22 co2, DP2 formaldehyd / 100, DP21 voc / 10.
struct cfgRy { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::temperature_legacy_sign(18,"temperature"),  // DP18 tuyaSabTemp,        /10, legacy sign quirk
    ::zhc::tuya::dp::numeric(19,"humidity",10),     // DP19 tuyaSabHumidity,    /10
    ::zhc::tuya::dp::numeric(21,"voc",10),          // DP21 tuyaSabVOC,         /10 on this id
    ::zhc::tuya::dp::numeric(22,"co2",1),           // DP22 remap -> co2
    ::zhc::tuya::dp::numeric(2,"formaldehyd",100),  // DP2  remap -> formaldehyd / 100
    ::zhc::tuya::dp::numeric(20,"formaldehyd",1)};  // DP20 tuyaSahkFormaldehyd, raw
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaOnOff<cfg>;
using FXry=::zhc::tuya::factory::TuyaOnOff<cfgRy>;
constexpr const char* kM[]={"TS0601"};
static constexpr const auto& kExpAq = ::zhc::shared_tables::kTbl_Expose_59159283da93;   // temperature, humidity, co2, voc ppb, formaldehyd µg/m³
constexpr Expose kExpThCo2[] = {
    { "temperature", ExposeType::Numeric, Access::State, "°C",  nullptr, nullptr, 0 },
    { "humidity",    ExposeType::Numeric, Access::State, "%",   nullptr, nullptr, 0 },
    { "co2",         ExposeType::Numeric, Access::State, "ppm", nullptr, nullptr, 0 },
};
constexpr Expose kExpCo2[] = {
    { "co2",         ExposeType::Numeric, Access::State, "ppm", nullptr, nullptr, 0 },
};
// tuya.ts:4881-4889 minus the two remapped ids; yvx5lh6k and c2fmom5z come in both _TZE200 and _TZE204.
constexpr const char* kN[]={
    "_TZE200_8ygsuhe1",
    "_TZE200_c2fmom5z","_TZE204_c2fmom5z",
    "_TZE200_yvx5lh6k","_TZE204_yvx5lh6k"};
constexpr const char* kNRy[]={"_TZE200_ryfmq5rl"};
constexpr const char* kNThCo2[]={"_TZE200_ogkdpgy2","_TZE200_3ejwxpmu","_TZE204_3ejwxpmu"};   // tuya.ts:5013
constexpr const char* kNCo2[]={"_TZE204_ogkdpgy2"};                                           // tuya.ts:5022
}
extern const PreparedDefinition kDefTS0601_air_quality{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),.model="TS0601_air_quality_sensor",
    .vendor="Tuya",.meta=nullptr,.exposes=kExpAq,.exposes_count=sizeof(kExpAq)/sizeof(kExpAq[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
extern const PreparedDefinition kDefTS0601_air_quality_ryfmq5rl{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNRy,.manufacturer_names_count=sizeof(kNRy)/sizeof(kNRy[0]),.model="TS0601_air_quality_sensor",
    .vendor="Tuya",.meta=nullptr,.exposes=kExpAq,.exposes_count=sizeof(kExpAq)/sizeof(kExpAq[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FXry::fz_list,.from_zigbee_count=FXry::fz_count,
    .to_zigbee=FXry::tz_list,.to_zigbee_count=FXry::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
extern const PreparedDefinition kDefTS0601_th_co2_sensor{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNThCo2,.manufacturer_names_count=sizeof(kNThCo2)/sizeof(kNThCo2[0]),.model="TS0601_temperature_humidity_co2_sensor",
    .vendor="Tuya",.meta=nullptr,.exposes=kExpThCo2,.exposes_count=sizeof(kExpThCo2)/sizeof(kExpThCo2[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
extern const PreparedDefinition kDefTS0601_co2_sensor{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNCo2,.manufacturer_names_count=sizeof(kNCo2)/sizeof(kNCo2[0]),.model="TS0601_co2_sensor",
    .vendor="Tuya",.meta=nullptr,.exposes=kExpCo2,.exposes_count=sizeof(kExpCo2)/sizeof(kExpCo2[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
