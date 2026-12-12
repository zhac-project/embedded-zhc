// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya fan-coil unit (FCU) thermostat (z2m v26.95.0 parity, added v26.95.0).
// z2m-source: tuya.ts #TS0601_thermostat_fancoil  (TS0601 / _TZE200_xixlazkg)
//
// Divisors from each triple: local_temperature divideBy10, setpoint raw,
// everything else raw. child_lock is z2m `lockUnlock`, a lookup over booleans,
// so it is a Bool DP (the emitter falls back to a numeric pass-through).
//
// DP44 local_temperature_calibration is z2m's valueConverter.localTemperatureCalibration, a TWELVE-BIT signed wrap,
// `from: v => v > 4000 ? v - 4096 : v`, not a divisor and not the 32-bit two's complement the Tuya decoder already
// handles: dp::calibration_4096 reads it, Calibration4096<44> writes it (z2m expose -9.9..9.9 step 0.1).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/calibration_4096.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFanMode_fancoil = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb;
// z2m tuya.ts:9269-9279 DP2 system_mode lookup({fan_only: enum 0, cool: 1, dry: 2, heat: 3, auto: 4, emergency_heating: 5}); DP1 preset lookup({off: false, on: true}) (:9262).
constexpr ::zhc::tuya::TuyaEnumEntry kSystemMode_fancoil[] = { { 0, "fan_only" }, { 1, "cool" }, { 2, "dry" }, { 3, "heat" }, { 4, "auto" }, { 5, "emergency_heating" } };
constexpr ::zhc::tuya::TuyaEnumEntry kPreset_fancoil[] = { { 0, "off" }, { 1, "on" } };

struct cfg_fancoil {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        { 1, "preset", ::zhc::TuyaDpType::Bool, 1, kPreset_fancoil, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
        ::zhc::tuya::dp::enum_lookup(2, "system_mode", kSystemMode_fancoil, 6),
        ::zhc::tuya::dp::numeric(16, "current_heating_setpoint", 1),
        ::zhc::tuya::dp::numeric(24, "local_temperature", 10),
        ::zhc::tuya::dp::enum_lookup(28, "fan_mode", kFanMode_fancoil, 4),
        ::zhc::tuya::dp::binary_inv(35, "battery_low"),
        ::zhc::tuya::dp::binary(40, "child_lock"),
        ::zhc::tuya::dp::calibration_4096(44),
        ::zhc::tuya::dp::numeric(45, "error", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg_fancoil>;
// Keyed before the DP writer (it would send a negative calibration as s32).
const TzConverter* const kTz[] = { &::zhc::tuya::Calibration4096<44>::tz, FX::tz_array[0] };
constexpr const char* kFanOpts[] = { "low", "medium", "high", "auto" };
constexpr const char* kSystemModeOpts[] = { "heat", "cool", "dry", "fan_only", "emergency_heating", "auto" };   // z2m withSystemMode order (tuya.ts:9255)
constexpr const char* kPresetOpts[] = { "off", "on" };
constexpr Expose kExp[] = {
    {"system_mode",              ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, "Mode of this device",     kSystemModeOpts, 6},
    {"preset",                   ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, "Thermostat on/off",       kPresetOpts, 2},
    {"local_temperature",        ExposeType::Numeric, ::zhc::Access::State,    "\u00b0C",    "Measured temperature",    nullptr,    0},
    {"current_heating_setpoint", ExposeType::Numeric, ::zhc::Access::StateSet, "\u00b0C",    "Target temperature",      nullptr,    0, ExposeCategory::State, 10, 35, 1},
    {"fan_mode",                 ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, "Fan mode",                kFanOpts,   4},
    {"local_temperature_calibration", ExposeType::Numeric, ::zhc::Access::StateSet, "\u00b0C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -99, 99, 1, 1},
    {"child_lock",               ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, "Child lock",              nullptr,    0},
    {"battery_low",              ExposeType::Binary,  ::zhc::Access::State,    nullptr, "Battery low",             nullptr,    0},
    {"error",                    ExposeType::Numeric, ::zhc::Access::State,    nullptr, "Error code",              nullptr,    0},
};
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE200_xixlazkg" };
}  // namespace
extern const PreparedDefinition kDef_TS0601_thermostat_fancoil{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="TS0601_thermostat_fancoil",.vendor="Tuya",.meta=nullptr,
    .exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };
}  // namespace zhc::devices::tuya
