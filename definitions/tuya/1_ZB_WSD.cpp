// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Scimagic 1-ZB-WSD smart temperature and humidity switch (thermostat / hygrostat), TS0001 / _TZE21C_dohbhb5k and _TZE21C_i2ij4rb3, z2m
// tuya.ts:26601-26707 (tuyaBase({dp: true}), meta.tuyaDatapoints). `_TZE21C_dohbhb5k` was a battery stub (state / battery / voltage over ZCL, model
// TYONOFFTS) and `_TZE21C_i2ij4rb3` the plain TS0001 on/off switch; neither decoded a datapoint.
//   DP2 state, DP27 temperature /10, DP46 humidity, DP30 temperature_calibration /2, DP47 humidity_calibration, DP29 temperature_range /10,
//   DP9 auto_work, DP22 temperature_target /10, DP41 humidity_target, DP42 humidity_range, DP8 mode {heating 0, dehumidify 1, cooling 2, wet 3}
//   (a plain-number lookup in z2m: the Enum row writes, a decode-only Numeric twin reads, Q4), DP56 delay, DP55 delay_time (minutes).
// z2m decodes all thirteen rows for both manufacturers; its expose list is a function of the manufacturer (tuya.ts:26607-26689): the humidity
// exposes and the words dehumidify / wet are only on `_TZE21C_i2ij4rb3`. So the two manufacturers are two definitions with one model and one
// datapoint table. Binds nothing, sets no power source; the magic packet at configure.
// z2m-source: tuya.ts #1-ZB-WSD.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"

namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kMode[] = { {0, "heating"}, {1, "dehumidify"}, {2, "cooling"}, {3, "wet"} };
constexpr std::uint8_t kModeN = sizeof(kMode) / sizeof(kMode[0]);
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::binary(0x02, "state"),
        ::zhc::tuya::dp::numeric(0x1b, "temperature", 10),
        ::zhc::tuya::dp::numeric(0x2e, "humidity", 1),
        ::zhc::tuya::dp::numeric(0x1e, "temperature_calibration", 2),
        ::zhc::tuya::dp::numeric(0x1d, "temperature_range", 10),
        ::zhc::tuya::dp::binary(0x09, "auto_work"),
        ::zhc::tuya::dp::numeric(0x16, "temperature_target", 10),
        ::zhc::tuya::dp::enum_lookup(0x08, "mode", kMode, kModeN),
        ::zhc::tuya::dp::lookup_twin(0x08, "mode", kMode, kModeN, ::zhc::TuyaDpType::Numeric),
        ::zhc::tuya::dp::binary(0x38, "delay"),
        ::zhc::tuya::dp::numeric(0x37, "delay_time", 1),
        ::zhc::tuya::dp::numeric(0x29, "humidity_target", 1),
        ::zhc::tuya::dp::numeric(0x2a, "humidity_range", 1),
        ::zhc::tuya::dp::numeric(0x2f, "humidity_calibration", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kModeBoth[] = { "heating", "cooling" };                                  // `_TZE21C_dohbhb5k`
constexpr const char* kModeAll[]  = { "heating", "dehumidify", "cooling", "wet" };             // `_TZE21C_i2ij4rb3`
// z2m's own lists and order (tuya.ts:26607-26689); steps of 0.5 / 0.1 are value_decimals 1 (bounds and step count in tenths).
constexpr Expose kExpDohbhb5k[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature calibration", nullptr, 0, ExposeCategory::State, -100, 100, 5, 1},
    {"auto_work", ExposeType::Binary, Access::StateSet, nullptr, "Auto work mode", nullptr, 0},
    {"temperature_target", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature target", nullptr, 0, ExposeCategory::State, -1000, 1000, 5, 1},
    {"temperature_range", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Keep the temperature in a range", nullptr, 0, ExposeCategory::State, 10, 100, 1, 1},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, "Work mode", kModeBoth, 2},
    {"delay", ExposeType::Binary, Access::StateSet, nullptr, "Switch delay time mode", nullptr, 0},
    {"delay_time", ExposeType::Numeric, Access::StateSet, "minute", "Switch delay time", nullptr, 0, ExposeCategory::State, 0, 10, 1},
};
constexpr Expose kExpI2ij4rb3[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature calibration", nullptr, 0, ExposeCategory::State, -100, 100, 5, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "Humidity calibration", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"auto_work", ExposeType::Binary, Access::StateSet, nullptr, "Auto work mode", nullptr, 0},
    {"temperature_target", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature target", nullptr, 0, ExposeCategory::State, -1000, 1000, 5, 1},
    {"temperature_range", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Keep the temperature in a range", nullptr, 0, ExposeCategory::State, 10, 100, 1, 1},
    {"humidity_range", ExposeType::Numeric, Access::StateSet, "%", "Humidity range / hysteresis", nullptr, 0, ExposeCategory::State, 1, 10, 1},
    {"humidity_target", ExposeType::Numeric, Access::StateSet, "%", "Target humidity", nullptr, 0, ExposeCategory::State, 1, 99, 1},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, "Work mode", kModeAll, 4},
    {"delay", ExposeType::Binary, Access::StateSet, nullptr, "Switch delay time mode", nullptr, 0},
    {"delay_time", ExposeType::Numeric, Access::StateSet, "minute", "Switch delay time", nullptr, 0, ExposeCategory::State, 0, 10, 1},
};
constexpr const char* kM[] = { "TS0001" };
constexpr const char* kNDohbhb5k[] = { "_TZE21C_dohbhb5k" };
constexpr const char* kNI2ij4rb3[] = { "_TZE21C_i2ij4rb3" };
}  // namespace

extern const PreparedDefinition kDef_1_ZB_WSD{
    .zigbee_models=kM, .zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNDohbhb5k, .manufacturer_names_count=1,
    .model="1-ZB-WSD", .vendor="Scimagic",
    .meta=nullptr, .exposes=kExpDohbhb5k, .exposes_count=sizeof(kExpDohbhb5k)/sizeof(kExpDohbhb5k[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

extern const PreparedDefinition kDef_1_ZB_WSD_i2ij4rb3{
    .zigbee_models=kM, .zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNI2ij4rb3, .manufacturer_names_count=1,
    .model="1-ZB-WSD", .vendor="Scimagic",
    .meta=nullptr, .exposes=kExpI2ij4rb3, .exposes_count=sizeof(kExpI2ij4rb3)/sizeof(kExpI2ij4rb3[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
