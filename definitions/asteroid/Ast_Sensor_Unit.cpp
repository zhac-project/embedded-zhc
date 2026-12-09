// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA Sensor Unit T1 Z (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: asteroid/_attrs.hpp.
// z2m-source: asteroid.ts #Sensor Unit T1 Z.
// Tier 3: EFEKTA Sensor Unit TP1 Z (z2m v26.139.0, modernExtend only).
// deviceEndpoints: per-endpoint keys suffixed by the endpoint map; device-level keys skip-listed.
// z2m-source: asteroid.ts #Sensor Unit TP1 Z.
#include "definitions/asteroid/_attrs.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::asteroid {

namespace {

const FzConverter* const kFz_Sensor_Unit_T1_Z[] = {
    &kFz_TemperatureMeasurement_babd5e,
    &kFz_BinaryInput_6b804f,
    &kFz_AnalogOutput_77620e,
    &kFz_BinaryOutput_6fbb4e,
};
const TzConverter* const kTz_Sensor_Unit_T1_Z[] = {
    &kTz_temperature_offset_c62d0c,
    &kTz_reset_pairing_7da7bc,
};
constexpr Expose kExp_Sensor_Unit_T1_Z[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"sensor_status", ExposeType::Binary, Access::State, nullptr, "DS18B20 connection status", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature_offset", ExposeType::Numeric, Access::StateSet, "°C", "Temperature offset", nullptr, 0, ExposeCategory::Config, -100, 100, 1, 1},   // -10..10 step 0.1
    {"reset_pairing", ExposeType::Enum, Access::Set, nullptr, "Reset Zigbee pairing (device leaves the network)", kLb_RESET_f599b5, sizeof(kLb_RESET_f599b5) / sizeof(kLb_RESET_f599b5[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBind_Sensor_Unit_T1_Z[] = { {1, 0x0402}, {1, 0x000F} };
constexpr ReportingSpec kRep_Sensor_Unit_T1_Z[] = {
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
    {1, 0x000F, 0x0055, 0x10, 1, 60, 1, 0x0000},
};
constexpr std::uint8_t kRead0_Sensor_Unit_T1_Z[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1_Sensor_Unit_T1_Z[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead2_Sensor_Unit_T1_Z[] = { 0x55, 0x00 };
constexpr ConfigStep kSteps_Sensor_Unit_T1_Z[] = {
    { ConfigStepOp::Read, 0, 0x0402, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_Sensor_Unit_T1_Z, sizeof(kRead0_Sensor_Unit_T1_Z), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x000F, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1_Sensor_Unit_T1_Z, sizeof(kRead1_Sensor_Unit_T1_Z), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x000D, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2_Sensor_Unit_T1_Z, sizeof(kRead2_Sensor_Unit_T1_Z), 0, 0x0000 },
};
constexpr const char* kModels_Sensor_Unit_T1_Z[] = { "Sensor Unit T1 Z" };

}  // namespace

extern const PreparedDefinition kDef_Sensor_Unit_T1_Z{
    .zigbee_models=kModels_Sensor_Unit_T1_Z, .zigbee_models_count=sizeof(kModels_Sensor_Unit_T1_Z)/sizeof(kModels_Sensor_Unit_T1_Z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Sensor Unit T1 Z", .vendor="AsteroID",
    .meta=nullptr, .exposes=kExp_Sensor_Unit_T1_Z, .exposes_count=sizeof(kExp_Sensor_Unit_T1_Z)/sizeof(kExp_Sensor_Unit_T1_Z[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_Sensor_Unit_T1_Z, .from_zigbee_count=sizeof(kFz_Sensor_Unit_T1_Z)/sizeof(kFz_Sensor_Unit_T1_Z[0]),
    .to_zigbee=kTz_Sensor_Unit_T1_Z, .to_zigbee_count=sizeof(kTz_Sensor_Unit_T1_Z)/sizeof(kTz_Sensor_Unit_T1_Z[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_Sensor_Unit_T1_Z, .bindings_count=sizeof(kBind_Sensor_Unit_T1_Z)/sizeof(kBind_Sensor_Unit_T1_Z[0]),
    .reports=kRep_Sensor_Unit_T1_Z, .reports_count=sizeof(kRep_Sensor_Unit_T1_Z)/sizeof(kRep_Sensor_Unit_T1_Z[0]),
    .config_steps=kSteps_Sensor_Unit_T1_Z, .config_steps_count=sizeof(kSteps_Sensor_Unit_T1_Z)/sizeof(kSteps_Sensor_Unit_T1_Z[0]),
};

namespace {

const FzConverter* const kFz_Sensor_Unit_TP1_Z[] = {
    &kFz_TemperatureMeasurement_babd5e,
    &kFz_PressureMeasurement_8da277,
    &kFz_BinaryInput_6b804f,
    &kFz_AnalogOutput_ep1_7bd04f,
    &kFz_AnalogOutput_ep2_50719f,
    &kFz_BinaryOutput_ep1_36a110,
    &kFz_BinaryOutput_ep2_04fc55,
};
const TzConverter* const kTz_Sensor_Unit_TP1_Z[] = {
    &kTz_temperature_offset_c62d0c,
    &kTz_pressure_offset_2ed5cd,
    &kTz_display_e2977a,
    &kTz_reset_pairing_7da7bc,
};
constexpr Expose kExp_Sensor_Unit_TP1_Z[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"pressure", ExposeType::Numeric, Access::State, "hPa", "The measured liquid pressure", nullptr, 0, ExposeCategory::State},
    {"sensor_status", ExposeType::Binary, Access::State, nullptr, "XDB401 connection status", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature_offset_1", ExposeType::Numeric, Access::StateSet, "°C", "Temperature offset", nullptr, 0, ExposeCategory::Config, -100, 100, 1, 1},   // -10..10 step 0.1
    {"pressure_offset_2", ExposeType::Numeric, Access::StateSet, "bar", "Pressure offset", nullptr, 0, ExposeCategory::Config, -50, 50, 1, 2},   // -0.5..0.5 step 0.01
    {"display_1", ExposeType::Binary, Access::StateSet, nullptr, "Display on/off", nullptr, 0, ExposeCategory::Config},
    {"reset_pairing_2", ExposeType::Enum, Access::Set, nullptr, "Reset Zigbee pairing (device leaves the network)", kLb_RESET_f599b5, sizeof(kLb_RESET_f599b5) / sizeof(kLb_RESET_f599b5[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBind_Sensor_Unit_TP1_Z[] = { {0, 0x0402}, {0, 0x0403}, {0, 0x000F} };
constexpr ReportingSpec kRep_Sensor_Unit_TP1_Z[] = {
    {0, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
    {0, 0x0403, 0x0000, 0x29, 10, 3600, 5, 0x0000},
    {0, 0x000F, 0x0055, 0x10, 1, 60, 1, 0x0000},
};
constexpr std::uint8_t kRead0_Sensor_Unit_TP1_Z[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1_Sensor_Unit_TP1_Z[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2_Sensor_Unit_TP1_Z[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead3_Sensor_Unit_TP1_Z[] = { 0x55, 0x00, 0x55, 0x00 };
constexpr std::uint8_t kRead4_Sensor_Unit_TP1_Z[] = { 0x55, 0x00 };
constexpr ConfigStep kSteps_Sensor_Unit_TP1_Z[] = {
    { ConfigStepOp::Read, 0, 0x0402, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0_Sensor_Unit_TP1_Z, sizeof(kRead0_Sensor_Unit_TP1_Z), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0403, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1_Sensor_Unit_TP1_Z, sizeof(kRead1_Sensor_Unit_TP1_Z), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x000F, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2_Sensor_Unit_TP1_Z, sizeof(kRead2_Sensor_Unit_TP1_Z), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x000D, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead3_Sensor_Unit_TP1_Z, sizeof(kRead3_Sensor_Unit_TP1_Z), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0010, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead4_Sensor_Unit_TP1_Z, sizeof(kRead4_Sensor_Unit_TP1_Z), 0, 0x0000 },
};
static constexpr const auto& kEndpoints_Sensor_Unit_TP1_Z = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr const char* kSkip_Sensor_Unit_TP1_Z[] = {
    "pressure", "sensor_status", "temperature",
};
constexpr const char* kModels_Sensor_Unit_TP1_Z[] = { "Sensor Unit TP1 Z" };

}  // namespace

extern const PreparedDefinition kDef_Sensor_Unit_TP1_Z{
    .zigbee_models=kModels_Sensor_Unit_TP1_Z, .zigbee_models_count=sizeof(kModels_Sensor_Unit_TP1_Z)/sizeof(kModels_Sensor_Unit_TP1_Z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Sensor Unit TP1 Z", .vendor="AsteroID",
    .meta=nullptr, .exposes=kExp_Sensor_Unit_TP1_Z, .exposes_count=sizeof(kExp_Sensor_Unit_TP1_Z)/sizeof(kExp_Sensor_Unit_TP1_Z[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_Sensor_Unit_TP1_Z, .from_zigbee_count=sizeof(kFz_Sensor_Unit_TP1_Z)/sizeof(kFz_Sensor_Unit_TP1_Z[0]),
    .to_zigbee=kTz_Sensor_Unit_TP1_Z, .to_zigbee_count=sizeof(kTz_Sensor_Unit_TP1_Z)/sizeof(kTz_Sensor_Unit_TP1_Z[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_Sensor_Unit_TP1_Z, .bindings_count=sizeof(kBind_Sensor_Unit_TP1_Z)/sizeof(kBind_Sensor_Unit_TP1_Z[0]),
    .reports=kRep_Sensor_Unit_TP1_Z, .reports_count=sizeof(kRep_Sensor_Unit_TP1_Z)/sizeof(kRep_Sensor_Unit_TP1_Z[0]),
    .config_steps=kSteps_Sensor_Unit_TP1_Z, .config_steps_count=sizeof(kSteps_Sensor_Unit_TP1_Z)/sizeof(kSteps_Sensor_Unit_TP1_Z[0]),
    .endpoint_map=kEndpoints_Sensor_Unit_TP1_Z, .endpoint_map_count=sizeof(kEndpoints_Sensor_Unit_TP1_Z)/sizeof(kEndpoints_Sensor_Unit_TP1_Z[0]),
    .endpoint_skip_keys=kSkip_Sensor_Unit_TP1_Z, .endpoint_skip_keys_count=sizeof(kSkip_Sensor_Unit_TP1_Z)/sizeof(kSkip_Sensor_Unit_TP1_Z[0]),
};

}  // namespace zhc::devices::asteroid
