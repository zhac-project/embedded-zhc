// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lonsonho VM-Zigbee-S02-0-10V 2 channel Zigbee 0-10V dimmer module (TS0603 _TZE600_wxq8dpha).
// W5-T1: the device was recognised (z2m's fingerprint carries a trailing NUL the hub drops) but the
// generated body wired genOnOff / genLevelCtrl to a Tuya MCU device, so nothing decoded. Now z2m's
// tuyaBase({dp: true}) datapoints:
//   DP1 / DP7 state_l1 / _l2, DP2 / DP8 brightness (scale0_254to0_1000), DP3 / DP9 min_brightness,
//   DP5 / DP11 max_brightness (both scale0_254to0_1000), DP4 / DP10 switch_type (momentary 0 / toggle 1 /
//   state 2), DP6 / DP12 countdown (s, raw), DP14 power_on_behavior (off 0 / on 1 / previous 2).
// All channels share endpoint 1 (z2m endpoint map l1/l2/l3 -> 1): the datapoint names the channel, so no
// endpoint map here. configure: the Tuya magic packet; no binds (z2m binds none).
// Deferred: the mcuVersionRequest tuyaBase sends at configure.
// z2m-source: lonsonho.ts #VM-Zigbee-S02-0-10V
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::lonsonho {
namespace {
namespace t = ::zhc::tuya;
static constexpr const auto& kSwitchType = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a7b3420395de;
static constexpr const auto& kPowerOn = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;
struct cfg {
    static constexpr t::TuyaDpMapEntry e[] = {
        t::dp::binary(1, "state_l1"),
        t::dp::scale_0_254(2, "brightness_l1"),
        t::dp::scale_0_254(3, "min_brightness_l1"),
        t::dp::enum_lookup(4, "switch_type_l1", kSwitchType, 3),
        t::dp::scale_0_254(5, "max_brightness_l1"),
        t::dp::numeric(6, "countdown_l1"),
        t::dp::binary(7, "state_l2"),
        t::dp::scale_0_254(8, "brightness_l2"),
        t::dp::scale_0_254(9, "min_brightness_l2"),
        t::dp::enum_lookup(10, "switch_type_l2", kSwitchType, 3),
        t::dp::scale_0_254(11, "max_brightness_l2"),
        t::dp::numeric(12, "countdown_l2"),
        t::dp::enum_lookup(14, "power_on_behavior", kPowerOn, 3),
    };
    static constexpr t::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = t::factory::TuyaRw<cfg>;
constexpr const char* kSwitchTypes[] = { "toggle", "state", "momentary" };
constexpr const char* kPob[] = { "off", "previous", "on" };   // z2m: DP14 off / on / previous (W3-T2 fix round 1)
#define CHANNEL(n) \
    {"state_l" #n, ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0}, \
    {"brightness_l" #n, ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, \
     ExposeCategory::State, 0, 254, 0}, \
    {"min_brightness_l" #n, ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, \
     ExposeCategory::State, 1, 255, 0}, \
    {"max_brightness_l" #n, ExposeType::Numeric, Access::StateSet, nullptr, "Maximum light brightness", nullptr, 0, \
     ExposeCategory::State, 1, 255, 0}, \
    {"countdown_l" #n, ExposeType::Numeric, Access::StateSet, "s", "Countdown to turn device off after a certain time", \
     nullptr, 0, ExposeCategory::State, 0, 43200, 1}, \
    {"switch_type_l" #n, ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kSwitchTypes, \
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config}
constexpr Expose kExposes[] = {
    CHANNEL(1), CHANNEL(2),
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss",
     kPob, sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
#undef CHANNEL
constexpr const char* kModels[] = { "TS0603" };
constexpr const char* kManus[] = { "_TZE600_wxq8dpha" };   // z2m: the name and a NUL; cut at the NUL
}  // namespace

extern const PreparedDefinition kDef_VM_Zigbee_S02_0_10V{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="VM-Zigbee-S02-0-10V", .vendor="Lonsonho",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};

}  // namespace zhc::devices::lonsonho
