// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya SA12IZL smart smoke alarm (TS0601 / _TZE200_5d3vhjro). This file was a metering-plug stub
// (state / energy / current / power); z2m has a smoke alarm behind the fingerprint.
// z2m: legacy fz SA12IZL (lib/legacy.ts:1252-1279) + tz SA12IZL_silence_siren / SA12IZL_alarm (:4033-4047):
//   DP1 smoke = (value === 0) on whatever number the device sends (an enum or a value datapoint),
//   DP15 battery (raw %), DP16 silence_siren (raw bool), DP20 alarm {0: true, 1: false}.
//   Writes: silence_siren -> sendDataPointBool(16), alarm -> sendDataPointEnum(20, value ? 0 : 1).
//   z2m never fills battery_level; the expose stays (it is on the z2m definition).
// DP1 has two read rows: the enum row (EnumBool, true for raw 0) and value_is for a value-typed report.
// Deferred: meta timeout 30000 / disableDefaultResponse (no hub equivalent); the tuyaBase magic packet (Task 11).
// z2m-source: tuya.ts #SA12IZL
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
namespace t = ::zhc::tuya;
constexpr t::TuyaEnumEntry kZero[] = { {0, "true"} };   // z2m {0: true, 1: false}: raw 0 is true
struct cfg { static constexpr t::TuyaDpMapEntry e[] = {
    { 1, "smoke", TuyaDpType::Enum, 1, kZero, 1, t::kTuyaDpFlagEnumBool },
    t::dp::value_is(1, "smoke", kZero, 1),
    t::dp::numeric(15, "battery", 1),
    t::dp::binary(16, "silence_siren"),
    { 20, "alarm", TuyaDpType::Enum, 1, kZero, 1, t::kTuyaDpFlagEnumBool } };
    static constexpr t::TuyaDatapointMap dp_map{e, sizeof(e) / sizeof(e[0])}; };
using FX = t::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"TS0601"}; constexpr const char* kN[]={"_TZE200_5d3vhjro"};
constexpr const char* kLevels[] = { "low", "middle", "high" };
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"smoke", ExposeType::Binary, Access::State, nullptr, "Smoke alarm status", nullptr, 0},
    {"battery_level", ExposeType::Enum, Access::State, nullptr, "Battery level state", kLevels,
     sizeof(kLevels) / sizeof(kLevels[0])},
    {"alarm", ExposeType::Binary, Access::StateSet, nullptr, "Enable the alarm", nullptr, 0},
    {"silence_siren", ExposeType::Binary, Access::StateSet, nullptr, "Silence the siren", nullptr, 0},
};
}

extern const PreparedDefinition kDefTZE200_5d3vhjro{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,.model="SA12IZL",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}
