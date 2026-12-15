// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Nous D5Z — Zigbee smart energy meter with leakage and prepayment (`_TZE204_t9ffmdin`), z2m nous.ts #D5Z.
// The datapoint map is the D1Z one (see Nou_D1Z.cpp: phaseVariant4 on DP6, circuitBreakerFaults, the alarm sets DP17 / DP18 / DP126, reset, status, power-on behaviour)
// plus DP15 leakage_current (raw mA), DP110 energy_produced /100, DP124 over_current_threshold_time and DP125 lost_flow_threshold_time (raw seconds).
// Access round 2026-12-14: this was a generated stub (every datapoint under its Tuya name, DP6 the phase blob read as `current`, DP9 a bool `fault`, DP15 /10, the
// alarm sets plain numbers, writable rows `fault` / `reclosing_enable` / `switch_prepayment`); the keys are z2m's now (faults, reclosing, prepayment, countdown, ...).
// NOT PORTED: dp106 cycle_schedule, dp109 inching (no codec); dp16 state is a plain bool (z2m onOffWithZeros also publishes status off, current 0, power 0 when off).
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: faults; z2m also lists inching, which no datapoint here decodes (not exposed).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/word_keys.hpp"
#include "definitions/nous/alarm_sets.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::nous {
namespace {

// z2m `circuitBreakerFaultList`, indexed by bit position.
constexpr const char* kFaultNames[] = {
    "short_circuit", "surge", "overload", "leakage_current",
    "temperature", "fire", "high_power", "self_test",
    "over_current", "unbalance", "over_voltage", "under_voltage",
    "miss_phase", "outage", "magnetism", "credit",
    "no_balance",
};
constexpr ::zhc::tuya::TuyaFaultTable kFaultTable{
    kFaultNames, sizeof(kFaultNames)/sizeof(kFaultNames[0]) };

// z2m tuya.valueConverter.reset.from: always "idle".
bool static_label(const ::zhc::tuya::TuyaDpMapEntry& e, const Value&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value v{}; v.type = ValueType::StringRef; v.str = static_cast<const char*>(e.expand_cfg);
    out.put(e.out_key, v);
    return true;
}

// z2m tuya.valueConverter.reset.to: "RESET" -> Bool false.
static constexpr const auto& kResetWords = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b9b9bac5abd2;
constexpr ::zhc::tuya::TuyaEnumEntry kStatus[]          = { {0, "off"}, {1, "consumption"}, {2, "production"} };
static constexpr const auto& kPowerOnBehavior = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

struct cfg_d5z {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::numeric(1, "energy", 100),
        ::zhc::tuya::dp::phase_variant2_with_phase(6, &::zhc::tuya::kTuyaPhaseKeysPlain),
        ::zhc::tuya::dp::fault_bitmap(9, "faults", &kFaultTable),
        ::zhc::tuya::dp::binary(11, "prepayment"),
        { 12, "energy_balance_reset", ::zhc::TuyaDpType::Bool, 1, kResetWords, 1,
          ::zhc::tuya::kTuyaDpFlagBoolEnum, 0.0f, &static_label, "idle" },
        ::zhc::tuya::dp::numeric(13, "energy_balance", 100),
        ::zhc::tuya::dp::numeric(14, "energy_balance_add", 100),
        ::zhc::tuya::dp::numeric(15, "leakage_current", 1),   // z2m raw (mA); the stub had /10
        ::zhc::tuya::dp::binary(16, "state"),
        ::zhc::tuya::dp::alarm_set(17, &kAlarmThreshold4),
        ::zhc::tuya::dp::alarm_set(18, &kAlarmThreshold5),
        ::zhc::tuya::dp::ignored(101),   // deprecated in the device schema
        ::zhc::tuya::dp::numeric(102, "reclosing_count", 1),
        ::zhc::tuya::dp::numeric(103, "device_temperature", 1),
        ::zhc::tuya::dp::binary(104, "reclosing"),
        ::zhc::tuya::dp::numeric(105, "countdown", 1),
        ::zhc::tuya::dp::numeric(107, "reclosing_delay", 1),
        ::zhc::tuya::dp::numeric(108, "random_timing", 1),
        ::zhc::tuya::dp::numeric(110, "energy_produced", 100),
        ::zhc::tuya::dp::numeric(119, "power_on_delay", 1),
        ::zhc::tuya::dp::numeric(124, "over_current_threshold_time", 1),
        ::zhc::tuya::dp::numeric(125, "lost_flow_threshold_time", 1),
        ::zhc::tuya::dp::alarm_set(126, &kAlarmThreshold6),
        ::zhc::tuya::dp::enum_lookup(127, "status", kStatus, 3),
        ::zhc::tuya::dp::enum_lookup(134, "power_on_behavior", kPowerOnBehavior, 3),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg_d5z>;

// z2m tuya.valueConverter.reset.to (tuya.ts:3057-3060) returns a value for the word "RESET" only and sends nothing for anything else. The generic writer read false / 0 as the reset
// (DP12 bool 00) and true / 5 as a bool 01 of unknown meaning, and with `prepayment` on a zero balance can trip the breaker (final review I-3): the key takes the word only.
constexpr ::zhc::tuya::TuyaWordKey kWordKeys[] = { {"energy_balance_reset", false} };
constexpr TzConverter kTzDpWords{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_word_keys<kWordKeys, 1>,
    .user_config = &cfg_d5z::dp_map,
};
const TzConverter* const kTzWords[] = { &kTzDpWords };


constexpr const char* kEnum_D5Z_power_on_behavior[] = { "off", "on", "previous" };
constexpr const char* kEnum_D5Z_status[] = { "off", "consumption", "production" };
constexpr const char* kEnum_D5Z_energy_balance_reset[] = { "RESET" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 86400, 1},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "State to apply after a power outage (It takes ~35s to check faults before applying)", kEnum_D5Z_power_on_behavior, 3, ExposeCategory::Config},
    {"status", ExposeType::Enum, Access::State, nullptr, "Current operating status", kEnum_D5Z_status, 3, ExposeCategory::Diagnostic},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
    {"energy_produced", ExposeType::Numeric, Access::State, "kWh", "Sum of produced energy", nullptr, 0},
    {"leakage_current", ExposeType::Numeric, Access::State, "mA", "Current measured by the external ring. Place it over BOTH live and neutral wires to detect leakage current", nullptr, 0, ExposeCategory::Diagnostic},
    {"device_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Temperature of the device", nullptr, 0, ExposeCategory::Diagnostic},
    { "faults", ExposeType::String, ::zhc::Access::State, nullptr,
      "Active faults, comma separated; empty when none", nullptr, 0, ExposeCategory::Diagnostic },
    {"reclosing", ExposeType::Binary, Access::StateSet, nullptr, "Automatically attempt switching ON the circuit after it was turned OFF by a detected fault (WARNING: It seems this happens even when disabled)", nullptr, 0, ExposeCategory::Config},
    {"reclosing_delay", ExposeType::Numeric, Access::StateSet, "s", "Time to wait after the fault is cleared, before attempting reclose", nullptr, 0, ExposeCategory::Config, 1, 99, 1},
    {"reclosing_count", ExposeType::Numeric, Access::StateSet, nullptr, "Number of allowed reclosing attempts per fault", nullptr, 0, ExposeCategory::Config, 0, 30, 1},
    {"prepayment", ExposeType::Binary, Access::StateSet, nullptr, "Automatically switch OFF the circuit when the energy balance reaches zero", nullptr, 0, ExposeCategory::Config},
    {"energy_balance", ExposeType::Numeric, Access::State, "kWh", "Amount of energy allowed for consumption (Decreases when Prepayment is enabled)", nullptr, 0, ExposeCategory::Diagnostic},
    {"energy_balance_add", ExposeType::Numeric, Access::StateSet, "kWh", "Add an amount of energy to the balance", nullptr, 0, ExposeCategory::Config, 0, 99999900, 1, 2},
    {"energy_balance_reset", ExposeType::Enum, Access::StateSet, nullptr, "Set the energy balance to zero", kEnum_D5Z_energy_balance_reset, 1, ExposeCategory::Config},
    {"leakage_current_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Automatically switch OFF the circuit when the leakage current is above the limit (Default ON)", nullptr, 0, ExposeCategory::Config},
    {"leakage_current_threshold", ExposeType::Numeric, Access::StateSet, "mA", "Leakage current limit (Default 50mA)", nullptr, 0, ExposeCategory::Config, 1, 99, 1},
    {"device_temperature_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Automatically switch OFF the circuit when the measured temperature exceeds the limit (Default ON)", nullptr, 0, ExposeCategory::Config},
    {"device_temperature_threshold", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature limit (Default 80\xc2\xb0""C)", nullptr, 0, ExposeCategory::Config, 10, 85, 1},
    {"over_current_threshold_time", ExposeType::Numeric, Access::StateSet, "s", "Time overcurrent is allowed before the circuit is switched OFF (Default 0s)", nullptr, 0, ExposeCategory::Config, 0, 999, 1},
    {"over_current_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Automatically switch OFF the circuit when the circuit draws more current than the limit (Default ON)", nullptr, 0, ExposeCategory::Config},
    {"over_current_threshold", ExposeType::Numeric, Access::StateSet, "A", "Current upper limit (Default 63A)", nullptr, 0, ExposeCategory::Config, 10, 800, 1, 1},
    {"over_voltage_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Automatically switch OFF the circuit when the voltage is above the limit (Default ON)", nullptr, 0, ExposeCategory::Config},
    {"over_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Voltage upper limit (Default 275V)", nullptr, 0, ExposeCategory::Config, 120, 300, 1},
    {"under_voltage_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Automatically switch OFF the circuit when the voltage is below the limit (Default ON)", nullptr, 0, ExposeCategory::Config},
    {"under_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Voltage lower limit (Default 175V)", nullptr, 0, ExposeCategory::Config, 80, 210, 1},
    {"lost_flow_alarm", ExposeType::Binary, Access::StateSet, nullptr, "Unknown", nullptr, 0, ExposeCategory::Config},
    {"lost_flow_threshold", ExposeType::Numeric, Access::StateSet, "A", "Unknown", nullptr, 0, ExposeCategory::Config, 10, 1000, 1, 1},
    {"lost_flow_threshold_time", ExposeType::Numeric, Access::StateSet, "s", "Unknown (Default 0s)", nullptr, 0, ExposeCategory::Config, 0, 999, 1},
};

static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus[]  = { "_TZE204_t9ffmdin" };

}  // namespace

extern const PreparedDefinition kDefNou__TZE204_t9ffmdin{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="D5Z", .vendor="Nous",
    .meta=nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=kTzWords, .to_zigbee_count=sizeof(kTzWords)/sizeof(kTzWords[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};

}  // namespace zhc::devices::nous
