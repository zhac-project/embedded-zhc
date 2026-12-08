// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Owon AC221 — uses shared owon converters.
// AC controller / IR blaster
// Parity fix: z2m exposes a cooling setpoint (.withSetpoint("occupied_cooling_
// setpoint", ...)) decoded by fz.thermostat from hvacThermostat attr 0x0011.
// The generic kFzThermostat decodes only 0x0000/0x0012/0x001C, so
// current_cooling_setpoint was a dead expose. Wired kFzOwonThermostatExtras.
// ac_louver_position was dead too (nothing coded 0x0045); now on the shared
// kFz/kTzAcLouverPosition (z2m v26.125.0 writes 1 for fully_closed).
// z2m-source: owon.ts #AC221 + fromZigbee.ts fz.thermostat.
// W6-T4: z2m fz.thermostat names / tz.thermostat_* writers (z2m-source: owon.ts #AC221).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/owon/_shared.hpp"

namespace zhc::devices::owon {
namespace {
const FzConverter* const kFz_AC221[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::owon::kFzOwonThermostatExtras,
    &::zhc::generic::kFzFanMode,
    &::zhc::generic::kFzAcLouverPosition,
};
const TzConverter* const kTz_AC221[] = {
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatOccupiedCoolingSetpoint,
    &::zhc::generic::kTzThermostat,
    &::zhc::generic::kTzAcLouverPosition,
};
constexpr const char* kModels_AC221[] = { "AC221", "AC221_019E" };

}  // namespace


// z2m: same as AC201 plus manuSpecificOwonAc cluster (0xffac) for one-key pairing,
// writePairingCode, readPairingCode commands. Manufacturer-specific cluster handlers
// (mfgcode OWON_TECHNOLOGY_INC) are runtime-blocked: no ZHC infra to register them.
// TODO(zhc): wire manuSpec OWON cluster 0xffac when vendor command framework lands.
constexpr const char* kW6V_AC221_sm_system_mode[] = {"off", "heat", "cool", "auto", "dry", "fan_only"};
constexpr Expose kAutoExposes[] = {
    {"local_temperature",        ExposeType::Numeric, Access::State,    "°C", nullptr, nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"current_cooling_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kW6V_AC221_sm_system_mode, sizeof(kW6V_AC221_sm_system_mode) / sizeof(kW6V_AC221_sm_system_mode[0])},
    {"fan_mode",                 ExposeType::Enum,    Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"ac_louver_position",       ExposeType::Enum,    Access::StateSet, nullptr, nullptr, ::zhc::generic::kAcLouverPositions, 5},
    {"occupied_cooling_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 8, 30},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0201},  // hvacThermostat
    {1, 0x0202},  // hvacFanCtrl
};

extern const PreparedDefinition kDef_AC221{
    .zigbee_models=kModels_AC221, .zigbee_models_count=sizeof(kModels_AC221)/sizeof(kModels_AC221[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="AC221", .vendor="Owon",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_AC221, .from_zigbee_count=sizeof(kFz_AC221)/sizeof(kFz_AC221[0]),
    .to_zigbee=kTz_AC221, .to_zigbee_count=sizeof(kTz_AC221)/sizeof(kTz_AC221[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::owon
