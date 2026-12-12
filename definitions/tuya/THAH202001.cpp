// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya THAH202001 thermostatic radiator valve (z2m v26.95.0 parity).
// z2m-source: tuya.ts #THAH202001 (added v26.95.0)
// Datapoint map emitted from the upstream tuyaDatapoints triples; each
// divisor is the one that device's own valueConverter uses. Where upstream
// maps ONE datapoint to several keys with different lookups, the emitter
// names both tables after the DP and they collide -- those are suffixed _vN.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {

// z2m DP2 (tuya.ts:12498-12516): one enum feeds both keys; 0..3 = heat + manual / eco / away / holiday, 4 = off, any other value = heat + manual
// (`lookup[v] ?? {heat, manual}`); system_mode takes the fallback word `heat` (its last row) for another value, preset publishes nothing for it (not ported: a 4 must not
// publish a preset). The word a write takes is the first row of it (preset manual 0, system_mode heat 0 / off 4).
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_m5r5nlxc_2_v1[] = { {1,"eco"},{2,"away"},{3,"holiday"},{0,"manual"} };
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_m5r5nlxc_2_v2[] = { {4,"off"},{0,"heat"},{1,"heat"},{2,"heat"},{3,"heat"} };
static constexpr const auto& kEnum_m5r5nlxc_3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470;
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_m5r5nlxc_15[] = { {0,"true"} };   // z2m lookup({OPEN: enum 0, CLOSE: enum 1}) behind a Binary State expose: true = open

struct cfg_THAH202001 {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum_m5r5nlxc_2_v1, sizeof(kEnum_m5r5nlxc_2_v1)/sizeof(kEnum_m5r5nlxc_2_v1[0]) },   // 4 (off) publishes no preset, as z2m
    { 2, "system_mode", ::zhc::TuyaDpType::Enum, 1, kEnum_m5r5nlxc_2_v2, sizeof(kEnum_m5r5nlxc_2_v2)/sizeof(kEnum_m5r5nlxc_2_v2[0]), ::zhc::tuya::kTuyaDpFlagLookupFallback },
    ::zhc::tuya::dp::enum_lookup(3,"running_state",kEnum_m5r5nlxc_3,2),
    ::zhc::tuya::dp::numeric(4,"current_heating_setpoint",10),
    ::zhc::tuya::dp::numeric(5,"local_temperature",10),
    ::zhc::tuya::dp::numeric(6,"battery",1),
    ::zhc::tuya::dp::binary(14,"window_detection"),
    { 15, "window_open", ::zhc::TuyaDpType::Enum, 1, kEnum_m5r5nlxc_15, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    ::zhc::tuya::dp::numeric(21,"holiday_temperature",10),
    ::zhc::tuya::dp::numeric(24,"eco_temperature",10),
    ::zhc::tuya::dp::numeric(25,"away_temperature",10),
    ::zhc::tuya::dp::error_or_battery_low(35,nullptr),   // z2m [35, null, errorOrBatteryLow]: `error` only
    ::zhc::tuya::dp::binary(36,"frost_protection"),
    ::zhc::tuya::dp::binary(39,"scale_protection"),
    ::zhc::tuya::dp::numeric(47,"local_temperature_calibration",10),
    ::zhc::tuya::dp::numeric(101,"operating_time",10),
    ::zhc::tuya::dp::numeric(102,"scale_protection_remaining_time",10)
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg_THAH202001>;

constexpr const char* kOpts_THAH202001_preset[] = { "manual", "eco", "away", "holiday" };   // z2m withPreset (tuya.ts:12467)
constexpr const char* kOpts_THAH202001_system_mode[] = { "off", "heat" };   // z2m withSystemMode(["off", "heat"])
constexpr const char* kOpts_THAH202001_running_state[] = { "idle", "heat" };

constexpr Expose kExp_THAH202001[] = {
    {"preset", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, nullptr, kOpts_THAH202001_preset, 4},
    {"system_mode", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, nullptr, kOpts_THAH202001_system_mode, 2},
    {"running_state", ExposeType::Enum, ::zhc::Access::State, nullptr, nullptr, kOpts_THAH202001_running_state, 2},
    {"current_heating_setpoint", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"local_temperature", ExposeType::Numeric, ::zhc::Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, ::zhc::Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"window_detection", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"window_open", ExposeType::Binary, ::zhc::Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"holiday_temperature", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"eco_temperature", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"away_temperature", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 50, 300, 5, 1},
    {"frost_protection", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"scale_protection", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, -95, 95, 5, 1},
    {"operating_time", ExposeType::Numeric, ::zhc::Access::State, "h", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"scale_protection_remaining_time", ExposeType::Numeric, ::zhc::Access::State, "h", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"error", ExposeType::Numeric, ::zhc::Access::State, nullptr, "If NTC is damaged, \"Er\" will be on the TRV display.", nullptr, 0},
};

constexpr const char* kM_THAH202001[] = { "TS0601" };
constexpr const char* kN_THAH202001[] = { "_TZE204_m5r5nlxc" };
}  // namespace

extern const PreparedDefinition kDef_THAH202001{
    .zigbee_models=kM_THAH202001,.zigbee_models_count=sizeof(kM_THAH202001)/sizeof(kM_THAH202001[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN_THAH202001,.manufacturer_names_count=sizeof(kN_THAH202001)/sizeof(kN_THAH202001[0]),
    .model="THAH202001",.vendor="THALEOS",.meta=nullptr,
    .exposes=kExp_THAH202001,.exposes_count=sizeof(kExp_THAH202001)/sizeof(kExp_THAH202001[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };

}  // namespace zhc::devices::tuya
