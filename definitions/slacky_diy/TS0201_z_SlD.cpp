// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA TS0201-z-SlD (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: slacky_diy/_attrs.hpp.
// deviceEndpoints: per-endpoint keys suffixed by the endpoint map; device-level keys skip-listed.
// z2m-source: slacky_diy.ts #TS0201-z-SlD.
#include "definitions/slacky_diy/_attrs.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::slacky_diy {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_62be07,
    &kFz_RelativeHumidity_e69174,
    &kFz_OnOffSwitchCfg_ep1_d49fac,
    &kFz_OnOffSwitchCfg_ep2_dcf524,
};
const TzConverter* const kTz[] = {
    &kTz_temperature_offset_a218dd,
    &kTz_humidity_offset_e4d406,
    &kTz_read_interval_47f1c2,
    &kTz_enabling_repeat_command_8eba95,
    &kTz_enabling_temperature_control_a4dea9,
    &kTz_low_temperature_6e92f6,
    &kTz_high_temperature_8268f0,
    &kTz_temperature_actions_783176,
    &kTz_enabling_humidity_control_eddb12,
    &kTz_low_humidity_89b765,
    &kTz_high_humidity_e5a3bd,
    &kTz_humidity_actions_af6d57,
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Offset to add/subtract to the inside temperature", nullptr, 0, ExposeCategory::Config, -5, 5, 0},
    {"humidity_offset", ExposeType::Numeric, Access::StateSet, "%", "Offset to add/subtract to the inside humidity", nullptr, 0, ExposeCategory::Config, -10, 10, 1},
    {"read_interval", ExposeType::Numeric, Access::StateSet, "Sec", "Sensors reading period", nullptr, 0, ExposeCategory::Config, 5, 600, 1},
    {"enabling_repeat_command", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables repeat command", nullptr, 0, ExposeCategory::Config},
    {"enabling_temperature_control", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables Tempearure control", nullptr, 0, ExposeCategory::Config},
    {"low_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Temperature low turn-off limit", nullptr, 0, ExposeCategory::Config, -40, 125, 0},
    {"high_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Temperature high turn-on limit", nullptr, 0, ExposeCategory::Config, -40, 125, 0},
    {"temperature_actions_1", ExposeType::Enum, Access::StateSet, nullptr, "Heat or cool", kLb_heat_3189c3, sizeof(kLb_heat_3189c3) / sizeof(kLb_heat_3189c3[0]), ExposeCategory::Config},
    {"enabling_humidity_control", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables Humidity control", nullptr, 0, ExposeCategory::Config},
    {"low_humidity", ExposeType::Numeric, Access::StateSet, "%", "Humidity low turn-off limit", nullptr, 0, ExposeCategory::Config, 1, 100, 1},
    {"high_humidity", ExposeType::Numeric, Access::StateSet, "%", "Humidity high turn-on limit", nullptr, 0, ExposeCategory::Config, 1, 100, 1},
    {"humidity_actions_2", ExposeType::Enum, Access::StateSet, nullptr, "Wet or dry", kLb_wet_29c174, sizeof(kLb_wet_29c174) / sizeof(kLb_wet_29c174[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBind[] = { {1, 0x0001}, {0, 0x0402}, {0, 0x0405} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 0, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 0, 0x0000},
    {0, 0x0402, 0x0000, 0x29, 10, 3600, 10, 0x0000},
    {0, 0x0405, 0x0000, 0x21, 10, 3600, 10, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00, 0x20, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00, 0x01, 0xF0, 0x00, 0xF0, 0x09, 0xF0, 0x02, 0xF0, 0x03, 0xF0, 0x04, 0xF0 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00, 0x05, 0xF0, 0x06, 0xF0, 0x07, 0xF0, 0x08, 0xF0 };
constexpr std::uint8_t kRead3[] = { 0x10, 0x00, 0x10, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0001, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0402, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0405, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0007, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead3, sizeof(kRead3), 0, 0x0000 },
};
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr const char* kSkip[] = {
    "battery", "battery_low", "enabling_humidity_control", "enabling_repeat_command", "enabling_temperature_control", "high_humidity",
    "high_temperature", "humidity", "humidity_offset", "low_humidity", "low_temperature", "read_interval",
    "temperature", "temperature_offset", "voltage",
};
constexpr const char* kModels[] = { "TS0201-z-SlD", "TS0201-z15-SlD", "TS0201-z21-SlD", "TS0201-z22-SlD", "TS0201-z23-SlD", "TS0201-z24-SlD", "TS0201-z28-SlD", "TS0201-z29-SlD" };

}  // namespace

extern const PreparedDefinition kDef_TS0201_z_SlD{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TS0201-z-SlD", .vendor="SlackyDiy",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

}  // namespace zhc::devices::slacky_diy
