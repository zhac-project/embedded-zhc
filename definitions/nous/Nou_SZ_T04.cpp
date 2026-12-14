// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Nous SZ-T04 — graduated from generated/ to wire Tuya-DP decode.
// Temperature & humidity sensor with clock (TS0601, multiple TZE200 manufacturers).
// Streams every channel over manuSpecificTuya (0xEF00) DP, not the standard
// genPowerCfg/msTemperature clusters. The generated def carried kFzBattery
// (genPowerCfg) only, so temperature/humidity/battery never decoded. Wire the
// generic Tuya-DP decoder with the z2m legacy DP map.
// White-label: Tuya TH01Z (_TZE200_locansqn).
// z2m-source: nous.ts #SZ-T04 + lib/legacy.ts fz.nous_lcd_temperature_humidity_sensor.
//   DP 1=temperature/10, 2=humidity, 4=battery, 9=temperature_unit_convert,
//   10=max_temperature/10, 11=min_temperature/10, 12=max_humidity,
//   13=min_humidity, 14=temperature_alarm, 15=humidity_alarm,
//   17=temperature_report_interval, 18=humidity_report_interval,
//   19=temperature_sensitivity/10, 20=humidity_sensitivity.
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows.
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::nous {
namespace {
static constexpr const auto& kTempUnit_SZ_T04 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;
static constexpr const auto& kAlarm_SZ_T04 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_51688a54167e;
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_SZ_T04[] = {
    { 1,  "temperature",                 ::zhc::TuyaDpType::Numeric, 10, nullptr,          0, 0 },
    { 2,  "humidity",                    ::zhc::TuyaDpType::Numeric, 1,  nullptr,          0, 0 },
    { 4,  "battery",                     ::zhc::TuyaDpType::Numeric, 1,  nullptr,          0, 0 },
    { 9,  "temperature_unit_convert",    ::zhc::TuyaDpType::Enum,    0,  kTempUnit_SZ_T04, 2, 0 },
    { 10, "max_temperature",             ::zhc::TuyaDpType::Numeric, 10, nullptr,          0, 0 },
    { 11, "min_temperature",             ::zhc::TuyaDpType::Numeric, 10, nullptr,          0, 0 },
    { 12, "max_humidity",                ::zhc::TuyaDpType::Numeric, 1,  nullptr,          0, 0 },
    { 13, "min_humidity",                ::zhc::TuyaDpType::Numeric, 1,  nullptr,          0, 0 },
    { 14, "temperature_alarm",           ::zhc::TuyaDpType::Enum,    0,  kAlarm_SZ_T04,    3, 0 },
    { 15, "humidity_alarm",              ::zhc::TuyaDpType::Enum,    0,  kAlarm_SZ_T04,    3, 0 },
    { 17, "temperature_report_interval", ::zhc::TuyaDpType::Numeric, 1,  nullptr,          0, 0 },
    { 18, "humidity_report_interval",    ::zhc::TuyaDpType::Numeric, 1,  nullptr,          0, 0 },
    { 19, "temperature_sensitivity",     ::zhc::TuyaDpType::Numeric, 10, nullptr,          0, 0 },
    { 20, "humidity_sensitivity",        ::zhc::TuyaDpType::Numeric, 1,  nullptr,          0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_SZ_T04{
    kEntries_SZ_T04, sizeof(kEntries_SZ_T04) / sizeof(kEntries_SZ_T04[0]) };
constexpr FzConverter kFzDp_SZ_T04{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap_SZ_T04,
};
const FzConverter* const kFz_SZ_T04[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp_SZ_T04,
};

constexpr const char* kModels_SZ_T04[] = { "TS0601" };
constexpr const char* kManus_SZ_T04[] = {
    "_TZE200_lve3dvpy", "_TZE200_c7emyjom", "_TZE200_locansqn", "_TZE200_qrztc3ev",
    "_TZE200_snloy4rw", "_TZE200_eanjj2pa", "_TZE200_ydrdfkim", "_TZE284_locansqn",
};

constexpr const char* kEnum_SZ_T04_temperature_unit_convert[] = { "celsius", "fahrenheit" };
constexpr const char* kEnum_SZ_T04_temperature_alarm[] = { "canceled", "lower_alarm", "upper_alarm" };
constexpr const char* kEnum_SZ_T04_humidity_alarm[] = { "canceled", "lower_alarm", "upper_alarm" };
constexpr Expose kExp_SZ_T04[] = {
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"temperature_report_interval", ExposeType::Numeric, Access::StateSet, "min", "Temperature Report interval", nullptr, 0, ExposeCategory::State, 5, 120, 5},
    {"humidity_report_interval", ExposeType::Numeric, Access::StateSet, "min", "Humidity Report interval", nullptr, 0, ExposeCategory::State, 5, 120, 5},
    {"temperature_unit_convert", ExposeType::Enum, Access::StateSet, nullptr, "Current display unit", kEnum_SZ_T04_temperature_unit_convert, 2},
    {"temperature_alarm", ExposeType::Enum, Access::State, nullptr, "Temperature alarm status", kEnum_SZ_T04_temperature_alarm, 3},
    {"max_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Alarm temperature max", nullptr, 0, ExposeCategory::State, -20, 60},
    {"min_temperature", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Alarm temperature min", nullptr, 0, ExposeCategory::State, -20, 60},
    {"temperature_sensitivity", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature sensitivity", nullptr, 0, ExposeCategory::State, 1, 500, 1, 1},
    {"humidity_alarm", ExposeType::Enum, Access::State, nullptr, "Humidity alarm status", kEnum_SZ_T04_humidity_alarm, 3},
    {"max_humidity", ExposeType::Numeric, Access::StateSet, "%", "Alarm humidity max", nullptr, 0, ExposeCategory::State, 0, 100},
    {"min_humidity", ExposeType::Numeric, Access::StateSet, "%", "Alarm humidity min", nullptr, 0, ExposeCategory::State, 0, 100},
    {"humidity_sensitivity", ExposeType::Numeric, Access::StateSet, "%", "Humidity sensitivity", nullptr, 0, ExposeCategory::State, 1, 100, 1},
};
static constexpr const auto& kBind_SZ_T04 = ::zhc::shared_tables::kTbl_BindingSpec_47f6a834d481;
constexpr TzConverter kTzDp_SZ_T04{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_SZ_T04,
};
const TzConverter* const kTz_SZ_T04[] = { &kTzDp_SZ_T04 };
}  // namespace


constexpr WhiteLabel kWhiteLabels_SZ_T04[] = {
    {"Tuya","TH01Z"},
};
extern const PreparedDefinition kDef_SZ_T04{
    .zigbee_models=kModels_SZ_T04, .zigbee_models_count=sizeof(kModels_SZ_T04)/sizeof(kModels_SZ_T04[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_SZ_T04, .manufacturer_names_count=sizeof(kManus_SZ_T04)/sizeof(kManus_SZ_T04[0]),
    .model="SZ-T04", .vendor="Nous",
    .meta=nullptr, .exposes=kExp_SZ_T04, .exposes_count=sizeof(kExp_SZ_T04)/sizeof(kExp_SZ_T04[0]),
    .white_labels=kWhiteLabels_SZ_T04, .white_labels_count=sizeof(kWhiteLabels_SZ_T04)/sizeof(kWhiteLabels_SZ_T04[0]),
    .from_zigbee=kFz_SZ_T04, .from_zigbee_count=sizeof(kFz_SZ_T04)/sizeof(kFz_SZ_T04[0]),
    .to_zigbee=kTz_SZ_T04, .to_zigbee_count=sizeof(kTz_SZ_T04)/sizeof(kTz_SZ_T04[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBind_SZ_T04, .bindings_count=sizeof(kBind_SZ_T04)/sizeof(kBind_SZ_T04[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::nous
