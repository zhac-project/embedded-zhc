// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601 1-gang switch (z2m TS0601_switch_1_gang, legacy
// tuya_switch, non-multiEndpoint): DP1 <-> state (bool, ON = 1).
// READ + WRITE (control via tz_tuya_datapoints / factory::TuyaRw). The write
// encode is host-tested; on-device on/off behaviour is unverified (no hardware).
// z2m-source: tuya.ts #TS0601_switch_1_gang (C5D: genOnOff bind).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::binary(1,"state")};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,1}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE200_ojtqawav","_TZE204_ojtqawav","_TZE204_gbagoilo"};
static constexpr const auto& kExp = ::zhc::shared_tables::kTbl_Expose_f987070a55c7;
}
// z2m configure: reporting.bind(device.getEndpoint(1), ["genOnOff"]).
static constexpr const auto& kZ2mBinds = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;

static constexpr const auto& kWL_kDefTS0601_switch_1g = ::zhc::tuya::z2m_white_labels::kTS0601_switch_1_gang;
extern const PreparedDefinition kDefTS0601_switch_1g{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=3,.model="TS0601_switch_1_gang",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=1,
    .white_labels=kWL_kDefTS0601_switch_1g, .white_labels_count=sizeof(kWL_kDefTS0601_switch_1g)/sizeof(kWL_kDefTS0601_switch_1g[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .bindings=kZ2mBinds,
    .bindings_count=sizeof(kZ2mBinds)/sizeof(kZ2mBinds[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
