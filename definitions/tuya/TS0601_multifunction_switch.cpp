// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601 multifunction 1-gang touch panel switch _TZE284_7e6v8u9f (z2m v26.76.0 parity).
// OMITTED: DP19 "inching" (z2m inchingSwitch2 — packed converter, a composite expose: no mechanism for it here).
// Access round 2026-12-14: DP103 on_color / DP104 off_color (z2m enum lookups, written as enum datapoints) and the exposes of z2m's list.
// z2m-source: tuya.ts #TS0601_multifunction_switch
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; z2m also lists inching, which no datapoint here decodes (not exposed).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kPob = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;
static constexpr const auto& kInd = ::zhc::shared_tables::kTbl_TuyaEnumEntry_42b386f73abc;
constexpr ::zhc::tuya::TuyaEnumEntry kColor[] = {{0,"red"},{1,"blue"},{2,"green"},{3,"white"},{4,"yellow"},{5,"magenta"},{6,"cyan"}};
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::binary(1,"state"),                          // DP1 onOff
    ::zhc::tuya::dp::numeric(7,"countdown",1),                   // DP7 countdown (s)
    ::zhc::tuya::dp::enum_lookup(14,"power_on_behavior",kPob,3), // DP14 powerOnBehaviorEnum
    ::zhc::tuya::dp::enum_lookup(15,"indicator_mode",kInd,3),    // DP15 none/relay/pos
    ::zhc::tuya::dp::binary(16,"backlight_mode"),                // DP16 onOff
    ::zhc::tuya::dp::binary(101,"child_lock"),                   // DP101 onOff
    ::zhc::tuya::dp::numeric(102,"backlight_brightness",1),      // DP102 raw
    ::zhc::tuya::dp::enum_lookup(103,"on_color",kColor,7),       // z2m lookup({red: enum(0), blue 1, green 2, white 3, yellow 4, magenta 5, cyan 6})
    ::zhc::tuya::dp::enum_lookup(104,"off_color",kColor,7)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,9}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"TS0601"};
// z2m v26.115.0 adds `_TZE28C1000000_rzdkn5rx`, sold as the Zemismart ZNS-LRL2E
// 30 A immersion switch.
constexpr const char* kN[]={"_TZE284_7e6v8u9f","_TZE28C1000000_rzdkn5rx"};
constexpr WhiteLabel kWL[]={{"Zemismart","ZNS-LRL2E"}};
constexpr const char* kEnum_TZE284_7e6v8u9f_power_on_behavior[] = { "off", "previous", "on" };
constexpr const char* kEnum_TZE284_7e6v8u9f_indicator_mode[] = { "none", "relay", "pos" };
constexpr const char* kEnum_TZE284_7e6v8u9f_on_color[] = { "red", "blue", "green", "white", "yellow", "magenta", "cyan" };
constexpr const char* kEnum_TZE284_7e6v8u9f_off_color[] = { "red", "blue", "green", "white", "yellow", "magenta", "cyan" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum_TZE284_7e6v8u9f_power_on_behavior, 3, ExposeCategory::Config},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Countdown to turn off", nullptr, 0, ExposeCategory::State, 0, 86400},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the indicator light", kEnum_TZE284_7e6v8u9f_indicator_mode, 3, ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Backlight", nullptr, 0},
    {"on_color", ExposeType::Enum, Access::StateSet, nullptr, "ON Color", kEnum_TZE284_7e6v8u9f_on_color, 7},
    {"off_color", ExposeType::Enum, Access::StateSet, nullptr, "OFF Color", kEnum_TZE284_7e6v8u9f_off_color, 7},
    {"backlight_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Backlight Brightness", nullptr, 0, ExposeCategory::State, 0, 100},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Child Lock", nullptr, 0},
};
}
extern const PreparedDefinition kDef_TS0601_multifunction_switch{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),.model="TS0601_multifunction_switch",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL,.white_labels_count=sizeof(kWL)/sizeof(kWL[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };
}  // namespace zhc::devices::tuya
