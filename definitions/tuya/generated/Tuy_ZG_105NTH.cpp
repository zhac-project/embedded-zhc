// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Excellux ZG-105NTH temperature and humidity sensor with probe (Excellux / NTCHT01, NTCHT02, NTCHT03), z2m tuya.ts:29955-30082
// (tuyaBase({dp: true}), meta.tuyaDatapoints). Was a generated min stub (a `state` / `battery` / `voltage` list, genOnOff / genPowerCfg
// binds) that decoded no datapoint.
//   DP1 probe_temperature /10, DP4 battery, DP5 temperature /100, DP101 sampling_interval, DP108 probe_temperature_calibration /10,
//   DP109 / DP110 probe_temperature_v0_set / _v1_set /10, DP112 probe_temperature_warning, DP114 temperature_calibration /100,
//   DP115 / DP116 temperature_v0_set / _v1_set /100, DP117 temperature_warning, DP118 humidity /100, DP119 humidity_calibration /100,
//   DP120 / DP121 humidity_v0_set / _v1_set /100, DP122 humidity_warning; the warnings are {none 0, low 1, high 2}. Binds nothing.
// z2m-source: tuya.ts #ZG-105NTH.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kNoneLowHigh = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7c834bd6cc34;
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::numeric(1, "probe_temperature", 10),
        ::zhc::tuya::dp::numeric(4, "battery", 1),
        ::zhc::tuya::dp::numeric(5, "temperature", 100),
        ::zhc::tuya::dp::numeric(101, "sampling_interval", 1),
        ::zhc::tuya::dp::numeric(108, "probe_temperature_calibration", 10),
        ::zhc::tuya::dp::numeric(109, "probe_temperature_v0_set", 10),
        ::zhc::tuya::dp::numeric(110, "probe_temperature_v1_set", 10),
        ::zhc::tuya::dp::enum_lookup(112, "probe_temperature_warning", kNoneLowHigh, 3),
        ::zhc::tuya::dp::numeric(114, "temperature_calibration", 100),
        ::zhc::tuya::dp::numeric(115, "temperature_v0_set", 100),
        ::zhc::tuya::dp::numeric(116, "temperature_v1_set", 100),
        ::zhc::tuya::dp::enum_lookup(117, "temperature_warning", kNoneLowHigh, 3),
        ::zhc::tuya::dp::numeric(118, "humidity", 100),
        ::zhc::tuya::dp::numeric(119, "humidity_calibration", 100),
        ::zhc::tuya::dp::numeric(120, "humidity_v0_set", 100),
        ::zhc::tuya::dp::numeric(121, "humidity_v1_set", 100),
        ::zhc::tuya::dp::enum_lookup(122, "humidity_warning", kNoneLowHigh, 3),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kOptsWarning[] = { "none", "low", "high" };
// z2m's own list and order (tuya.ts:29963-30059); steps of 0.1 / 0.01 are value_decimals 1 / 2 (bounds and step count in tenths / hundredths).
constexpr Expose kExp[] = {
    {"probe_temperature_warning", ExposeType::Enum, Access::State, nullptr,
     "Probe temperature sensor warning. Low: temperature is lower than v0 and v1. High: temperature is higher than v0 and v1", kOptsWarning, 3},
    {"temperature_warning", ExposeType::Enum, Access::State, nullptr,
     "Temperature warning. Low: temperature is lower than v0 and v1. High: temperature is higher than v0 and v1", kOptsWarning, 3},
    {"humidity_warning", ExposeType::Enum, Access::State, nullptr,
     "Humidity warning. Low: humidity is lower than v0 and v1. High: humidity is higher than v0 and v1", kOptsWarning, 3},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"probe_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Probe temperature sensor", nullptr, 0, ExposeCategory::State, -400, 1200, 1, 1},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"sampling_interval", ExposeType::Numeric, Access::StateSet, "s", "Sampling interval", nullptr, 0, ExposeCategory::State, 5, 1200, 5},
    {"probe_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Probe temperature sensor calibration", nullptr, 0, ExposeCategory::State, -20, 20, 1, 1},
    {"probe_temperature_v0_set", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Probe temperature sensor v0 threshold setting", nullptr, 0, ExposeCategory::State, -400, 1250, 1, 1},
    {"probe_temperature_v1_set", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Probe temperature sensor v1 threshold setting", nullptr, 0, ExposeCategory::State, -400, 1250, 1, 1},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature calibration", nullptr, 0, ExposeCategory::State, -200, 200, 1, 2},
    {"temperature_v0_set", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature v0 threshold setting", nullptr, 0, ExposeCategory::State, -4000, 8500, 1, 2},
    {"temperature_v1_set", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature v1 threshold setting", nullptr, 0, ExposeCategory::State, -4000, 8500, 1, 2},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "Humidity calibration", nullptr, 0, ExposeCategory::State, -1000, 1000, 1, 2},
    {"humidity_v0_set", ExposeType::Numeric, Access::StateSet, "%", "Humidity v0 threshold setting", nullptr, 0, ExposeCategory::State, 0, 10000, 1, 2},
    {"humidity_v1_set", ExposeType::Numeric, Access::StateSet, "%", "Humidity v1 threshold setting", nullptr, 0, ExposeCategory::State, 0, 10000, 1, 2},
};
constexpr const char* kModels_ZG_105NTH[] = { "Excellux" };
constexpr const char* kManus_ZG_105NTH[] = { "NTCHT01", "NTCHT02", "NTCHT03" };
}  // namespace

static constexpr const auto& kWL_kDef_ZG_105NTH = ::zhc::tuya::z2m_white_labels::kZG_105NTH;
extern const PreparedDefinition kDef_ZG_105NTH{
    .zigbee_models=kModels_ZG_105NTH, .zigbee_models_count=sizeof(kModels_ZG_105NTH)/sizeof(kModels_ZG_105NTH[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZG_105NTH, .manufacturer_names_count=sizeof(kManus_ZG_105NTH)/sizeof(kManus_ZG_105NTH[0]),
    .model="ZG-105NTH", .vendor="Excellux",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL_kDef_ZG_105NTH, .white_labels_count=sizeof(kWL_kDef_ZG_105NTH)/sizeof(kWL_kDef_ZG_105NTH[0]),
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
