// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF Dongle-LMG21, Dongle Lite Zigbee MG21 (EFR32MG21) with router firmware, hand-kept (was auto-generated); SONOFF + MiBoxer parity round (2026-12-10, task 7).
// z2m: fz.linkquality_from_basic + m.forcePowerSource Mains (single phase) -> power_source_override.
// A router, not a controllable device: it carries an identity (model, vendor and power source Mains) and no on/off state, converter or bind.
// z2m-source: sonoff.ts #Dongle-LMG21.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::sonoff {
namespace {
constexpr const char* kModels[] = { "Dongle-LMG21_ZBRouter" };
}  // namespace

extern const PreparedDefinition kDef_Dongle_LMG21{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Dongle-LMG21", .vendor="SONOFF",
    .meta=nullptr, .exposes=nullptr, .exposes_count=0,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=nullptr, .from_zigbee_count=0,
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .power_source_override=1,   // ZCL Basic 0x0007 = Mains (single phase)
};

}  // namespace zhc::devices::sonoff
