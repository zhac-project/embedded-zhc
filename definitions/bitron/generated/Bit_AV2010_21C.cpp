// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Bitron AV2010/21C — hand-rewritten 2026-04-28.
// Ultra-flat magnetic contact sensor.
// z2m-source: bitron.ts #AV2010/21C.
//
// z2m bundle: fz.ias_contact_alarm_1
//   exposes [contact, battery_low].
//
// Mapped:
//   kFzIasContactAlarm — ssIasZone status → "contact" + "tamper" + "battery_low".
//                        z2m omits tamper for this SKU but the generic decoder
//                        always emits it; harmless.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::bitron {
namespace {
static constexpr const auto& kFz_AV2010_21C = ::zhc::shared_tables::kTbl_FzPtr_1683f0ab63fb;

constexpr const char* kModels_AV2010_21C[] = { "AV2010/21C", "902010/21C" };

}  // namespace


constexpr Expose kAutoExposes[] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_46850176eeef;

extern const PreparedDefinition kDef_AV2010_21C{
    .zigbee_models=kModels_AV2010_21C, .zigbee_models_count=sizeof(kModels_AV2010_21C)/sizeof(kModels_AV2010_21C[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="AV2010/21C", .vendor="Bitron",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_AV2010_21C, .from_zigbee_count=sizeof(kFz_AV2010_21C)/sizeof(kFz_AV2010_21C[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::bitron
