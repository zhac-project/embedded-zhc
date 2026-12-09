// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Bitron AV2010/24 — hand-rewritten 2026-04-28.
// Optical smoke detector (hardware version v1).
// z2m-source: bitron.ts #AV2010/24.
//
// z2m bundle: fz.ias_smoke_alarm_1 + tz.warning
//   exposes [smoke, battery_low, tamper, warning].
//
// Mapped:
//   kFzIasSmokeAlarm — ssIasZone status → "smoke" + "tamper" + "battery_low".
//   kTzWarning       — ssIasWd warning command.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_wd.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::bitron {
namespace {
static constexpr const auto& kFz_AV2010_24 = ::zhc::shared_tables::kTbl_FzPtr_32d906c9763c;
static constexpr const auto& kTz_AV2010_24 = ::zhc::shared_tables::kTbl_TzPtr_14e892a6e0ee;
constexpr const char* kModels_AV2010_24[] = { "AV2010/24", "902010/24" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_4932aa275df6;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_46850176eeef;

extern const PreparedDefinition kDef_AV2010_24{
    .zigbee_models=kModels_AV2010_24, .zigbee_models_count=sizeof(kModels_AV2010_24)/sizeof(kModels_AV2010_24[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="AV2010/24", .vendor="Bitron",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_AV2010_24, .from_zigbee_count=sizeof(kFz_AV2010_24)/sizeof(kFz_AV2010_24[0]),
    .to_zigbee=kTz_AV2010_24, .to_zigbee_count=sizeof(kTz_AV2010_24)/sizeof(kTz_AV2010_24[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::bitron
