// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF NSPanelP-Router, Router, hand-kept (was auto-generated); SONOFF + MiBoxer parity round (2026-12-10, task 7).
// z2m: fz.linkquality_from_basic only (link quality is transport metadata the hub carries on every frame); no m.forcePowerSource.
// A router, not a controllable device: it carries an identity (model, vendor) and no on/off state, converter or bind.
// z2m-source: sonoff.ts #NSPanelP-Router.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::sonoff {
namespace {
constexpr const char* kModels[] = { "NSPanelP-Router", "Cuber ZLI Router" };
}  // namespace

extern const PreparedDefinition kDef_NSPanelP_Router{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="NSPanelP-Router", .vendor="SONOFF",
    .meta=nullptr, .exposes=nullptr, .exposes_count=0,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=nullptr, .from_zigbee_count=0,
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::sonoff
