// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0041 1-button scene remote.
// z2m-source: tuya.ts #TS0041 (:8958): tuyaBase() + fromZigbee [tuya.fz.on_off_action, fz.battery], exposes [battery, action
// [single, double, hold]], configure = tuya.configureMagicPacket, NO battery reporting (z2m #8072: it dropped the devices off the
// network). The definition decodes genPowerCfg itself and exposes the battery, so the hub's genPowerCfg supplement (bind +
// report) stays off (zhc_adapter_fallback.cpp base_handles_cluster).
#include "definitions/_generic/_shared.hpp"   // ::zhc::generic::kFzBattery
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// Single-button device: cmd 0xFD payload 0/1/2 → bare "single"/"double"/
// "hold" (matches z2m action enum; z2m adds no `<ep>_` prefix on TS0041 / TS0041A, lib/tuya.ts:4057-4058).
// kFzTuyaActionFlat handles 0xFD (and 0xFC for rotaries — harmless here, button-only).
const FzConverter* const kFz[] = { &::zhc::tuya::kFzTuyaActionFlat, &::zhc::generic::kFzBattery };
constexpr const char* kActionValues[] = { "single", "double", "hold" };
constexpr const char* kModels[] = { "TS0041" };
}

// z2m exposes: e.battery(), e.action([...]).
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActionValues,
     sizeof(kActionValues) / sizeof(kActionValues[0]), ExposeCategory::Diagnostic},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;


constexpr WhiteLabel kWhiteLabels_TS0041[] = {
    {"Tuya","SH-SC07"},
    {"Tuya","MINI-ZSB"},
    {"Nous","LZ4"},
    {"Marmitek","Push_LE"},
    {"Smart9","S9TSZGB"},
    {"Lonsonho","TS0041"},
    {"Benexmart","ZM-sui1"},
};
extern const PreparedDefinition kDefTS0041{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0041",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_TS0041, .white_labels_count=sizeof(kWhiteLabels_TS0041)/sizeof(kWhiteLabels_TS0041[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    // z2m configure = tuya.configureMagicPacket: some remotes send nothing until the genBasic read arrives.
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}
