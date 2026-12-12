// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya BAC-001 heating/cooling thermostat with fan control
// (z2m v26.92.0 parity, added v26.89.0).
// z2m-source: tuya.ts #BAC-001  (fingerprint TS0601 / _TZE204_hpkusvom)
//
// system_mode is z2m's composite of two datapoints (dp::system_mode_power / system_mode_mode, dp_extra.hpp): DP1 is the power (a bool), DP2
// the mode {cool 0, heat 1, fan_only 2}; the published value is "off" while the power is off (power_state_device, kept), else the kept
// mode (system_mode_device), else "cool". A write is DP1 false for "off", else DP1 true and then DP2.
//
// Also: setpoint, measured temperature, calibration, fan mode.
//
// DP27 local_temperature_calibration: z2m's inline converter is the signed
// 32-bit two's-complement pass-through (`v > 0x7fffffff ? v - 0x100000000 : v`)
// with divisor 1 — this is the same family whose named helpers upstream
// deleted in this window. Decode sign handling comes from the s32 fix in
// 4ace25e; see the Task 12 calibration ticket.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kFanMode = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb;

// BAC-001: a DP2 report follows the power (bac001SystemMode reads power_state_device); the default mode is cool.
static constexpr ::zhc::tuya::TuyaSystemModeCfg kSysMode{ 1, 2, ::zhc::tuya::kTuyaFcuSystemModes, 3, "cool", true };

struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::system_mode_power(kSysMode),
        ::zhc::tuya::dp::system_mode_mode(kSysMode),
        ::zhc::tuya::dp::numeric(16, "current_heating_setpoint", 10),
        ::zhc::tuya::dp::numeric(24, "local_temperature", 10),
        ::zhc::tuya::dp::numeric(27, "local_temperature_calibration", 1),
        ::zhc::tuya::dp::enum_lookup(28, "fan_mode", kFanMode, 4),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;

constexpr const char* kFanModeOpts[] = { "low", "medium", "high", "auto" };
constexpr const char* kSystemModeOpts[] = { "off", "cool", "heat", "fan_only" };

constexpr Expose kExp[] = {
    { "system_mode",                   ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, "System mode",                   kSystemModeOpts, 4 },
    { "local_temperature",             ExposeType::Numeric, ::zhc::Access::State,    "°C",    "Measured room temperature",      nullptr,       0 },
    { "current_heating_setpoint",      ExposeType::Numeric, ::zhc::Access::StateSet, "°C",    "Target temperature",             nullptr,       0 , ExposeCategory::State, 50, 350, 5, 1},
    { "local_temperature_calibration", ExposeType::Numeric, ::zhc::Access::StateSet, "°C",    "Temperature calibration offset", nullptr,       0 },
    { "fan_mode",                      ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, "Fan mode",                       kFanModeOpts,  4 },
};

constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE204_hpkusvom" };
}  // namespace

extern const PreparedDefinition kDef_BAC_001{
    .zigbee_models=kM,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,
    .model="BAC-001",.vendor="Tuya",
    .meta=nullptr,
    .exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };

}  // namespace zhc::devices::tuya
