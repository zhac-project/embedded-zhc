// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EFEKTA EFEKTA_Air_Monitor (z2m v26.139.0, modernExtend only).
// W6-T5: written from z2m's own extends (m.numeric / m.binary / m.enumLookup with their cluster, attribute,
// type, scale and precision; m.battery / m.light / m.co2 / m.illuminance on the generic converters) and
// configure (binds, reporting, reads) as z2m's configure runs it. Shared converters: efekta/_attrs.hpp.
// z2m-source: efekta.ts #EFEKTA_Air_Monitor.
#include "definitions/efekta/_attrs.hpp"

namespace zhc::devices::efekta {

namespace {

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzCO2,
    &kFz_Time_bb5612,
    &kFz_PowerCfg_a01005,
    &kFz_CO2_f962a3,
};
const TzConverter* const kTz[] = {
    &kTz_report_delay_3efd37,
    &kTz_power_mode_9d7949,
    &kTz_forced_recalibration_753fbb,
    &kTz_manual_forced_recalibration_08e745,
    &kTz_automatic_scal_a0472f,
    &kTz_factory_reset_co2_8db2ec,
};
constexpr Expose kExp[] = {
    {"co2", ExposeType::Numeric, Access::State, "ppm", "Measured value", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"uptime", ExposeType::Numeric, Access::State, "Hours", "Uptime", nullptr, 0, ExposeCategory::State},
    {"report_delay", ExposeType::Numeric, Access::StateSet, "sec", "Setting the sensor report delay. Setting the time in seconds (20-1800), by default 60 seconds", nullptr, 0, ExposeCategory::Config, 20, 1800, 0},
    {"power_mode", ExposeType::Enum, Access::StateSet, nullptr, "Set power mode", kLb_Fast_479b8b, sizeof(kLb_Fast_479b8b) / sizeof(kLb_Fast_479b8b[0]), ExposeCategory::Config},
    {"forced_recalibration", ExposeType::Binary, Access::StateSet, nullptr, "Start FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config},
    {"manual_forced_recalibration", ExposeType::Numeric, Access::StateSet, "ppm", "Start Manual FRC (Perform Forced Recalibration of the CO2 Sensor)", nullptr, 0, ExposeCategory::Config, 0, 5000, 0},
    {"automatic_scal", ExposeType::Binary, Access::StateSet, nullptr, "Automatic self calibration", nullptr, 0, ExposeCategory::Config},
    {"factory_reset_co2", ExposeType::Binary, Access::StateSet, nullptr, "Factory Reset CO2 sensor", nullptr, 0, ExposeCategory::Config},
};
constexpr const char* kModels[] = { "EFEKTA_Air_Monitor" };

}  // namespace

extern const PreparedDefinition kDef_EFEKTA_Air_Monitor{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EFEKTA_Air_Monitor", .vendor="Efekta",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::efekta
