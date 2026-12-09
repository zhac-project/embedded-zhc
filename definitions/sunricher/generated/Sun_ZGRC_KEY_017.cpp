// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sunricher ZGRC-KEY-017 — auto-generated.
// ZGRC-KEY-017 (remote / scene emitter — no toZigbee).
// z2m-source: sunricher.ts #ZGRC-KEY-017.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
static constexpr const auto& kFz_ZGRC_KEY_017 = ::zhc::shared_tables::kTbl_FzPtr_3e0e4bc45df7;

constexpr const char* kModels_ZGRC_KEY_017[] = { "ZGRC-KEY-017" };

constexpr const char* kActions_ZGRC_KEY_017[] = {
    "on",
    "off",
    "brightness_step_up",
    "brightness_step_down",
    "brightness_move_up",
    "brightness_move_down",
    "brightness_stop",
    "color_temperature_move",
    "hue_move",
    "color_move",
    "recall_*",
};

constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_ZGRC_KEY_017, sizeof(kActions_ZGRC_KEY_017)/sizeof(kActions_ZGRC_KEY_017[0])},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_34f0139a93d0;

static constexpr const auto& kEndpoints_ZGRC_KEY_017 = ::zhc::shared_tables::kTbl_EndpointLabel_5738882a5639;

}  // namespace

extern const PreparedDefinition kDef_ZGRC_KEY_017{
    .zigbee_models=kModels_ZGRC_KEY_017, .zigbee_models_count=sizeof(kModels_ZGRC_KEY_017)/sizeof(kModels_ZGRC_KEY_017[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZGRC-KEY-017", .vendor="Sunricher",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZGRC_KEY_017, .from_zigbee_count=sizeof(kFz_ZGRC_KEY_017)/sizeof(kFz_ZGRC_KEY_017[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .endpoint_map       = kEndpoints_ZGRC_KEY_017,
    .endpoint_map_count = sizeof(kEndpoints_ZGRC_KEY_017)/sizeof(kEndpoints_ZGRC_KEY_017[0]),
};

}  // namespace zhc::devices::sunricher
