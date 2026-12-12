// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Arteco ZS-SF00 soil fertility sensor (Arteco / A89G12C), z2m tuya.ts:29430-29488 (tuyaBase({dp: true}), meta.tuyaDatapoints).
// Was a generated min stub (a `state` / `battery` / `voltage` list, genOnOff / genPowerCfg binds) that decoded no datapoint.
//   DP3 soil_moisture, DP5 temperature /10, DP14 battery, DP101 humidity, DP102 illuminance, DP103 soil_sampling, DP104 soil_calibration,
//   DP105 humidity_calibration, DP106 illuminance_calibration, DP107 temperature_calibration /10, DP110 soil_warning,
//   DP111 water_warning {none 0, alarm 1}, DP112 soil_fertility, DP114 soil_fertility_warning_setting, DP115 soil_fertility_warning {none, alarm}.
// Seven settings are writable (soil_sampling, the four calibrations, soil_warning, soil_fertility_warning_setting). Binds nothing.
// z2m-source: tuya.ts #ZS-SF00.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kNoneAlarm = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ca8cce472f67;
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::numeric(3, "soil_moisture", 1),
        ::zhc::tuya::dp::numeric(5, "temperature", 10),
        ::zhc::tuya::dp::numeric(14, "battery", 1),
        ::zhc::tuya::dp::numeric(101, "humidity", 1),
        ::zhc::tuya::dp::numeric(102, "illuminance", 1),
        ::zhc::tuya::dp::numeric(103, "soil_sampling", 1),
        ::zhc::tuya::dp::numeric(104, "soil_calibration", 1),
        ::zhc::tuya::dp::numeric(105, "humidity_calibration", 1),
        ::zhc::tuya::dp::numeric(106, "illuminance_calibration", 1),
        ::zhc::tuya::dp::numeric(107, "temperature_calibration", 10),
        ::zhc::tuya::dp::numeric(110, "soil_warning", 1),
        ::zhc::tuya::dp::enum_lookup(111, "water_warning", kNoneAlarm, 2),
        ::zhc::tuya::dp::numeric(112, "soil_fertility", 1),
        ::zhc::tuya::dp::numeric(114, "soil_fertility_warning_setting", 1),
        ::zhc::tuya::dp::enum_lookup(115, "soil_fertility_warning", kNoneAlarm, 2),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kOptsAlarm[] = { "none", "alarm" };
// z2m's own list and order (tuya.ts:29434-29466, lib/tuya.ts:781-830); the temperature calibration step 0.1 is value_decimals 1.
constexpr Expose kExp[] = {
    {"water_warning", ExposeType::Enum, Access::State, nullptr, "Water shortage warning", kOptsAlarm, 2},
    {"soil_fertility_warning", ExposeType::Enum, Access::State, nullptr, "Soil fertility warning", kOptsAlarm, 2},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", "Measured soil moisture value", nullptr, 0},
    {"soil_fertility", ExposeType::Numeric, Access::State, "\xce\xbc""S/cm", "Soil fertility value,between 0-5000", nullptr, 0, ExposeCategory::State, 0, 5000, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"soil_sampling", ExposeType::Numeric, Access::StateSet, "s", "Time interval between soil samplings", nullptr, 0, ExposeCategory::State, 5, 3600, 1},
    {"soil_calibration", ExposeType::Numeric, Access::StateSet, "%", "Offset for measured soil moisture", nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "Humidity calibration", nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"illuminance_calibration", ExposeType::Numeric, Access::StateSet, "lux", "Illuminance calibration", nullptr, 0, ExposeCategory::State, -15, 1000, 1},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature calibration", nullptr, 0, ExposeCategory::State, -20, 20, 1, 1},
    {"soil_warning", ExposeType::Numeric, Access::StateSet, "%", "Soil water shortage humidity value", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"soil_fertility_warning_setting", ExposeType::Numeric, Access::StateSet, "\xce\xbc""S/cm",
     "When the soil fertility value is lower than what threshold should a warning be issued", nullptr, 0, ExposeCategory::State, 100, 5000, 1},
};
constexpr const char* kModels_ZS_SF00[] = { "Arteco" };
constexpr const char* kManus_ZS_SF00[] = { "A89G12C" };
}  // namespace

extern const PreparedDefinition kDef_ZS_SF00{
    .zigbee_models=kModels_ZS_SF00, .zigbee_models_count=sizeof(kModels_ZS_SF00)/sizeof(kModels_ZS_SF00[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZS_SF00, .manufacturer_names_count=sizeof(kManus_ZS_SF00)/sizeof(kManus_ZS_SF00[0]),
    .model="ZS-SF00", .vendor="Arteco",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
