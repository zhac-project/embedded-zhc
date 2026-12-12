// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya S-LUX-ZB light sensor (TS0601 / _TZE200_pisltm67, and isltm67 / _TYST11_pisltm67), z2m tuya.ts:7282-7295 with the legacy
// converter fromZigbee.SLUXZB (lib/legacy.ts:4009-4028). Was a "body presence + fall detector" (presence, fall_detected, heart_rate on
// DP1-3, one `state` expose, a genOnOff bind): z2m has no such device for these ids.
//   DP2 illuminance (raw lx), DP4 battery (raw %), DP1 brightness_level {0 low, 1 middle, 2 high}; the legacy converter reads every
//   wire type, so DP1 decodes from an enum (the device's own type) and a value datapoint.
// The expose list says low / middle / high, the words the converter publishes (tuya.ts:7291 lists LOW / MEDIUM / HIGH, which
// the converter never emits). No tuyaBase, so no magic packet; configure binds genBasic only (tuya.ts:7286-7290); toZigbee [].
// z2m-source: tuya.ts #S-LUX-ZB.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kBrightnessLevel = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163;
static constexpr const auto& kBindBasic = ::zhc::shared_tables::kTbl_BindingSpec_1c5e5370145f;
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::numeric(2,"illuminance",1),
    ::zhc::tuya::dp::numeric(4,"battery",1),
    ::zhc::tuya::dp::enum_lookup(1,"brightness_level",kBrightnessLevel,3),
    ::zhc::tuya::dp::lookup_twin(1,"brightness_level",kBrightnessLevel,3,::zhc::TuyaDpType::Numeric)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaOnOff<cfg>;
constexpr const char* kM[]={"TS0601"}; constexpr const char* kN[]={"_TZE200_pisltm67"};
constexpr const char* const kLevels[] = { "low", "middle", "high" };
// z2m: e.battery(), e.illuminance(), e.enum("brightness_level", STATE, ...).
constexpr Expose kExp[] = {
    { "battery",          ExposeType::Numeric, Access::State, "%",  "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0 },
    { "illuminance",      ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0 },
    { "brightness_level", ExposeType::Enum,    Access::State, nullptr, nullptr, kLevels, 3 },
};
}

constexpr FingerprintPair kFp_S_LUX_ZB[] = { {"isltm67", "_TYST11_pisltm67"} };
extern const PreparedDefinition kDef_S_LUX_ZB{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,.model="S-LUX-ZB",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindBasic,.bindings_count=sizeof(kBindBasic)/sizeof(kBindBasic[0]),
    .fingerprints=kFp_S_LUX_ZB, .fingerprints_count=sizeof(kFp_S_LUX_ZB)/sizeof(kFp_S_LUX_ZB[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}
