// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya ZPIR-10 Treatlife human presence sensor (TS0601 / _TZE200_ppuj1vem), z2m tuya.ts:24522-24535 (tuyaBase({dp: true})).
// Was an HCHO + CO2 combo (formaldehyde, co2, temperature, humidity on DP2 / 3 / 18 / 19, a `state` expose, a genOnOff bind) that
// z2m has no such device for. z2m: DP1 occupancy (trueFalse0: `value === 0`), DP4 battery (raw), DP101 illuminance (raw); exposes
// occupancy, battery, illuminance; binds nothing; the magic packet at configure.
// z2m-source: tuya.ts #ZPIR-10.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
namespace zhc::devices::tuya {
namespace {
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::binary_inv(1,"occupancy"),
    ::zhc::tuya::dp::numeric(4,"battery",1),
    ::zhc::tuya::dp::numeric(101,"illuminance",1)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"TS0601"}; constexpr const char* kN[]={"_TZE200_ppuj1vem"};
// z2m: e.occupancy(), e.battery(), e.illuminance().
constexpr Expose kExp[] = {
    { "occupancy",   ExposeType::Binary,  Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0 },
    { "battery",     ExposeType::Numeric, Access::State, "%",  "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0 },
    { "illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0 },
};
}

extern const PreparedDefinition kDef_ZPIR_10{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,.model="ZPIR-10",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
};
}
