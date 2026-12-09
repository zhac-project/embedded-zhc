// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: uses shared stelpro converters. Graduated from generated/ to
// wire keypad_lockout decode+write (z2m fz.hvac_user_interface +
// tz.thermostat_keypad_lockout); the expose was declared StateSet but
// neither converter was wired, so it was a dead attribute.
// Stelpro SMT402AD — Maestro, line-voltage thermostat (anti-dust
// variant). z2m-source: stelpro.ts #SMT402AD (fzLocal.stelpro_
// thermostat + fz.hvac_user_interface + fz.humidity + outdoor-temp
// manuSpec write at mfgcode 0x1185).
#include "definitions/_generic/_shared.hpp"
#include "definitions/stelpro/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::stelpro {
namespace {
const FzConverter* const kFz_SMT402AD[] = {
    &::zhc::stelpro::kFzStelproThermostat,
    &::zhc::stelpro::kFzStelproKeypadLockout,
    &::zhc::generic::kFzHumidity,
};
const TzConverter* const kTz_SMT402AD[] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint, &::zhc::generic::kTzThermostat,
    &::zhc::stelpro::kTzStelproKeypadLockout,
    &::zhc::stelpro::kTzStelproOutdoorTemp,
};
constexpr const char* kModels_SMT402AD[] = { "SMT402AD" };

}  // namespace


// --- hand-authored exposes block. ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_ad4ee5bcde8d;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_a3c0b410f1ff;
// --- end hand-authored block ---

extern const PreparedDefinition kDef_SMT402AD{
    .zigbee_models=kModels_SMT402AD, .zigbee_models_count=sizeof(kModels_SMT402AD)/sizeof(kModels_SMT402AD[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SMT402AD", .vendor="Stelpro",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SMT402AD, .from_zigbee_count=sizeof(kFz_SMT402AD)/sizeof(kFz_SMT402AD[0]),
    .to_zigbee=kTz_SMT402AD, .to_zigbee_count=sizeof(kTz_SMT402AD)/sizeof(kTz_SMT402AD[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::stelpro
