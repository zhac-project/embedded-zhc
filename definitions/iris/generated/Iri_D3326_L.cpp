// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Iris 3326-L — hand-rewritten 2026-04-28q.
// Motion and temperature sensor.
// z2m-source: iris.ts #3326-L.
//   fromZigbee: [fz.ias_occupancy_alarm_2, fz.temperature, fz.battery]
//   exposes:    [occupancy, battery_low, temperature, battery]
//   Note: z2m's `ias_occupancy_alarm_2` reads bit 1 (alarm_2); the generic
//   `kFzIasMotionAlarm` decoder reads bit 0 (alarm_1). Output key is the same;
//   bit-selection mismatch is a known cross-vendor gap (centralite 3328-G also
//   notes this). Pending `kFzIasMotionAlarm2` landing.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::iris {
namespace {
static constexpr const auto& kFz_D3326_L = ::zhc::shared_tables::kTbl_FzPtr_e7cac6ef6ffc;

constexpr const char* kModels_D3326_L[] = { "3326-L" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_049a6011275f;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_bd67f3824e54;

}  // namespace

extern const PreparedDefinition kDef_D3326_L{
    .zigbee_models=kModels_D3326_L, .zigbee_models_count=sizeof(kModels_D3326_L)/sizeof(kModels_D3326_L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3326-L", .vendor="Iris",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D3326_L, .from_zigbee_count=sizeof(kFz_D3326_L)/sizeof(kFz_D3326_L[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::iris
