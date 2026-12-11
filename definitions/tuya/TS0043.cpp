// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0043 3-button scene switch (non-DP, genOnOff commands).
// z2m-source: tuya.ts #TS0043 (:9030): tuyaBase() + [tuya.fz.on_off_action, fz.battery], exposes [battery, action 1_single .. 3_hold],
// configure = tuya.configureMagicPacket, no battery reporting (z2m #8072): the definition handles genPowerCfg itself, so the hub's
// genPowerCfg supplement (bind + report) stays off.
#include "definitions/_generic/_shared.hpp"   // ::zhc::generic::kFzBattery
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// 3-button device: cmd 0xFD payload 0/1/2 + src_endpoint 1..3 →
// "1_single".."3_hold" matching z2m action enum.
const FzConverter* const kFz[] = { &::zhc::tuya::kFzTuyaActionPerEp, &::zhc::generic::kFzBattery };
constexpr const char* kActionValues[] = {
    "1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold",
    "3_single", "3_double", "3_hold",
};
constexpr const char* kModels[] = { "TS0043" };
}

// z2m exposes: e.battery(), e.action([...]) — no voltage.
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActionValues,
     sizeof(kActionValues) / sizeof(kActionValues[0]), ExposeCategory::Diagnostic},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;


constexpr WhiteLabel kWhiteLabels_TS0043[] = {
    {"Smart9","S9TSZGB"},
    {"Lonsonho","TS0043"},
    {"LoraTap","SS600ZB"},
};
extern const PreparedDefinition kDefTS0043{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0043",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_TS0043, .white_labels_count=sizeof(kWhiteLabels_TS0043)/sizeof(kWhiteLabels_TS0043[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    // z2m configure = tuya.configureMagicPacket: some remotes send nothing until the genBasic read arrives.
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}
