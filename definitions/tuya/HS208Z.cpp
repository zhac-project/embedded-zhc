// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: HYSYIOT HS208Z PIR + 24 GHz presence sensor (z2m v26.113.0, #13269).
// Upstream matches TS0202 + `_TZD200_sjjp9bti`, or the zigbeeModel HS208Z alone; the
// matcher's manufacturer list applies to every listed model, so the bare-model
// fingerprint is an any-manufacturer row (W6-T1).
// z2m v26.125.0: occupancy and battery moved off DP1/DP4 onto ZCL
// (iasZoneAlarm occupancy alarm_1 + m.battery: genPowerCfg bind and
// percentage reporting 1 h / max / 10); the DP rows are gone upstream.
// z2m-source: tuya.ts #HS208Z.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kBatteryState3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163;
static constexpr const auto& kPirSensitivity9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163;
constexpr ::zhc::tuya::TuyaEnumEntry kMotionState105[] = { {0,"none"}, {1,"move"}, {2,"Micro-move"}, {3,"static"} };
static constexpr const auto& kTemperatureUnit109 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;
static constexpr const auto& kMotionDetectionMode122 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b35b1292fc0d;
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        { 3, "battery_state", ::zhc::TuyaDpType::Numeric, 1, kBatteryState3, 3, ::zhc::tuya::kTuyaDpFlagNumericLookup },
        { 9, "pir_sensitivity", ::zhc::TuyaDpType::Numeric, 1, kPirSensitivity9, 3, ::zhc::tuya::kTuyaDpFlagNumericLookup },
        ::zhc::tuya::dp::numeric(11, "illuminance", 1),
        ::zhc::tuya::dp::numeric(12, "pir_delay", 1),
        ::zhc::tuya::dp::numeric(101, "light_sensor_time", 1),
        ::zhc::tuya::dp::binary(102, "vibration"),
        ::zhc::tuya::dp::numeric(103, "detection_distance", 1),
        ::zhc::tuya::dp::numeric(104, "static_sensitivity", 1),
        { 105, "motion_state", ::zhc::TuyaDpType::Numeric, 1, kMotionState105, 4, ::zhc::tuya::kTuyaDpFlagNumericLookup },
        ::zhc::tuya::dp::numeric(106, "temperature_calibration", 10),
        ::zhc::tuya::dp::binary(107, "indicator"),
        ::zhc::tuya::dp::numeric(108, "humidity_calibration", 1),
        ::zhc::tuya::dp::enum_lookup(109, "temperature_unit", kTemperatureUnit109, 2),
        ::zhc::tuya::dp::numeric(110, "temperature", 10),
        ::zhc::tuya::dp::numeric(111, "humidity", 1),
        ::zhc::tuya::dp::numeric(112, "vibration_sensitivity", 1),
        ::zhc::tuya::dp::numeric(113, "vibration_delay", 1),
        ::zhc::tuya::dp::enum_lookup(122, "motion_detection_mode", kMotionDetectionMode122, 3),
        ::zhc::tuya::dp::numeric(123, "detection_sensitivity", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
// m.iasZoneAlarm({zoneType: "occupancy", zoneAttributes: ["alarm_1"]}): `occupancy` = bit 0 and nothing else, from the status change,
// a zoneStatus report and a read response.
constexpr ::zhc::generic::IasZoneAlarmCfg kIasCfg{ "occupancy", nullptr, ::zhc::generic::kIasAlarm1, false };
constexpr FzConverter kFzIas = ::zhc::generic::ias_zone_alarm_fz(&kIasCfg);
const FzConverter* const kFz[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::factory::detail::BoundFz<cfg>::converter,
    &kFzIas,
    &::zhc::generic::kFzBattery,
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
constexpr const char* kOpts1[] = { "none", "move", "Micro-move", "static" };
constexpr const char* kOpts7[] = { "celsius", "fahrenheit" };
constexpr const char* kOpts8[] = { "low", "middle", "high" };
constexpr const char* kOpts9[] = { "low", "middle", "high" };
constexpr const char* kOpts15[] = { "pir_and_radar", "pir_or_radar", "only_radar" };
constexpr Expose kExp[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"motion_state", ExposeType::Enum, Access::State, nullptr, "Radar Motion State Detail", kOpts1, 4},
    {"vibration", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, "Temperature unit", kOpts7, 2},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, "Battery State", kOpts8, 3},
    {"pir_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "PIR Sensitivity", kOpts9, 3},
    {"pir_delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 30, 120, 0},
    {"light_sensor_time", ExposeType::Numeric, Access::StateSet, nullptr, "Light Sensor Sample Time", nullptr, 0, ExposeCategory::State, 1, 60, 0},
    {"detection_distance", ExposeType::Numeric, Access::StateSet, "cm", "Radar Detection Distance", nullptr, 0, ExposeCategory::State, 1, 500, 0},
    {"static_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Static Detection Sensitivity", nullptr, 0, ExposeCategory::State, 1, 10, 0},
    {"detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Motion Detection Sensitivity", nullptr, 0, ExposeCategory::State, 1, 10, 0},
    {"motion_detection_mode", ExposeType::Enum, Access::StateSet, nullptr, "Motion detection mode", kOpts15, 3},
    {"indicator", ExposeType::Binary, Access::StateSet, nullptr, "LED indicator mode", nullptr, 0},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", "Temperature Calibration", nullptr, 0, ExposeCategory::State, -40, 40, 5, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", "Humidity Calibration", nullptr, 0, ExposeCategory::State, -10, 10, 0},
    {"vibration_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Vibration Sensitivity", nullptr, 0, ExposeCategory::State, 1, 100, 0},
    {"vibration_delay", ExposeType::Numeric, Access::StateSet, "s", "Vibration Clear Delay Time", nullptr, 0, ExposeCategory::State, 1, 1440, 0},
};
constexpr const char* kM[] = { "TS0202" };
constexpr const char* kN[] = { "_TZD200_sjjp9bti" };
}  // namespace

// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDef_HS208Z[] = { {"HS208Z", nullptr} };
extern const PreparedDefinition kDef_HS208Z{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="HS208Z",.vendor="HYSYIOT",.meta=nullptr,
    .exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .bindings=kBindings,.bindings_count=1,
    .reports=kReports,.reports_count=1,
    .power_source_when_unknown=0x03,
    .fingerprints=kAnyManu_kDef_HS208Z, .fingerprints_count=sizeof(kAnyManu_kDef_HS208Z)/sizeof(kAnyManu_kDef_HS208Z[0]),
};

}  // namespace zhc::devices::tuya

namespace zhc::devices::tuya {
namespace {
}  // namespace

}  // namespace zhc::devices::tuya
