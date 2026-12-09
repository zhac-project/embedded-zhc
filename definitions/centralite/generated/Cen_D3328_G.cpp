// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Centralite 3328-G — hand-rewritten 2026-04-28.
// 3-Series micro motion sensor.
// z2m-source: centralite.ts #3328-G.
//
// z2m bundle: fz.ias_occupancy_alarm_2 + fz.temperature
//   exposes [occupancy, battery_low, tamper, temperature].
//
// Mapped:
//   kFzIasMotionAlarm — ssIasZone status → "occupancy" + "tamper" + "battery_low".
//                       z2m's `ias_occupancy_alarm_2` reads bit 1 (alarm_2);
//                       the generic decoder currently exposes bit 0 (alarm_1).
//                       Output key matches; underlying bit selection is a known
//                       gap to revisit when a `kFzIasMotionAlarm2` lands.
//   kFzTemperature    — msTemperatureMeasurement → "temperature"
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::centralite {
namespace {
const FzConverter* const kFz_D3328_G[] = {
    &::zhc::generic::kFzIasMotionAlarm2,
    &::zhc::generic::kFzTemperature,
};

constexpr const char* kModels_D3328_G[] = { "3328-G" };

constexpr Expose kAutoExposes[] = {
    {"occupancy",   ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper",      ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_53f2ab3209ed;
}  // namespace

extern const PreparedDefinition kDef_D3328_G{
    .zigbee_models=kModels_D3328_G, .zigbee_models_count=sizeof(kModels_D3328_G)/sizeof(kModels_D3328_G[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3328-G", .vendor="Centralite",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D3328_G, .from_zigbee_count=sizeof(kFz_D3328_G)/sizeof(kFz_D3328_G[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::centralite
