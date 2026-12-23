// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Climax KP-23EL-ZBS-ACE — typed-IAS audit 2026-04-29a.
// Remote keypad — z2m fz: ias_keypad + battery + command_arm + command_panic +
// command_emergency. ZHC wires kFzBattery + kFzIas (tamper/battery_low, the
// ias_keypad role) + kFzIasAceArm (action + action_code + action_zone)
// + kFzIasAcePanic (action="panic"). command_emergency has no typed converter
// in zhc::generic yet — see CLIMAX_PARITY.md PARTIAL note. Spurious kFzOnOff +
// kTzOnOff + state expose dropped (z2m has no fz.on_off / tz.on_off here).
// z2m-source: climax.ts #KP-23EL-ZBS-ACE.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::climax {
namespace {
namespace g = ::zhc::generic;
constexpr g::IasZoneAlarmCfg kIas{nullptr, nullptr, g::kIasTamper | g::kIasBatteryLow, false};
constexpr FzConverter kFzIas = g::ias_zone_alarm_fz(&kIas);
const FzConverter* const kFz_KP_23EL_ZBS_ACE[] = {
    &::zhc::generic::kFzBattery,
    &kFzIas,
    &::zhc::generic::kFzIasAceArm,
    &::zhc::generic::kFzIasAcePanic,
    &::zhc::generic::kFzIasAceEmergency,
};
constexpr const char* kModels_KP_23EL_ZBS_ACE[] = { "KP-ACE_00.00.03.12TC", "KP-ACE_00.00.03.11TC" };

}  // namespace


constexpr const char* kAutoOpts_KP_23EL_ZBS_ACE_action[] = {"emergency", "panic", "disarm", "arm_all_zones", "arm_day_zones"};
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0): action ---
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts_KP_23EL_ZBS_ACE_action, 5},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_93ec596fa9ee;

extern const PreparedDefinition kDef_KP_23EL_ZBS_ACE{
    .zigbee_models=kModels_KP_23EL_ZBS_ACE, .zigbee_models_count=sizeof(kModels_KP_23EL_ZBS_ACE)/sizeof(kModels_KP_23EL_ZBS_ACE[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="KP-23EL-ZBS-ACE", .vendor="Climax",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_KP_23EL_ZBS_ACE, .from_zigbee_count=sizeof(kFz_KP_23EL_ZBS_ACE)/sizeof(kFz_KP_23EL_ZBS_ACE[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::climax
