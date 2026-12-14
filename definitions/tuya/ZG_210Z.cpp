// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: HOBEIAN ZG-210Z pressure/bed-occupancy sensor (z2m v26.76.0 parity).
// Matched by zigbeeModel "ZG-210Z" (no manufacturerName fingerprint in z2m).
// temperature /10; temperature_calibration /10 signed (localTempCalibration3);
// humidity_calibration /1 signed (localTempCalibration2); other numerics raw.
// z2m-source: hobeian.ts #ZG-210Z
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kPs[]={{0,"none"},{1,"sit"},{2,"sedentary"}};
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::enum_lookup(1,"pressure_state",kPs,3),
    ::zhc::tuya::dp::numeric(2,"current_pressure",1),
    ::zhc::tuya::dp::numeric(101,"temperature",10),
    ::zhc::tuya::dp::numeric(102,"humidity",1),
    ::zhc::tuya::dp::numeric(15,"battery",1),
    ::zhc::tuya::dp::numeric(105,"pressure_intensity",1),
    ::zhc::tuya::dp::numeric(106,"presence_delay",1),
    ::zhc::tuya::dp::numeric(107,"sedentary_reminder",1),
    ::zhc::tuya::dp::numeric(103,"temperature_calibration",10),
    ::zhc::tuya::dp::numeric(104,"humidity_calibration",1)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,10}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;  // z2m: six writable settings (access round 2026-12-14)
constexpr const char* kM[]={"ZG-210Z"};
// z2m hobeian.ts #ZG-210Z exposes: the six settings are writable there (access round 2026-12-14).
constexpr const char* kEnum_ZG_210Z_pressure_state[] = { "none", "sit", "sedentary" };
constexpr Expose kExp[] = {
    {"pressure_state", ExposeType::Enum, Access::State, nullptr, "Pressure state,none: Vacant,sit: Sitting,sedentary: Sedentary", kEnum_ZG_210Z_pressure_state, 3},
    {"current_pressure", ExposeType::Numeric, Access::State, "x", "Sensing pressure value", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"pressure_intensity", ExposeType::Numeric, Access::StateSet, "x", "Set Sensing pressure intensity value", nullptr, 0, ExposeCategory::State, 0, 2000, 1},
    {"presence_delay", ExposeType::Numeric, Access::StateSet, "s", "Delay to report no presence", nullptr, 0, ExposeCategory::State, 0, 3600, 1},
    {"sedentary_reminder", ExposeType::Numeric, Access::StateSet, "minutes", "Set sedentary Reminder Time", nullptr, 0, ExposeCategory::State, 0, 1440, 1},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature calibration", nullptr, 0, ExposeCategory::State, -20, 20, 1, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "Humidity calibration", nullptr, 0, ExposeCategory::State, -30, 30, 1},
};
}
extern const PreparedDefinition kDef_ZG_210Z{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr,.manufacturer_names_count=0,.model="ZG-210Z",
    .vendor="HOBEIAN",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };
}  // namespace zhc::devices::tuya
