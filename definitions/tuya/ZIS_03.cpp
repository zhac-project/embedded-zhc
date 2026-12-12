// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601 mmWave presence radar ZIS-03 _TZE204_izy1g1mb/_TZE204_f2rflfa6 (z2m v26.76.0 parity).
// DP1 presence: z2m {from:(v)=>v===1} => normal-polarity bool (wire 1 = present) -> dp::binary.
// All numerics are z2m raw (/1); indicator/presence_switch/radar/state_reversal are onOff bools.
// Task 56 (tuya.ts:31214-31287): the nine settings are written (TuyaRw: the datapoint writer), their exposes are StateSet with z2m's bounds, and configure
// sends the Bool datapoints 107 = true, 108 = true, 112 = false after the magic packet (z2m `configure`, tuya.ts:31221-31225).
// z2m-source: tuya.ts #ZIS-03
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kArea[]={{0,"all"},{1,"left"},{2,"right"}};
constexpr ::zhc::tuya::TuyaEnumEntry kSens[]={{0,"low"},{1,"medium"},{2,"high"},{3,"max"}};
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagDecodeOnly },   // z2m `v === 1` has no `to`: a write of `presence` is refused
    ::zhc::tuya::dp::numeric(4,"detection_range",1),
    ::zhc::tuya::dp::numeric(101,"detection_distance",1),
    ::zhc::tuya::dp::binary(102,"indicator"),
    ::zhc::tuya::dp::numeric(103,"illuminance",1),
    ::zhc::tuya::dp::numeric(104,"fading_time",1),
    ::zhc::tuya::dp::numeric(106,"compensation_coefficient",1),
    ::zhc::tuya::dp::binary(107,"presence_switch"),
    ::zhc::tuya::dp::binary(108,"radar"),
    ::zhc::tuya::dp::enum_lookup(111,"detection_area",kArea,3),
    ::zhc::tuya::dp::binary(112,"state_reversal"),
    ::zhc::tuya::dp::enum_lookup(113,"sensitivity",kSens,4)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
// z2m configure: sendDataPointBool(107, true), (108, true), (112, false): [status 0, seq, dp, type bool 1, len 0 1, value]
constexpr std::uint8_t kDp107[] = {0x00, 0x01, 107, 0x01, 0x00, 0x01, 0x01};
constexpr std::uint8_t kDp108[] = {0x00, 0x02, 108, 0x01, 0x00, 0x01, 0x01};
constexpr std::uint8_t kDp112[] = {0x00, 0x03, 112, 0x01, 0x00, 0x01, 0x00};
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Cmd, 1, 0xEF00, 0x00, kStepFlagDisableDefaultResponse, kDp107, sizeof(kDp107), 0, 0},
    {ConfigStepOp::Cmd, 1, 0xEF00, 0x00, kStepFlagDisableDefaultResponse, kDp108, sizeof(kDp108), 0, 0},
    {ConfigStepOp::Cmd, 1, 0xEF00, 0x00, kStepFlagDisableDefaultResponse, kDp112, sizeof(kDp112), 0, 0},
};
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE204_izy1g1mb","_TZE204_f2rflfa6"};
constexpr const char* kAreaOpts[]={"all","left","right"};
constexpr const char* kSensOpts[]={"low","medium","high","max"};
constexpr Expose kExp[]={
    {"presence",                 ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr,   0},
    {"detection_range",          ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr,   0, ExposeCategory::State, 1, 7, 1},
    {"detection_distance",       ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr,   0},
    {"indicator",                ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr,   0},
    {"illuminance",              ExposeType::Numeric, Access::State, "lx",    nullptr, nullptr,   0},
    {"fading_time",              ExposeType::Numeric, Access::StateSet, "s",     nullptr, nullptr,   0, ExposeCategory::State, 2, 3600, 1},
    {"compensation_coefficient", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr,   0, ExposeCategory::State, 1, 10, 1},
    {"presence_switch",          ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr,   0},
    {"radar",                    ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr,   0},
    {"detection_area",           ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kAreaOpts, 3},
    {"state_reversal",           ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr,   0, ExposeCategory::Config},
    {"sensitivity",              ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kSensOpts, 4}};
}
static constexpr const auto& kWL_kDef_ZIS_03 = ::zhc::tuya::z2m_white_labels::kZIS_03;
extern const PreparedDefinition kDef_ZIS_03{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=2,.model="ZIS-03",
    .vendor="Novato",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL_kDef_ZIS_03, .white_labels_count=sizeof(kWL_kDef_ZIS_03)/sizeof(kWL_kDef_ZIS_03[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .configure_first = true };   // z2m: tuyaBase's magic packet precedes the three setting writes; a refused write must not withhold it
}  // namespace zhc::devices::tuya
