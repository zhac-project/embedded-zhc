// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF Dongle-MP10, Dongle Max CC2674P10 with router firmware (modelID Dongle-MP10_ZBRouter).
// As Dongle-PP10: z2m wires only fz.linkquality_from_basic (link quality rides on every frame the hub
// receives) and m.forcePowerSource({powerSource: "Mains (single phase)"}); no exposes, no configure.
// z2m-source: sonoff.ts #Dongle-MP10
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::sonoff {
namespace {
constexpr const char* kModels[] = { "Dongle-MP10_ZBRouter" };
}  // namespace

extern const PreparedDefinition kDef_Dongle_MP10{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Dongle-MP10", .vendor="SONOFF",
    .meta=nullptr, .exposes=nullptr, .exposes_count=0,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=nullptr, .from_zigbee_count=0,
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .power_source_override=0x01,  // ZCL Basic 0x0007 = Mains (single phase)
};

}  // namespace zhc::devices::sonoff
