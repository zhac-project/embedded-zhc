// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: graduated to fix IAS dead-key + missing temperature.
// Zigbee smart water leak detector with external sensor.
//
// z2m-source: sinope.ts #WL4200S — fromZigbee
//   [fz.ias_water_leak_alarm_1, fz.temperature, fz.battery].
//
// See Sin_WL4200.cpp for rationale: typed kFzIasWaterLeakAlarm (emits
// water_leak) replaces the bare-"alarm" kFzIasZone; the on-board
// temperature sensor (kFzTemperature + 0x0402 bind) is restored.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sinope {
namespace {
static constexpr const auto& kFz_WL4200S = ::zhc::shared_tables::kTbl_FzPtr_67916bea1233;

constexpr const char* kModels_WL4200S[] = { "WL4200S" };

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_90bde3143442;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_bd67f3824e54;

extern const PreparedDefinition kDef_WL4200S{
    .zigbee_models=kModels_WL4200S, .zigbee_models_count=sizeof(kModels_WL4200S)/sizeof(kModels_WL4200S[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WL4200S", .vendor="Sinope",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WL4200S, .from_zigbee_count=sizeof(kFz_WL4200S)/sizeof(kFz_WL4200S[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::sinope
