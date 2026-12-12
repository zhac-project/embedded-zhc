// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601 curtain motor RM28-LE _TZE200_fodv6bkr (z2m v26.76.0 parity).
// v26.35->v26.76 delta: reworked to full cover model (DP6/8/9/10/11/19 + mode/motor_direction/etc).
// DP2 & DP3 both carry position. Task 59 (z2m tuya.ts:28659-28720): DP1 state upper case, DP4 slow_mode, DP7 motor_state, DP16 cover_limit, DP19
// favorite_position, click_control exposed. motor_fault (DP12) is z2m's
// `v !== 0` behind a Binary State expose: a Bool row takes any fault code and publishes true for anything but 0.
// z2m-source: tuya.ts #RM28-LE
// z2m v26.95.0 renamed the motor_direction labels: the inline lookup
// {forward:0, back:1} became valueConverter.tubularMotorDirection,
// {normal:0, reversed:1}. Wire values are unchanged; only the published
// strings differ. Renamed here for z2m parity (product decision).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kState = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7a3beb063c72;   // coverAction {OPEN 0, STOP 1, CLOSE 2, CONTINUE 3}
static constexpr const auto& kSlowOn = ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2;   // {1, ON}: an enum datapoint read as a boolean
static constexpr const auto& kDir = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f;
static constexpr const auto& kMotorSt = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c729c7cf63c2;
constexpr ::zhc::tuya::TuyaEnumEntry kCd[]={{0,"cancel"},{1,"1h"},{2,"2h"},{3,"3h"},{4,"4h"}};
static constexpr const auto& kSit = ::zhc::shared_tables::kTbl_TuyaEnumEntry_eefb41ae62c1;
static constexpr const auto& kLimit = ::zhc::shared_tables::kTbl_TuyaEnumEntry_00a05c02c543;
static constexpr const auto& kClick = ::zhc::shared_tables::kTbl_TuyaEnumEntry_da5ccbd5fa5e;
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::enum_lookup(1,"state",kState,4),
    ::zhc::tuya::dp::cover_position(2,"position"),
    ::zhc::tuya::dp::cover_position(3,"position"),
    { 4, "slow_mode", ::zhc::TuyaDpType::Enum, 1, kSlowOn, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },   // z2m onOffEnumOn1: ON enum 1, OFF enum 0
    ::zhc::tuya::dp::enum_lookup(5,"motor_direction",kDir,2),
    ::zhc::tuya::dp::binary(6,"auto_power"),
    ::zhc::tuya::dp::enum_lookup(7,"motor_state",kMotorSt,3),
    ::zhc::tuya::dp::enum_lookup(8,"countdown",kCd,5),
    ::zhc::tuya::dp::numeric(9,"countdown_left",1),
    ::zhc::tuya::dp::numeric(10,"time_total",1),
    ::zhc::tuya::dp::enum_lookup(11,"situation_set",kSit,2),
    ::zhc::tuya::dp::binary(12,"motor_fault"),
    ::zhc::tuya::dp::numeric(13,"battery",1),
    ::zhc::tuya::dp::enum_lookup(16,"cover_limit",kLimit,5),
    ::zhc::tuya::dp::numeric(19,"favorite_position",1),
    ::zhc::tuya::dp::enum_lookup(20,"click_control",kClick,2)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,16}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE200_fodv6bkr"};
constexpr const char* kStateOpts[]={"OPEN","CLOSE","STOP"};   // z2m cover expose
constexpr const char* kDirOpts[]={"normal","reversed"};
constexpr const char* kMotorStOpts[]={"opening","closing","stopped"};
constexpr const char* kLimitOpts[]={"set_up","set_down","delete_up","delete_down","delete_both"};
constexpr const char* kCdOpts[]={"cancel","1h","2h","3h","4h"};
constexpr const char* kSitOpts[]={"fully_open","fully_close"};
constexpr const char* kClickOpts[]={"up","down"};
constexpr Expose kExp[]={
    {"state",          ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kStateOpts, 3},
    {"position",       ExposeType::Numeric, Access::StateSet, "%",     nullptr, nullptr,     0},
    {"slow_mode",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr,     0, ExposeCategory::Config},
    {"motor_direction",ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kDirOpts,    2},
    {"auto_power",     ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr,     0},
    {"motor_state",    ExposeType::Enum,    Access::State,    nullptr, nullptr, kMotorStOpts,3, ExposeCategory::Diagnostic},
    {"countdown",      ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kCdOpts,     5},
    {"countdown_left", ExposeType::Numeric, Access::State,    "s",     nullptr, nullptr,     0},
    {"time_total",     ExposeType::Numeric, Access::State,    "ms",    nullptr, nullptr,     0},
    {"situation_set",  ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kSitOpts,    2},
    {"motor_fault",    ExposeType::Binary,  Access::State,    nullptr, nullptr, nullptr,     0},
    {"battery",        ExposeType::Numeric, Access::State,    "%",     nullptr, nullptr,     0},
    {"cover_limit",    ExposeType::Enum,    Access::StateSet, nullptr, "Set current position as the limit position", kLimitOpts, 5, ExposeCategory::Config},
    {"favorite_position", ExposeType::Numeric, Access::StateSet, "%",  "Favorite position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"click_control",  ExposeType::Enum,    Access::StateSet, nullptr, "Step control", kClickOpts, 2}};
}
extern const PreparedDefinition kDef_RM28_LE{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,.model="RM28-LE",
    .vendor="Ronco",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };
}  // namespace zhc::devices::tuya
