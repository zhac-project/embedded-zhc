// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0046 6-button scene remote — manual override of generated/Gen_TS0046.cpp (no longer registered).
// z2m-source: tuya.ts #TS0046 (:16796): tuyaBase() + fromZigbee [tuya.fz.on_off_action, fz.battery], exposes [battery, action
// 1_single .. 6_hold], configure = tuya.configureMagicPacket, NO battery reporting (z2m #8072). The definition decodes genPowerCfg
// itself and exposes the battery, so the hub's genPowerCfg supplement (bind + report) stays off. on_off_action prefixes the button
// number on a device with more than one endpoint (lib/tuya.ts:4057-4058): the six-endpoint TS0046 publishes `1_single` .. `6_hold`.
#include "definitions/_generic/_shared.hpp"   // ::zhc::generic::kFzBattery
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzTuyaActionPerEp,
    &::zhc::generic::kFzBattery,
};
constexpr const char* kActionValues[] = {
    "1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold",
    "3_single", "3_double", "3_hold", "4_single", "4_double", "4_hold",
    "5_single", "5_double", "5_hold", "6_single", "6_double", "6_hold",
};
constexpr const char* kModels[] = { "TS0046" };
}

// z2m exposes: e.battery(), e.action([...]) — no voltage.
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActionValues,
     sizeof(kActionValues) / sizeof(kActionValues[0]), ExposeCategory::Diagnostic},
};

// genOnOff + manuSpecificTuya, as the generated definition had them (z2m binds neither; not changed here).
static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;

constexpr WhiteLabel kWhiteLabels_TS0046[] = {
    {"LoraTap","SS9600ZB"},
};
extern const PreparedDefinition kDefTS0046{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0046",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_TS0046, .white_labels_count=sizeof(kWhiteLabels_TS0046)/sizeof(kWhiteLabels_TS0046[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    // z2m configure = tuya.configureMagicPacket: some remotes send nothing until the genBasic read arrives.
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}
