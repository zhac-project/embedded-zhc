// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Haozee HZ-SL10 soil moisture sensor (z2m v26.76.0 parity).
// Matched by zigbeeModel "ZG-303B"/"ZG-303L" (no manufacturerName fingerprint in z2m).
// temperature /10; temperature_calibration /10 signed (localTempCalibration3);
// soil_calibration /1 signed (localTempCalibration2); other numerics raw.
// Re-verified against z2m v26.92.0: upstream replaced the localTempCalibrationN
// helpers with plain divideBy10 / raw, which confirms both divisors here were
// already right. The one real change was illuminance moving DP103 -> DP105.
// z2m-source: tuya.ts #HZ-SL10
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: illuminance, illuminance_sampling.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kUnit = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::binary(106,"dry"),
    ::zhc::tuya::dp::numeric(5,"temperature",10),
    ::zhc::tuya::dp::numeric(3,"soil_moisture",1),
    ::zhc::tuya::dp::numeric(15,"battery",1),
    ::zhc::tuya::dp::enum_lookup(9,"temperature_unit",kUnit,2),
    ::zhc::tuya::dp::lookup_twin(9,"temperature_unit",kUnit,2,::zhc::TuyaDpType::Numeric),   // z2m temperatureUnit is a value datapoint: its own report decodes (Q4)
    ::zhc::tuya::dp::numeric(104,"temperature_calibration",10),
    ::zhc::tuya::dp::numeric(102,"soil_calibration",1),
    ::zhc::tuya::dp::numeric(111,"temperature_sampling",1),
    ::zhc::tuya::dp::numeric(112,"soil_sampling",1),
    ::zhc::tuya::dp::numeric(110,"soil_warning",1),
    // z2m v26.92.0 moved illuminance from DP103 to DP105. Decoding it off 103
    // read whatever that datapoint now carries, not the light level.
    ::zhc::tuya::dp::numeric(105,"illuminance",1),
    ::zhc::tuya::dp::numeric(107,"illuminance_sampling",1)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,13}; };
// z2m writes temperature_unit / the calibrations / the samplings / soil_warning (meta.tuyaDatapoints with a `to`): the read + write bundle.
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"ZG-303B","ZG-303L"};
constexpr const char* kEnum_HZ_SL10_temperature_unit[] = { "celsius", "fahrenheit" };
constexpr Expose kExp[] = {
    {"dry", ExposeType::Binary, Access::State, nullptr, "Water shortage warning", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", "Measured soil moisture value", nullptr, 0},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, "Temperature unit", kEnum_HZ_SL10_temperature_unit, 2},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature calibration", nullptr, 0, ExposeCategory::State, -20, 20, 1, 1},
    {"soil_calibration", ExposeType::Numeric, Access::StateSet, "%", "Offset for measured soil moisture", nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"temperature_sampling", ExposeType::Numeric, Access::StateSet, "s", "Air temperature and humidity sampling", nullptr, 0, ExposeCategory::State, 5, 3600, 1},
    {"soil_sampling", ExposeType::Numeric, Access::StateSet, "s", "Time interval between soil samplings", nullptr, 0, ExposeCategory::State, 5, 3600, 1},
    {"soil_warning", ExposeType::Numeric, Access::StateSet, "%", "Soil water shortage humidity value", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    // ZG-303L only in z2m (device.modelID === "ZG-303L", tuya.ts:31697-31713); this definition serves both ids, so both rows are listed, as z2m's ZG-303L list has them.
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"illuminance_sampling", ExposeType::Numeric, Access::StateSet, "s", "Brightness acquisition interval (refresh and update only while active)", nullptr, 0, ExposeCategory::State, 5, 3600, 1},
};
}
extern const PreparedDefinition kDef_HZ_SL10{
    .zigbee_models=kM,.zigbee_models_count=2,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr,.manufacturer_names_count=0,.model="HZ-SL10",
    .vendor="Haozee",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };
}  // namespace zhc::devices::tuya
