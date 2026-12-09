// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: MakeGood MG-AU01ZLMV01-XX 1-gang light switch with energy monitoring
// and RGB backlights, TS0601 _TZE200_xnwxmj8z, white-label Sparkelec SWS1TZ
// (z2m v26.125.0 window). One-channel MG-AU03: tuyaBase({dp, timeStart:
// "1970"}). W6-T7b5: DP 20 energy (the device's increments accumulated, as
// z2m's energyConverter) and DP 107 backlight_color (the 1-socket colour object,
// read and written as z2m's backlightColorConverter) — makegood/_shared.hpp.
// z2m-source: makegood.ts #MG-AU01ZLMV01-XX.
#include "definitions/makegood/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::makegood {
namespace {
static constexpr const auto& kPowerOnBehavior = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::binary(1, "state_l1"),
        ::zhc::tuya::dp::numeric(7, "countdown_l1", 1),
        ::zhc::tuya::dp::binary(16, "backlight_mode"),
        energy_dp(),
        ::zhc::tuya::dp::numeric(21, "current", 1000),
        ::zhc::tuya::dp::numeric(22, "power", 10),
        ::zhc::tuya::dp::numeric(23, "voltage", 10),
        ::zhc::tuya::dp::enum_lookup(29, "power_on_behavior_l1", kPowerOnBehavior, 3),
        ::zhc::tuya::dp::binary(101, "child_lock"),
        backlight_dp(&kSockets1),
        ::zhc::tuya::dp::binary(136, "all_on_off"),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr FzConverter kFzDp = datapoints_fz(&cfg::dp_map);   // tuya.fz.datapoints + z2m's retransmit filter
const FzConverter* const kFz[] = { FX::fz_list[0], &kFzDp };
const TzConverter* const kTz[] = { &kTzBacklight1, FX::tz_list[0] };   // the raw DP 107 writer first
constexpr const char* kPowerOnOpts[] = { "off", "on", "previous" };
constexpr Expose kExp[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPowerOnOpts, 3, ExposeCategory::Config},
    {"all_on_off", ExposeType::Binary, Access::StateSet, nullptr, "Turn all channels on or off simultaneously", nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"backlight_color", ExposeType::String, Access::StateSet, nullptr,
     "Backlight colour configuration, only meaningful when backlight mode is ON: {mode (single / multi), socket1 "
     "{on_brightness, on_hue, on_saturation, off_brightness, off_hue, off_saturation}}", nullptr, 0, ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
};
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE200_xnwxmj8z" };
constexpr WhiteLabel kWL[] = { {"Sparkelec", "SWS1TZ"} };
}  // namespace

extern const PreparedDefinition kDef_MG_AU01ZLMV01_XX{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="MG-AU01ZLMV01-XX",.vendor="MakeGood",.meta=nullptr,
    .exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL,.white_labels_count=sizeof(kWL)/sizeof(kWL[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .tuya_time_start=1 };

}  // namespace zhc::devices::makegood
