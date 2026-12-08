// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_eTH_POW (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// z2m-source: efekta.ts #EFEKTA_eTH_POW.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFz_TemperatureMeasurement_a068dd,
    &kFz_RelativeHumidity_ba3217,
    &kFz_PowerCfg_31e0f2,
};
const TzConverter* const kTz[] = {
    &kTz_reading_interval_0cafb1,
    &kTz_heater_309516,
    &kTz_tx_radio_power_17b888,
    &kTz_comparison_previous_data_d692fe,
    &kTz_invert_b165e5,
    &kTz_fastmode_677b21,
};
constexpr Expose kExp[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"mains_voltage", ExposeType::Numeric, Access::State, "V", "Mains voltage", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"reading_interval", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor reading interval in seconds, by default 40 seconds", nullptr, 0, ExposeCategory::Config, 10, 300, 0},
    {"heater", ExposeType::Binary, Access::StateSet, nullptr, "Activation of the sensor heating service mode, 15 minutes", nullptr, 0, ExposeCategory::Config},
    {"tx_radio_power", ExposeType::Enum, Access::StateSet, nullptr, "Set TX Radio Power, dbm", kLb_4dbm_4aa754, sizeof(kLb_4dbm_4aa754) / sizeof(kLb_4dbm_4aa754[0]), ExposeCategory::Config},
    {"comparison_previous_data", ExposeType::Binary, Access::StateSet, nullptr, "Enable сontrol of comparison with previous data", nullptr, 0, ExposeCategory::Config},
    {"invert", ExposeType::Enum, Access::StateSet, nullptr, "Invert display color", kLb_BW_8af5e6, sizeof(kLb_BW_8af5e6) / sizeof(kLb_BW_8af5e6[0]), ExposeCategory::Config},
    {"fastmode", ExposeType::Enum, Access::StateSet, nullptr, "Display refresh mode", kLb_Fast_9e3c6c, sizeof(kLb_Fast_9e3c6c) / sizeof(kLb_Fast_9e3c6c[0]), ExposeCategory::Config},
};
constexpr const char* kModels[] = { "EFEKTA_eTH_POW_E_LR", "EFEKTA_eTH_POW_R_LR", "EFEKTA_eTH_POW_E", "EFEKTA_eTH_POW_E_WT", "EFEKTA_eTH_POW_E_LR_WT", "EFEKTA_eTH_POW_R_LR_WT" };

}  // namespace

extern const PreparedDefinition kDefEfekta_eTH_POW{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_eTH_POW", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::efekta
