// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Nous D4Z three-phase DIN-rail energy meter
// (`_TZE204_loejka0i` / `_TZE284_loejka0i` / `_TZE200_loejka0i`).
//
// Graduated 2026-09-02 out of tuya/generated/ (two per-manufacturer copies)
// to pick up the `_TZE200_loejka0i` batch z2m v26.103.0 detects (#13070),
// and to wire the datapoints the generated copies never carried:
//   dp9   circuitBreakerFaults1 — fault bitmap, joined into one `faults`
//         string (z2m publishes a list; ZHC has no list Value)
//   dp16  energy_reset — write-only. Upstream's `reset` converter sends Bool
//         false for the "RESET" enum, so writing `false` here is the reset.
//   dp17  threshold_7 — RS-485 config + high-power alarm records
//   dp18  threshold_8 — over/under voltage, over-current, unbalanced load,
//         phase loss, negative power, reporting interval, locating
// Unlike the sibling D4Z-M this meter reports per-phase voltage / current /
// power on plain numeric datapoints 102-110 — no packed phase blobs (upstream
// comments dp6/7/8 out as duplicates).
//
// Thresholds (access round 2026-12-14): the alarm sets (nous/alarm_sets.hpp) decode as upstream does, `rs485_baud_rate` as the word 2400 .. 38400 (z2m: 1200 * 2^raw),
// `rs485_data_format` as N81 / E81 / O81 / N82, `data_reporting_interval` halved; and they WRITE: one key re-sends the whole set as upstream's encodeThresholds does,
// the other records from the message or the kept state (tuya/raw_write.hpp, writer kTuyaRawWriterAlarmSet).
//
// z2m-source: nous.ts #D4Z.
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: faults, energy_reset, device_locating, device_locating_threshold.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/nous/alarm_sets.hpp"

namespace zhc::devices::nous {
namespace {

// z2m `circuitBreakerFaultList`, indexed by BIT POSITION; bit 14 is named
// "magnetism" upstream but published as "negative_power".
constexpr const char* kFaultNames[] = {
    "short_circuit", "surge", "overload", "leakage_current",
    "temperature", "fire", "high_power", "self_test",
    "over_current", "unbalance", "over_voltage", "under_voltage",
    "miss_phase", "outage", "negative_power", "credit",
    "no_balance",
};
constexpr ::zhc::tuya::TuyaFaultTable kFaultTable{
    kFaultNames, sizeof(kFaultNames)/sizeof(kFaultNames[0]) };

struct cfg_d4z {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::numeric(1,   "energy",            100),
        ::zhc::tuya::dp::numeric(2,   "produced_energy",   100),
        ::zhc::tuya::dp::fault_bitmap(9, "faults", &kFaultTable),
        ::zhc::tuya::dp::numeric(15,  "power_factor",      1),
        ::zhc::tuya::dp::binary(16,   "energy_reset"),
        ::zhc::tuya::dp::alarm_set(17, &kAlarmThreshold7),
        ::zhc::tuya::dp::alarm_set(18, &kAlarmThreshold8),
        ::zhc::tuya::dp::numeric(101, "ac_frequency",      100),
        ::zhc::tuya::dp::numeric(102, "voltage_a",         10),
        ::zhc::tuya::dp::numeric(103, "current_a",         1000),
        ::zhc::tuya::dp::numeric(104, "power_a",           1),
        ::zhc::tuya::dp::numeric(105, "voltage_b",         10),
        ::zhc::tuya::dp::numeric(106, "current_b",         1000),
        ::zhc::tuya::dp::numeric(107, "power_b",           1),
        ::zhc::tuya::dp::numeric(108, "voltage_c",         10),
        ::zhc::tuya::dp::numeric(109, "current_c",         1000),
        ::zhc::tuya::dp::numeric(110, "power_c",           1),
        ::zhc::tuya::dp::numeric(111, "power",             1),
        ::zhc::tuya::dp::numeric(112, "energy_a",          100),
        ::zhc::tuya::dp::numeric(113, "energy_produced_a", 100),
        ::zhc::tuya::dp::numeric(114, "energy_b",          100),
        ::zhc::tuya::dp::numeric(115, "energy_produced_b", 100),
        ::zhc::tuya::dp::numeric(116, "energy_c",          100),
        ::zhc::tuya::dp::numeric(117, "energy_produced_c", 100),
        ::zhc::tuya::dp::numeric(118, "power_factor_a",    1),
        ::zhc::tuya::dp::numeric(119, "power_factor_b",    1),
        ::zhc::tuya::dp::numeric(120, "power_factor_c",    1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FXD4z = ::zhc::tuya::factory::TuyaRw<cfg_d4z>;

constexpr const char* kEnum_D4Z_rs485_baud_rate[] = { "2400", "4800", "9600", "19200", "38400" };
constexpr const char* kEnum_D4Z_rs485_data_format[] = { "N81", "E81", "O81", "N82" };
constexpr Expose kExposes_D4Z[] = {
    { "faults", ExposeType::String, ::zhc::Access::State, nullptr,
      "Active faults, comma separated; empty when none", nullptr, 0, ExposeCategory::Diagnostic },
    // Controls
    {"power", ExposeType::Numeric, Access::State, "W", "Total active power", nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", "Total power factor", nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", "Measured electrical AC frequency", nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Total consumed energy", nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", "Total produced energy", nullptr, 0},
    { "energy_reset", ExposeType::Binary, ::zhc::Access::Set, nullptr,
      "Write false to reset the energy counters (the wire value upstream sends for RESET)",
      nullptr, 0, ExposeCategory::Config },
    // Alarm flags and thresholds — read-only, see the header note on writes.
    {"power_a", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power (phase A)", nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power (phase B)", nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power (phase C)", nullptr, 0},
    {"power_factor_a", ExposeType::Numeric, Access::State, "%", "Instantaneous measured power factor (phase A)", nullptr, 0},
    {"power_factor_b", ExposeType::Numeric, Access::State, "%", "Instantaneous measured power factor (phase B)", nullptr, 0},
    {"power_factor_c", ExposeType::Numeric, Access::State, "%", "Instantaneous measured power factor (phase C)", nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current (phase A)", nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current (phase B)", nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current (phase C)", nullptr, 0},
    {"voltage_a", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value (phase A)", nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value (phase B)", nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value (phase C)", nullptr, 0},
    {"energy_a", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy (phase A)", nullptr, 0},
    {"energy_b", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy (phase B)", nullptr, 0},
    {"energy_c", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy (phase C)", nullptr, 0},
    {"energy_produced_a", ExposeType::Numeric, Access::State, "kWh", "Sum of produced energy (phase A)", nullptr, 0},
    {"energy_produced_b", ExposeType::Numeric, Access::State, "kWh", "Sum of produced energy (phase B)", nullptr, 0},
    {"energy_produced_c", ExposeType::Numeric, Access::State, "kWh", "Sum of produced energy (phase C)", nullptr, 0},
    {"rs485_baud_rate_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"rs485_baud_rate", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_D4Z_rs485_baud_rate, 5, ExposeCategory::Config},
    {"rs485_address_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"rs485_address", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config, 1, 100, 1},
    {"rs485_data_format_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"rs485_data_format", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_D4Z_rs485_data_format, 4, ExposeCategory::Config},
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
    { "device_locating",           ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Config },
    { "device_locating_threshold", ExposeType::Numeric, ::zhc::Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Config },
    // RS-485 gateway config
};

constexpr const char* kM_D4z[] = { "TS0601" };
constexpr const char* kN_D4z[] = {
    "_TZE204_loejka0i", "_TZE284_loejka0i", "_TZE200_loejka0i",
};

}  // namespace

extern const PreparedDefinition kDef_D4Z{
    .zigbee_models=kM_D4z, .zigbee_models_count=sizeof(kM_D4z)/sizeof(kM_D4z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN_D4z, .manufacturer_names_count=sizeof(kN_D4z)/sizeof(kN_D4z[0]),
    .model="D4Z", .vendor="Nous",
    .meta=nullptr,
    .exposes=kExposes_D4Z, .exposes_count=sizeof(kExposes_D4Z)/sizeof(kExposes_D4Z[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FXD4z::fz_list, .from_zigbee_count=FXD4z::fz_count,
    .to_zigbee=FXD4z::tz_list, .to_zigbee_count=FXD4z::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};

}  // namespace zhc::devices::nous
