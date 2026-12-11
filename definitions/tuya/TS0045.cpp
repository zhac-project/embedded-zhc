// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0045 5-button scene remote.
// z2m-source: tuya.ts #TS0045 (:16766; z2m pins _TZ3000_qfhhb5y4, the bare model here is broader): tuyaBase() + [tuya.fz.on_off_action,
// fz.battery], exposes [battery, action 1_single .. 5_hold], configure = tuya.configureMagicPacket, no battery reporting (z2m #8072):
// the definition handles genPowerCfg itself, so the hub's genPowerCfg supplement (bind + report) stays off.
#include "definitions/_generic/_shared.hpp"   // ::zhc::generic::kFzBattery
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// 5-button device: cmd 0xFD payload 0/1/2 + src_endpoint 1..5 →
// "1_single".."5_hold". Same wire shape as the rest of the TS004X family.
const FzConverter* const kFz[] = { &::zhc::tuya::kFzTuyaActionPerEp, &::zhc::generic::kFzBattery };
constexpr const char* kActionValues[] = {
    "1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold",
    "3_single", "3_double", "3_hold", "4_single", "4_double", "4_hold",
    "5_single", "5_double", "5_hold",
};
constexpr const char* kModels[] = { "TS0045" };
}

// z2m exposes: e.battery(), e.action([...]) — no voltage.
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActionValues,
     sizeof(kActionValues) / sizeof(kActionValues[0]), ExposeCategory::Diagnostic},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;

extern const PreparedDefinition kDefTS0045{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0045",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    // z2m configure = tuya.configureMagicPacket: some remotes send nothing until the genBasic read arrives.
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}
