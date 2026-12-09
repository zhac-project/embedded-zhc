// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yandex YNDX_00527 — graduated from generated/ (vendor-parity sweep).
// Leak sensor. z2m uses `m.iasZoneAlarm({zoneType:"water_leak"})` which emits
// the semantic key `water_leak` (zoneStatus bit 0). The generated def lowered
// the generic kFzIasZone (bare key "alarm"), which never matched the declared
// expose — the primary state never reached the shadow. Swap in the typed
// kFzIasWaterLeakAlarm (emits "water_leak" directly).
// z2m-source: yandex.ts #YNDX_00527 (m.iasZoneAlarm zoneType:"water_leak").
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::yandex {
namespace {
static constexpr const auto& kFz_YNDX_00527 = ::zhc::shared_tables::kTbl_FzPtr_373c13b0beb6;

constexpr const char* kModels_YNDX_00527[] = { "YNDX-00527" };

}  // namespace


// --- exposes / bindings (graduated; semantic IAS key) ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b0a336a20fb8;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;
// --- end auto-generated block ---

extern const PreparedDefinition kDef_YNDX_00527{
    .zigbee_models=kModels_YNDX_00527, .zigbee_models_count=sizeof(kModels_YNDX_00527)/sizeof(kModels_YNDX_00527[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YNDX_00527", .vendor="Yandex",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_YNDX_00527, .from_zigbee_count=sizeof(kFz_YNDX_00527)/sizeof(kFz_YNDX_00527[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::yandex
