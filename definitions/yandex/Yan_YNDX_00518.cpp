// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yandex YNDX-00518 — graduated from generated/ (vendor-parity sweep).
// Thermostatic radiator valve. z2m wires m.thermostat() over hvacThermostat
// (0x0201): LocalTemperature (0x0000), OccupiedHeatingSetpoint (0x0012) and
// localTemperatureCalibration, plus m.onOff() and a child_lock / display_flip /
// calibrated trio. The generated def decoded ONLY genOnOff + battery and bound
// neither hvacThermostat nor any decoder for it — so the entire thermostat
// surface (local_temperature, setpoint, mode) was missing from the shadow.
//
// Wire the generic thermostat read decoder (kFzThermostat → local_temperature,
// current_heating_setpoint, system_mode) and the matching write encoder
// (kTzThermostat: setpoint °C with x100 scaling + system_mode), plus the
// already-built Yandex display_flip write. Exposes kept FLAT (project rule —
// no ExposeType::Climate). local_temperature_calibration (0x0010), child_lock
// (hvacUserInterfaceCfg) and the manuSpecific `calibrated` flag still need
// generic helpers that do not exist yet → deferred (INFRA).
// z2m-source: yandex.ts #YNDX-00518 (m.thermostat() + m.onOff()).
// W6-T4: z2m fz.thermostat names / tz.thermostat_* writers (z2m-source: yandex.ts #YNDX-00518).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/yandex/_shared.hpp"  // kTzYxDisplayFlip

namespace zhc::devices::yandex {
namespace {
// W6-T4b: z2m settings (child_lock, auto_calibration) — attribute writes / reports as z2m's converters.
// z2m expose / converter words (W6-H2 fix 1): the converter writes 1 only for its on word.
constexpr ::zhc::generic::ZclWriteLookup kW6b_YNDX_00518_0_specWords[] = {{"LOCK", 1}, {"UNLOCK", 0}};
constexpr ::zhc::generic::ZclWriteSpec kW6b_YNDX_00518_0_spec{"child_lock", 0x0001, 0x30, 0x0000, kW6b_YNDX_00518_0_specWords, sizeof(kW6b_YNDX_00518_0_specWords) / sizeof(kW6b_YNDX_00518_0_specWords[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kW6b_YNDX_00518_0_tz = ::zhc::generic::zcl_write_tz("hvacUserInterfaceCfg", 0x0204, &kW6b_YNDX_00518_0_spec);
constexpr ::zhc::generic::ZclWriteSpec kW6b_YNDX_00518_1_spec{"auto_calibration", 0x000F, 0x10, 0x132F, nullptr, 0, ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kW6b_YNDX_00518_1_tz = ::zhc::generic::zcl_write_tz("manuSpecificYandex", 0xFC03, &kW6b_YNDX_00518_1_spec);
constexpr ::zhc::generic::ZclAttrRow kW6b_YNDX_00518_m0_rows[] = {{0x0001, "child_lock", 1, nullptr, static_cast<std::uint8_t>(0), ::zhc::generic::kZclAttrFlagBool}};
constexpr ::zhc::generic::ZclAttrMap kW6b_YNDX_00518_m0{kW6b_YNDX_00518_m0_rows, sizeof(kW6b_YNDX_00518_m0_rows) / sizeof(kW6b_YNDX_00518_m0_rows[0]), 0x0000};
constexpr FzConverter kW6b_YNDX_00518_m0_fz = ::zhc::generic::zcl_attr_fz("hvacUserInterfaceCfg", &kW6b_YNDX_00518_m0);
constexpr ::zhc::generic::ZclAttrRow kW6b_YNDX_00518_m1_rows[] = {{0x000F, "auto_calibration", 1, nullptr, static_cast<std::uint8_t>(0), ::zhc::generic::kZclAttrFlagBool}};
constexpr ::zhc::generic::ZclAttrMap kW6b_YNDX_00518_m1{kW6b_YNDX_00518_m1_rows, sizeof(kW6b_YNDX_00518_m1_rows) / sizeof(kW6b_YNDX_00518_m1_rows[0]), 0x132F};
constexpr FzConverter kW6b_YNDX_00518_m1_fz = ::zhc::generic::zcl_attr_fz("manuSpecificYandex", &kW6b_YNDX_00518_m1);
const FzConverter* const kFz_YNDX_00518[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::generic::kFzBattery,
    &kW6b_YNDX_00518_m0_fz,
    &kW6b_YNDX_00518_m1_fz,
};
const TzConverter* const kTz_YNDX_00518[] = {
    &kW6b_YNDX_00518_0_tz,
    &kW6b_YNDX_00518_1_tz,
    &::zhc::generic::kTzThermostatLocalTemperatureCalibration,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzThermostat,
    &::zhc::yandex::kTzYxDisplayFlip,
};
constexpr const char* kModels_YNDX_00518[] = { "YNDX-00518" };

}  // namespace


// --- exposes / bindings (graduated; flat thermostat surface) ---
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"display_flip", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -2, 2},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"auto_calibration", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},  // genOnOff
    {1, 0x0201},  // hvacThermostat (local_temperature / setpoint / system_mode)
    {1, 0x0001},  // genPowerCfg
};
// --- end ---

extern const PreparedDefinition kDef_YNDX_00518{
    .zigbee_models=kModels_YNDX_00518, .zigbee_models_count=sizeof(kModels_YNDX_00518)/sizeof(kModels_YNDX_00518[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YNDX-00518", .vendor="Yandex",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_YNDX_00518, .from_zigbee_count=sizeof(kFz_YNDX_00518)/sizeof(kFz_YNDX_00518[0]),
    .to_zigbee=kTz_YNDX_00518, .to_zigbee_count=sizeof(kTz_YNDX_00518)/sizeof(kTz_YNDX_00518[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::yandex
