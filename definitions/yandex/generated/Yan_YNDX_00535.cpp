// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yandex YNDX_00535 — hand-rewritten (vendor-parity sweep 2026-04-28).
// Double gang wireless switch (battery-powered, NO relays). Four virtual
// endpoints: {b1_down: 1, b2_down: 2, b1_up: 3, b2_up: 4}. We surface
// genOnOff cluster commands as `action` plus battery.
// z2m-source: yandex.ts #YNDX-00535.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::yandex {
namespace {
static constexpr const auto& kFz_YNDX_00535 = ::zhc::shared_tables::kTbl_FzPtr_8f4af27f7091;

constexpr const char* kModels_YNDX_00535[] = { "YNDX-00535" };

constexpr ::zhc::EndpointLabel kEndpoints_YNDX_00535[] = { {"b1_down", 1}, {"b2_down", 2}, {"b1_up", 3}, {"b2_up", 4} };

}  // namespace


// --- hand-authored exposes / bindings ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b9683c27ad18;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_7e36563eca51;
// --- end ---

extern const PreparedDefinition kDef_YNDX_00535{
    .zigbee_models=kModels_YNDX_00535, .zigbee_models_count=sizeof(kModels_YNDX_00535)/sizeof(kModels_YNDX_00535[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YNDX_00535", .vendor="Yandex",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_YNDX_00535, .from_zigbee_count=sizeof(kFz_YNDX_00535)/sizeof(kFz_YNDX_00535[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .endpoint_map       = kEndpoints_YNDX_00535,
    .endpoint_map_count = sizeof(kEndpoints_YNDX_00535)/sizeof(kEndpoints_YNDX_00535[0]),
};

}  // namespace zhc::devices::yandex
