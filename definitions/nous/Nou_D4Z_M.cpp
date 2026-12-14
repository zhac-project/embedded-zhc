// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Nous D4Z-M three-phase DIN-rail energy meter
// (`_TZE204_agjqiu4h` / `_TZE284_agjqiu4h` / `_TZE200_agjqiu4h`).
// New upstream in z2m v26.100.0; deferred at the time because every
// per-phase measurement rides a packed payload with no decoder in this tree.
//
// Those decoders now exist (see the packed-payload expanders in
// definitions/tuya/_shared.hpp), so the meter is fully wired on the read
// side:
//
//   dp6/7/8   phaseVariant2WithPhase — voltage, current and power for phases
//             A, B and C, packed 8 bytes per phase. Current and power are
//             24-bit big-endian; negative power is reported as
//             0x19999A + power rather than two's complement, so the sign is
//             recovered by an implausibility test, not a sign bit.
//   dp9       circuitBreakerFaults1 — a fault bitmap, joined into one
//             comma-separated `faults` string (z2m publishes a list; ZHC has
//             no list Value).
//   dp17/18   packed threshold records — [id, enabled, value_be16] tuples
//             covering the RS-485 config, the high-power alarm, and the
//             over/under voltage, over-current, unbalanced-load, phase-loss
//             and negative-power alarms.
//
// Thresholds (access round 2026-12-14): the alarm sets (nous/alarm_sets.hpp) decode as upstream does, `rs485_baud_rate` as the word 2400 .. 38400 (z2m: 1200 * 2^raw),
// `rs485_data_format` as N81 / E81 / O81 / N82, `data_reporting_interval` halved; and they WRITE: one key re-sends the whole set as upstream's encodeThresholds does,
// the other records from the message or the kept state (tuya/raw_write.hpp, writer kTuyaRawWriterAlarmSet).
//
// z2m-source: nous.ts #D4Z-M.
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: faults.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/nous/alarm_sets.hpp"

namespace zhc::devices::nous {
namespace {

constexpr ::zhc::tuya::TuyaPhaseKeys kPhaseA{ "voltage_a", "current_a", "power_a" };
constexpr ::zhc::tuya::TuyaPhaseKeys kPhaseB{ "voltage_b", "current_b", "power_b" };
constexpr ::zhc::tuya::TuyaPhaseKeys kPhaseC{ "voltage_c", "current_c", "power_c" };

// z2m `circuitBreakerFaultList`, indexed by BIT POSITION. Bit 14 is named
// "magnetism" upstream but published as "negative_power"; that substitution
// is applied here rather than at decode time.
constexpr const char* kFaultNames[] = {
    "short_circuit", "surge", "overload", "leakage_current",
    "temperature", "fire", "high_power", "self_test",
    "over_current", "unbalance", "over_voltage", "under_voltage",
    "miss_phase", "outage", "negative_power", "credit",
    "no_balance",
};
constexpr ::zhc::tuya::TuyaFaultTable kFaultTable{
    kFaultNames, sizeof(kFaultNames)/sizeof(kFaultNames[0]) };

struct cfg_d4z_m {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::numeric(1, "energy", 100),
        ::zhc::tuya::dp::phase_variant2_with_phase(6, &kPhaseA),
        ::zhc::tuya::dp::phase_variant2_with_phase(7, &kPhaseB),
        ::zhc::tuya::dp::phase_variant2_with_phase(8, &kPhaseC),
        ::zhc::tuya::dp::fault_bitmap(9, "faults", &kFaultTable),
        ::zhc::tuya::dp::alarm_set(17, &kAlarmThreshold7),
        ::zhc::tuya::dp::alarm_set(18, &kAlarmThreshold8),
        ::zhc::tuya::dp::numeric(23, "produced_energy", 100),
        ::zhc::tuya::dp::numeric(29, "power", 1),
        ::zhc::tuya::dp::numeric(32, "ac_frequency", 100),
        ::zhc::tuya::dp::numeric(50, "power_factor", 1),
        ::zhc::tuya::dp::numeric(53, "energy_a", 100),
        ::zhc::tuya::dp::numeric(54, "energy_b", 100),
        ::zhc::tuya::dp::numeric(55, "energy_c", 100),
        ::zhc::tuya::dp::numeric(57, "energy_produced_a", 100),
        ::zhc::tuya::dp::numeric(58, "energy_produced_b", 100),
        ::zhc::tuya::dp::numeric(59, "energy_produced_c", 100),
        ::zhc::tuya::dp::binary(101, "device_locating"),
        ::zhc::tuya::dp::numeric(102, "update_frequency", 1),
        ::zhc::tuya::dp::numeric(108, "power_factor_a", 1),
        ::zhc::tuya::dp::numeric(117, "power_factor_b", 1),
        ::zhc::tuya::dp::numeric(126, "power_factor_c", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FXD4zM = ::zhc::tuya::factory::TuyaRw<cfg_d4z_m>;

constexpr const char* kEnum_D4Z_M_rs485_baud_rate[] = { "2400", "4800", "9600", "19200", "38400" };
constexpr const char* kEnum_D4Z_M_rs485_data_format[] = { "N81", "E81", "O81", "N82" };
constexpr Expose kExposes_D4Z_M[] = {
    {"voltage_a", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value (phase A)", nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value (phase B)", nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value (phase C)", nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power (phase A)", nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power (phase B)", nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power (phase C)", nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current (phase A)", nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current (phase B)", nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current (phase C)", nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Total forward active energy", nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", "Total reverse active energy", nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", "Total power factor", nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", "Total active power", nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", "Measured electrical AC frequency", nullptr, 0},
    {"device_locating", ExposeType::Binary, Access::Set, nullptr, "Locate device", nullptr, 0},
    {"energy_a", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy (phase A)", nullptr, 0},
    {"energy_b", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy (phase B)", nullptr, 0},
    {"energy_c", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy (phase C)", nullptr, 0},
    {"energy_produced_a", ExposeType::Numeric, Access::State, "kWh", "Sum of produced energy (phase A)", nullptr, 0},
    {"energy_produced_b", ExposeType::Numeric, Access::State, "kWh", "Sum of produced energy (phase B)", nullptr, 0},
    {"energy_produced_c", ExposeType::Numeric, Access::State, "kWh", "Sum of produced energy (phase C)", nullptr, 0},
    {"power_factor_a", ExposeType::Numeric, Access::State, "%", "Instantaneous measured power factor (phase A)", nullptr, 0},
    {"power_factor_b", ExposeType::Numeric, Access::State, "%", "Instantaneous measured power factor (phase B)", nullptr, 0},
    {"power_factor_c", ExposeType::Numeric, Access::State, "%", "Instantaneous measured power factor (phase C)", nullptr, 0},
    {"rs485_baud_rate_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"rs485_baud_rate", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_D4Z_M_rs485_baud_rate, 5, ExposeCategory::Config},
    {"rs485_address_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"rs485_address", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config, 1, 100, 1},
    {"rs485_data_format_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"rs485_data_format", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_D4Z_M_rs485_data_format, 4, ExposeCategory::Config},
    {"high_power_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Trigger alarm when power draw exceeds the limit (Default OFF)", nullptr, 0, ExposeCategory::Config},
    {"high_power_threshold", ExposeType::Numeric, Access::StateSet, "kW", "Power limit (Default 25 kW)", nullptr, 0, ExposeCategory::Config, 0, 65535, 1},
    {"over_current_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Trigger alarm when current is higher than the limit (Default OFF)", nullptr, 0, ExposeCategory::Config},
    {"over_current_threshold", ExposeType::Numeric, Access::StateSet, "A", "Current upper limit (Default 100A)", nullptr, 0, ExposeCategory::Config, 0, 65535, 1},
    {"over_voltage_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Trigger alarm when the voltage is above the limit (Default ON)", nullptr, 0, ExposeCategory::Config},
    {"over_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Voltage upper limit (Default 253V)", nullptr, 0, ExposeCategory::Config, 0, 65535, 1},
    {"under_voltage_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Trigger alarm when the voltage is below the limit (Default OFF)", nullptr, 0, ExposeCategory::Config},
    {"under_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Voltage lower limit (Default 180V)", nullptr, 0, ExposeCategory::Config, 0, 65535, 1},
    {"unbalanced_load_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Trigger alarm when power factor is below the limit (Default 15%)", nullptr, 0, ExposeCategory::Config},
    {"unbalanced_load_threshold", ExposeType::Numeric, Access::StateSet, "%", "Power factor lower limit (Default 15%)", nullptr, 0, ExposeCategory::Config, 0, 100, 1},
    {"phase_loss_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Trigger alarm when one phase is unavailable (Default OFF)", nullptr, 0, ExposeCategory::Config},
    {"negative_active_power_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Trigger alarm when the active power is negative (Default ON)", nullptr, 0, ExposeCategory::Config},
    {"custom_data_reporting_interval", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"data_reporting_interval", ExposeType::Numeric, Access::StateSet, "s", "How often the device should report measurements (Default 5s)", nullptr, 0, ExposeCategory::Config, 50, 6000, 5, 1},
    {"update_frequency", ExposeType::Numeric, Access::StateSet, "s", "Update frequency", nullptr, 0, ExposeCategory::State, 5, 3600},
    { "faults", ExposeType::String, ::zhc::Access::State, nullptr,
      "Active faults, comma separated; empty when none", nullptr, 0, ExposeCategory::Diagnostic },
    // Controls
};

constexpr const char* kM_D4zM[] = { "TS0601" };
constexpr const char* kN_D4zM[] = {
    "_TZE204_agjqiu4h", "_TZE284_agjqiu4h", "_TZE200_agjqiu4h",
};

}  // namespace

extern const PreparedDefinition kDef_D4Z_M{
    .zigbee_models=kM_D4zM, .zigbee_models_count=sizeof(kM_D4zM)/sizeof(kM_D4zM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN_D4zM, .manufacturer_names_count=sizeof(kN_D4zM)/sizeof(kN_D4zM[0]),
    .model="D4Z-M", .vendor="Nous",
    .meta=nullptr,
    .exposes=kExposes_D4Z_M, .exposes_count=sizeof(kExposes_D4Z_M)/sizeof(kExposes_D4Z_M[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FXD4zM::fz_list, .from_zigbee_count=FXD4zM::fz_count,
    .to_zigbee=FXD4zM::tz_list, .to_zigbee_count=FXD4zM::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr };

}  // namespace zhc::devices::nous
