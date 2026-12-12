// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601 garage-door opener (z2m TS0601_garage_door_opener, tuya.ts:16424-16488, modernExtend dp*):
// DP1 trigger (open=true/close=false), DP2 countdown, DP3 garage_door_contact (dpBinary valueOn [true, false]: wire bool 0 =
// closed = true, wire bool 1 = open = false), DP4 run_time, DP5 open_alarm_time, DP12 status (enum 0 "Open Time Alarm",
// 1 "Run Time Alarm", 2 "Normal").
// READ + WRITE via factory::TuyaRw (trigger exposed StateSet).
// *** SECURITY: `trigger` opens/closes a physical garage door. The write
// encode is host-tested but on-device actuation is UNVERIFIED — validate on
// hardware AND review remote-access exposure before enabling control. ***
// z2m-source: tuya.ts #TS0601_garage_door_opener
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kStatus[]={{0,"Open Time Alarm"},{1,"Run Time Alarm"},{2,"Normal"}};
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::binary(1,"trigger"),               // DP1 open/close
    ::zhc::tuya::dp::numeric(2,"countdown",1),          // DP2
    ::zhc::tuya::dp::binary_inv(3,"garage_door_contact"),  // DP3 wire 0 = closed = true
    ::zhc::tuya::dp::numeric(4,"run_time",1),           // DP4
    ::zhc::tuya::dp::numeric(5,"open_alarm_time",1),    // DP5
    ::zhc::tuya::dp::enum_lookup(12,"status",kStatus,sizeof(kStatus)/sizeof(kStatus[0])),  // DP12 read-only
    // z2m dpEnumLookup reads the datapoint whatever its wire type (lib/tuya.ts:4385-4400): a value datapoint reads too.
    ::zhc::tuya::dp::lookup_twin(12,"status",kStatus,sizeof(kStatus)/sizeof(kStatus[0]),::zhc::TuyaDpType::Numeric)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={
    "_TZE200_nklqjk62","_TZE204_nklqjk62","_TZE284_nklqjk62","_TZE204_jktmrpoj"};
constexpr const char* const kStatusOpts[]={"Open Time Alarm","Run Time Alarm","Normal"};
constexpr Expose kExp[]={
    {"trigger", ExposeType::Binary, Access::StateSet, nullptr,
     "Request door to close (= false) or open (= true), will not pulse output if contact shows door is already in requested state",
     nullptr, 0},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s",
     "Countdown to trigger door movement after a certain time, will pulse output in all cases", nullptr, 0,
     ExposeCategory::State, 0, 43200, 0},
    {"garage_door_contact", ExposeType::Binary, Access::State, nullptr,
     "Indicates if the garage door contact is closed (= true) or open (= false)", nullptr, 0},
    {"run_time", ExposeType::Numeric, Access::StateSet, "s",
     "Configure the time to wait for the door contact status to change before triggering a run time alarm", nullptr, 0,
     ExposeCategory::State, 0, 120, 0},
    {"open_alarm_time", ExposeType::Numeric, Access::StateSet, "s",
     "Configure the amount of time the door may be open before an open time alarm is triggered", nullptr, 0,
     ExposeCategory::State, 0, 86400, 0},
    {"status", ExposeType::Enum, Access::State, nullptr,
     "Indicates run time alarm, door open alarm or normal status, will not return to normal until door is triggered again",
     kStatusOpts, sizeof(kStatusOpts)/sizeof(kStatusOpts[0])}};
}
static constexpr const auto& kWL_kDefTS0601_garage = ::zhc::tuya::z2m_white_labels::kTS0601_garage_door_opener;
extern const PreparedDefinition kDefTS0601_garage{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=4,.model="TS0601_garage_door_opener",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL_kDefTS0601_garage, .white_labels_count=sizeof(kWL_kDefTS0601_garage)/sizeof(kWL_kDefTS0601_garage[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
