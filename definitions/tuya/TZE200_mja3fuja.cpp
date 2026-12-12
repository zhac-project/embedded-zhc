// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: _TZE200_mja3fuja "Smart Air Box" air-quality monitor
// (temperature, humidity, VOC, CO2, formaldehyde).
//
// z2m-source: tuya.ts via legacy.fromZigbee.tuya_air_quality (lib/legacy.ts:2052-2097).
// The mja3fuja branch remaps two datapoints: DP22 (tuyaSabFormaldehyd) -> co2,
// DP2 (tuyaSabCO2) -> formaldehyd (z2m's key; the hub said `formaldehyde`). (Its dwcarsat sibling instead maps
// DP2 -> pm25; see TS0601_air_house_keeper.cpp.) DP20 is formaldehyd on every
// manufacturer, DP18 temperature has the legacy sign quirk. The exposes are the
// ones of z2m's TS0601_air_quality_sensor (tuya.ts:4901).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::temperature_legacy_sign(18,"temperature"), // DP18 tuyaSabTemp,     /10, legacy sign quirk
    ::zhc::tuya::dp::numeric(19,"humidity",10),    // DP19 tuyaSabHumidity, /10
    ::zhc::tuya::dp::numeric(21,"voc",1),          // DP21 tuyaSabVOC,      raw
    ::zhc::tuya::dp::numeric(22,"co2",1),          // DP22 mja3fuja remap -> co2
    ::zhc::tuya::dp::numeric(2,"formaldehyd",1),   // DP2  mja3fuja remap -> formaldehyd
    ::zhc::tuya::dp::numeric(20,"formaldehyd",1)}; // DP20 tuyaSahkFormaldehyd, raw
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaOnOff<cfg>;
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE200_mja3fuja"};
static constexpr const auto& kExp = ::zhc::shared_tables::kTbl_Expose_59159283da93;   // temperature, humidity, co2, voc ppb, formaldehyd µg/m³
}
extern const PreparedDefinition kDefTZE200_mja3fuja{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,.model="TS0601_air_quality_sensor",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
