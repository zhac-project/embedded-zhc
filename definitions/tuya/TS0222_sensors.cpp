// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0222 battery sensors with illuminance (non-DP), four z2m definitions. They replace the neutered
// generated stubs Gen__TZ3000_kky16aay / _ceplrhnu / _8uxxzz4b / _9kbbfeho / _l6rsaipj / _t9qqxn70 / _j6adk9id
// (model ids that could never match).
// z2m (tuya.ts):
//   TS0222_temperature_humidity (_TZ3000_kky16aay, _TZE204_myd45weu, _TZ3000_ceplrhnu; white label Tuya QT-07S):
//     fzLocal.TS0222_humidity (fz.humidity x 10, i.e. measuredValue / 10), fz.battery, fz.temperature;
//     exposes battery / temperature / humidity; m.illuminance().
//   TS0222_light (_TZ3000_8uxxzz4b, _9kbbfeho, _l6rsaipj; white label Moes ZSS-QT-LS-C): fz.battery; battery;
//     m.illuminance().
//   THE01860A (_TZ3000_t9qqxn70): fz.humidity, fz.battery, fz.temperature; m.illuminance().
//   TS0222_solar_light (_TZ3000_j6adk9id): m.illuminance(), m.battery().
//   Configure: tuya.configureMagicPacket; m.illuminance binds msIlluminanceMeasurement and reports measuredValue
//   {10 s, 1 h, 5}; m.battery (solar) binds genPowerCfg and reports batteryPercentageRemaining {1 h, MAX, 10}.
// Deferred: configure reads of reported attributes.
// z2m-source: tuya.ts #TS0222_temperature_humidity #TS0222_light #THE01860A #TS0222_solar_light
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::tuya {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclAttrRow kHumRows[] = { {0x0000, "humidity", 10} };
constexpr g::ZclAttrMap kHumMap{ kHumRows, 1 };
constexpr FzConverter kFzHumidityX10 = g::zcl_attr_fz("msRelativeHumidity", &kHumMap);   // fzLocal.TS0222_humidity

const FzConverter* const kFzTh[] = { &kFzHumidityX10, &g::kFzBattery, &g::kFzTemperature, &g::kFzIlluminance };
const FzConverter* const kFzLight[] = { &g::kFzBattery, &g::kFzIlluminance };
const FzConverter* const kFzThe[] = { &g::kFzHumidity, &g::kFzBattery, &g::kFzTemperature, &g::kFzIlluminance };

#define DEG "\xC2\xB0""C"
#define BATTERY {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, \
    ExposeCategory::Diagnostic, 0, 100, 0}
#define TEMPERATURE {"temperature", ExposeType::Numeric, Access::State, DEG, "Measured temperature value", nullptr, 0}
#define HUMIDITY {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0}
#define ILLUMINANCE {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0}
constexpr Expose kExpTh[] = { BATTERY, TEMPERATURE, HUMIDITY, ILLUMINANCE };
constexpr Expose kExpLight[] = { BATTERY, ILLUMINANCE };
constexpr Expose kExpSolar[] = { ILLUMINANCE, BATTERY };
#undef DEG
#undef BATTERY
#undef TEMPERATURE
#undef HUMIDITY
#undef ILLUMINANCE

constexpr BindingSpec kBindLux[] = { {0, 0x0400} };
constexpr ReportingSpec kRepLux[] = { {0, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0} };
constexpr BindingSpec kBindSolar[] = { {0, 0x0400}, {0, 0x0001} };
constexpr ReportingSpec kRepSolar[] = {
    {0, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0}, {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0} };

// z2m tuya.fingerprint("TS0222", [...]): model TS0222 + an exact manufacturer list (the hub's Tuya pass).
constexpr const char* kModelTs0222[] = { "TS0222" };
constexpr const char* kManuTh[] = { "_TZ3000_kky16aay", "_TZE204_myd45weu", "_TZ3000_ceplrhnu" };
constexpr const char* kManuLight[] = { "_TZ3000_8uxxzz4b", "_TZ3000_9kbbfeho", "_TZ3000_l6rsaipj" };
constexpr const char* kManuThe[] = { "_TZ3000_t9qqxn70" };
constexpr const char* kManuSolar[] = { "_TZ3000_j6adk9id" };
constexpr WhiteLabel kWlTh[] = { {"Tuya", "QT-07S"} };
constexpr WhiteLabel kWlLight[] = { {"Moes", "ZSS-QT-LS-C"} };
}  // namespace

#define CNT(a) sizeof(a) / sizeof(a[0])
#define TS0222_DEF(var, mdl, fp, exp, fz, wl, wln, bind, rep, ps)                                           \
    extern const PreparedDefinition var{                                                                    \
        .zigbee_models = kModelTs0222, .zigbee_models_count = 1, .manufacturer_name_prefix = nullptr,        \
        .manufacturer_names = fp, .manufacturer_names_count = CNT(fp), .model = mdl, .vendor = "Tuya",      \
        .meta = nullptr, .exposes = exp, .exposes_count = CNT(exp), .white_labels = wl,                     \
        .white_labels_count = wln, .from_zigbee = fz, .from_zigbee_count = CNT(fz), .to_zigbee = nullptr,  \
        .to_zigbee_count = 0, .configure = nullptr, .on_event = nullptr, .bindings = bind,                  \
        .bindings_count = CNT(bind), .reports = rep, .reports_count = CNT(rep),                             \
        .config_steps = ::zhc::tuya::kConfigStepsTuyaMagicPacket,                                           \
        .config_steps_count = ::zhc::tuya::kConfigStepsTuyaMagicPacketCount,                                \
        .power_source_when_unknown = ps, };
TS0222_DEF(kDefTS0222_temperature_humidity, "TS0222_temperature_humidity", kManuTh, kExpTh, kFzTh, kWlTh, 1,
           kBindLux, kRepLux, 0)
TS0222_DEF(kDefTS0222_light, "TS0222_light", kManuLight, kExpLight, kFzLight, kWlLight, 1, kBindLux, kRepLux, 0)
TS0222_DEF(kDefTHE01860A, "THE01860A", kManuThe, kExpTh, kFzThe, nullptr, 0, kBindLux, kRepLux, 0)
// z2m tuya.ts:16283: m.illuminance() + m.battery() -> "Battery" when unknown (the other three set none).
TS0222_DEF(kDefTS0222_solar_light, "TS0222_solar_light", kManuSolar, kExpSolar, kFzLight, nullptr, 0, kBindSolar,
           kRepSolar, 0x03)
#undef TS0222_DEF
#undef CNT

}  // namespace zhc::devices::tuya
