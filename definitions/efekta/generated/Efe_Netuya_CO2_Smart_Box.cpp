// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA Netuya_CO2_Smart_Box (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// identify: added by the hub when the descriptors list genIdentify (W6-T2).
// z2m-source: efekta.ts #Netuya_CO2_Smart_Box.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzCO2,
    &kFz_Time_d9d494,
    &kFz_LevelCtrl_e91db9,
    &kFz_CO2_b2856e,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &kTz_night_onoff_backlight_ecbb53,
    &kTz_night_on_backlight_9a386c,
    &kTz_night_off_backlight_8a35ef,
    &kTz_alarm_416644,
    &kTz_alarm_volume_464d5f,
    &kTz_alarm_level_39a4d1,
    &kTz_calibration_mode_a54ceb,
    &kTz_forced_recalibration_753fbb,
    &kTz_factory_reset_co2_8db2ec,
    &kTz_manual_forced_recalibration_08e745,
    &kTz_invert_logic_onoff_d76072,
    &kTz_enable_co2_gas_a4e2d6,
    &kTz_high_co2_gas_229df5,
    &kTz_low_co2_gas_485b86,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"lifetime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"night_onoff_backlight", ExposeType::Binary, Access::StateSet, nullptr, "Complete shutdown of the backlight at night mode", nullptr, 0, ExposeCategory::Config},
    {"night_on_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode activation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"night_off_backlight", ExposeType::Numeric, Access::StateSet, "Hr", "Night mode deactivation time", nullptr, 0, ExposeCategory::Config, 0, 23, 0},
    {"alarm", ExposeType::Binary, Access::StateSet, nullptr, "Enable alarm", nullptr, 0, ExposeCategory::Config},
    {"alarm_volume", ExposeType::Numeric, Access::StateSet, nullptr, "Set alarm volume", nullptr, 0, ExposeCategory::Config, 0, 10, 0},
    {"alarm_level", ExposeType::Numeric, Access::StateSet, "ppm", "Set alarm level", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"calibration_mode", ExposeType::Binary, Access::StateSet, nullptr, "Set calibration mode of the CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"forced_recalibration", ExposeType::Binary, Access::StateSet, nullptr, "Start FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config},
    {"factory_reset_co2", ExposeType::Binary, Access::StateSet, nullptr, "Factory Reset CO2 sensor", nullptr, 0, ExposeCategory::Config},
    {"manual_forced_recalibration", ExposeType::Numeric, Access::StateSet, "ppm", "Start Manual FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config, 0, 5000, 0},
    {"invert_logic_onoff", ExposeType::Binary, Access::StateSet, nullptr, "Enable invert logic onoff", nullptr, 0, ExposeCategory::Config},
    {"enable_co2_gas", ExposeType::Binary, Access::StateSet, nullptr, "Enable CO2 Gas Control", nullptr, 0, ExposeCategory::Config},
    {"high_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting High CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
    {"low_co2_gas", ExposeType::Numeric, Access::StateSet, "ppm", "Setting Low CO2 Gas Border", nullptr, 0, ExposeCategory::Config, 400, 5000, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x040D}, {1, 0x0006}, {1, 0x0008} };
constexpr ReportingSpec kRep[] = {
    {1, 0x040D, 0x0000, 0x39, 10, 600, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
    {1, 0x0008, 0x0000, 0x20, 600, 3600, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x0A, 0x40, 0x0B, 0x40, 0x0C, 0x40 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 0, 0x0300, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0006, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead1, sizeof(kRead1), 0, 0x0000 },
    { ConfigStepOp::Read, 0, 0x0008, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead2, sizeof(kRead2), 0, 0x0000 },
};
constexpr const char* kModels[] = { "Netuya_CO2_Smart_Box", "Netuya_CO2_Smart_Box_PA" };

}  // namespace

extern const PreparedDefinition kDef_Netuya_CO2_Smart_Box{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Netuya_CO2_Smart_Box", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::efekta
