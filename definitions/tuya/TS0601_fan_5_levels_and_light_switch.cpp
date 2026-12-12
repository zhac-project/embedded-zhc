// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601_fan_5_levels_and_light_switch (z2m v26.115.1 parity).
// Graduated from tuya/generated/Gen__TZE200_lawxy9e2.cpp and
// Gen__TZE204_lawxy9e2.cpp (identical copies).
//
// z2m v26.108.0 (#13151) exposes the device as a fan: DP3 is `speed` (it was
// `fan_speed`), labels "1".."5" over enums 0..4 as upstream's lookup, next to
// the fan's on/off `state` (DP1). DP5 `status_indication` is the light switch,
// DP11 the power-on behaviour {OFF, ON}.
// z2m-source: tuya.ts #TS0601_fan_5_levels_and_light_switch.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kSpeed = ::zhc::shared_tables::kTbl_TuyaEnumEntry_1adda3852562;
static constexpr const auto& kPob = ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845;
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::binary(1, "state"),
        { 3, "speed", ::zhc::TuyaDpType::Enum, 1, kSpeed, 5, ::zhc::tuya::kTuyaDpFlagLookupFallback },   // z2m lookup(..., "5"): an unmapped value reads "5"
        ::zhc::tuya::dp::binary(5, "status_indication"),
        ::zhc::tuya::dp::enum_lookup(11, "power_on_behavior", kPob, 2),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kPobOpts[]   = { "OFF", "ON" };
constexpr Expose kExp[] = {
    {"state",             ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the fan", nullptr, 0},
    {"speed",             ExposeType::Numeric, Access::StateSet, nullptr, "Speed of this fan", nullptr, 0, ExposeCategory::State, 1, 5, 1},   // z2m e.fan().withSpeed(1, 5): the value stays the word "1".."5" the lookup returns
    {"status_indication", ExposeType::Binary, Access::StateSet, nullptr, "Light switch", nullptr, 0},
    {"power_on_behavior", ExposeType::Enum,   Access::StateSet, nullptr, "Fan On Off", kPobOpts, 2},
};
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE200_lawxy9e2", "_TZE204_lawxy9e2" };
static constexpr const auto& kWL = ::zhc::shared_tables::kTbl_WhiteLabel_87f19c66379e;
}  // namespace

extern const PreparedDefinition kDef_TS0601_fan_5_levels_and_light_switch{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="TS0601_fan_5_levels_and_light_switch",.vendor="Tuya",.meta=nullptr,
    .exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL,.white_labels_count=sizeof(kWL)/sizeof(kWL[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };

}  // namespace zhc::devices::tuya
