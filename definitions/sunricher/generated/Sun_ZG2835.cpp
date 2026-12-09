// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher ZG2835 knob — generated copy, hand-edited for z2m v26.133.0.
// ZG2835 (remote / scene emitter — no toZigbee): on / off / move_to_level
// actions, plus (new since v26.125.0) m.battery({voltage, voltageReporting}):
// batteryPercentageRemaining / 2 -> battery %, batteryVoltage x 100 -> mV.
// genPowerCfg is bound; only the voltage is reported (1 h .. max, change 10 x 100 mV),
// as upstream asks; the percentage reporting row is not ported (house rule).
// z2m-source: sunricher.ts #ZG2835.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
const FzConverter* const kFz_ZG2835[] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandMoveToLevel, &::zhc::generic::kFzCommandMoveToLevelWithOnOff,
    &::zhc::generic::kFzBattery,
};

constexpr const char* kModels_ZG2835[] = { "ZG2835" };

constexpr const char* kActions_ZG2835[] = {
    "on",
    "off",
    "brightness_move_to_level",
};

constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_ZG2835, sizeof(kActions_ZG2835)/sizeof(kActions_ZG2835[0])},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_336f980f3a96;
constexpr ReportingSpec kReports_ZG2835[] = {
    {1, 0x0001, 0x0020, 0x20, 3600, 65000, 10, 0},   // batteryVoltage (voltageReporting)
};

}  // namespace

extern const PreparedDefinition kDef_ZG2835{
    .zigbee_models=kModels_ZG2835, .zigbee_models_count=sizeof(kModels_ZG2835)/sizeof(kModels_ZG2835[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZG2835", .vendor="Sunricher",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZG2835, .from_zigbee_count=sizeof(kFz_ZG2835)/sizeof(kFz_ZG2835[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports_ZG2835, .reports_count=sizeof(kReports_ZG2835)/sizeof(kReports_ZG2835[0]),
};

}  // namespace zhc::devices::sunricher
