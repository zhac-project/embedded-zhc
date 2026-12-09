// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Iris 3320-L — hand-rewritten 2026-04-28q.
// Contact and temperature sensor.
// z2m-source: iris.ts #3320-L.
//   fromZigbee: [fz.ias_contact_alarm_1, fz.temperature, fz.battery]
//   exposes:    [contact, battery_low, temperature, battery]
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::iris {
namespace {
static constexpr const auto& kFz_D3320_L = ::zhc::shared_tables::kTbl_FzPtr_65de77d439d6;

constexpr const char* kModels_D3320_L[] = { "3320-L" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_d69cdd4d7ffd;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_bd67f3824e54;

}  // namespace

extern const PreparedDefinition kDef_D3320_L{
    .zigbee_models=kModels_D3320_L, .zigbee_models_count=sizeof(kModels_D3320_L)/sizeof(kModels_D3320_L[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3320-L", .vendor="Iris",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D3320_L, .from_zigbee_count=sizeof(kFz_D3320_L)/sizeof(kFz_D3320_L[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::iris
